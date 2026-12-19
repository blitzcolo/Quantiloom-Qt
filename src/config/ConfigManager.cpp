/**
 * @file ConfigManager.cpp
 * @brief TOML configuration import/export implementation
 */

#include "ConfigManager.hpp"
#include "../PathControlNames.hpp"
#include "../ui/ModeCatalog.hpp"

#include <QFile>
#include <QDir>
#include <QSaveFile>
#include <QRegularExpression>
#include <QStringList>
#include <QFileInfo>
#include <QTextStream>
#include <QLocale>
#include <QDebug>

#include <core/Log.hpp>
#include <postprocess/CameraConfigIO.hpp>
#include <postprocess/PostprocessConfig.hpp>
#include <renderer/LightingParams.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>

// The camera's [sensor] tree is the SDK's serialization, in both directions:
// reading goes through ParseCameraConfig (which also migrates legacy
// unversioned [sensor] keys) and writing through CameraConfigToToml, so the
// GUI and the CLI emit byte-identical sections and the two cannot drift the
// way the hand-rolled writer once drifted from ParseSensorParams (noiseSeed
// was parsed on load and dropped on save for a while).

QString tomlQuoted(const QString& s) {
    QString quoted;
    quoted.reserve(s.size() + 2);
    quoted += QLatin1Char('"');
    for (const QChar c : s) {
        switch (c.unicode()) {
            case '"':  quoted += QLatin1String("\\\""); break;
            case '\\': quoted += QLatin1String("\\\\"); break;
            case '\n': quoted += QLatin1String("\\n");  break;
            case '\r': quoted += QLatin1String("\\r");  break;
            case '\t': quoted += QLatin1String("\\t");  break;
            default:
                if (c.unicode() < 0x20) {
                    quoted += QStringLiteral("\\u%1").arg(int(c.unicode()), 4, 16,
                                                          QLatin1Char('0'));
                } else {
                    quoted += c;
                }
        }
    }
    quoted += QLatin1Char('"');
    return quoted;
}

namespace {

// Rewrites the path-valued keys of a carried [[models]] or [[volumes]] block
// through `rebase`: `file` of a [[models]] entry and `keys_file` of its motion
// table (a [models.motion] section or an inline motion = { ... }); `file` and
// `water_refractive_index` of a [[volumes]] entry and `refractive_index` of its
// [[volumes.components]]. Those are the keys ConfigResolve.cpp and
// MotionSpec.cpp resolve against the config's directory; nothing else in either
// block is a path. The text is edited in place, line by line, so everything else
// the SDK serialised stays as it was, and a value that rebase leaves unchanged
// is not touched at all.
QString rebaseCarriedToml(const QString& toml, const std::function<void(QString&)>& rebase) {
    static const QString kValue =
        QStringLiteral(R"re((?:"((?:[^"\\]|\\.)*)"|'([^']*)'))re");
    static const QRegularExpression fileKey(
        QStringLiteral(R"re(^(\s*file\s*=\s*))re") + kValue);
    static const QRegularExpression keysFileKey(
        QStringLiteral(R"re((?<![\w.-])(keys_file\s*=\s*))re") + kValue);
    static const QRegularExpression waterIndexKey(
        QStringLiteral(R"re(^(\s*water_refractive_index\s*=\s*))re") + kValue);
    static const QRegularExpression refractiveIndexKey(
        QStringLiteral(R"re(^(\s*refractive_index\s*=\s*))re") + kValue);

    const auto rewrite = [&](const QString& line, const QRegularExpression& key) {
        QString result;
        qsizetype last = 0;
        auto it = key.globalMatch(line);
        while (it.hasNext()) {
            const QRegularExpressionMatch m = it.next();
            const bool basic = m.capturedStart(2) >= 0;
            QString path = basic ? m.captured(2) : m.captured(3);
            if (basic && path.contains(QLatin1Char('\\'))) continue;  // escapes not decoded here
            const QString original = path;
            rebase(path);
            if (path == original) continue;
            result += line.mid(last, m.capturedStart(0) - last);
            result += m.captured(1) + tomlQuoted(path);
            last = m.capturedEnd(0);
        }
        if (last == 0) return line;
        return result + line.mid(last);
    };

    QStringList lines = toml.split(QLatin1Char('\n'));
    bool inModelEntry = false;
    bool inMotionTable = false;
    bool inVolumeEntry = false;
    bool inVolumeComponent = false;
    for (QString& line : lines) {
        const QString head = line.trimmed();
        if (head.startsWith(QLatin1Char('['))) {
            inModelEntry = head.startsWith(QLatin1String("[[models]]"));
            inMotionTable = head.startsWith(QLatin1String("[models.motion]"));
            inVolumeEntry = head.startsWith(QLatin1String("[[volumes]]"));
            inVolumeComponent = head.startsWith(QLatin1String("[[volumes.components]]"));
            continue;
        }
        if (inModelEntry) {
            line = rewrite(rewrite(line, fileKey), keysFileKey);
        } else if (inMotionTable) {
            line = rewrite(line, keysFileKey);
        } else if (inVolumeEntry) {
            line = rewrite(rewrite(line, fileKey), waterIndexKey);
        } else if (inVolumeComponent) {
            line = rewrite(line, refractiveIndexKey);
        }
    }
    return lines.join(QLatin1Char('\n'));
}

}  // namespace

ConfigManager::ConfigManager(QObject* parent)
    : QObject(parent)
{
}

bool ConfigManager::loadConfig(const QString& filePath, SceneConfig& outConfig) {
    // Use libQuantiloom's Config::Load
    auto result = quantiloom::Config::Load(filePath.toStdString());

    if (!result.has_value()) {
        m_lastError = QString::fromStdString(result.error());
        return false;
    }

    // Store the loaded config for later use
    m_loadedConfig = std::make_shared<quantiloom::Config>(std::move(result.value()));

    // Store base directory for resolving relative paths before extracting, so
    // the camera's response-curve files resolve the same way the SDK's own
    // ApplyConfig will resolve them.
    QFileInfo fileInfo(filePath);
    outConfig.baseDir = fileInfo.absolutePath();

    // Extract values for UI panels
    extractSceneConfig(*m_loadedConfig, outConfig);

    return true;
}

const quantiloom::Config* ConfigManager::getRawConfig() const {
    return m_loadedConfig.get();
}

std::shared_ptr<const quantiloom::Config> ConfigManager::sharedRawConfig() const {
    return m_loadedConfig;
}

void ConfigManager::adoptRawConfig(std::shared_ptr<quantiloom::Config> config) {
    m_loadedConfig = std::move(config);
}

void ConfigManager::clearLoadedConfig() {
    m_loadedConfig.reset();
}

namespace {

/// Split what `Config::ToToml("<key>")` produced into the header line and the
/// body, dropping any line that sets @p ownedKey.
///
/// The core writes one `key = value` per line under the header, so a line-level
/// filter is enough -- and it is the whole of how Studio carries a section it
/// does not understand while still owning one key inside it.
QString sectionBodyWithout(const std::string& serialised, const QString& ownedKey,
                           std::optional<double>* ownedValue) {
    QStringList kept;
    const QStringList lines = QString::fromStdString(serialised).split('\n');
    for (const QString& line : lines) {
        const QString trimmed = line.trimmed();
        if (trimmed.isEmpty() || trimmed.startsWith('[')) {
            continue;  // the header, and the blank line after it
        }
        if (trimmed.startsWith(ownedKey + " =") || trimmed.startsWith(ownedKey + "=")) {
            if (ownedValue != nullptr) {
                const int eq = trimmed.indexOf('=');
                bool parsed = false;
                const double value = trimmed.mid(eq + 1).trimmed().toDouble(&parsed);
                if (parsed) *ownedValue = value;
            }
            continue;
        }
        kept << trimmed;
    }
    return kept.join('\n');
}

}  // namespace

void ConfigManager::extractSceneConfig(const quantiloom::Config& config, SceneConfig& out) {
    // Initialize with defaults
    out.lighting = quantiloom::CreateDefaultLightingParams();

    // [renderer]
    auto resolution = config.GetArray<quantiloom::i32>("renderer.resolution");
    if (resolution.size() >= 2) {
        out.width = static_cast<uint32_t>(resolution[0]);
        out.height = static_cast<uint32_t>(resolution[1]);
    }
    out.spp = config.Get<quantiloom::u32>("renderer.spp", 1);
    out.outputPath = QString::fromStdString(config.GetString("renderer.output", "output.exr"));
    out.environmentMap = QString::fromStdString(config.GetString("renderer.environment_map", ""));
    out.environmentMapEnabled = config.Get<bool>("renderer.environment_map_enabled", true);
    out.samplingSeed = config.Get<quantiloom::u32>(
        "renderer.seed", quantiloom::constants::DEFAULT_SAMPLING_SEED);
    // The path controls. radiance_terms is an array of names, a single name or
    // "all"; unknown names are ignored here, and every bit set is 0, the beauty
    // frame. The SDK's reading of the file is the authority and MainWindow
    // reseeds from it, so this is only what a panel shows until then.
    out.pathControls = {};
    out.pathControls.maxPathDepth = static_cast<quantiloom::u32>(std::clamp<quantiloom::i32>(
        config.Get<quantiloom::i32>("renderer.max_path_depth",
                                    static_cast<quantiloom::i32>(quantiloom::kMaxPathDepthLimit)),
        0, static_cast<quantiloom::i32>(quantiloom::kMaxPathDepthLimit)));
    QStringList termNames;
    for (const std::string& name : config.GetStringArray("renderer.radiance_terms")) {
        termNames << QString::fromStdString(name);
    }
    if (termNames.isEmpty()) {
        const std::string single = config.GetString("renderer.radiance_terms", "");
        if (!single.empty()) termNames << QString::fromStdString(single);
    }
    out.pathControls.radianceTerms = pathcontrolnames::radianceTermMask(termNames);
    out.pathControls.skyEstimator = pathcontrolnames::skyEstimatorFromName(
        QString::fromStdString(config.GetString("renderer.sky_estimator", "residual")));
    out.pathControls.skyVisibility = config.Get<bool>("renderer.sky_visibility", true);
    out.pathControls.skyPortals = config.Get<bool>("renderer.sky_portals", false);

    // The display mapping, by the SDK's reading: a misspelt operator is an
    // error there, and here it leaves the defaults on screen rather than
    // stopping the document opening.
    if (auto mapping = quantiloom::ReadDisplayMapping(config)) {
        out.displayMapping = *mapping;
    } else {
        out.displayMapping = {};
        qWarning() << "[ConfigManager] display mapping ignored:"
                   << QString::fromStdString(mapping.error());
    }

    // Everything else in [renderer], carried for the writer: the keys above are
    // written from their fields, enable_shadow_rays from the lighting below, the
    // path controls from pathControls, the display mapping from displayMapping,
    // and debug_mode is session state.
    const auto rendererTable = config.GetTable("renderer");
    out.rendererCarried =
        rendererTable ? rendererTable.value().WithoutKeys(
                            {"resolution", "spp", "seed", "output", "environment_map",
                             "environment_map_enabled", "enable_shadow_rays", "debug_mode",
                             "max_path_depth", "radiance_terms", "sky_estimator",
                             "sky_visibility", "sky_portals", "preview_tonemap",
                             "preview_palette", "preview_exposure", "preview_contrast",
                             "preview_clip_limit", "preview_tiles", "preview_percentiles",
                             "preview_luminance_only"})
                      : quantiloom::Config{};

    // [spectral]
    std::string modeStr = config.GetString("spectral.mode", "rgb");
    out.spectralMode = parseSpectralMode(modeStr);
    // Same rule as the CLI, for the same modes it applies it to: an absent
    // wavelength means the centre of the band being rendered, not 550 nm. A
    // thermal config that did not spell the key out was being rendered here at
    // a visible wavelength.
    out.wavelength_nm = 550.0f;
    const bool wavelengthMatters =
        out.spectralMode == quantiloom::SpectralMode::Single ||
        out.spectralMode == quantiloom::SpectralMode::MWIR_Fused ||
        out.spectralMode == quantiloom::SpectralMode::LWIR_Fused ||
        out.spectralMode == quantiloom::SpectralMode::SWIR_Fused;
    if (wavelengthMatters) {
        if (config.Has("spectral.wavelength_nm")) {
            out.wavelength_nm = config.GetFloat("spectral.wavelength_nm", 550.0f);
        } else if (auto band = quantiloom::GetFusedBandInfo(out.spectralMode)) {
            out.wavelength_nm = band->CenterNm();
        }
    }
    out.lambda_min = config.GetFloat("spectral.lambda_min", 380.0f);
    out.lambda_max = config.GetFloat("spectral.lambda_max", 760.0f);
    out.delta_lambda = config.GetFloat("spectral.delta_lambda", 5.0f);

    // [scene]
    out.gltfPath = QString::fromStdString(config.GetString("scene.gltf", ""));
    out.usdPath = QString::fromStdString(config.GetString("scene.usd", ""));
    out.variant = QString::fromStdString(config.GetString("scene.variant", ""));
    out.worldUnitsToMeters = config.GetFloat("scene.world_units_to_meters", 1.0f);
    // The SDK's reading, so `true` and "on" are one value here as they are
    // there; a string read would take a TOML boolean for "auto".
    out.vertexColors = catalog::vertexColorModeId(quantiloom::ParseVertexColorMode(config));

    // The three USD load options. Studio has no widget for any of them and no
    // reading of what they mean -- the core decides that, in ConfigResolve and
    // RenderCore -- so they are carried purely so that saving does not lose
    // them. Presence is the value, hence Has() rather than a default.
    out.usdTimeCode.reset();
    if (config.Has("scene.usd_time_code")) {
        out.usdTimeCode = config.Get<double>("scene.usd_time_code", 0.0);
    }
    out.usdPayloads = QString::fromStdString(config.GetString("scene.usd_payloads", ""));
    out.usdStageMetrics.reset();
    if (config.Has("scene.usd_stage_metrics")) {
        out.usdStageMetrics = config.Get<bool>("scene.usd_stage_metrics", true);
    }

    // [timeline] and [[models]], both carried rather than interpreted.
    //
    // Studio has no reading of what these keys mean and must not acquire one:
    // `end_s = "36h"` and `end_s = 129600` are the same timeline, and three
    // grammars of motion -- one of them with an expression parser behind it --
    // are not something a config writer should be duplicating. What the panels
    // show comes from TimelineInfo, which the SDK resolved.
    out.timeline = {};
    out.models.clear();
    out.modelsToml.clear();
    if (config.HasSection("timeline")) {
        out.timeline.present = true;
        out.timeline.body =
            sectionBodyWithout(config.ToToml("timeline"), "time_s", &out.timeline.timeS);
    }

    for (const quantiloom::Config& entry : config.GetTableArray("models")) {
        ModelConfig model;
        model.file = QString::fromStdString(entry.GetString("file", ""));
        model.name = QString::fromStdString(entry.GetString("name", ""));
        if (model.name.isEmpty()) {
            model.name = QFileInfo(model.file).completeBaseName();
        }
        model.variant = QString::fromStdString(entry.GetString("variant", ""));
        model.hasMotion = entry.HasSection("motion");
        out.models.push_back(model);
    }
    out.modelsToml = QString::fromStdString(config.ToToml("models"));
    // [[volumes]] the same way: what a medium is made of is the SDK's to read.
    out.volumesToml = QString::fromStdString(config.ToToml("volumes"));

    // [camera]
    auto camPos = config.GetArray<quantiloom::f32>("camera.position");
    if (camPos.size() >= 3) {
        out.cameraPosition[0] = camPos[0];
        out.cameraPosition[1] = camPos[1];
        out.cameraPosition[2] = camPos[2];
    }

    auto camLookAt = config.GetArray<quantiloom::f32>("camera.look_at");
    if (camLookAt.size() >= 3) {
        out.cameraLookAt[0] = camLookAt[0];
        out.cameraLookAt[1] = camLookAt[1];
        out.cameraLookAt[2] = camLookAt[2];
    }

    auto camUp = config.GetArray<quantiloom::f32>("camera.up");
    if (camUp.size() >= 3) {
        out.cameraUp[0] = camUp[0];
        out.cameraUp[1] = camUp[1];
        out.cameraUp[2] = camUp[2];
    }

    auto camViewUp = config.GetArray<quantiloom::f32>("camera.view_up");
    if (camViewUp.size() >= 3) {
        out.cameraViewUp[0] = camViewUp[0];
        out.cameraViewUp[1] = camViewUp[1];
        out.cameraViewUp[2] = camViewUp[2];
    }

    // 60, the core Camera's own default -- not 45, which framed every config
    // without the key differently here than in the CLI.
    out.cameraFovY = config.GetFloat("camera.fov_y", 60.0f);

    // [lighting]
    auto sunDir = config.GetArray<quantiloom::f32>("lighting.sun_direction");
    if (sunDir.size() >= 3) {
        const glm::vec3 raw(sunDir[0], sunDir[1], sunDir[2]);
        // normalize() of a zero (or non-finite) vector is NaN, which would reach
        // the sun-angle widgets and the renderer. Keep the default direction.
        const float length = glm::length(raw);
        if (std::isfinite(length) && length > 1e-6f) {
            out.lighting.sunDirection = raw / length;
        } else {
            QL_LOG_WARN("lighting.sun_direction has no usable length; keeping the default direction");
        }
    }

    auto sunRad = config.GetArray<quantiloom::f32>("lighting.sun_radiance");
    if (sunRad.size() >= 3) {
        out.lighting.sunRadiance_rgb = glm::vec3(sunRad[0], sunRad[1], sunRad[2]);
        out.lighting.sunRadiance_spectral = (sunRad[0] + sunRad[1] + sunRad[2]) / 3.0f;
    }

    auto skyRad = config.GetArray<quantiloom::f32>("lighting.sky_radiance");
    if (skyRad.size() >= 3) {
        out.lighting.skyRadiance_rgb = glm::vec3(skyRad[0], skyRad[1], skyRad[2]);
        out.lighting.skyRadiance_spectral = (skyRad[0] + skyRad[1] + skyRad[2]) / 3.0f;
    }

    out.lighting.atmosphereTemperature_K = config.GetFloat("lighting.atmosphere_temperature_k", 260.0f);
    out.lighting.worldUnitsToMeters = out.worldUnitsToMeters;

    // [quality] VIS_Fused chromaticity correction
    out.lighting.chromaR_correction = config.GetFloat(
        "quality.chroma_r_correction",
        quantiloom::LightingDefaults::CHROMA_R_CORRECTION);
    out.lighting.chromaB_correction = config.GetFloat(
        "quality.chroma_b_correction",
        quantiloom::LightingDefaults::CHROMA_B_CORRECTION);

    // [renderer] Shadow ray control. On unless the config says otherwise, which
    // is the core's default -- with it off here, every one of the shipped
    // configs (none of them spell the key out) rendered shadowless in the
    // viewport and shadowed from the CLI.
    bool enableShadowRays = config.Get<bool>("renderer.enable_shadow_rays", true);
    out.lighting.enableShadowRays = enableShadowRays ? 1u : 0u;

    // [atmospheric] / [atmosphere] — prefer the NN [atmosphere] section,
    // fall back to the legacy [atmospheric] one
    out.atmosphericPreset = QString::fromStdString(
        config.GetString("atmosphere.preset",
                         config.GetString("atmospheric.preset", "disabled")));
    // Map legacy analytic preset names to their closest NN preset
    const QString p = out.atmosphericPreset.toLower();
    if (p == "clear_day" || p == "mountain_top") {
        out.atmosphericPreset = "clear";
    } else if (p == "hazy") {
        out.atmosphericPreset = "haze";
    } else if (p == "polluted_urban") {
        out.atmosphericPreset = "urban_haze";
    } else if (p == "mars") {
        out.atmosphericPreset = "disabled";
    }
    out.atmosphericEnabled = (out.atmosphericPreset != "disabled");

    // The nine weather features, each overridable on its own. Reading them
    // back is half of making the round trip lossless; exportConfig() writes
    // the same keys.
    out.atmosphere.ApplyPreset(out.atmosphericPreset.toStdString());
    out.atmosphere.modelPackDir = config.GetString("atmosphere.model_pack", "");
    out.atmosphere.preset = out.atmosphericPreset.toStdString();
    // Naming a preset is the opt-in; the model pack is a deployment artifact
    // that ships next to the executable, so a scene does not have to name a
    // path to it. An explicit atmosphere.model_pack still wins, and
    // ViewportRenderer::applyAtmosphereToContext resolves an empty one.
    out.atmosphere.enabled = out.atmosphericEnabled;

    out.atmosphere.atmosModel = config.GetFloat("atmosphere.atmos_model",
        static_cast<quantiloom::f32>(out.atmosphere.atmosModel));
    out.atmosphere.ihaze = config.GetFloat("atmosphere.ihaze",
        static_cast<quantiloom::f32>(out.atmosphere.ihaze));
    out.atmosphere.icld = config.GetFloat("atmosphere.icld",
        static_cast<quantiloom::f32>(out.atmosphere.icld));
    out.atmosphere.visKm = config.GetFloat("atmosphere.vis_km",
        static_cast<quantiloom::f32>(out.atmosphere.visKm));
    out.atmosphere.rainrtMmH = config.GetFloat("atmosphere.rainrt_mm_h",
        static_cast<quantiloom::f32>(out.atmosphere.rainrtMmH));
    out.atmosphere.tGroundK = config.GetFloat("atmosphere.t_ground_K",
        static_cast<quantiloom::f32>(out.atmosphere.tGroundK));
    out.atmosphere.rh = config.GetFloat("atmosphere.rh",
        static_cast<quantiloom::f32>(out.atmosphere.rh));
    // The field is a fraction in [0.05, 1]. A value above 1 can only be a
    // percentage (the shipped scenes wrote 25, 35, 85); the core reads it the
    // same way, so the panel, the dew point and a re-save all agree with it.
    if (out.atmosphere.rh > 1.0) {
        QL_LOG_WARN("atmosphere.rh = {} is above 1; reading it as a percentage ({})",
                    out.atmosphere.rh, out.atmosphere.rh / 100.0);
        out.atmosphere.rh /= 100.0;
    }
    out.atmosphere.pHPa = config.GetFloat("atmosphere.p_hPa",
        static_cast<quantiloom::f32>(out.atmosphere.pHPa));
    out.atmosphere.h2oScale = config.GetFloat("atmosphere.h2o_scale",
        static_cast<quantiloom::f32>(out.atmosphere.h2oScale));

    // The energy balance's clear sky and the air it is derived from, with the
    // core's default for the air: the render's isotropic thermal sky.
    out.clearSkyModel = config.GetString("thermal.sky_model", "isotropic") == "clear_sky";
    out.skyAirTemperatureK =
        config.Get<float>("thermal.air_temperature_k", out.lighting.atmosphereTemperature_K);
    out.skyAirTemperatureStated = config.Has("thermal.air_temperature_k");
    out.skyRelativeHumidity = config.Get<float>("atmosphere.relative_humidity", 50.0f);

    // [thermal] -- the surface energy balance
    out.thermalEnabled = config.Get<bool>("thermal.enabled", false);
    out.thermalTimeH = config.Get<double>("thermal.time_h", 12.0);
    out.thermalStartTimeH = config.Get<double>("thermal.start_time_h", 0.0);
    out.thermalTimestepS = config.Get<double>("thermal.timestep_s", 60.0);
    out.thermalLayers = static_cast<int>(config.Get<quantiloom::u32>("thermal.layers", 10));
    out.thermalInitial = QString::fromStdString(config.GetString("thermal.initial", "steady"));
    out.thermalInitialTemperatureK =
        config.Get<double>("thermal.initial_temperature_k", 288.15);
    out.thermalSunIrradiance = config.Get<double>("thermal.sun_irradiance_w_m2", 0.0);
    out.thermalDiffuseIrradiance =
        config.Get<double>("thermal.diffuse_irradiance_w_m2", 0.0);
    out.thermalExchangeRays =
        static_cast<int>(config.Get<quantiloom::u32>("thermal.exchange_rays", 256));
    out.thermalExchangeTopK =
        static_cast<int>(config.Get<quantiloom::u32>("thermal.exchange_top_k", 32));
    out.thermalCheckpointStrideH =
        config.Get<double>("thermal.checkpoint_stride_h", 1.0);
    out.thermalForcingFile =
        QString::fromStdString(config.GetString("thermal.forcing_file", ""));
    out.thermalSunCorrection = config.Get<bool>("thermal.sun_correction", true);
    out.thermalSunOcclusion = config.Get<bool>("thermal.sun_occlusion", true);
    out.thermalSkyOcclusion = config.Get<bool>("thermal.sky_occlusion", true);
    out.thermalDumpElements =
        QString::fromStdString(config.GetString("thermal.dump_elements", ""));

    // The convection law and the two solver features that size the state.
    // Defaults are the SDK's, so a document that says nothing about them round
    // trips as a document that says nothing about them.
    out.thermalConvectionModel =
        QString::fromStdString(config.GetString("thermal.convection_model", "constant"));
    out.thermalConvectionWindA = config.Get<double>("thermal.convection_wind_a", 5.7);
    out.thermalConvectionWindB = config.Get<double>("thermal.convection_wind_b", 3.8);
    out.thermalConvectionFreeC = config.Get<double>("thermal.convection_free_c", 1.52);
    out.thermalConvectionReferenceHeightM =
        config.Get<double>("thermal.convection_reference_height_m", 2.0);
    out.thermalConvectionStableDamping =
        config.Get<double>("thermal.convection_stable_damping", 10.0);
    out.thermalLateralConduction = config.Get<bool>("thermal.lateral_conduction", false);
    out.thermalSunMemoryLags =
        static_cast<int>(config.Get<quantiloom::u32>("thermal.sun_memory_lags", 0));
    out.thermalParameterSensitivities.clear();
    for (const auto& name : config.GetStringArray("thermal.parameter_sensitivities")) {
        out.thermalParameterSensitivities << QString::fromStdString(name);
    }
    out.thermalSkyTemperatureK = config.Get<double>("thermal.sky_temperature_k", 0.0);

    // [sensor] -- the versioned physical camera. ParseCameraConfig migrates a
    // legacy unversioned [sensor] block, and reads a versioned one (optionally
    // starting from sensor.preset). Parsed whether or not it is enabled, so a
    // host can turn it on later without rereading the file.
    {
        auto camera = quantiloom::ParseCameraConfig(
            config, out.spectralMode, out.baseDir.toStdString());
        if (camera) {
            out.cameraConfig = std::move(*camera);
        } else {
            // A camera section that fails to parse (a missing response file,
            // a bad version) must not stop the document opening: the editor
            // shows the rest. The SDK's own ApplyConfig reports the same error
            // when the scene is applied, so the user still sees it.
            qWarning() << "[ConfigManager] camera config ignored:"
                       << QString::fromStdString(camera.error());
            out.cameraConfig = quantiloom::camera::CameraConfig{};
        }
        out.sensorEnabled = out.cameraConfig.enabled;
    }

    // [thermography] - same rule: parsed whether or not it is on, so turning
    // it off and saving does not discard what the camera was told.
    out.thermographyEnabled = quantiloom::PostprocessConfig::IsThermographyEnabled(config);
    out.thermography = quantiloom::PostprocessConfig::ParseThermographyParams(config);

    // [material] - the scene-wide fallback albedo
    if (const auto albedo = config.GetFloatArray("material.albedo"); albedo.size() >= 3) {
        out.defaultAlbedo = glm::vec3(albedo[0], albedo[1], albedo[2]);
    }

    // [[materials]] - parse material IR overrides
    // TOML format:
    // [[materials]]
    // name = "material_name"
    // ir_emissivity = 0.8
    // ir_transmittance = 0.0
    // ir_temperature_k = 350.0
    out.materialConfigs.clear();
    quantiloom::Vector<quantiloom::Config> materialTables;
    const auto findByName = [&materialTables](const std::string& name) {
        return std::find_if(materialTables.begin(), materialTables.end(),
                            [&name](const auto& t) {
                                return t.GetString("name") == name;
                            });
    };
    for (const auto& table : config.GetTableArray("materials")) {
        const auto name = table.GetString("name");
        auto previous = findByName(name);
        if (previous == materialTables.end()) {
            materialTables.push_back(table);
        } else {
            *previous = previous->MergedWith(table);
        }
    }
    // Canonicalise both syntaxes before extracting widget state. Named overrides win.
    const auto overrides = config.GetTable("material_overrides");
    for (const auto& name : config.GetSubtableNames("material_overrides")) {
        auto value = overrides.value().GetNamedTable(name);
        if (!value) {
            continue;
        }
        auto current = findByName(name);
        const auto named = quantiloom::Config::Parse(
            "name = " + tomlQuoted(QString::fromStdString(name)).toStdString() + "\n");
        if (!named) {
            continue;
        }
        if (current != materialTables.end()) {
            *current = current->MergedWith(*value).MergedWith(*named);
        } else {
            materialTables.push_back(value.value().MergedWith(*named));
        }
    }
    for (const auto& matTable : materialTables) {
        std::string name = matTable.GetString("name", "");
        if (name.empty()) {
            continue;
        }

        MaterialConfig matConfig;
        matConfig.name = QString::fromStdString(name);
        matConfig.preserved = matTable;
        matConfig.irEmissivity = matTable.GetFloat("ir_emissivity", 0.0f);
        matConfig.irTransmittance = matTable.GetFloat("ir_transmittance", 0.0f);
        matConfig.irTemperature_K = matTable.GetFloat("ir_temperature_k", 0.0f);

        // A temperature map, and the kelvin mapping it is decoded with. Scale
        // and offset are read whether or not a path is present: they also
        // retune a map a glTF or USD scene provided.
        matConfig.temperatureTexture =
            QString::fromStdString(matTable.GetString("temperature_texture", ""));
        matConfig.temperatureScale = matTable.GetFloat("temperature_scale", 500.0f);
        matConfig.temperatureOffset = matTable.GetFloat("temperature_offset", 200.0f);

        // Thermal properties. Read whether or not a conductivity is present,
        // so tuning them, turning the solve off and saving does not discard
        // the tuning.
        matConfig.thermal.conductivity =
            matTable.GetFloat("thermal_conductivity_w_mk", 0.0f);
        matConfig.thermal.density = matTable.GetFloat("density_kg_m3", 2000.0f);
        matConfig.thermal.specificHeat = matTable.GetFloat("specific_heat_j_kgk", 900.0f);
        matConfig.thermal.thickness = matTable.GetFloat("thickness_m", 0.2f);
        matConfig.thermal.convection = matTable.GetFloat("convection_h_w_m2k", 5.0f);
        matConfig.thermal.shortwaveAbsorptivity =
            matTable.GetFloat("shortwave_absorptivity", 0.7f);
        matConfig.thermal.absorptivityExplicit = matTable.Has("shortwave_absorptivity");
        matConfig.thermal.wetness = matTable.GetFloat("wetness_factor", 0.0f);
        matConfig.thermal.internalHeat = matTable.GetFloat("internal_heat_w_m2", 0.0f);
        matConfig.thermal.isShell = matTable.GetBool("shell", false);
        matConfig.thermal.interiorBoundary =
            QString::fromStdString(matTable.GetString("interior_bc", "adiabatic"));
        matConfig.thermal.interiorTemperature =
            matTable.GetFloat("interior_temperature_k", 293.15f);
        matConfig.thermal.interiorConvection =
            matTable.GetFloat("interior_convection_h_w_m2k", 3.0f);

        // The PBR half, kept only if the file actually carries it -- so a
        // reload/save cycle does not invent one for an entry that had none.
        if (const auto colour = matTable.GetFloatArray("base_color"); colour.size() >= 3) {
            matConfig.baseColor = glm::vec3(colour[0], colour[1], colour[2]);
            matConfig.hasPbr = true;
        }
        if (matTable.Has("metallic")) {
            matConfig.metallic = matTable.GetFloat("metallic", 0.0f);
            matConfig.hasPbr = true;
        }
        if (matTable.Has("roughness")) {
            matConfig.roughness = matTable.GetFloat("roughness", 1.0f);
            matConfig.hasPbr = true;
        }
        if (const auto emissive = matTable.GetFloatArray("emissive"); emissive.size() >= 3) {
            matConfig.emissive = glm::vec3(emissive[0], emissive[1], emissive[2]);
            matConfig.hasPbr = true;
        }

        // The spectral binding, read so the writer can put it back. Both forms
        // land in the same list; which one gets written out depends only on
        // how many entries there are.
        matConfig.spectralMaterialType =
            QString::fromStdString(matTable.GetString("spectral_material_type", ""));
        if (const auto ref = matTable.GetString("spectral_material_ref", ""); !ref.empty()) {
            matConfig.spectralMaterialRefs << QString::fromStdString(ref);
        }
        for (const auto& ref : matTable.GetStringArray("spectral_material_refs")) {
            matConfig.spectralMaterialRefs << QString::fromStdString(ref);
        }
        matConfig.spectralUnmix =
            QString::fromStdString(matTable.GetString("spectral_unmix", ""));
        matConfig.spectralWeightTexture =
            QString::fromStdString(matTable.GetString("spectral_weight_texture", ""));

        // The emission binding, read for the same reason: a config that names a
        // lamp spectrum must survive being opened and saved. Dropping it would
        // put the material back on the RGB-times-D65 expansion without saying
        // so, which is the substitution the key exists to remove.
        matConfig.emissiveCurve =
            QString::fromStdString(matTable.GetString("emissive_curve", ""));
        matConfig.emissiveCurveColumn = matTable.GetInt("emissive_curve_column", 0);
        matConfig.fluorescenceExcitationCurve = QString::fromStdString(
            matTable.GetString("fluorescence_excitation_curve", ""));
        matConfig.fluorescenceExcitationColumn =
            matTable.GetInt("fluorescence_excitation_curve_column", 0);
        matConfig.fluorescenceEmissionCurve = QString::fromStdString(
            matTable.GetString("fluorescence_emission_curve", ""));
        matConfig.fluorescenceEmissionColumn =
            matTable.GetInt("fluorescence_emission_curve_column", 0);
        matConfig.fluorescenceYield = matTable.GetFloat("fluorescence_yield", 0.0f);
        matConfig.emissiveScale =
            QString::fromStdString(matTable.GetString("emissive_scale", ""));

        out.materialConfigs.append(matConfig);

        qDebug() << "Loaded material config:" << matConfig.name
                 << "emissivity=" << matConfig.irEmissivity
                 << "transmittance=" << matConfig.irTransmittance
                 << "temperature=" << matConfig.irTemperature_K << "K";
    }
    // [[nodes]] - transform overrides, matched to the scene by node name
    out.nodeConfigs.clear();
    for (const auto& nodeTable : config.GetTableArray("nodes")) {
        const std::string name = nodeTable.GetString("name", "");
        if (name.empty()) {
            continue;
        }

        NodeConfig nodeConfig;
        nodeConfig.name = QString::fromStdString(name);

        if (const auto matrix = nodeTable.GetFloatArray("matrix"); matrix.size() == 16) {
            for (int c = 0; c < 4; ++c) {
                for (int r = 0; r < 4; ++r) {
                    nodeConfig.transform[c][r] = matrix[static_cast<size_t>(c * 4 + r)];
                }
            }
        } else {
            // The core also reads translation/rotation/scale, which a person may
            // well have written by hand; recompose them the same way it does.
            const auto translation = nodeTable.GetFloatArray("translation");
            const auto rotation = nodeTable.GetFloatArray("rotation_euler_degrees");
            const auto scale = nodeTable.GetFloatArray("scale");
            glm::mat4 transform(1.0f);
            if (translation.size() >= 3) {
                transform = glm::translate(
                    transform, glm::vec3(translation[0], translation[1], translation[2]));
            }
            if (rotation.size() >= 3) {
                transform = glm::rotate(transform, glm::radians(rotation[0]), glm::vec3(1, 0, 0));
                transform = glm::rotate(transform, glm::radians(rotation[1]), glm::vec3(0, 1, 0));
                transform = glm::rotate(transform, glm::radians(rotation[2]), glm::vec3(0, 0, 1));
            }
            if (scale.size() >= 3) {
                transform = glm::scale(transform, glm::vec3(scale[0], scale[1], scale[2]));
            }
            nodeConfig.transform = transform;
        }

        out.nodeConfigs.append(nodeConfig);
    }

    // [[duplicates]] - pasted nodes, and scene.removed_nodes - deleted ones.
    // Both are read so a save can write them back; the scene-side effect
    // (creating the copies, tombstoning the removals) is ApplyConfig's.
    out.duplicateConfigs.clear();
    for (const auto& dupTable : config.GetTableArray("duplicates")) {
        const std::string source = dupTable.GetString("source", "");
        const std::string name = dupTable.GetString("name", "");
        if (source.empty() || name.empty()) {
            continue;
        }

        DuplicateConfig dup;
        dup.sourceName = QString::fromStdString(source);
        dup.name = QString::fromStdString(name);

        if (const auto matrix = dupTable.GetFloatArray("matrix"); matrix.size() == 16) {
            for (int c = 0; c < 4; ++c) {
                for (int r = 0; r < 4; ++r) {
                    dup.transform[c][r] = matrix[static_cast<size_t>(c * 4 + r)];
                }
            }
        } else {
            const auto translation = dupTable.GetFloatArray("translation");
            const auto rotation = dupTable.GetFloatArray("rotation_euler_degrees");
            const auto scale = dupTable.GetFloatArray("scale");
            glm::mat4 transform(1.0f);
            if (translation.size() >= 3) {
                transform = glm::translate(
                    transform, glm::vec3(translation[0], translation[1], translation[2]));
            }
            if (rotation.size() >= 3) {
                transform = glm::rotate(transform, glm::radians(rotation[0]), glm::vec3(1, 0, 0));
                transform = glm::rotate(transform, glm::radians(rotation[1]), glm::vec3(0, 1, 0));
                transform = glm::rotate(transform, glm::radians(rotation[2]), glm::vec3(0, 0, 1));
            }
            if (scale.size() >= 3) {
                transform = glm::scale(transform, glm::vec3(scale[0], scale[1], scale[2]));
            }
            dup.transform = transform;
        }

        out.duplicateConfigs.append(dup);
    }

    out.removedNodes.clear();
    for (const auto& name : config.GetStringArray("scene.removed_nodes")) {
        if (!name.empty()) {
            out.removedNodes.append(QString::fromStdString(name));
        }
    }

    extractQuantitativeSpectral(config, out);
}

void ConfigManager::extractQuantitativeSpectral(const quantiloom::Config& config,
                                                SceneConfig& out) {
    // None of this drives a widget yet. It is read so that writeConfig() can
    // put it back: a hand-authored quantitative config opened and saved here
    // used to come out stripped of every section below, silently.

    // [spectral_curves] and [refractive_index]: name -> path maps.
    out.spectralCurves.clear();
    if (config.HasSection("spectral_curves")) {
        for (const auto& [materialName, csvPath] : config.GetSection("spectral_curves")) {
            out.spectralCurves.insert(QString::fromStdString(materialName),
                                      QString::fromStdString(csvPath));
        }
    }

    out.refractiveIndexFiles.clear();
    if (config.HasSection("refractive_index")) {
        for (const auto& [materialName, yamlPath] : config.GetSection("refractive_index")) {
            out.refractiveIndexFiles.insert(QString::fromStdString(materialName),
                                            QString::fromStdString(yamlPath));
        }
    }

    // lighting.solar_lut*: the illuminant. Absent stays empty rather than
    // becoming a default, because writing a path the file never named would
    // change what renders.
    out.solarLutPath = QString::fromStdString(config.GetString("lighting.solar_lut", ""));
    out.solarLutColumns.clear();
    for (const auto column : config.GetArray<quantiloom::i32>("lighting.solar_lut_columns")) {
        out.solarLutColumns.append(static_cast<int>(column));
    }
    out.solarLutNormalise =
        QString::fromStdString(config.GetString("lighting.solar_lut_normalise", ""));
    out.solarLutDiffuseIsGlobal =
        config.Get<bool>("lighting.solar_lut_diffuse_is_global", false);
    out.renderSolarScale.reset();
    if (config.Has("lighting.render_solar_scale")) {
        out.renderSolarScale = config.Get<double>("lighting.render_solar_scale", 1.0);
    }

    // [ground] and the sky model are applied by the SDK; only whether the
    // document spelled them out is read here, so a save leaves an absent one
    // absent.
    out.groundPresent = config.HasSection("ground");
    out.skyDistributionPresent = config.Has("lighting.sky_distribution");
    out.skyTurbidityPresent = config.Has("lighting.sky_turbidity");
    // The Prague keys likewise: the SDK resolves them and the shell reads the
    // result back from the renderer. Only the visibility needs its presence
    // remembered -- the dataset, the altitude and the albedo say "absent"
    // through their own values (empty, negative).
    out.pragueVisibilityPresent = config.Has("lighting.prague_visibility_km");

    // [spectral] NMF basis.
    out.basisFile = QString::fromStdString(config.GetString("spectral.basis_file", ""));
    out.materialsJson = QString::fromStdString(config.GetString("spectral.materials_json", ""));
    out.spectralBand = QString::fromStdString(config.GetString("spectral.band", ""));

    // Optional scalars: presence is the value, so Has() rather than a default.
    out.defaultTemperatureK.reset();
    if (config.Has("scene.default_temperature_k")) {
        out.defaultTemperatureK = config.GetFloat("scene.default_temperature_k", 300.0f);
    }
    out.failOnSrgbUpsample.reset();
    if (config.Has("quality.fail_on_srgb_upsample")) {
        out.failOnSrgbUpsample = config.Get<bool>("quality.fail_on_srgb_upsample", false);
    }
    out.logMaterialSources.reset();
    if (config.Has("quality.log_material_sources")) {
        out.logMaterialSources = config.Get<bool>("quality.log_material_sources", false);
    }

    out.datasetToml = QString::fromStdString(config.ToToml("dataset"));

    // [hyperspectral]: carried whole, honoured by the offline renderer only.
    out.hyperspectral.reset();
    if (config.HasSection("hyperspectral")) {
        HyperspectralConfig hs;
        hs.wavelengthMin_nm = config.GetFloat("hyperspectral.wavelength_min_nm", 400.0f);
        hs.wavelengthMax_nm = config.GetFloat("hyperspectral.wavelength_max_nm", 2500.0f);
        hs.wavelengthStep_nm = config.GetFloat("hyperspectral.wavelength_step_nm", 10.0f);
        hs.useGpuReconstruction =
            config.Get<bool>("hyperspectral.use_gpu_reconstruction", true);
        hs.saveIntermediates = config.Get<bool>("hyperspectral.save_intermediates", false);
        hs.outputFormat = QString::fromStdString(
            config.GetString("hyperspectral.output_format", "envi_bsq"));
        out.hyperspectral = hs;
    }
}

quantiloom::SpectralMode ConfigManager::parseSpectralMode(const std::string& modeStr) {
    // The SDK's parser, not a second one. The hand-written version this
    // replaces lower-cased its input first, which lost every uppercase alias
    // the core accepts ("VIS", "LWIR", ...), and had no case for
    // "multispectral" at all -- all of them fell through to RGB without a
    // word, so a config asking for a band rendered in another one.
    auto parsed = quantiloom::ParseSpectralMode(modeStr);
    if (parsed.has_value()) {
        return *parsed;
    }
    QL_LOG_WARN("{} - falling back to RGB", parsed.error());
    return quantiloom::SpectralMode::RGB;
}

bool ConfigManager::exportConfig(const QString& filePath, const SceneConfig& config) {
    SceneConfig output = config;
    const QDir destination(QFileInfo(filePath).absolutePath());
    const auto rebase = [&](QString& path) {
        if (path.isEmpty() || path == QLatin1String("equal_energy")) return;
        QString resolved = path;
        if (QFileInfo(path).isRelative()) {
            const QString besideConfig = QDir(config.baseDir).absoluteFilePath(path);
            resolved = QFileInfo::exists(besideConfig) || !QFileInfo::exists(path)
                ? besideConfig : QFileInfo(path).absoluteFilePath();
        }
        path = destination.relativeFilePath(QDir::cleanPath(resolved));
    };
    rebase(output.gltfPath);
    rebase(output.usdPath);
    rebase(output.solarLutPath);
    rebase(output.environmentMap);
    rebase(output.basisFile);
    rebase(output.materialsJson);
    rebase(output.thermalForcingFile);
    {
        QString dataset = QString::fromStdString(output.pragueSky.datasetPath);
        rebase(dataset);
        output.pragueSky.datasetPath = dataset.toStdString();
    }
    // [[models]] and [[volumes]] are carried as text, so the structured fields
    // above never saw their paths. A save beside the document leaves the blocks
    // byte-for-byte alone.
    if (QDir::cleanPath(destination.absolutePath()) != QDir::cleanPath(QDir(config.baseDir).absolutePath())) {
        output.modelsToml = rebaseCarriedToml(output.modelsToml, rebase);
        output.volumesToml = rebaseCarriedToml(output.volumesToml, rebase);
    }
    for (auto& path : output.spectralCurves) rebase(path);
    for (auto& path : output.refractiveIndexFiles) rebase(path);
    for (auto& material : output.materialConfigs) {
        rebase(material.temperatureTexture);
        rebase(material.spectralWeightTexture);
        rebase(material.emissiveCurve);
        rebase(material.fluorescenceExcitationCurve);
        rebase(material.fluorescenceEmissionCurve);
    }
    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_lastError = tr("Cannot open file for writing: %1").arg(filePath);
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    writeConfig(out, output);
    out.flush();
    if (out.status() != QTextStream::Ok || !file.commit()) {
        m_lastError = file.errorString();
        return false;
    }
    return true;
}

QString ConfigManager::exportConfigToString(const SceneConfig& config) {
    QString text;
    QTextStream out(&text);
    writeConfig(out, config);
    return text;
}

namespace {

// The shortest spelling of a value that reads back as the same number. TOML
// numbers are doubles on the way in, and QTextStream's default six significant
// digits does not survive the trip: a clock at 2592000.5 s was written as
// 2.592e+06, so reopening the document rendered a different instant. Shortest
// round-trip also keeps a hand-edited file readable, which a fixed 17 digits
// does not -- that spells a third as 0.33333333333333331.
QString tomlReal(double value) {
    return QString::number(value, 'g', QLocale::FloatingPointShortest);
}

// QString::number() takes a double only, and widening a float asks for
// seventeen digits: 0.1f would come out as 0.10000000149011612. So this looks
// for the fewest digits that still parse back to the same float.
QString tomlReal(float value) {
    for (int precision = 1; precision < std::numeric_limits<float>::max_digits10; ++precision) {
        const QString text = QString::number(static_cast<double>(value), 'g', precision);
        if (text.toFloat() == value) {
            return text;
        }
    }
    return QString::number(static_cast<double>(value), 'g',
                           std::numeric_limits<float>::max_digits10);
}

// The exporter's stream. Every number writeConfig() prints goes through here,
// so no key can be written at a precision that loses it -- including a field
// added later as a plain `out << value`.
class TomlWriter {
public:
    explicit TomlWriter(QTextStream& stream) : m_stream(stream) {}

    TomlWriter& operator<<(double value) {
        m_stream << tomlReal(value);
        return *this;
    }
    TomlWriter& operator<<(float value) {
        m_stream << tomlReal(value);
        return *this;
    }
    template <typename T>
    TomlWriter& operator<<(const T& value) {
        m_stream << value;
        return *this;
    }

private:
    QTextStream& m_stream;
};

// A carried table's text, written inside [section]. Config::ToToml() emits a
// table's subtables as [x] or [[x]]; under a section they must be [section.x]
// or [[section.x]], or they would attach to the document instead.
void writeNestedToml(TomlWriter& out, const QString& section, const QString& toml) {
    for (const auto& line : toml.split('\n')) {
        if (line.startsWith('[')) {
            const int prefix = line.startsWith("[[") ? 2 : 1;
            out << line.left(prefix) << section << "." << line.mid(prefix) << "\n";
        } else {
            out << line << "\n";
        }
    }
}

}  // namespace

void ConfigManager::writeConfig(QTextStream& stream, const SceneConfig& config) {
    TomlWriter out(stream);

    // Header
    out << "# ============================================================================\n";
    out << "# Quantiloom Scene Configuration\n";
    out << "# Exported from Quantiloom Qt GUI\n";
    out << "# ============================================================================\n\n";

    // [renderer]
    out << "[renderer]\n";
    out << "resolution = [" << config.width << ", " << config.height << "]\n";
    out << "spp = " << config.spp << "\n";
    out << "seed = " << config.samplingSeed << "\n";
    if (!config.outputPath.isEmpty()) {
        out << "output = " << tomlQuoted(config.outputPath) << "\n";
    }
    if (!config.environmentMap.isEmpty()) {
        out << "environment_map = " << tomlQuoted(config.environmentMap) << "\n";
    }
    // Written only when off: true is the default, and a key restating a default
    // on every save is noise in the diff of a hand-edited file.
    if (!config.environmentMapEnabled) {
        out << "environment_map_enabled = false\n";
    }
    // Shadow ray control, written in both states: the reader defaults an absent
    // key to true, so omitting "false" turned shadows back on at the next open.
    out << "enable_shadow_rays = " << (config.lighting.enableShadowRays ? "true" : "false") << "\n";
    // The path controls, each only when it is not the SDK's default: a document
    // that never named one does not acquire it, and the beauty frame is what an
    // absent radiance_terms means.
    const quantiloom::PathControls pathDefaults;
    const quantiloom::PathControls& path = config.pathControls;
    if (path.maxPathDepth != pathDefaults.maxPathDepth) {
        out << "max_path_depth = " << path.maxPathDepth << "\n";
    }
    if (path.radianceTerms != 0) {
        QStringList termNames = pathcontrolnames::radianceTermNames(path.radianceTerms);
        for (QString& name : termNames) name = tomlQuoted(name);
        out << "radiance_terms = [" << termNames.join(QStringLiteral(", ")) << "]\n";
    }
    if (path.skyEstimator != pathDefaults.skyEstimator) {
        out << "sky_estimator = " << tomlQuoted(pathcontrolnames::skyEstimatorName(path.skyEstimator))
            << "\n";
    }
    if (path.skyVisibility != pathDefaults.skyVisibility) {
        out << "sky_visibility = false\n";
    }
    if (path.skyPortals != pathDefaults.skyPortals) {
        out << "sky_portals = true\n";
    }
    // The display mapping, each key only when it is not the SDK's default, for
    // the same reason as the path controls above.
    const quantiloom::DisplayMappingParams mapDefaults;
    const quantiloom::DisplayMappingParams& map = config.displayMapping;
    if (map.tone != mapDefaults.tone) {
        out << "preview_tonemap = "
            << tomlQuoted(QString::fromStdString(quantiloom::DisplayMapToneName(map.tone))) << "\n";
    }
    if (map.palette != mapDefaults.palette) {
        out << "preview_palette = "
            << tomlQuoted(QString::fromStdString(quantiloom::DisplayPaletteName(map.palette)))
            << "\n";
    }
    if (map.exposure != mapDefaults.exposure) {
        out << "preview_exposure = " << map.exposure << "\n";
    }
    if (map.contrast != mapDefaults.contrast) {
        out << "preview_contrast = " << map.contrast << "\n";
    }
    if (map.clipLimit != mapDefaults.clipLimit) {
        out << "preview_clip_limit = " << map.clipLimit << "\n";
    }
    if (map.tileSize != mapDefaults.tileSize) {
        out << "preview_tiles = " << map.tileSize << "\n";
    }
    if (map.percentileLow != mapDefaults.percentileLow ||
        map.percentileHigh != mapDefaults.percentileHigh) {
        out << "preview_percentiles = [" << map.percentileLow << ", " << map.percentileHigh
            << "]\n";
    }
    if (map.luminanceOnly != mapDefaults.luminanceOnly) {
        out << "preview_luminance_only = " << (map.luminanceOnly ? "true" : "false") << "\n";
    }
    // The keys Studio has no field for, as the document had them.
    const QString carriedRenderer =
        QString::fromStdString(config.rendererCarried.ToToml()).trimmed();
    if (!carriedRenderer.isEmpty()) {
        writeNestedToml(out, QStringLiteral("renderer"), carriedRenderer);
    }
    out << "\n";

    // [spectral]
    out << "[spectral]\n";
    QString modeStr;
    switch (config.spectralMode) {
        case quantiloom::SpectralMode::Single: modeStr = "single"; break;
        case quantiloom::SpectralMode::VIS_Hero: modeStr = "vis_hero"; break;
        case quantiloom::SpectralMode::VIS_Fused: modeStr = "vis_fused"; break;
        case quantiloom::SpectralMode::MWIR_Fused: modeStr = "mwir_fused"; break;
        case quantiloom::SpectralMode::LWIR_Fused: modeStr = "lwir_fused"; break;
        case quantiloom::SpectralMode::SWIR_Fused: modeStr = "swir_fused"; break;
        case quantiloom::SpectralMode::NIR_Fused: modeStr = "nir_fused"; break;
        // Not offered in the viewport (ModeCatalog leaves it out; a cube is
        // rendered offline), but a config that asks for it must not be
        // downgraded to RGB by the act of saving it.
        case quantiloom::SpectralMode::Multispectral: modeStr = "multispectral"; break;
        default: modeStr = "rgb"; break;
    }
    out << "mode = " << tomlQuoted(modeStr) << "\n";
    // Written for every mode, not just Single: the legacy sensor migration
    // reads spectral.wavelength_nm regardless of mode, so omitting it here
    // silently reset the migrated sensor's peak wavelength to 550 nm on the
    // next load.
    out << "wavelength_nm = " << config.wavelength_nm << "\n";
    out << "lambda_min = " << config.lambda_min << "\n";
    out << "lambda_max = " << config.lambda_max << "\n";
    out << "delta_lambda = " << config.delta_lambda << "\n";
    // The NMF measured-material database. The core needs basis_file and
    // materials_json together -- either alone loads nothing -- so neither is
    // written on its own.
    if (!config.basisFile.isEmpty() && !config.materialsJson.isEmpty()) {
        out << "basis_file = " << tomlQuoted(config.basisFile) << "\n";
        out << "materials_json = " << tomlQuoted(config.materialsJson) << "\n";
        if (!config.spectralBand.isEmpty()) {
            out << "band = " << tomlQuoted(config.spectralBand) << "\n";
        }
    }
    out << "\n";

    // [scene]
    out << "[scene]\n";
    if (!config.gltfPath.isEmpty()) {
        out << "gltf = " << tomlQuoted(config.gltfPath) << "\n";
    }
    if (!config.usdPath.isEmpty()) {
        out << "usd = " << tomlQuoted(config.usdPath) << "\n";
    }
    // Written only when one was chosen, so a scene that never asked for a
    // variant does not acquire an empty selection by being saved.
    if (!config.variant.isEmpty()) {
        out << "variant = " << tomlQuoted(config.variant) << "\n";
    }
    out << "world_units_to_meters = " << config.worldUnitsToMeters << "\n";
    // "auto" is the SDK's default, so it is left unsaid: a document that
    // never chose a vertex-colour mode is written back as it was.
    if (!config.vertexColors.isEmpty() && config.vertexColors != QLatin1String("auto")) {
        out << "vertex_colors = " << tomlQuoted(config.vertexColors) << "\n";
    }
    // Backfilled onto materials with no IR temperature of their own. Written
    // only when the file named it, so a scene that never asked for the
    // backfill does not acquire one by being saved.
    if (config.defaultTemperatureK) {
        out << "default_temperature_k = " << *config.defaultTemperatureK << "\n";
    }
    // The USD load options, each written only when the file named it, so a
    // scene that never asked for one does not acquire it by being saved.
    if (config.usdTimeCode) {
        out << "usd_time_code = " << *config.usdTimeCode << "\n";
    }
    if (!config.usdPayloads.isEmpty()) {
        out << "usd_payloads = " << tomlQuoted(config.usdPayloads) << "\n";
    }
    if (config.usdStageMetrics) {
        out << "usd_stage_metrics = " << (*config.usdStageMetrics ? "true" : "false") << "\n";
    }
    if (!config.removedNodes.isEmpty()) {
        // Nodes the file placed but the user deleted; the core tombstones
        // them at load, matched by name
        out << "removed_nodes = [";
        for (int i = 0; i < config.removedNodes.size(); ++i) {
            if (i > 0) {
                out << ", ";
            }
            out << tomlQuoted(config.removedNodes[i]);
        }
        out << "]\n";
    }
    out << "\n";

    // [timeline] -- the block as it was read, plus the one key Studio owns.
    // `time_s` is where the transport stands, and a document with a clock
    // records that; everything else is carried verbatim.
    if (config.timeline.present) {
        out << "[timeline]\n";
        if (!config.timeline.body.isEmpty()) {
            out << config.timeline.body << "\n";
        }
        if (config.timeline.timeS) {
            out << "time_s = " << *config.timeline.timeS << "\n";
        }
        out << "\n";
    }

    // [camera]
    out << "[camera]\n";
    out << "position = [" << config.cameraPosition[0] << ", "
                          << config.cameraPosition[1] << ", "
                          << config.cameraPosition[2] << "]\n";
    out << "look_at = [" << config.cameraLookAt[0] << ", "
                         << config.cameraLookAt[1] << ", "
                         << config.cameraLookAt[2] << "]\n";
    out << "up = [" << config.cameraUp[0] << ", "
                    << config.cameraUp[1] << ", "
                    << config.cameraUp[2] << "]\n";
    // The up the view was shown with. Only a view along `up` reads it, but
    // that is the one view `up` cannot describe: without it a straight-down
    // camera reopens facing the SDK's fallback axis instead of how it was saved.
    if (config.cameraViewUp[0] != 0.0f || config.cameraViewUp[1] != 0.0f ||
        config.cameraViewUp[2] != 0.0f) {
        out << "view_up = [" << config.cameraViewUp[0] << ", "
                             << config.cameraViewUp[1] << ", "
                             << config.cameraViewUp[2] << "]\n";
    }
    out << "fov_y = " << config.cameraFovY << "\n";
    // Written only when orthographic: perspective is the default, and a key
    // restating a default on every save is noise in a hand-edited file.
    if (config.cameraOrthographic) {
        out << "projection = \"orthographic\"\n";
        if (config.cameraOrthoHeight > 0.0f) {
            out << "ortho_height = " << config.cameraOrthoHeight << "\n";
        }
    }
    out << "\n";

    // [lighting]
    out << "[lighting]\n";
    out << "sun_direction = [" << config.lighting.sunDirection.x << ", "
                               << config.lighting.sunDirection.y << ", "
                               << config.lighting.sunDirection.z << "]\n";
    out << "sun_radiance = [" << config.lighting.sunRadiance_rgb.r << ", "
                              << config.lighting.sunRadiance_rgb.g << ", "
                              << config.lighting.sunRadiance_rgb.b << "]\n";
    out << "sky_radiance = [" << config.lighting.skyRadiance_rgb.r << ", "
                              << config.lighting.skyRadiance_rgb.g << ", "
                              << config.lighting.skyRadiance_rgb.b << "]\n";
    out << "atmosphere_temperature_k = " << config.lighting.atmosphereTemperature_K << "\n";
    // Read back by extractSceneConfig, so leaving it out was one more value
    // lighting.transmittance is gone: the key was deprecated when the NN
    // atmosphere took the view path, and the slot it occupied in
    // LightingParams now carries the clear sky's zenith emissivity, which is
    // written under [atmosphere] as the air temperature and humidity it is
    // derived from.
    // The illuminant. No panel owns it yet, but without it the quantitative
    // spectral modes render black, so dropping it on save turned a working
    // config into a black frame.
    if (!config.solarLutPath.isEmpty()) {
        out << "solar_lut = " << tomlQuoted(config.solarLutPath) << "\n";
        if (config.solarLutColumns.size() >= 2) {
            out << "solar_lut_columns = [" << config.solarLutColumns[0] << ", "
                << config.solarLutColumns[1] << "]\n";
        }
        if (!config.solarLutNormalise.isEmpty()) {
            out << "solar_lut_normalise = " << tomlQuoted(config.solarLutNormalise) << "\n";
        }
        if (config.solarLutDiffuseIsGlobal) {
            out << "solar_lut_diffuse_is_global = true\n";
        }
    }
    // Not under solar_lut: it scales the RGB sun and sky as well.
    if (config.renderSolarScale) {
        out << "render_solar_scale = " << *config.renderSolarScale << "\n";
    }
    if (config.skyDistributionPresent ||
        config.skyDistribution != QLatin1String("isotropic")) {
        out << "sky_distribution = " << tomlQuoted(config.skyDistribution) << "\n";
    }
    if (config.skyTurbidityPresent || config.skyTurbidity != 3.0f) {
        out << "sky_turbidity = " << config.skyTurbidity << "\n";
    }
    // The Prague sky's inputs, each only when the document named it or it
    // differs from the SDK's default -- written whatever the distribution, so
    // switching the sky away from Prague and back does not lose them. A
    // negative altitude or albedo is "auto", which the file says by leaving
    // the key out.
    const quantiloom::PragueSkyParams defaultPrague;
    if (!config.pragueSky.datasetPath.empty()) {
        out << "prague_dataset = "
            << tomlQuoted(QString::fromStdString(config.pragueSky.datasetPath)) << "\n";
    }
    if (config.pragueVisibilityPresent ||
        config.pragueSky.visibilityKm != defaultPrague.visibilityKm) {
        out << "prague_visibility_km = " << config.pragueSky.visibilityKm << "\n";
    }
    if (config.pragueSky.observerAltitudeM >= 0.0f) {
        out << "prague_altitude_m = " << config.pragueSky.observerAltitudeM << "\n";
    }
    if (config.pragueSky.groundAlbedo >= 0.0f) {
        out << "prague_albedo = " << config.pragueSky.groundAlbedo << "\n";
    }
    out << "\n";

    // [ground]
    const quantiloom::GroundParams defaultGround;
    const quantiloom::GroundParams& ground = config.ground;
    const bool groundIsDefault =
        ground.enabled == defaultGround.enabled &&
        ground.heightAuto == defaultGround.heightAuto &&
        ground.height == defaultGround.height && ground.albedo == defaultGround.albedo &&
        ground.emissivity == defaultGround.emissivity &&
        ground.temperatureK == defaultGround.temperatureK;
    if (config.groundPresent || !groundIsDefault) {
        out << "[ground]\n";
        out << "enabled = " << (ground.enabled ? "true" : "false") << "\n";
        if (ground.heightAuto) {
            out << "height = \"auto\"\n";
        } else {
            out << "height = " << ground.height << "\n";
        }
        out << "albedo = " << ground.albedo << "\n";
        out << "emissivity = " << ground.emissivity << "\n";
        out << "temperature_k = " << ground.temperatureK << "\n";
        out << "\n";
    }

    // [atmosphere] - preset plus the nine weather features. extractSceneConfig
    // reads all of them (and maps the legacy [atmospheric] names onto the
    // preset), so anything omitted here reverts on the next load.
    out << "[atmosphere]\n";
    out << "preset = " << tomlQuoted(config.atmosphericPreset) << "\n";
    if (!config.atmosphere.modelPackDir.empty()) {
        out << "model_pack = "
            << tomlQuoted(QString::fromStdString(config.atmosphere.modelPackDir)) << "\n";
    }
    out << "atmos_model = " << config.atmosphere.atmosModel << "\n";
    out << "ihaze = " << config.atmosphere.ihaze << "\n";
    out << "icld = " << config.atmosphere.icld << "\n";
    out << "vis_km = " << config.atmosphere.visKm << "\n";
    out << "rainrt_mm_h = " << config.atmosphere.rainrtMmH << "\n";
    out << "t_ground_K = " << config.atmosphere.tGroundK << "\n";
    out << "rh = " << config.atmosphere.rh << "\n";
    out << "p_hPa = " << config.atmosphere.pHPa << "\n";
    out << "h2o_scale = " << config.atmosphere.h2oScale << "\n";
    // The humidity the thermal balance evaporates into and derives its clear
    // sky's dew point from. Written whatever the network says: it outlives
    // the switch that reads it.
    out << "relative_humidity = " << config.skyRelativeHumidity << "\n";
    out << "\n";

    // [quality] - VIS_Fused chromaticity correction (only if non-default),
    // plus the two gates the core reads. The section is written when any of
    // the four has something to say.
    const bool chromaCustom =
        config.lighting.chromaR_correction != quantiloom::LightingDefaults::CHROMA_R_CORRECTION ||
        config.lighting.chromaB_correction != quantiloom::LightingDefaults::CHROMA_B_CORRECTION;
    if (chromaCustom || config.failOnSrgbUpsample || config.logMaterialSources) {
        out << "[quality]\n";
        if (chromaCustom) {
            out << "chroma_r_correction = " << config.lighting.chromaR_correction << "\n";
            out << "chroma_b_correction = " << config.lighting.chromaB_correction << "\n";
        }
        if (config.failOnSrgbUpsample) {
            out << "fail_on_srgb_upsample = "
                << (*config.failOnSrgbUpsample ? "true" : "false") << "\n";
        }
        if (config.logMaterialSources) {
            out << "log_material_sources = "
                << (*config.logMaterialSources ? "true" : "false") << "\n";
        }
        out << "\n";
    }

    // [material] - required by the core, and absent from everything this
    // exporter wrote before now: a configuration saved here rendered in Studio
    // and was refused by the CLI, which reads the same file strictly.
    out << "[material]\n";
    out << "albedo = [" << config.defaultAlbedo.r << ", " << config.defaultAlbedo.g
        << ", " << config.defaultAlbedo.b << "]\n";
    out << "\n";

    // [[materials]] - material overrides, IR and PBR
    for (const auto& matConfig : config.materialConfigs) {
        // A retuned scale or offset counts as something to say even with no
        // path here, because the map it decodes may come from the scene file.
        const bool hasTemperatureMap =
            !matConfig.temperatureTexture.isEmpty() ||
            matConfig.temperatureScale != 500.0f || matConfig.temperatureOffset != 200.0f;

        // The material carries keys no widget owns back from the document --
        // fusion_transport, ior and the like -- so an otherwise untouched
        // [[materials]] entry is still worth writing.
        const bool carriesKeys = !matConfig.preserved.ToToml().empty();
        if (carriesKeys || matConfig.hasPbr || matConfig.hasSpectral() ||
            matConfig.irEmissivity > 0.0f ||
            matConfig.irTransmittance > 0.0f || matConfig.irTemperature_K > 0.0f ||
            hasTemperatureMap || matConfig.hasThermal() || matConfig.hasEmissiveCurve()) {
            QString materialText;
            QTextStream materialStream(&materialText);
            TomlWriter materialOut(materialStream);
            materialOut << "name = " << tomlQuoted(matConfig.name) << "\n";
            if (matConfig.hasPbr) {
                materialOut << "base_color = [" << matConfig.baseColor.r << ", "
                    << matConfig.baseColor.g << ", " << matConfig.baseColor.b << "]\n";
                materialOut << "metallic = " << matConfig.metallic << "\n";
                materialOut << "roughness = " << matConfig.roughness << "\n";
                materialOut << "emissive = [" << matConfig.emissive.r << ", "
                    << matConfig.emissive.g << ", " << matConfig.emissive.b << "]\n";
            }
            if (matConfig.irEmissivity > 0.0f || matConfig.preserved.Has("ir_emissivity")) {
                materialOut << "ir_emissivity = " << matConfig.irEmissivity << "\n";
            }
            if (matConfig.irTransmittance > 0.0f || matConfig.preserved.Has("ir_transmittance")) {
                materialOut << "ir_transmittance = " << matConfig.irTransmittance << "\n";
            }
            if (matConfig.irTemperature_K > 0.0f || matConfig.preserved.Has("ir_temperature_k")) {
                materialOut << "ir_temperature_k = " << matConfig.irTemperature_K << "\n";
            }
            if (matConfig.hasThermal()) {
                materialOut << "thermal_conductivity_w_mk = " << matConfig.thermal.conductivity << "\n";
                materialOut << "density_kg_m3 = " << matConfig.thermal.density << "\n";
                materialOut << "specific_heat_j_kgk = " << matConfig.thermal.specificHeat << "\n";
                materialOut << "thickness_m = " << matConfig.thermal.thickness << "\n";
                materialOut << "convection_h_w_m2k = " << matConfig.thermal.convection << "\n";
                if (matConfig.thermal.absorptivityExplicit) {
                    materialOut << "shortwave_absorptivity = "
                                << matConfig.thermal.shortwaveAbsorptivity << "\n";
                }
                materialOut << "wetness_factor = " << matConfig.thermal.wetness << "\n";
                materialOut << "internal_heat_w_m2 = " << matConfig.thermal.internalHeat << "\n";
                if (matConfig.thermal.isShell) {
                    // Only when true: a shell is a claim about the object, and
                    // "shell = false" in every material would read as one that
                    // had been considered and rejected.
                    materialOut << "shell = true\n";
                }
                materialOut << "interior_bc = " << tomlQuoted(matConfig.thermal.interiorBoundary)
                    << "\n";
                materialOut << "interior_temperature_k = " << matConfig.thermal.interiorTemperature
                    << "\n";
                // Read only under interior_bc = "ambient", written always, for
                // the same reason the thermal block above is: a number the user
                // tuned and then switched away from should still be there when
                // they switch back.
                materialOut << "interior_convection_h_w_m2k = "
                    << matConfig.thermal.interiorConvection << "\n";
            }
            if (hasTemperatureMap) {
                if (!matConfig.temperatureTexture.isEmpty()) {
                    materialOut << "temperature_texture = "
                        << tomlQuoted(matConfig.temperatureTexture) << "\n";
                }
                // Both, or neither: reading half a mapping out of a file and
                // taking the other half from a default is the kind of thing
                // that only shows up as a render being wrong by an offset.
                materialOut << "temperature_scale = " << matConfig.temperatureScale << "\n";
                materialOut << "temperature_offset = " << matConfig.temperatureOffset << "\n";
            }
            if (matConfig.hasSpectral()) {
                if (!matConfig.spectralMaterialType.isEmpty()) {
                    materialOut << "spectral_material_type = "
                        << tomlQuoted(matConfig.spectralMaterialType) << "\n";
                }
                // Singular for one, plural for a mixture. The core treats them
                // as the same key with the same first entry, and writing a
                // one-element array would rewrite nearly every existing config
                // for no change in meaning.
                if (matConfig.spectralMaterialRefs.size() == 1) {
                    materialOut << "spectral_material_ref = "
                        << tomlQuoted(matConfig.spectralMaterialRefs.first()) << "\n";
                } else {
                    materialOut << "spectral_material_refs = [";
                    for (int i = 0; i < matConfig.spectralMaterialRefs.size(); ++i) {
                        if (i > 0) materialOut << ", ";
                        materialOut << tomlQuoted(matConfig.spectralMaterialRefs.at(i));
                    }
                    materialOut << "]\n";
                }
                if (!matConfig.spectralUnmix.isEmpty()) {
                    materialOut << "spectral_unmix = " << tomlQuoted(matConfig.spectralUnmix) << "\n";
                }
                if (!matConfig.spectralWeightTexture.isEmpty()) {
                    materialOut << "spectral_weight_texture = "
                        << tomlQuoted(matConfig.spectralWeightTexture) << "\n";
                }
            }
            // The emission binding. Outside hasSpectral(), deliberately: a lamp
            // with a measured spectrum need not also have a measured
            // reflectance, and gating one on the other would drop it.
            if (matConfig.hasEmissiveCurve()) {
                materialOut << "emissive_curve = " << tomlQuoted(matConfig.emissiveCurve) << "\n";
                if (matConfig.emissiveCurveColumn > 0) {
                    materialOut << "emissive_curve_column = " << matConfig.emissiveCurveColumn << "\n";
                }
                if (!matConfig.emissiveScale.isEmpty()) {
                    materialOut << "emissive_scale = " << tomlQuoted(matConfig.emissiveScale) << "\n";
                }
            }
            if (matConfig.hasFluorescence()) {
                materialOut << "fluorescence_excitation_curve = "
                    << tomlQuoted(matConfig.fluorescenceExcitationCurve) << "\n";
                if (matConfig.fluorescenceExcitationColumn > 0) {
                    materialOut << "fluorescence_excitation_curve_column = "
                        << matConfig.fluorescenceExcitationColumn << "\n";
                }
                materialOut << "fluorescence_emission_curve = "
                    << tomlQuoted(matConfig.fluorescenceEmissionCurve) << "\n";
                if (matConfig.fluorescenceEmissionColumn > 0) {
                    materialOut << "fluorescence_emission_curve_column = "
                        << matConfig.fluorescenceEmissionColumn << "\n";
                }
                materialOut << "fluorescence_yield = " << matConfig.fluorescenceYield << "\n";
            }
            materialStream.flush();
            const auto edited =
                quantiloom::Config::Parse(materialText.toStdString());
            QString merged;
            if (!edited) {
                // The serializer wrote this text itself, so a parse failure is
                // a defect here rather than in the document -- and this runs
                // through Qt slots (Save, refreshDocumentModified), where a
                // throw terminates the app. Warn and write the widget-owned
                // keys as they are; the carried keys for this one material
                // are lost.
                qWarning() << "[ConfigManager] material" << matConfig.name
                           << "serialised a block TOML rejects:"
                           << QString::fromStdString(edited.error())
                           << "-- carried keys for it are lost";
                merged = materialText;
            } else {
                // Replace widget-owned bindings as a group, including absent/cleared
                // values and mutually exclusive singular/plural aliases.
                const auto carried = matConfig.preserved.WithoutKeys({
                    "spectral_material_type", "spectral_material_ref", "spectral_material_refs",
                    "spectral_unmix", "spectral_weight_texture", "emissive_curve",
                    "emissive_curve_column", "emissive_scale", "fluorescence_excitation_curve",
                    "fluorescence_excitation_curve_column", "fluorescence_emission_curve",
                    "fluorescence_emission_curve_column", "fluorescence_yield", "temperature_texture",
                    // Absent means derived from the reflectance; a carried copy
                    // would undo switching a hand-written value back to that.
                    "shortwave_absorptivity"});
                merged = QString::fromStdString(carried.MergedWith(*edited).ToToml());
            }
            out << "[[materials]]\n";
            writeNestedToml(out, QStringLiteral("materials"), merged);
        }
    }

    // [[models]] -- carried through unchanged. It has to come after every
    // top-level scalar section above, because once an array of tables is open
    // a bare `key = value` belongs to its last element rather than to the
    // document.
    for (const QString& carried : {config.modelsToml, config.volumesToml}) {
        if (carried.isEmpty()) continue;
        out << carried;
        if (!carried.endsWith('\n')) {
            out << "\n";
        }
        out << "\n";
    }

    // [[duplicates]] - pasted nodes. Before [[nodes]], because the core
    // resolves them in that order (an override may address a copy by name),
    // and in creation order, so a copy of a copy follows its source.
    for (const auto& dup : config.duplicateConfigs) {
        out << "[[duplicates]]\n";
        out << "source = " << tomlQuoted(dup.sourceName) << "\n";
        out << "name = " << tomlQuoted(dup.name) << "\n";
        out << "matrix = [\n";
        for (int c = 0; c < 4; ++c) {
            out << "    ";
            for (int r = 0; r < 4; ++r) {
                out << dup.transform[c][r];
                if (c != 3 || r != 3) {
                    out << ", ";
                }
            }
            out << "\n";
        }
        out << "]\n\n";
    }

    // [[nodes]] - transforms for nodes moved since the document was opened.
    // A matrix rather than translation/rotation/scale: the viewport holds a
    // matrix, and decomposing one to write it down does not always round-trip.
    for (const auto& nodeConfig : config.nodeConfigs) {
        out << "[[nodes]]\n";
        out << "name = " << tomlQuoted(nodeConfig.name) << "\n";
        out << "matrix = [\n";
        for (int c = 0; c < 4; ++c) {
            out << "    ";
            for (int r = 0; r < 4; ++r) {
                out << nodeConfig.transform[c][r];
                if (c != 3 || r != 3) {
                    out << ", ";
                }
            }
            out << "\n";
        }
        out << "]\n\n";
    }

    // [sensor] -- the versioned physical camera, serialized by the SDK so the
    // GUI and the CLI emit the same sections. The tree includes [sensor.optics]
    // through [sensor.products], [isp], [isp.auto], [isp.hsv], [effects.hsv]
    // and any [[sensor.channels]]/[[sensor.parameter_sources]] the config
    // carries. Written unconditionally for the same reason [thermal] is: the
    // parameters outlive the switch that reads them. The enabled flag lives
    // on the panel's switch, which is a separate undo step, so it is folded
    // into the serialized config here.
    {
        quantiloom::camera::CameraConfig camera = config.cameraConfig;
        camera.enabled = config.sensorEnabled;
        out << QString::fromStdString(quantiloom::CameraConfigToToml(camera));
        out << "\n";
    }

    // [thermography] - what the camera is told, which decides what the
    // temperature map means. Unconditional for the same reason [sensor.fpn]
    // is: the parameters outlive the switch that reads them.
    // [thermal] - the surface energy balance. Written unconditionally, like
    // the sensor's parameters: the settings outlive the switch that reads them.
    out << "[thermal]\n";
    out << "enabled = " << (config.thermalEnabled ? "true" : "false") << "\n";
    out << "time_h = " << config.thermalTimeH << "\n";
    out << "start_time_h = " << config.thermalStartTimeH << "\n";
    out << "timestep_s = " << config.thermalTimestepS << "\n";
    out << "layers = " << config.thermalLayers << "\n";
    out << "initial = " << tomlQuoted(config.thermalInitial) << "\n";
    out << "initial_temperature_k = " << config.thermalInitialTemperatureK << "\n";
    out << "sun_irradiance_w_m2 = " << config.thermalSunIrradiance << "\n";
    out << "diffuse_irradiance_w_m2 = " << config.thermalDiffuseIrradiance << "\n";
    out << "exchange_rays = " << config.thermalExchangeRays << "\n";
    out << "exchange_top_k = " << config.thermalExchangeTopK << "\n";
    out << "checkpoint_stride_h = " << config.thermalCheckpointStrideH << "\n";
    if (!config.thermalForcingFile.isEmpty()) {
        out << "forcing_file = " << tomlQuoted(config.thermalForcingFile) << "\n";
    }
    // Only when it is not the default, unlike the keys above: a measurement
    // switch written into every document would suggest Studio has an opinion
    // about it, and it has none -- nothing here can turn the correction off.
    if (!config.thermalSunCorrection) {
        out << "sun_correction = false\n";
    }
    // The two occlusion switches, likewise only when off.
    if (!config.thermalSunOcclusion) {
        out << "sun_occlusion = false\n";
    }
    if (!config.thermalSkyOcclusion) {
        out << "sky_occlusion = false\n";
    }
    if (!config.thermalDumpElements.isEmpty()) {
        out << "dump_elements = " << tomlQuoted(config.thermalDumpElements) << "\n";
    }
    // The convection law and its constants, written only when the law is not
    // the default one -- five numbers in every document would suggest they had
    // been chosen, and under "constant" none of them is read.
    if (config.thermalConvectionModel != QStringLiteral("constant")) {
        out << "convection_model = " << tomlQuoted(config.thermalConvectionModel) << "\n";
        out << "convection_wind_a = " << config.thermalConvectionWindA << "\n";
        out << "convection_wind_b = " << config.thermalConvectionWindB << "\n";
        if (config.thermalConvectionModel == QStringLiteral("stability")) {
            out << "convection_free_c = " << config.thermalConvectionFreeC << "\n";
            out << "convection_reference_height_m = "
                << config.thermalConvectionReferenceHeightM << "\n";
            out << "convection_stable_damping = "
                << config.thermalConvectionStableDamping << "\n";
        }
    }
    if (config.thermalLateralConduction) {
        out << "lateral_conduction = true\n";
    }
    if (config.thermalSunMemoryLags > 0) {
        out << "sun_memory_lags = " << config.thermalSunMemoryLags << "\n";
    }
    if (!config.thermalParameterSensitivities.isEmpty()) {
        out << "parameter_sensitivities = [";
        for (int i = 0; i < config.thermalParameterSensitivities.size(); ++i) {
            if (i > 0) out << ", ";
            out << tomlQuoted(config.thermalParameterSensitivities.at(i));
        }
        out << "]\n";
    }
    if (config.thermalSkyTemperatureK > 0.0) {
        out << "sky_temperature_k = " << config.thermalSkyTemperatureK << "\n";
    }
    // The balance's clear sky, and the air it is derived from -- which is
    // what makes the air temperature this document's rather than the render
    // sky's. An air the document stated is restated too: left out, it would
    // reopen as the atmosphere's, which under an NN atmosphere is t_ground_K
    // rather than lighting.atmosphere_temperature_k.
    if (config.clearSkyModel) {
        out << "sky_model = \"clear_sky\"\n";
    }
    if (config.clearSkyModel || config.skyAirTemperatureStated) {
        out << "air_temperature_k = " << config.skyAirTemperatureK << "\n";
    }
    out << "\n";

    out << "[thermography]\n";
    out << "enabled = " << (config.thermographyEnabled ? "true" : "false") << "\n";
    out << "emissivity = " << config.thermography.emissivity << "\n";
    out << "reflected_temperature_k = " << config.thermography.reflectedTemperature_K << "\n";
    out << "atmosphere_transmittance = " << config.thermography.atmosphereTransmittance << "\n";
    out << "atmosphere_temperature_k = " << config.thermography.atmosphereTemperature_K << "\n";
    out << "\n";

    // Last, because these are the sections a hand-authored quantitative config
    // brings and no panel edits -- keeping them together at the end makes what
    // the GUI carried through visible in a diff.

    // [spectral_curves] - material name -> measured reflectance CSV
    if (!config.spectralCurves.isEmpty()) {
        out << "[spectral_curves]\n";
        for (auto it = config.spectralCurves.constBegin();
             it != config.spectralCurves.constEnd(); ++it) {
            out << tomlQuoted(it.key()) << " = " << tomlQuoted(it.value()) << "\n";
        }
        out << "\n";
    }

    // [refractive_index] - material name -> RefractiveIndex.INFO YAML
    if (!config.refractiveIndexFiles.isEmpty()) {
        out << "[refractive_index]\n";
        for (auto it = config.refractiveIndexFiles.constBegin();
             it != config.refractiveIndexFiles.constEnd(); ++it) {
            out << tomlQuoted(it.key()) << " = " << tomlQuoted(it.value()) << "\n";
        }
        out << "\n";
    }

    if (!config.datasetToml.isEmpty()) out << config.datasetToml << "\n";

    // [hyperspectral] - the offline cube. The viewport honours none of it.
    if (config.hyperspectral) {
        const HyperspectralConfig& hs = *config.hyperspectral;
        out << "[hyperspectral]\n";
        out << "wavelength_min_nm = " << hs.wavelengthMin_nm << "\n";
        out << "wavelength_max_nm = " << hs.wavelengthMax_nm << "\n";
        out << "wavelength_step_nm = " << hs.wavelengthStep_nm << "\n";
        out << "use_gpu_reconstruction = " << (hs.useGpuReconstruction ? "true" : "false") << "\n";
        out << "save_intermediates = " << (hs.saveIntermediates ? "true" : "false") << "\n";
        out << "output_format = " << tomlQuoted(hs.outputFormat) << "\n";
        out << "\n";
    }
}
