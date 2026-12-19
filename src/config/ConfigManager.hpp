/**
 * @file ConfigManager.hpp
 * @brief TOML configuration import/export using libQuantiloom's Config class
 */

#pragma once

#include <QString>
#include <QMap>
#include <QVector>

#include <optional>

class QTextStream;
#include <QObject>

#include <atmos/AtmosphereNNConfig.hpp>
#include <core/Config.hpp>
#include <core/Types.hpp>
#include <glm/glm.hpp>
#include <renderer/DisplayControl.hpp>
#include <renderer/GroundParams.hpp>
#include <renderer/LightingParams.hpp>
#include <renderer/PathControls.hpp>
#include <renderer/SkyDistribution.hpp>
#include <postprocess/CameraPipeline.hpp>
#include <postprocess/Thermography.hpp>

/**
 * @struct MaterialThermalProps
 * @brief What a material is made of, thermally
 *
 * Solver inputs, matched to a material by name. Kept apart from
 * quantiloom::Material because that header is a layout contract Quantiloom-Qt
 * reads by offset and has no business carrying them -- so unlike every other
 * material property, these travel from the panel to the config directly rather
 * than on the material the viewport is rendering.
 */
struct MaterialThermalProps {
    float conductivity = 0.0f;     ///< W/(m K); above zero opts the material in
    float density = 2000.0f;       ///< kg/m^3
    float specificHeat = 900.0f;   ///< J/(kg K)
    float thickness = 0.2f;        ///< m
    float convection = 5.0f;       ///< W/(m^2 K)
    float shortwaveAbsorptivity = 0.7f;
    /// The config wrote shortwave_absorptivity by hand. Unset, the SDK derives
    /// it from the material's measured reflectance under the scene's sun, the
    /// value above is only what the panel shows, and a save writes no key --
    /// writing it back would turn a derived number into a hand-filled one.
    bool absorptivityExplicit = false;
    /// 0 for dry, 1 for open water. What makes a lawn cooler than the
    /// pavement beside it: evaporation carries heat away that no combination
    /// of the properties above can account for.
    float wetness = 0.0f;
    /// A flux entering the back face, W/m^2: an engine, a battery, a
    /// compartment. The only way a shaded surface can be the warmest thing in
    /// an infrared scene, and it does nothing under interiorBoundary "fixed",
    /// which holds the back node whatever reaches it.
    float internalHeat = 0.0f;
    /// Two sides of one thin slab rather than a surface with something behind
    /// it: a panel, a sign, a tent. The two sheets an asset models it as share
    /// one column, and the interior keys below then have nothing to act on.
    bool isShell = false;
    QString interiorBoundary = QStringLiteral("adiabatic");  ///< "fixed", or "ambient"
    float interiorTemperature = 293.15f;
    /// What the back face convects to under "ambient": a panel over a bay
    /// rather than a wall. Ignored by the other two boundaries.
    float interiorConvection = 3.0f;
};

/**
 * @struct MaterialConfig
 * @brief Material overrides from TOML config, matched to the scene by name
 */
struct MaterialConfig {
    /// The material's merged [[materials]]/[material_overrides] table as the
    /// document had it. Keys no widget owns -- fusion_transport, ior and the
    /// like -- come from here and are written back; writeConfig() replaces
    /// the widget-owned keys in it as a group before merging.
    quantiloom::Config preserved;
    QString name;                // Material name to match
    float irEmissivity = 0.0f;   // IR emissivity [0,1]
    float irTransmittance = 0.0f; // IR transmittance [0,1]
    float irTemperature_K = 0.0f; // Surface temperature (K)

    /// A temperature field instead of one temperature. The path is relative to
    /// the config; the core loads it and decodes the R channel as
    /// T = value * scale + offset. Storage is UNORM8, so the resolution is
    /// scale/255 -- the defaults are the core's, and give 1.96 K per step.
    QString temperatureTexture;
    float temperatureScale = 500.0f;
    float temperatureOffset = 200.0f;

    /// Thermal properties for the surface energy balance. A conductivity
    /// above zero is what opts the material in; the rest describe masonry
    /// until told otherwise. Carried whether or not [thermal] is enabled,
    /// for the same reason the sensor parameters are.
    ///
    /// Not on quantiloom::Material: that header is a layout contract read by
    /// offset, and these are solver inputs nothing in the shader touches. So
    /// they travel from the panel to the config through this rather than on
    /// the material, which is why they are a struct of their own.
    MaterialThermalProps thermal;

    [[nodiscard]] bool hasThermal() const { return thermal.conductivity > 0.0f; }

    /// The PBR half. Written only when hasPbr is set, so an entry that exists
    /// to carry a temperature does not also assert a colour nobody chose.
    bool hasPbr = false;
    glm::vec3 baseColor{1.0f, 1.0f, 1.0f};
    float metallic = 0.0f;
    float roughness = 1.0f;
    glm::vec3 emissive{0.0f, 0.0f, 0.0f};

    /// Which measured spectral curves this surface stands for. Carried, never
    /// interpreted: the core matches the strings against its libraries and
    /// decides what they mean. Before these existed the writer dropped them,
    /// so opening a scene with spectral bindings and saving it silently
    /// deleted them.
    ///
    /// One entry is written back as `spectral_material_ref`, several as
    /// `spectral_material_refs` -- the singular form is what older configs and
    /// the majority of materials use, and rewriting every one of them as a
    /// one-element array would be a large diff that says nothing.
    QString spectralMaterialType;   // "quantiloom_usgs", "quantiloom_ecostress", ...
    QStringList spectralMaterialRefs;
    QString spectralUnmix;          // "auto" | "texture" | "off"; empty = leave unwritten
    QString spectralWeightTexture;

    [[nodiscard]] bool hasSpectral() const { return !spectralMaterialRefs.isEmpty(); }

    /// What this surface EMITS, per wavelength. A built-in token ("d65",
    /// "illuminant_a", "halogen", "cie_f7", "blackbody_3000k", ...) or a path
    /// to a table; empty means the emissive triple above is all there is, and
    /// the core expands it through D65 as it always did.
    ///
    /// Carried, never interpreted, exactly like the spectral refs above: the
    /// core owns the token list, so a build of Studio that predates a new
    /// built-in still round-trips a config that names one.
    QString emissiveCurve;
    int emissiveCurveColumn = 0;    ///< 1-based; 0 = leave unwritten (core default 2)
    QString emissiveScale;          ///< "match_luminance" | "absolute"; empty = unwritten

    [[nodiscard]] bool hasEmissiveCurve() const { return !emissiveCurve.isEmpty(); }

    /// Fluorescence: what this surface absorbs at one wavelength and gives back
    /// at another. Carried, never interpreted, for the same reason the emission
    /// curve above is -- the core owns what a curve file may be, and a Studio
    /// that does not know a format still round-trips a config that names one.
    ///
    /// All three or none: a shape with no partner and a strength with no shape
    /// each describe nothing, and the core refuses the halves rather than
    /// defaulting them.
    QString fluorescenceExcitationCurve;
    int fluorescenceExcitationColumn = 0;  ///< 1-based; 0 = leave unwritten
    QString fluorescenceEmissionCurve;
    int fluorescenceEmissionColumn = 0;
    float fluorescenceYield = 0.0f;

    [[nodiscard]] bool hasFluorescence() const {
        return !fluorescenceExcitationCurve.isEmpty() &&
               !fluorescenceEmissionCurve.isEmpty();
    }
};

/**
 * @struct NodeConfig
 * @brief A world transform for a node the scene file already placed
 *
 * Written as a matrix rather than as translation/rotation/scale: what the
 * viewport holds is a matrix, and decomposing one into Euler angles to write it
 * down and recomposing it on load is a round trip that does not always return
 * what it was given. The core reads either.
 */
struct NodeConfig {
    QString name;
    glm::mat4 transform{1.0f};
};

/**
 * @struct DuplicateConfig
 * @brief A node pasted in the editor: a named shallow copy of a placed node
 *
 * Same matrix-not-Euler reasoning as NodeConfig. The core resolves these
 * before [[nodes]] and in file order, so a copy of a copy is written after
 * its source.
 */
struct DuplicateConfig {
    QString sourceName;
    QString name;
    glm::mat4 transform{1.0f};
};

/**
 * @struct TimelineConfig
 * @brief The [timeline] block, carried rather than interpreted
 *
 * Studio does not read what these keys mean. It cannot: `end_s = "36h"` and
 * `end_s = 129600` are the same timeline, and a second implementation of that
 * grammar is exactly the divergence this file exists to prevent. What the
 * panels display comes from `TimelineInfo`, which the SDK resolved.
 *
 * So the block travels as text, and the one key Studio owns -- `time_s`, where
 * the transport stands -- is stripped out of it on the way in and written back
 * separately on the way out.
 */
struct TimelineConfig {
    bool present = false;

    /// Everything under `[timeline]` except `time_s`, as the core serialised
    /// it: one `key = value` per line, no header.
    QString body;

    /// `timeline.time_s`. Written whenever there is a timeline at all, because
    /// a document with a clock records where it stands.
    std::optional<double> timeS;
};

/**
 * @struct ModelConfig
 * @brief One `[[models]]` entry, for display only
 *
 * What a panel needs to say the scene has two models and one of them moves.
 * The entries themselves are carried through SceneConfig::modelsToml verbatim,
 * because the motion grammar is the core's and Studio has no business having a
 * second reading of it.
 */
struct ModelConfig {
    QString name;
    QString file;
    QString variant;
    bool hasMotion = false;
};

/**
 * @struct HyperspectralConfig
 * @brief The [hyperspectral] block, read by the core's offline renderer
 *
 * Carried whole rather than field by field because the viewport honours none
 * of it -- a cube is rendered offline. It exists here so a config written for
 * the CLI survives being opened and saved by the GUI.
 */
struct HyperspectralConfig {
    float wavelengthMin_nm = 400.0f;
    float wavelengthMax_nm = 2500.0f;
    float wavelengthStep_nm = 10.0f;
    bool useGpuReconstruction = true;
    bool saveIntermediates = false;
    QString outputFormat = QStringLiteral("envi_bsq");
};

/**
 * @struct SceneConfig
 * @brief Extracted configuration values for UI panels
 */
struct SceneConfig {
    // [renderer]
    uint32_t width = 1280;
    uint32_t height = 720;
    uint32_t spp = 4;
    QString outputPath;
    QString environmentMap;
    /// renderer.environment_map_enabled -- whether image-based lighting
    /// contributes. Independent of whether a map is named: with no path the
    /// built-in sky is what lights the scene, and it always has.
    bool environmentMapEnabled = true;
    /// renderer.seed -- path tracer sampling seed. Same convention as the CLI:
    /// nonzero reproduces, 0 draws a nondeterministic seed each run.
    uint32_t samplingSeed = quantiloom::constants::DEFAULT_SAMPLING_SEED;
    /// The five path-estimation keys -- max_path_depth, radiance_terms,
    /// sky_estimator, sky_visibility, sky_portals -- which the Render panel and
    /// the Render menu own. Read here only to show and to save; the SDK's own
    /// reading of the file is what renders, and MainWindow reseeds from it
    /// after ApplyConfig. Each is written only when it differs from the SDK's
    /// default, so a document that never named one does not acquire it. None of
    /// them is in rendererCarried.
    quantiloom::PathControls pathControls;
    /// The eight preview_* keys -- preview_tonemap, preview_palette,
    /// preview_exposure, preview_contrast, preview_clip_limit, preview_tiles,
    /// preview_percentiles, preview_luminance_only -- which the Display Mapping
    /// panel and the View menu own. Read with the SDK's ReadDisplayMapping (an
    /// invalid value is reported and the defaults kept), written from the
    /// struct, each only when it differs from the default. None of them is in
    /// rendererCarried.
    quantiloom::DisplayMappingParams displayMapping;
    /// The rest of [renderer] -- enable_light_sampling, texture_lod and
    /// whatever the SDK reads there next -- as the document
    /// had it, written back unread. Studio has no field for any of them and no
    /// reading of what they mean, which is ConfigResolve's; [renderer] is
    /// regenerated from this struct on save, so without it a key with no field
    /// was dropped from any config Studio touched.
    quantiloom::Config rendererCarried;

    // [spectral]
    quantiloom::SpectralMode spectralMode = quantiloom::SpectralMode::RGB;
    float wavelength_nm = 550.0f;
    float lambda_min = 380.0f;
    float lambda_max = 760.0f;
    float delta_lambda = 5.0f;

    // [scene]
    QString gltfPath;
    QString usdPath;
    /// scene.variant -- for a glTF, a KHR_materials_variants selection by name;
    /// for a USD, "/Root/Car{color=red}", comma-separated, or a bare
    /// "set=variant" for every prim owning the set. Empty means the file's own
    /// materials and default variants, which is what glTF calls vanilla
    /// behaviour -- the format declares the names but has no "default variant"
    /// field, so the choice belongs here. Which syntax the string is in follows
    /// from which loader reads it. Mirrored in the writer as well as the
    /// reader: [scene] is regenerated from this struct on save, so a key with
    /// no field is silently dropped from any config Studio touches.
    QString variant;
    float worldUnitsToMeters = 1.0f;
    /// scene.vertex_colors -- "auto", "on" or "off": whether glTF COLOR_0
    /// tints the surface. What "auto" decides (COLOR_0 present and the scene
    /// read as a Minecraft export) is the SDK's, in ConfigResolve. The Render
    /// panel owns it, so collectCurrentConfig() reads it back from there;
    /// written only when it is not "auto", so a document that never chose
    /// does not acquire the key by being saved.
    QString vertexColors = QStringLiteral("auto");

    /// scene.usd_time_code -- which sample a USD stage is read at. Absent means
    /// the stage's own default time, which is not time zero: time zero is a
    /// sample an unanimated attribute does not have. Optional so a file that
    /// never pinned an instant does not acquire one by being saved.
    std::optional<double> usdTimeCode;

    /// scene.usd_payloads -- "all" or "none". Empty means the key was absent
    /// and the core's default ("all") stands; "none" opens the stage's
    /// hierarchy without the heavy geometry hanging off it.
    QString usdPayloads;

    /// scene.usd_stage_metrics -- whether a USD stage's upAxis and authored
    /// metersPerUnit are folded into its node transforms. Absent means the
    /// core's default, which is on; a scene that was authored against the
    /// unfolded orientation turns it off.
    std::optional<bool> usdStageMetrics;

    // [camera]
    float cameraPosition[3] = {0.0f, 0.0f, 5.0f};
    float cameraLookAt[3] = {0.0f, 0.0f, 0.0f};
    float cameraUp[3] = {0.0f, 1.0f, 0.0f};
    /// camera.view_up: the film's up the view was shown with. The SDK reads
    /// it only when the view runs along cameraUp, which then cannot say which
    /// way a straight-down picture faces. All zero means absent.
    float cameraViewUp[3] = {0.0f, 0.0f, 0.0f};
    float cameraFovY = 45.0f;
    /// camera.projection / camera.ortho_height. Absent means perspective,
    /// which is what every scene written before the key existed meant.
    bool cameraOrthographic = false;
    float cameraOrthoHeight = 0.0f;

    // [lighting]
    quantiloom::LightingParams lighting;

    /// [ground] -- the virtual ground below the horizon, and
    /// lighting.sky_distribution / lighting.sky_turbidity -- the sky's
    /// directional model ("isotropic", "hosek_wilkie" or "prague", the same
    /// words the MCP tools use; see SkyNames.hpp). The SDK reads them on load, so these hold
    /// what the renderer runs on at save time. Each is written only when it
    /// differs from the SDK's default or the document spelled it out, so a
    /// file that never named either does not acquire them.
    quantiloom::GroundParams ground;
    bool groundPresent = false;
    QString skyDistribution = QStringLiteral("isotropic");
    bool skyDistributionPresent = false;
    float skyTurbidity = 3.0f;
    bool skyTurbidityPresent = false;
    /// lighting.prague_dataset / prague_visibility_km / prague_altitude_m /
    /// prague_albedo -- the Prague sky model's inputs (PragueSkyParams), read
    /// by the SDK only while sky_distribution is "prague", and held here as the
    /// renderer has them at save time. The dataset is a path like the other
    /// paths in the file, so a Save As rebases it; empty means the SDK's own
    /// search (QUANTILOOM_PRAGUE_DATASET, then the resource root). Altitude and
    /// albedo are negative for "auto", which is written as the key's absence:
    /// the camera's height, and the virtual ground's albedo or 0.15.
    quantiloom::PragueSkyParams pragueSky;
    bool pragueVisibilityPresent = false;

    // [atmosphere]
    QString atmosphericPreset = "disabled";  // Preset name
    bool atmosphericEnabled = false;
    /// The full NN configuration, not just the preset. The nine weather
    /// features are overridable per key in the TOML, so carrying only the
    /// preset meant every override the GUI could set was dropped on save.
    quantiloom::AtmosphereNNConfig atmosphere;

    /// The energy balance's clear sky ([thermal] sky_model) and the air and
    /// humidity it is derived from. The render's sky is not changed by any of
    /// them; the humidity itself has nowhere else to live, so a document that
    /// set it would lose it on save without this.
    bool clearSkyModel = false;
    float skyAirTemperatureK = 288.15f;
    /// Whether the document states thermal.air_temperature_k. Unstated, the
    /// air the surfaces exchange with is the atmosphere's -- an enabled NN
    /// atmosphere's t_ground_K, else lighting.atmosphere_temperature_k -- which
    /// the SDK resolves, so it is not this value. Written back whenever true.
    bool skyAirTemperatureStated = false;
    float skyRelativeHumidity = 50.0f;

    // [sensor]
    bool sensorEnabled = false;
    /// The versioned physical camera. Reading goes through the SDK's
    /// ParseCameraConfig, which migrates legacy unversioned [sensor] keys;
    /// writing goes through CameraConfigToToml, so the GUI and the CLI emit
    /// the same sections. `sensorEnabled` mirrors cameraConfig.enabled -- the
    /// panel's switch is a separate undo step from the parameters, and both
    /// read and write keep the two consistent.
    quantiloom::camera::CameraConfig cameraConfig;

    // [thermography] -- what the virtual camera is told about the surface it
    // looks at, so a render can be turned into the temperature map a thermal
    // camera would have displayed. The CLI writes that map; here the settings
    // drive the viewport's pixel readout and are carried back to the file.
    bool thermographyEnabled = false;
    quantiloom::ThermographyParams thermography;

    // [thermal] -- the surface energy balance. The temperatures it produces
    // replace whatever the materials were given, so a scene that enables it
    // stops needing a temperature typed into it at all. Offline only: a solve
    // is a state the viewport would have to be told about rather than compute.
    bool thermalEnabled = false;
    double thermalTimeH = 12.0;
    double thermalStartTimeH = 0.0;
    double thermalTimestepS = 60.0;
    int thermalLayers = 10;
    QString thermalInitial = QStringLiteral("steady");
    double thermalInitialTemperatureK = 288.15;
    double thermalSunIrradiance = 0.0;
    /// Diffuse horizontal irradiance: the sky dome rather than the disc, and
    /// the whole of the solar input under overcast.
    double thermalDiffuseIrradiance = 0.0;
    int thermalExchangeRays = 256;
    int thermalExchangeTopK = 32;
    double thermalCheckpointStrideH = 1.0;
    QString thermalForcingFile;

    /// `sun_correction = false` asks for the uncorrected temperature field,
    /// one constant per triangle, which is what the correction has to be
    /// compared against. It reaches the solve: ThermalSolveParams carries it,
    /// and turning it off sizes the tangent out of the state rather than
    /// suppressing it at the shader, so the viewport shows the field a config
    /// asked for rather than the corrected one with the correction hidden.
    bool thermalSunCorrection = true;

    /// `sun_occlusion = false` takes the scene's shadows off the sun: every
    /// element's sun visibility is its facing alone, and the SDK then ignores
    /// sun_correction (the correction would restore the shadows).
    /// `sky_occlusion = false` drops the view-factor exchange with neighbours
    /// and treats every facet as open to the whole sky. Both default to true
    /// and are written only when false.
    bool thermalSunOcclusion = true;
    bool thermalSkyOcclusion = true;

    /// `dump_elements` names a file the solve writes one row per element into.
    /// Carried rather than driven, and deliberately: the write is an explicit
    /// call, because a viewport re-solves on every scrub of the hour slider and
    /// a parameter that wrote a file each time would turn dragging a slider
    /// into hundreds of writes.
    QString thermalDumpElements;

    /// Where the convective coefficient comes from when the forcing file does
    /// not carry one: "constant" is the material's own number all day, "wind"
    /// is h = a + b U from the forcing's wind column, "stability" adds the
    /// free-convection floor that carries the exchange on a calm night.
    QString thermalConvectionModel = QStringLiteral("constant");
    double thermalConvectionWindA = 5.7;
    double thermalConvectionWindB = 3.8;
    double thermalConvectionFreeC = 1.52;
    double thermalConvectionReferenceHeightM = 2.0;
    double thermalConvectionStableDamping = 10.0;

    /// Let heat cross the edge between two triangles of one object. Off by
    /// default; turning it on is a geometry rebuild, not a flag flip, because
    /// the mesh only carries its shared edges when it was asked to.
    bool thermalLateralConduction = false;

    /// How many of the sun's recent columns carry a tangent of their own, so a
    /// shading pass can trace a pixel's shadow at the hour it was cast instead
    /// of assuming it looked like now. Each slot costs a state vector, an
    /// elimination pass and a ray per shaded pixel.
    int thermalSunMemoryLags = 0;

    /// Material parameters the solve differentiates itself with respect to,
    /// by name: any of h, epsilon, alpha, k, rhoc. Empty costs nothing.
    QStringList thermalParameterSensitivities;

    /// [thermal] sky_temperature_k -- the sky the surfaces radiate against,
    /// stated outright for a measured one. 0 leaves it to the SDK's
    /// derivation from the atmosphere, which is what an absent key means.
    double thermalSkyTemperatureK = 0.0;

    /// [material] albedo -- the fallback surface for scenes that bring no
    /// materials of their own. Required by the core's strict reading, so a
    /// document saved without it renders here and is rejected by the CLI.
    glm::vec3 defaultAlbedo{0.8f, 0.8f, 0.8f};

    // [[materials]] - IR material overrides
    QVector<MaterialConfig> materialConfigs;

    // [[nodes]] -- transforms for nodes edited since the document was opened
    QVector<NodeConfig> nodeConfigs;

    // [[duplicates]] -- nodes pasted in the editor, shallow copies by name
    QVector<DuplicateConfig> duplicateConfigs;

    // scene.removed_nodes -- nodes the file placed but the user deleted
    QStringList removedNodes;

    // ====================================================================
    // Quantitative spectral state. No widget owns any of it yet, but the
    // core reads all of it, so a hand-authored config used to lose these
    // sections the first time it was saved from the GUI -- the failure this
    // block exists to prevent. Everything here is document state: it
    // describes what the scene *is*, not how it is being looked at.
    // ====================================================================

    /// [spectral_curves] -- material name to reflectance CSV path.
    QMap<QString, QString> spectralCurves;

    /// [refractive_index] -- material name to RefractiveIndex.INFO YAML path.
    QMap<QString, QString> refractiveIndexFiles;

    /// lighting.solar_lut -- a file path, or the literal "equal_energy".
    /// Empty means the key was absent; without it the quantitative spectral
    /// modes render black, which is why it must survive a round trip.
    QString solarLutPath;
    /// lighting.solar_lut_columns -- [direct, diffuse]. Empty keeps the
    /// core's libRadtran default of [2, 3] rather than asserting it.
    QVector<int> solarLutColumns;
    /// lighting.solar_lut_normalise -- "unit_luminance", or empty for none.
    QString solarLutNormalise;
    /// lighting.solar_lut_diffuse_is_global -- ASTM G-173's column 3 is
    /// global rather than sky.
    bool solarLutDiffuseIsGlobal = false;
    /// lighting.render_solar_scale -- what the render multiplies every solar
    /// term by, for an image taken in low light or at night after a day in
    /// the sun; the thermal balance keeps the unscaled sun. The SDK hands the
    /// RGB sun and sky back already multiplied by it, so the lighting written
    /// out is divided by it again (MainWindow::collectCurrentConfig). Absent
    /// stays absent.
    std::optional<double> renderSolarScale;

    /// [spectral] NMF basis: the measured-material database and the band
    /// reconstructed from it.
    QString basisFile;
    QString materialsJson;
    QString spectralBand;

    // The three below are optional so that a file which never spelled them
    // out does not acquire them on save, the same convention as
    // MaterialConfig::hasPbr.

    /// scene.default_temperature_k -- backfilled onto materials with no IR
    /// temperature of their own.
    std::optional<float> defaultTemperatureK;
    /// quality.fail_on_srgb_upsample -- refuse to guess a spectrum from sRGB.
    std::optional<bool> failOnSrgbUpsample;
    /// quality.log_material_sources -- log where each material's data came from.
    std::optional<bool> logMaterialSources;

    /// [hyperspectral] -- honoured by the offline renderer only.
    std::optional<HyperspectralConfig> hyperspectral;

    /// The [dataset] section, carried as text the way [timeline] is, because
    /// the SDK owns its meaning -- no widget here edits it, and interpreting
    /// it would be a second reading of the same keys.
    QString datasetToml;

    /// [timeline] -- the clock, when the document has one.
    TimelineConfig timeline;

    /// [[models]], summarised for the panels.
    QVector<ModelConfig> models;

    /// The `[[models]]` block exactly as the core serialised it, written back
    /// unchanged.
    ///
    /// Studio cannot author a trajectory and has no reading of the motion
    /// grammar -- three grammars' worth of it, with an expression parser
    /// behind one. Carrying the text is what lets a config with a hand-written
    /// trajectory survive a save from here, which is the alternative to
    /// silently deleting it. Empty when the file had no [[models]].
    QString modelsToml;

    /// The `[[volumes]]` block -- the scene's smoke, cloud and fog media and
    /// their particles -- carried the same way: the optics are the SDK's to
    /// compute, and no widget edits them. Empty when the file had none.
    QString volumesToml;

    // Config file base directory (for resolving relative paths)
    QString baseDir;
};

// TOML basic strings give the backslash to escape sequences, so streaming a
// value into quotes raw writes a file the loader refuses to read back: a
// Windows path like D:\Quantiloom-Qt fails the very next open with
// "unknown escape sequence '\Q'". Every quoted string writeConfig() emits --
// values and the quoted keys of [spectral_curves]/[refractive_index] alike --
// goes through here, as does any other hand-written TOML in this repo.
[[nodiscard]] QString tomlQuoted(const QString& s);

/**
 * @class ConfigManager
 * @brief Manages TOML configuration import/export
 *
 * Uses libQuantiloom's Config class for parsing, extracts values for Qt panels.
 */
class ConfigManager : public QObject {
    Q_OBJECT

public:
    explicit ConfigManager(QObject* parent = nullptr);

    /**
     * @brief Load and parse TOML config file
     * @param filePath Path to TOML file
     * @param outConfig Output configuration struct
     * @return true if parsing succeeded
     */
    bool loadConfig(const QString& filePath, SceneConfig& outConfig);

    /**
     * @brief Get the raw Config object (for passing to ExternalRenderContext)
     * @return Pointer to loaded Config, or nullptr if not loaded
     */
    const quantiloom::Config* getRawConfig() const;

    /**
     * @brief The loaded config, shared with whoever needs it to outlive the call
     *
     * The renderer keeps it: a destroyed render context is rebuilt by applying
     * the same config again, which restores state no widget holds.
     *
     * @return The config, or nullptr when the open document is not one
     */
    std::shared_ptr<const quantiloom::Config> sharedRawConfig() const;

    /// Adopt a validated in-memory document after an editor creates a new
    /// section, so later mode switches read the same config as the renderer.
    void adoptRawConfig(std::shared_ptr<quantiloom::Config> config);

    /**
     * @brief Forget the loaded config, so getRawConfig() reports none.
     *
     * Call this when opening something that is not a scene configuration --
     * a bare model. The raw config outlives the document it came from
     * otherwise, and everything keyed off it (the solar LUT, the spectral
     * curves) gets replayed onto the next scene opened.
     */
    void clearLoadedConfig();

    /**
     * @brief Export configuration to TOML file
     * @param filePath Output file path
     * @param config Configuration to export
     * @return true if export succeeded
     */
    bool exportConfig(const QString& filePath, const SceneConfig& config);

    /**
     * @brief Serialise the same document exportConfig() writes, without a file
     *
     * One writer, two destinations: an agent asking what the open document
     * currently says gets the bytes that Save would have produced, rather than
     * a second rendering of the same struct that could drift from it.
     */
    QString exportConfigToString(const SceneConfig& config);

    /**
     * @brief Get last error message
     */
    QString lastError() const { return m_lastError; }

private:
    /// The single writer. exportConfig() points it at a file,
    /// exportConfigToString() at a string.
    void writeConfig(QTextStream& out, const SceneConfig& config);
    void extractSceneConfig(const quantiloom::Config& config, SceneConfig& out);
    /// The sections no widget owns, split out only for length. Called by
    /// extractSceneConfig; see SceneConfig for why they are carried at all.
    void extractQuantitativeSpectral(const quantiloom::Config& config, SceneConfig& out);
    quantiloom::SpectralMode parseSpectralMode(const std::string& modeStr);

    QString m_lastError;
    std::shared_ptr<quantiloom::Config> m_loadedConfig;
};
