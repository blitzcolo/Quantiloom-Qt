/**
 * @file McpTools.cpp
 * @brief What Studio offers an agent
 *
 * MainWindow::registerMcpTools() and the handlers it installs. These are
 * MainWindow's own members -- split into their own translation unit because the
 * catalogue is long, not because it is a separate thing.
 *
 * **Every mutation goes through an apply* dispatcher.** That is the whole
 * reason the dispatchers exist: a tool that called the renderer directly would
 * leave the panels showing the old value, and "the renderer knows, the panel
 * does not" is the state this shell is built to prevent. It also means a tool
 * gets the undo entry, the modified marker and the status message for free.
 *
 * **Tool names and descriptions are not translated.** They are protocol
 * identifiers and API documentation for a model, not labels for a person; the
 * agent reads the same English whatever language the window is in.
 *
 * Handlers run on the GUI thread, from MainWindow::pumpMcp(). They may touch
 * widgets and the render context freely; what they may not do is assume either
 * exists: there is no render context before the first scene opens, nor for the
 * moment after a lost device.
 *
 * @author blitzcolo
 */

#include "MainWindow.hpp"

#include "PathControlNames.hpp"
#include "SkyNames.hpp"
#include "ThermalNames.hpp"

#include "config/ConfigManager.hpp"
#include "editing/SelectionManager.hpp"
#include "editing/UndoStack.hpp"
#include "panels/RenderSettingsPanel.hpp"
#include "panels/AtmosphericPanel.hpp"
#include "panels/DebugVisualizationPanel.hpp"
#include "panels/MaterialEditorPanel.hpp"
#include "panels/SceneTreePanel.hpp"
#include "panels/SensorPanel.hpp"
#include "panels/SpectralConfigPanel.hpp"
#include "ui/ModeCatalog.hpp"
#include "viewport/ViewportWindow.hpp"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>

#include <core/Log.hpp>
#include <io/ImageIO.hpp>
#include <scene/Scene.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <optional>
#include <string>

namespace mcp = quantiloom::mcp;

namespace {

/// The operator that actually draws the frame: Auto resolved against the
/// spectral mode, or "camera_display" when the camera simulation is on and Auto
/// leaves the camera's own display product unmapped.
QString resolvedDisplayToneName(const quantiloom::DisplayMappingParams& mapping,
                                quantiloom::SpectralMode mode, bool cameraSimulation) {
    if (cameraSimulation && mapping.tone == quantiloom::DisplayMapTone::Auto) {
        return QStringLiteral("camera_display");
    }
    return QString::fromStdString(
        quantiloom::DisplayMapToneName(quantiloom::ResolveDisplayTone(mapping.tone, mode)));
}

}  // namespace

namespace {

/// Everything TimelineInfo carries, under the names the tools' descriptions
/// use. One place, so the read tool and the write tool cannot describe the
/// clock differently.
QJsonObject TimelineJson(const quantiloom::TimelineInfo& info) {
    QJsonObject out;
    out["present"] = info.present;
    if (!info.present) {
        return out;
    }
    out["start_s"] = info.start_s;
    out["end_s"] = info.end_s;
    out["ticks_per_second"] = info.ticksPerSecond;
    out["tick_count"] = static_cast<double>(info.TickCount());
    out["current_s"] = info.current_s;
    out["current_tick"] = static_cast<double>(info.TickOf(info.current_s));
    out["thermal_mapped"] = info.thermalMapped;
    out["thermal_hour_at_start"] = info.thermalHourAtStart;
    out["thermal_time_scale"] = info.thermalTimeScale;
    out["current_thermal_hour"] = info.currentThermalHour;
    out["thermal_epoch_count"] = static_cast<int>(info.thermalEpochCount);
    out["current_thermal_epoch"] = static_cast<int>(info.currentThermalEpoch);
    out["animated_nodes"] = static_cast<int>(info.animatedNodeCount);
    out["models"] = static_cast<int>(info.modelCount);
    return out;
}

mcp::ToolResult Json(const QJsonObject& document) {
    return mcp::ToolResult::Text(
        QJsonDocument(document).toJson(QJsonDocument::Indented).toStdString());
}

mcp::ToolResult Json(const QJsonArray& document) {
    return mcp::ToolResult::Text(
        QJsonDocument(document).toJson(QJsonDocument::Indented).toStdString());
}

quantiloom::String Dump(const QJsonObject& document) {
    return QJsonDocument(document).toJson(QJsonDocument::Indented).toStdString();
}

/// Parses the arguments object, or explains why it could not.
bool ParseArgs(const quantiloom::String& argumentsJson, QJsonObject& out, mcp::ToolResult& error) {
    QJsonParseError parseError{};
    const QJsonDocument document =
        QJsonDocument::fromJson(QByteArray::fromStdString(argumentsJson), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        error = mcp::ToolResult::Error("arguments are not a JSON object: " +
                                       parseError.errorString().toStdString());
        return false;
    }
    out = document.object();
    return true;
}

/// Reads the optional 3-number array under `key` into `value`. An absent key
/// leaves `value` alone. A key that is present but is not an array of exactly
/// three numbers is an error: carrying on with the old value would answer a
/// malformed argument with a reply that looks like success.
bool ReadVec3(const QJsonObject& args, const char* key, glm::vec3& value,
              mcp::ToolResult& error) {
    const QString name = QLatin1String(key);
    if (!args.contains(name)) {
        return true;
    }
    const QJsonArray array = args.value(name).toArray();
    bool wellFormed = args.value(name).isArray() && array.size() == 3;
    for (int i = 0; wellFormed && i < 3; ++i) {
        wellFormed = array[i].isDouble();
    }
    if (!wellFormed) {
        error = mcp::ToolResult::Error(std::string(key) +
                                       " must be an array of exactly 3 numbers.");
        return false;
    }
    value = glm::vec3(static_cast<float>(array[0].toDouble()),
                      static_cast<float>(array[1].toDouble()),
                      static_cast<float>(array[2].toDouble()));
    return true;
}

/// The virtual ground as ql_set_ground and ql_get_status report it. The
/// height is the word "auto" until a number was given, the same two spellings
/// the [ground] key takes.
QJsonObject WriteGround(const quantiloom::GroundParams& ground) {
    QJsonObject out;
    out["enabled"] = ground.enabled;
    if (ground.heightAuto) {
        out["height"] = QStringLiteral("auto");
    } else {
        out["height"] = static_cast<double>(ground.height);
    }
    out["albedo"] = static_cast<double>(ground.albedo);
    out["emissivity"] = static_cast<double>(ground.emissivity);
    out["temperature_k"] = static_cast<double>(ground.temperatureK);
    return out;
}

/// The Prague sky's inputs as ql_set_sky_distribution and ql_get_status report
/// them. Altitude and albedo are the word "auto" while negative, the spelling
/// the tool accepts back; the dataset is "" for the SDK's default search.
QJsonObject WritePragueSky(const quantiloom::PragueSkyParams& params) {
    QJsonObject out;
    out["dataset"] = QString::fromStdString(params.datasetPath);
    out["visibility_km"] = static_cast<double>(params.visibilityKm);
    if (params.observerAltitudeM < 0.0f) {
        out["altitude_m"] = QStringLiteral("auto");
    } else {
        out["altitude_m"] = static_cast<double>(params.observerAltitudeM);
    }
    if (params.groundAlbedo < 0.0f) {
        out["albedo"] = QStringLiteral("auto");
    } else {
        out["albedo"] = static_cast<double>(params.groundAlbedo);
    }
    return out;
}

QJsonArray WriteVec3(const glm::vec3& v) {
    return QJsonArray{v.x, v.y, v.z};
}

/// Checks one argument against the schema fragment that describes it: type,
/// enum, minimum and maximum, and for an array its length and its items. These
/// are the only keywords the tools' schemas use. The server advertises the
/// schema but does not enforce it, so without this a handler's toDouble()
/// turned a string into 0 and an out-of-range number went straight to the
/// renderer.
std::optional<std::string> ValidateValue(const std::string& name, const QJsonObject& schema,
                                         const QJsonValue& value) {
    const auto fail = [&name](const std::string& why) {
        return std::optional<std::string>(name + " " + why + ".");
    };
    const auto text = [](double number) {
        return QString::number(number, 'g', 10).toStdString();
    };

    const QString type = schema.value(QStringLiteral("type")).toString();
    if (type == QLatin1String("number") || type == QLatin1String("integer")) {
        if (!value.isDouble()) {
            return fail("must be a number");
        }
        const double number = value.toDouble();
        if (type == QLatin1String("integer") && number != std::floor(number)) {
            return fail("must be an integer");
        }
        if (schema.contains(QStringLiteral("minimum")) &&
            number < schema.value(QStringLiteral("minimum")).toDouble()) {
            return fail("must be at least " +
                        text(schema.value(QStringLiteral("minimum")).toDouble()));
        }
        if (schema.contains(QStringLiteral("maximum")) &&
            number > schema.value(QStringLiteral("maximum")).toDouble()) {
            return fail("must be at most " +
                        text(schema.value(QStringLiteral("maximum")).toDouble()));
        }
    } else if (type == QLatin1String("string")) {
        if (!value.isString()) {
            return fail("must be a string");
        }
    } else if (type == QLatin1String("boolean")) {
        if (!value.isBool()) {
            return fail("must be true or false");
        }
    } else if (type == QLatin1String("array")) {
        if (!value.isArray()) {
            return fail("must be an array");
        }
        const QJsonArray array = value.toArray();
        if (schema.contains(QStringLiteral("minItems")) &&
            array.size() < schema.value(QStringLiteral("minItems")).toInt()) {
            return fail("needs at least " +
                        std::to_string(schema.value(QStringLiteral("minItems")).toInt()) +
                        " items");
        }
        if (schema.contains(QStringLiteral("maxItems")) &&
            array.size() > schema.value(QStringLiteral("maxItems")).toInt()) {
            return fail("takes at most " +
                        std::to_string(schema.value(QStringLiteral("maxItems")).toInt()) +
                        " items");
        }
        const QJsonObject items = schema.value(QStringLiteral("items")).toObject();
        for (int i = 0; i < array.size(); ++i) {
            if (auto problem =
                    ValidateValue(name + "[" + std::to_string(i) + "]", items, array[i])) {
                return problem;
            }
        }
    }

    if (schema.contains(QStringLiteral("enum"))) {
        const QJsonArray allowed = schema.value(QStringLiteral("enum")).toArray();
        std::string list;
        for (const QJsonValue& candidate : allowed) {
            if (candidate == value) {
                return std::nullopt;
            }
            list += (list.empty() ? "" : ", ") +
                    (candidate.isString() ? candidate.toString().toStdString()
                                          : text(candidate.toDouble()));
        }
        return fail("must be one of: " + list);
    }
    return std::nullopt;
}

/// Every argument that is present, checked against its entry in the schema's
/// "properties". An argument the schema does not name is left to the handler.
std::optional<std::string> ValidateArguments(const QJsonObject& schema,
                                             const QJsonObject& args) {
    const QJsonObject properties = schema.value(QStringLiteral("properties")).toObject();
    for (auto it = args.begin(); it != args.end(); ++it) {
        if (!properties.contains(it.key())) {
            continue;
        }
        if (auto problem = ValidateValue(it.key().toStdString(),
                                         properties.value(it.key()).toObject(), it.value())) {
            return problem;
        }
    }
    return std::nullopt;
}

/// The one sentence every tool that needs a live renderer says when there is
/// not one. The context is created when the viewport first shows, which is
/// when a scene opens, and rebuilt -- document replayed -- after a lost device.
/// A minimise no longer releases it.
mcp::ToolResult NoContext() {
    return mcp::ToolResult::Error(
        "Studio has no render context right now: there is none until a scene has been opened, "
        "and none for a moment after the GPU device was lost. Open a scene and retry.");
}

/// The scalar view of a material's infrared curves, as the material editor
/// shows it: the first point of each curve.
float IrScalar(const quantiloom::Vector<std::pair<float, float>>& curve) {
    return curve.empty() ? 0.0f : curve[0].second;
}

/// The thermal solve as one undoable value. Three things the user thinks of
/// together -- whether it runs, when, and how -- so one tool call is one
/// history entry rather than three.
struct ThermalToolState {
    bool enabled = false;
    double time_h = 12.0;
    quantiloom::ThermalSolveParams params;

    bool operator==(const ThermalToolState& other) const {
        return enabled == other.enabled && time_h == other.time_h &&
               settingsEqual(params, other.params);
    }
};

/// The sky as ql_set_sky_distribution edits it: the distribution and its
/// turbidity, and the Prague model's inputs. Two settings in the shell (each
/// has its own dispatcher and its own panel signal), one value here, so a call
/// that picks Prague and its dataset together is one history entry.
struct SkyToolState {
    SkyDistributionSetting sky;
    quantiloom::PragueSkyParams prague;
    bool operator==(const SkyToolState&) const = default;
};

/// The path controls as ql_get_status and ql_set_path_controls report them.
/// radiance_terms is ["all"] for the beauty frame, which is the SDK's 0.
void WritePathControls(QJsonObject& out, const quantiloom::PathControls& controls) {
    out["max_path_depth"] = static_cast<int>(controls.maxPathDepth);
    QStringList terms = pathcontrolnames::radianceTermNames(controls.radianceTerms);
    if (terms.isEmpty()) terms << QStringLiteral("all");
    out["radiance_terms"] = QJsonArray::fromStringList(terms);
    out["sky_estimator"] = pathcontrolnames::skyEstimatorName(controls.skyEstimator);
    out["sky_visibility"] = controls.skyVisibility;
    out["sky_portals"] = controls.skyPortals;
}

/// What both thermal tools return: what was asked for, and what the solver did
/// with it. One shape, so an agent that set something reads its outcome in the
/// same fields it would poll.
QJsonObject ThermalStatusJson(bool enabled, double time_h,
                              const quantiloom::ThermalSolveParams& params,
                              const quantiloom::ThermalSolveStatus& status) {
    QJsonObject out;
    out["enabled"] = enabled;
    out["time_h"] = time_h;
    out["start_time_h"] = params.startTime_h;
    out["timestep_s"] = params.timestep_s;
    out["layers"] = static_cast<int>(params.layerCount);
    out["initial"] = params.initial == quantiloom::ThermalInitialCondition::Steady
                         ? QStringLiteral("steady")
                         : QStringLiteral("uniform");
    out["initial_temperature_k"] = params.initialTemperature_K;
    out["sun_irradiance_w_m2"] = params.sunIrradiance_W_m2;
    out["diffuse_irradiance_w_m2"] = params.diffuseIrradiance_W_m2;
    out["air_temperature_k"] = params.airTemperature_K;
    out["sky_temperature_k"] = params.skyTemperature_K;
    out["relative_humidity"] = params.relativeHumidity;
    out["exchange_rays"] = static_cast<int>(params.exchangeRays);
    out["exchange_top_k"] = static_cast<int>(params.exchangeTopK);
    out["checkpoint_stride_h"] = params.checkpointStride_h;
    out["forcing_file"] = QString::fromStdString(params.forcingFile);

    // The convection law and the three switches that size the solve state.
    // Reported as well as accepted, because a caller that set one has no other
    // way to confirm it took -- and because a status that lists nine fields
    // out of thirteen reads as though the other four do not exist.
    out["convection_model"] = thermalnames::convectionModelName(params.convectionModel);
    out["convection_wind_a"] = params.convectionWindA_W_m2K;
    out["convection_wind_b"] = params.convectionWindB_W_s_m3K;
    out["convection_free_c"] = params.convectionFreeC;
    out["convection_reference_height_m"] = params.convectionReferenceHeight_m;
    out["convection_stable_damping"] = params.convectionStableDamping;
    out["lateral_conduction"] = params.lateralConduction;
    out["sun_memory_lags"] = static_cast<int>(params.sunMemoryLags);
    out["sun_correction"] = params.sunCorrection;
    out["sun_occlusion"] = params.sunOcclusion;
    out["sky_occlusion"] = params.skyOcclusion;
    out["parameter_sensitivities"] = QJsonArray::fromStringList(
        thermalnames::sensitivityNames(params.parameterSensitivities));

    out["solve_valid"] = status.solveValid;
    out["element_count"] = static_cast<qint64>(status.elementCount);
    out["participating_elements"] = static_cast<qint64>(status.participatingElements);
    out["exchange_non_zeros"] = static_cast<qint64>(status.exchangeNonZeros);
    out["exchange_run_count"] = static_cast<qint64>(status.exchangeRunCount);
    out["sun_samples"] = static_cast<qint64>(status.sunSampleCount);
    out["last_step_count"] = static_cast<qint64>(status.lastStepCount);
    out["checkpoint_count"] = static_cast<qint64>(status.checkpointCount);
    out["min_temperature_k"] = status.minTemperature_K;
    out["max_temperature_k"] = status.maxTemperature_K;
    out["mean_temperature_k"] = status.meanTemperature_K;
    out["shortest_time_constant_s"] = status.shortestTimeConstant_s;
    out["slider_start_time_h"] = status.sliderStartTime_h;
    out["slider_end_time_h"] = status.sliderEndTime_h;
    out["stepper"] = QString::fromStdString(status.stepperName);
    out["error"] = QString::fromStdString(status.error);
    return out;
}

/// What the SDK resolved about a scene's vertex colours, under the names
/// ql_get_scene and ql_set_vertex_colors both answer with.
QJsonObject VertexColorsJson(const quantiloom::SceneVertexColors& state) {
    QJsonObject out;
    out["mode"] = catalog::vertexColorModeId(state.mode);
    out["has_vertex_colors"] = state.present;
    out["minecraft_export"] = state.minecraftExport;
    out["active"] = state.active;
    return out;
}

}  // namespace

namespace {

/// Directories the user adds to what an MCP caller may read from and write to.
constexpr auto kMcpAllowedRootsKey = "mcp_allowed_roots";

/// Appended to the description of every tool that takes a file path, so a
/// caller learns the policy from the catalogue instead of from a refusal.
constexpr const char* kMcpPathPolicy =
    "\n\nThe path is confined: it must resolve (symbolic links followed) inside the open "
    "document's directory, the Quantiloom folder under Documents, the system temporary "
    "directory, or a directory listed in the mcp_allowed_roots application setting. "
    "Anything else is refused.";

}  // namespace

/// The tool arguments come from a client that may itself be acting on text it
/// found in a scene, so a path in them is a request, not an instruction. This is
/// the one place that decides whether it is granted.
bool MainWindow::resolveMcpPath(const QString& requested, bool mustExist,
                                const QStringList& suffixes, QString& resolved,
                                QString& problem) const {
    const QString cleaned = QDir::cleanPath(QFileInfo(requested).absoluteFilePath());
    const QFileInfo info(cleaned);
    const bool exists = info.exists();
    const bool dangling = !exists && info.isSymLink();

    // What would actually be opened, with symbolic links resolved. A file that
    // does not exist yet is placed by where its directory really is.
    QString candidate = cleaned;
    if (exists) {
        candidate = info.canonicalFilePath();
    } else if (!dangling) {
        const QString directory = QFileInfo(info.absolutePath()).canonicalFilePath();
        if (!directory.isEmpty()) {
            candidate = QDir(directory).filePath(info.fileName());
        }
    }

    QStringList roots;
    const QString document =
        m_currentConfigFile.isEmpty() ? m_currentSceneFile : m_currentConfigFile;
    if (!document.isEmpty()) {
        roots << QFileInfo(document).absolutePath();
    }
    const QString documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (!documents.isEmpty()) {
        roots << documents + QStringLiteral("/Quantiloom");
    }
    roots << QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    roots << QSettings().value(kMcpAllowedRootsKey).toStringList();

#if defined(Q_OS_WIN)
    constexpr Qt::CaseSensitivity caseRule = Qt::CaseInsensitive;
#else
    constexpr Qt::CaseSensitivity caseRule = Qt::CaseSensitive;
#endif
    bool inside = false;
    for (const QString& root : roots) {
        // A root that does not exist has no canonical path and grants nothing.
        const QString canonicalRoot = QFileInfo(root).canonicalFilePath();
        if (canonicalRoot.isEmpty()) {
            continue;
        }
        const QString prefix =
            canonicalRoot.endsWith(QLatin1Char('/')) ? canonicalRoot : canonicalRoot + QLatin1Char('/');
        if (candidate.startsWith(prefix, caseRule)) {
            inside = true;
            break;
        }
    }
    if (!inside) {
        problem = QStringLiteral(
                      "Refused: %1 is outside the directories the MCP tools may use (the open "
                      "document's directory, the Quantiloom folder under Documents, the system "
                      "temporary directory, and any listed in the mcp_allowed_roots setting).")
                      .arg(requested);
        return false;
    }

    if (!suffixes.contains(QFileInfo(candidate).suffix().toLower())) {
        problem = QStringLiteral("Refused: %1 must have one of the extensions: %2.")
                      .arg(requested, suffixes.join(QStringLiteral(", ")));
        return false;
    }
    if (dangling) {
        problem = QStringLiteral("Refused: %1 is a symbolic link that points nowhere.").arg(requested);
        return false;
    }
    if (exists && !info.isFile()) {
        problem = QStringLiteral("%1 is not a regular file.").arg(requested);
        return false;
    }
    if (mustExist && !exists) {
        problem = QStringLiteral("No such file: %1").arg(requested);
        return false;
    }
    if (!mustExist && !exists && !QFileInfo(info.absolutePath()).isDir()) {
        problem = QStringLiteral("The directory for %1 does not exist.").arg(requested);
        return false;
    }

    resolved = candidate;
    return true;
}

void MainWindow::registerMcpTools() {
    if (!m_mcpServer) {
        return;
    }

    int registered = 0;
    const auto add = [this, &registered](mcp::ToolDef tool) {
        // Every tool is checked against its own schema before its handler
        // runs, so a bound the schema declares is a bound the tool enforces.
        // Arguments that are not a JSON object are left for the handler's
        // ParseArgs to explain.
        const QJsonObject schema =
            QJsonDocument::fromJson(QByteArray::fromStdString(tool.inputSchemaJson)).object();
        tool.handler = [schema, inner = std::move(tool.handler)](
                           const quantiloom::String& argumentsJson) {
            const QJsonDocument document =
                QJsonDocument::fromJson(QByteArray::fromStdString(argumentsJson));
            if (document.isObject()) {
                if (const auto problem = ValidateArguments(schema, document.object())) {
                    return mcp::ToolResult::Error(*problem);
                }
            }
            return inner(argumentsJson);
        };
        if (auto added = m_mcpServer->RegisterTool(tool); added.has_value()) {
            ++registered;
        } else {
            QL_LOG_ERROR("MCP: could not register '{}': {}", tool.name, added.error());
        }
    };

    // ========================================================================
    // Reading
    // ========================================================================

    {
        mcp::ToolDef tool;
        tool.name = "ql_get_status";
        tool.description =
            "What Studio is rendering right now: accumulated and target samples, spectral mode, "
            "wavelength, debug visualisation mode, the extent being traced, whether a scene is "
            "loaded and whether the document has unsaved changes. It also reports the sky "
            "(distribution, turbidity, Prague inputs) and the five path controls "
            "(max_path_depth, radiance_terms, sky_estimator, sky_visibility, sky_portals; "
            "radiance_terms is [\"all\"] for the normal image), and the display mapping "
            "(tone, resolved_tone, palette).\n"
            "\n"
            "Cheap. Prefer it to ql_capture_viewport when a number would answer the question -- "
            "poll it to watch accumulation converge, since there is no convergence metric to wait "
            "on and 'converged' here means the sample count reached its target.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String&) {
            QJsonObject out;
            out["has_scene"] = m_viewport->getScene() != nullptr;
            out["scene_file"] = m_currentSceneFile;
            out["config_file"] = m_currentConfigFile;
            out["unsaved_changes"] = documentModified();
            out["accumulated_samples"] =
                static_cast<qint64>(m_viewport->currentSampleCount());
            out["target_samples"] = static_cast<qint64>(m_viewport->targetSPP());
            out["render_paused"] = m_viewport->isRenderPaused();
            out["spectral_mode"] = catalog::spectralModeId(m_viewport->spectralMode());
            out["wavelength_nm"] = m_viewport->wavelength();
            out["debug_mode"] = catalog::debugModeId(m_viewport->debugMode());
            {
                const quantiloom::DisplayMappingParams mapping = m_viewport->displayMapping();
                QJsonObject display;
                display["tone"] =
                    QString::fromStdString(quantiloom::DisplayMapToneName(mapping.tone));
                display["resolved_tone"] = resolvedDisplayToneName(
                    mapping, m_viewport->spectralMode(), m_viewport->sensorEnabled());
                display["palette"] =
                    QString::fromStdString(quantiloom::DisplayPaletteName(mapping.palette));
                out["display_mapping"] = display;
            }
            // The extent being traced, which is below the viewport's while a
            // camera or gizmo gesture is in progress. A capture taken then is
            // this size, not the viewport's.
            const QSize renderSize = m_viewport->currentRenderSize();
            out["render_scale"] = m_viewport->currentRenderScale();
            out["render_width"] = renderSize.width();
            out["render_height"] = renderSize.height();
            out["motion_adaptive_resolution"] = m_motionAdaptiveResolution;
            // The policy behind render_width/render_height: what the render
            // follows (fixed_* is the document's size even while following),
            // and how it is shown. display_zoom is shown size over traced size.
            out["resolution_mode"] =
                m_resolution.mode == viewport::ResolutionPolicy::Mode::Fixed
                    ? QStringLiteral("fixed")
                    : QStringLiteral("viewport");
            out["fixed_width"] = m_resolution.fixed.width();
            out["fixed_height"] = m_resolution.fixed.height();
            out["follow_scale"] = static_cast<double>(m_resolution.followScale);
            out["fit_to_view"] = m_fitToView;
            out["display_zoom"] = displayZoom();
            // The virtual ground and the sky's directional model, as the
            // renderer runs them.
            out["ground"] = WriteGround(m_viewport->ground());
            out["sun_disk"] = m_sunDiskVisible;
            out["sky_distribution"] =
                skynames::skyDistributionName(m_viewport->skyDistribution());
            out["sky_turbidity"] = static_cast<double>(m_viewport->skyTurbidity());
            // Only while Prague is the sky: under the other two the SDK does
            // not read them, and reporting them would suggest it did.
            if (m_viewport->skyDistribution() == quantiloom::SkyDistribution::Prague) {
                out["prague"] = WritePragueSky(m_viewport->pragueSky());
            }
            WritePathControls(out, m_viewport->pathControls());
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_get_scene";
        tool.description =
            "The loaded scene's contents: nodes with their indices, materials with their indices, "
            "triangle and vertex totals, and vertex_colors -- the [scene] vertex_colors mode, "
            "whether the scene carries COLOR_0, whether it reads as a Minecraft export, and "
            "whether vertex colours tint the surface now (ql_set_vertex_colors changes it).\n"
            "\n"
            "The indices are what ql_set_node_transform and ql_set_material take. "
            "response_format 'concise' (the default) gives names and indices alone; 'detailed' "
            "adds each node's transform and each material's parameters, which is a lot of text "
            "for a large scene.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "response_format": {
      "type": "string",
      "enum": ["concise", "detailed"],
      "description": "How much to return per node and material. Default concise."
    }
  }
})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const bool detailed =
                args.value(QStringLiteral("response_format")).toString(QStringLiteral("concise")) ==
                QLatin1String("detailed");

            const quantiloom::Scene* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error(
                    "No scene is loaded. Open one with ql_apply_config first.");
            }

            QJsonObject out;
            out["name"] = QString::fromStdString(scene->name);
            out["triangles"] = static_cast<qint64>(scene->GetTotalTriangleCount());
            out["vertices"] = static_cast<qint64>(scene->GetTotalVertexCount());
            out["mesh_count"] = static_cast<qint64>(scene->meshes.size());
            out["vertex_colors"] = VertexColorsJson(scene->vertexColors);

            QJsonArray nodes;
            for (size_t i = 0; i < scene->nodes.size(); ++i) {
                const auto& node = scene->nodes[i];
                QJsonObject entry;
                entry["index"] = static_cast<qint64>(i);
                entry["name"] = QString::fromStdString(node.name);
                if (!node.active) {
                    // Tombstoned by ql_delete (or an undone paste): the index
                    // stays reserved but nothing renders
                    entry["active"] = false;
                }
                if (detailed) {
                    // Column-major, as glm stores it and as ql_set_node_transform
                    // expects it back.
                    QJsonArray matrix;
                    for (int c = 0; c < 4; ++c) {
                        for (int r = 0; r < 4; ++r) {
                            matrix.append(node.transform[c][r]);
                        }
                    }
                    entry["transform"] = matrix;
                }
                nodes.append(entry);
            }
            out["nodes"] = nodes;

            QJsonArray materials;
            for (size_t i = 0; i < scene->materials.size(); ++i) {
                const auto& material = scene->materials[i];
                QJsonObject entry;
                entry["index"] = static_cast<qint64>(i);
                entry["name"] = QString::fromStdString(material.name);
                if (detailed) {
                    entry["base_color"] = WriteVec3(glm::vec3(material.baseColorFactor));
                    entry["metallic"] = material.metallicFactor;
                    entry["roughness"] = material.roughnessFactor;
                    entry["emissive"] = WriteVec3(material.emissiveFactor);
                    entry["emissive_curve"] =
                        QString::fromStdString(material.emissiveCurveSource);
                    entry["ir_emissivity"] = IrScalar(material.irEmissivityCurve);
                    entry["ir_transmittance"] = IrScalar(material.irTransmittanceCurve);
                    entry["ir_temperature_k"] = material.irTemperature_K;
                }
                materials.append(entry);
            }
            out["materials"] = materials;

            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_get_config";
        tool.description =
            "The open document as TOML -- the same bytes File > Save would write, produced by the "
            "same writer.\n"
            "\n"
            "Use it to see what an edit changed, or to hand the document to the command-line "
            "renderer, which reads it the same way. Everything you can change through these "
            "tools is in it, including node transforms and material edits and the display "
            "mapping, except the one thing that is a way of looking at a scene rather than "
            "part of it -- the debug visualisation mode. The reply lists it in "
            "session_only.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String&) {
            SceneConfig config;
            collectCurrentConfig(config);

            QJsonObject out;
            out["toml"] = m_configManager->exportConfigToString(config);
            out["config_file"] = m_currentConfigFile;
            out["unsaved_changes"] = documentModified();
            out["session_only"] = QJsonArray{
                QStringLiteral("debug visualisation mode (ql_set_debug_mode)"),
            };
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_capture_viewport";
        tool.description =
            "A picture of what the viewport is showing.\n"
            "\n"
            "view 'display' (the default) is what is on screen, display mapping included -- "
            "what a person would see. view 'raw' is the accumulated linear radiance before that, "
            "which is what the physical values look like and will often be very dark or clipped.\n"
            "\n"
            "Costs context roughly in proportion to area, so leave max_dimension at its default "
            "unless detail is the point. Reach for ql_get_status or ql_read_pixel first when a "
            "number would answer the question; use this when the question is about how it looks.\n"
            "\n"
            "Give save_path to also write the full-resolution capture to disk, as EXR or PNG "
            "chosen by extension.\n"
            "\n"
            "The capture reads the whole frame back from the GPU on Studio's UI thread, so the "
            "window stops responding while it runs -- longer for a larger viewport. Calls less "
            "than a second after the previous capture finished are refused; ql_read_pixel is the "
            "cheap alternative.";
        tool.description += kMcpPathPolicy;
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "view": {
      "type": "string",
      "enum": ["display", "raw"],
      "description": "'display' includes the display mapping; 'raw' is the linear radiance. Default display."
    },
    "max_dimension": {
      "type": "integer",
      "minimum": 64,
      "maximum": 2048,
      "description": "Long edge of the returned image in pixels. Default 768."
    },
    "save_path": {
      "type": "string",
      "description": "Optional. Also write the full-resolution capture here (.exr or .png)."
    }
  }
})";
        // Not readOnly: save_path writes a file.
        tool.timeoutMs = 60000;  // the readback stalls on the GPU
        // The SDK has no asynchronous full-frame readback, so each capture
        // freezes the UI thread for its duration. Calls run one at a time on
        // that thread, so they cannot overlap; what an agent in a loop can do
        // is run them back to back and leave the window frozen throughout.
        tool.handler = [this, sinceLastCapture = QElapsedTimer()](
                           const quantiloom::String& argumentsJson) mutable {
            constexpr qint64 kMinCaptureIntervalMs = 1000;
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            if (!m_viewport->getScene()) {
                return mcp::ToolResult::Error("No scene is loaded, so there is nothing to capture.");
            }
            if (sinceLastCapture.isValid() && sinceLastCapture.elapsed() < kMinCaptureIntervalMs) {
                return mcp::ToolResult::Error(
                    "The previous capture finished less than a second ago. A capture reads the "
                    "whole frame back on the UI thread and freezes the window, so they are "
                    "limited to one per second; retry shortly.");
            }

            // Resolved before the capture: a refused path should cost nothing,
            // and the capture freezes the UI thread.
            const QString requestedPath = args.value(QStringLiteral("save_path")).toString();
            QString savePath;
            if (!requestedPath.isEmpty()) {
                QString problem;
                if (!resolveMcpPath(requestedPath, false,
                                    {QStringLiteral("exr"), QStringLiteral("png")}, savePath,
                                    problem)) {
                    return mcp::ToolResult::Error(problem.toStdString());
                }
            }

            const bool raw =
                args.value(QStringLiteral("view")).toString(QStringLiteral("display")) ==
                QLatin1String("raw");
            std::unique_ptr<quantiloom::Image> image =
                raw ? m_viewport->captureScreenshot() : m_viewport->captureDisplayImage();
            if (!image) {
                return NoContext();
            }

            const int maxDim = args.value(QStringLiteral("max_dimension")).toInt(768);

            QJsonObject out;
            out["width"] = static_cast<qint64>(image->width);
            out["height"] = static_cast<qint64>(image->height);
            out["view"] = raw ? QStringLiteral("raw") : QStringLiteral("display");
            out["accumulated_samples"] =
                static_cast<qint64>(m_viewport->currentSampleCount());

            if (!savePath.isEmpty()) {
                const bool png = QFileInfo(savePath).suffix().compare(
                                     QStringLiteral("png"), Qt::CaseInsensitive) == 0;
                const bool wrote = png
                    ? quantiloom::ImageIO::WritePNG(savePath.toStdString(), *image)
                    : quantiloom::ImageIO::WriteEXR(savePath.toStdString(), *image);
                out["saved"] = wrote;
                out["save_path"] = savePath;
            }

            mcp::ToolResult result;
            result.text = Dump(out);
            result.imageBase64 =
                mcp::EncodeImageContent(*image, static_cast<quantiloom::u32>(maxDim));
            result.imageMimeType = "image/png";
            sinceLastCapture.start();
            return result;
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_read_pixel";
        tool.description =
            "The value at one pixel of the render output, with the reading the current debug "
            "visualisation mode gives it.\n"
            "\n"
            "This is the cheap way to ask a quantitative question about the image -- is that "
            "surface actually black, what temperature is the shader seeing there -- without "
            "spending context on a picture. Coordinates are in render pixels with (0,0) at the "
            "top left.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "x": {"type": "integer", "minimum": 0},
    "y": {"type": "integer", "minimum": 0}
  },
  "required": ["x", "y"]
})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            if (!args.contains(QStringLiteral("x")) || !args.contains(QStringLiteral("y"))) {
                return mcp::ToolResult::Error("x and y are both required.");
            }

            const int x = args.value(QStringLiteral("x")).toInt();
            const int y = args.value(QStringLiteral("y")).toInt();
            glm::vec4 value(0.0f);
            if (!m_viewport->readDebugPixel(x, y, value)) {
                return mcp::ToolResult::Error(
                    "Could not read that pixel. It may be outside the viewport, or no scene is "
                    "loaded.");
            }

            QJsonObject out;
            out["x"] = x;
            out["y"] = y;
            out["raw"] = QJsonArray{value.r, value.g, value.b, value.a};
            out["reading"] = m_viewport->formatDebugValue(value);
            out["debug_mode"] = catalog::debugModeId(m_viewport->debugMode());
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_list_debug_modes";
        tool.description =
            "Every debug visualisation this renderer has, grouped by category, with the identifier "
            "ql_set_debug_mode takes and a sentence on what each one shows.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.readOnly = true;
        tool.handler = [](const quantiloom::String&) {
            QJsonArray out;
            for (const auto category : catalog::debugCategories()) {
                QJsonObject entry;
                entry["category"] = catalog::debugCategoryName(category);
                QJsonArray modes;
                for (const auto mode : catalog::debugModesIn(category)) {
                    QJsonObject item;
                    item["id"] = catalog::debugModeId(mode);
                    item["shows"] = catalog::debugModeDescription(mode);
                    modes.append(item);
                }
                entry["modes"] = modes;
                out.append(entry);
            }
            return Json(out);
        };
        add(tool);
    }

    // ========================================================================
    // The document
    // ========================================================================

    {
        mcp::ToolDef tool;
        tool.name = "ql_apply_config";
        tool.description =
            "Open a scene configuration, replacing whatever is loaded.\n"
            "\n"
            "This is the whole document: geometry, illuminant, materials, atmosphere, camera, "
            "sensor. It is read by the same code the command-line renderer uses, so a "
            "configuration behaves identically in both.\n"
            "\n"
            "Slow the first time -- shaders compile, which is minutes on a cold cache. Discards "
            "unsaved changes and clears the undo history, so ask before calling it on a modified "
            "document; ql_get_status reports whether there are any.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "config_path": {
      "type": "string",
      "description": "Path to a .toml scene configuration, or to a model file (.gltf, .glb, .usd, .usdc, .usdz) to open on its own."
    }
  },
  "required": ["config_path"]
})";
        tool.destructive = true;
        // Runs from the event loop rather than from the pump: opening a scene
        // runs an event loop of its own while shaders compile, and nesting one
        // inside the other is a re-entrancy this shell has already paid for.
        tool.venue = mcp::ToolVenue::HostDispatch;
        static constexpr int kOpenTimeoutMs = 900000;
        tool.timeoutMs = kOpenTimeoutMs;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const QString path = args.value(QStringLiteral("config_path")).toString();
            if (path.isEmpty()) {
                return mcp::ToolResult::Error("config_path is required.");
            }
            if (!QFileInfo::exists(path)) {
                return mcp::ToolResult::Error("No such file: " + path.toStdString());
            }

            // The same route File > Open takes, so the recent-files list, the
            // window title and the panels all end up correct without this
            // having its own opinion about any of them.
            //
            // Failures come back here instead of in a modal box: nobody may be
            // at the screen, and the box would hold this call until somebody
            // was.
            m_lastSceneLoadSucceeded.reset();
            m_openFailuresGoToCaller = true;
            const bool started = openPath(path);
            if (started && !m_lastSceneLoadSucceeded.has_value()) {
                // No renderer yet -- the first scene of a session -- so the
                // load is queued until the viewport creates one and reports a
                // turn or more later. Wait for that report here, still in the
                // caller's mode: answering before it would leave the outcome
                // to a dialog and hand the caller no reason.
                QEventLoop wait;
                QTimer deadline;
                deadline.setSingleShot(true);
                connect(&deadline, &QTimer::timeout, &wait, &QEventLoop::quit);
                // Connected after MainWindow's own sceneLoaded handler, so the
                // report is recorded by the time this quits.
                connect(m_viewport, &ViewportWindow::sceneLoaded, &wait,
                        &QEventLoop::quit);
                connect(m_viewport, &ViewportWindow::renderContextFailed, &wait,
                        &QEventLoop::quit);
                deadline.start(kOpenTimeoutMs - 10000);
                wait.exec();
            }
            m_openFailuresGoToCaller = false;
            if (!started) {
                if (m_lastSceneLoadSucceeded.has_value()) {
                    return mcp::ToolResult::Error(
                        "Studio did not open " + path.toStdString() + ": " +
                        m_lastSceneLoadMessage.toStdString() +
                        " The scene that was loaded is unchanged.");
                }
                return mcp::ToolResult::Error(
                    "Studio did not start opening " + path.toStdString() +
                    ": another open is still running. The scene that was loaded is "
                    "unchanged.");
            }
            if (!m_lastSceneLoadSucceeded.has_value()) {
                return mcp::ToolResult::Error(
                    "Studio started opening " + path.toStdString() +
                    " but the load has not reported back: the renderer did not start, or "
                    "it is still loading. ql_get_status shows which.");
            }
            // A load that failed leaves the previous scene in place, so the
            // scene's presence says nothing about this call; the load's own
            // report does.
            if (!*m_lastSceneLoadSucceeded) {
                return mcp::ToolResult::Error(
                    "Failed to open " + path.toStdString() + ": " +
                    m_lastSceneLoadMessage.toStdString());
            }

            QJsonObject out;
            out["opened"] = path;
            out["has_scene"] = m_viewport->getScene() != nullptr;
            out["accumulated_samples"] =
                static_cast<qint64>(m_viewport->currentSampleCount());

            mcp::ToolResult result;
            result.text = Dump(out);
            result.isError = m_viewport->getScene() == nullptr;
            return result;
        };
        add(tool);
    }

    // ========================================================================
    // Changing the render
    // ========================================================================

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_camera";
        tool.description =
            "Move the camera. position and target are world-space points; fov_y is the vertical "
            "field of view in DEGREES. Give any subset -- what is omitted is left alone.\n"
            "\n"
            "Resets accumulation, so the sample count starts again from zero.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "position": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "target": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "fov_y": {"type": "number", "minimum": 1, "maximum": 179, "description": "Vertical field of view in DEGREES."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            glm::vec3 position;
            glm::vec3 target;
            glm::vec3 up;
            float fovY = 45.0f;
            m_viewport->getCameraState(position, target, up, fovY);

            glm::vec3 newPosition = position;
            glm::vec3 newTarget = target;
            if (!ReadVec3(args, "position", newPosition, error) ||
                !ReadVec3(args, "target", newTarget, error)) {
                return error;
            }
            if (args.contains(QStringLiteral("position")) ||
                args.contains(QStringLiteral("target"))) {
                applyCameraPose(newPosition, newTarget);
            }
            if (args.contains(QStringLiteral("fov_y"))) {
                applyCameraFov(static_cast<float>(args.value(QStringLiteral("fov_y")).toDouble()));
            }

            m_viewport->getCameraState(position, target, up, fovY);
            QJsonObject out;
            out["position"] = WriteVec3(position);
            out["target"] = WriteVec3(target);
            out["fov_y"] = fovY;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_lighting";
        tool.description =
            "Change the sun and sky. Give any subset.\n"
            "\n"
            "sun_direction points FROM the surface TO the sun and is normalised for you. "
            "Radiances are RGB in W/m^2/sr -- physical units, not a 0-1 brightness: a scene lit "
            "by a measured solar spectrum sits in the hundreds, and the viewport clips above 1.0 "
            "unless the configuration normalises it. Check the result with ql_capture_viewport or "
            "ql_read_pixel rather than assuming a number looks right.\n"
            "\n"
            "Resets accumulation.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "sun_direction": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3,
                      "description": "From surface toward the sun. Normalised for you."},
    "sun_radiance": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3,
                     "description": "RGB, W/m^2/sr."},
    "sky_radiance": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3,
                     "description": "RGB, W/m^2/sr."},
    "shadow_rays": {"type": "boolean", "description": "Trace shadow rays for the sun."},
    "environment_map_enabled": {"type": "boolean", "description": "Whether a loaded environment map contributes light."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            quantiloom::LightingParams params = *m_lightingParams;
            glm::vec3 sunDirection = params.sunDirection;
            if (!ReadVec3(args, "sun_direction", sunDirection, error) ||
                !ReadVec3(args, "sun_radiance", params.sunRadiance_rgb, error) ||
                !ReadVec3(args, "sky_radiance", params.skyRadiance_rgb, error)) {
                return error;
            }
            if (args.contains(QStringLiteral("sun_direction"))) {
                const float length = glm::length(sunDirection);
                if (length > 1e-6f) {
                    params.sunDirection = sunDirection / length;
                }
            }
            if (args.contains(QStringLiteral("shadow_rays"))) {
                params.enableShadowRays =
                    args.value(QStringLiteral("shadow_rays")).toBool() ? 1 : 0;
            }
            if (args.contains(QStringLiteral("environment_map_enabled"))) {
                params.enableEnvironmentMap =
                    args.value(QStringLiteral("environment_map_enabled")).toBool() ? 1 : 0;
            }

            // Through the history, like every other route into these
            // settings: an agent's change is as undoable as a user's, and
            // ql_undo is offered on the same footing as Ctrl+Z.
            pushSettingCommand(CommandId::ModifyLighting, tr("Lighting"),
                               *m_lightingParams, params,
                               [this](const quantiloom::LightingParams& v) {
                                   applyLightingParams(v);
                               });

            const quantiloom::LightingParams& now = *m_lightingParams;
            QJsonObject out;
            out["sun_direction"] = WriteVec3(now.sunDirection);
            out["sun_radiance"] = WriteVec3(now.sunRadiance_rgb);
            out["sky_radiance"] = WriteVec3(now.skyRadiance_rgb);
            out["shadow_rays"] = now.enableShadowRays != 0;
            out["environment_map_enabled"] = now.enableEnvironmentMap != 0;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_sun_disk";
        tool.description =
            "Show or hide the sun disk, the viewing aid drawn over the sky where the sun is.\n"
            "\n"
            "Display-only, like the grid: it does not touch the accumulation and is never part "
            "of the SDK's frame, so ql_capture_viewport, exports, pixel reads and auto exposure "
            "never contain it. ql_capture_composited shows it. It appears only where the "
            "primary ray misses the scene and points above the horizon, and only while the sun "
            "itself is above it. The setting persists across sessions.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "visible": {"type": "boolean"}
  },
  "required": ["visible"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            if (!args.value(QStringLiteral("visible")).isBool()) {
                return mcp::ToolResult::Error("visible must be a boolean");
            }
            applySunDiskVisible(args.value(QStringLiteral("visible")).toBool());
            QJsonObject out;
            out["sun_disk"] = m_sunDiskVisible;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_ground";
        tool.description =
            "The virtual ground: a grey Lambert plane below the horizon for rays that would "
            "otherwise see nothing. Give any subset.\n"
            "\n"
            "When on, a ray that goes down and starts above the plane hits it and returns the "
            "plane's radiance -- lit by the sun (with shadows) and the sky -- instead of the "
            "sky model's. Off by default in the SDK.\n"
            "\n"
            "height is a number in world units or the string 'auto' (the scene's lowest point). "
            "albedo is the reflectance in the reflective bands and RGB, emissivity the "
            "thermal-band emissivity, temperature_k the plane's temperature (0 = the scene's "
            "default temperature).\n"
            "\n"
            "Undoable. Resets accumulation. The result is the ground as applied.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "enabled": {"type": "boolean"},
    "height": {"description": "World units, or the string 'auto'."},
    "albedo": {"type": "number", "minimum": 0, "maximum": 1},
    "emissivity": {"type": "number", "minimum": 0, "maximum": 1},
    "temperature_k": {"type": "number", "minimum": 0, "description": "0 uses the scene's default temperature."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            quantiloom::GroundParams ground = m_viewport->ground();
            if (args.contains(QStringLiteral("enabled"))) {
                ground.enabled = args.value(QStringLiteral("enabled")).toBool();
            }
            if (args.contains(QStringLiteral("height"))) {
                const QJsonValue height = args.value(QStringLiteral("height"));
                if (height.isString() && height.toString() == QLatin1String("auto")) {
                    ground.heightAuto = true;
                } else if (height.isDouble() && std::isfinite(height.toDouble())) {
                    ground.heightAuto = false;
                    ground.height = static_cast<float>(height.toDouble());
                } else {
                    return mcp::ToolResult::Error("height must be a finite number or 'auto'");
                }
            }
            const auto readRange = [&args](const char* key, double low, double high,
                                           float& field, mcp::ToolResult& failure) {
                const QString name = QString::fromLatin1(key);
                if (!args.contains(name)) return true;
                const QJsonValue value = args.value(name);
                if (!value.isDouble() || !(value.toDouble() >= low) ||
                    !(value.toDouble() <= high)) {
                    failure = mcp::ToolResult::Error(
                        std::string(key) + " must be a number in [" + std::to_string(low) +
                        ", " + std::to_string(high) + "]");
                    return false;
                }
                field = static_cast<float>(value.toDouble());
                return true;
            };
            if (!readRange("albedo", 0.0, 1.0, ground.albedo, error) ||
                !readRange("emissivity", 0.0, 1.0, ground.emissivity, error) ||
                !readRange("temperature_k", 0.0, 1.0e4, ground.temperatureK, error)) {
                return error;
            }

            // Through the history, like every other route into a setting.
            editGround(ground);
            return Json(WriteGround(m_viewport->ground()));
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_sky_distribution";
        tool.description =
            "The sky when the NN atmosphere is off. Give any subset; what is left out keeps its "
            "current value.\n"
            "\n"
            "'isotropic' is one colour everywhere. 'hosek_wilkie' is the analytic daylight "
            "model: brighter toward the sun and the horizon, bluer at the zenith, scaled so the "
            "horizontal sky irradiance is unchanged. It applies to the visible bands only. "
            "turbidity is its haze, 1 (clear) to 10.\n"
            "\n"
            "'prague' is the Prague sky model (Wilkie et al. 2021, Vevoda et al. 2022): an "
            "atmosphere of its own rather than a shape over the solar file's sky, giving the "
            "sky's absolute radiance and the sun's and the view path's transmittance -- the same "
            "tables the NN atmosphere fills, so the two can be compared on one scene. It needs "
            "a dataset file from the model's GitHub page: dataset is its path (\"\" searches "
            "QUANTILOOM_PRAGUE_DATASET, then assets/sky_models); without one the sky stays "
            "isotropic. It applies in every band the dataset covers -- the visible with any "
            "dataset, NIR and SWIR with the wide-range SWIR one; RGB, MWIR and LWIR keep the "
            "isotropic sky. visibility_km is the ground-level meteorological range, 20 to 131.8. "
            "altitude_m is the observer's height above the ground, 0 to 15000, or 'auto' (or "
            "any negative number) for the camera's height. albedo is the ground albedo the "
            "model's multiple scattering sees, 0 to 1, or 'auto' (or negative) for the virtual "
            "ground's albedo when it is on, else 0.15. These four can be set while another "
            "distribution is in force; they are read once 'prague' is.\n"
            "\n"
            "With the NN atmosphere on, the atmosphere's own sky is used instead of any of "
            "these.\n"
            "\n"
            "Undoable, as one step. Resets accumulation. The result is the sky as applied.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "distribution": {"type": "string", "enum": ["isotropic", "hosek_wilkie", "prague"]},
    "turbidity": {"type": "number", "minimum": 1, "maximum": 10},
    "dataset": {"type": "string", "description": "Prague dataset (.dat) path; empty for the default search."},
    "visibility_km": {"type": "number", "minimum": 20, "maximum": 131.8},
    "altitude_m": {"description": "Prague observer altitude in metres (0-15000), or 'auto' / a negative number for the camera's height."},
    "albedo": {"description": "Prague ground albedo (0-1), or 'auto' / a negative number for the virtual ground's albedo or 0.15."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            const SkyToolState before{
                SkyDistributionSetting{m_viewport->skyDistribution(), m_viewport->skyTurbidity()},
                m_viewport->pragueSky()};
            SkyToolState after = before;
            quantiloom::SkyDistribution& distribution = after.sky.distribution;
            float& turbidity = after.sky.turbidity;
            if (args.contains(QStringLiteral("distribution"))) {
                const QString name = args.value(QStringLiteral("distribution")).toString();
                if (name != QLatin1String("isotropic") && name != QLatin1String("hosek_wilkie") &&
                    name != QLatin1String("prague")) {
                    return mcp::ToolResult::Error(
                        "distribution must be 'isotropic', 'hosek_wilkie' or 'prague'");
                }
                distribution = skynames::skyDistributionFromName(name);
            }
            if (args.contains(QStringLiteral("turbidity"))) {
                const QJsonValue value = args.value(QStringLiteral("turbidity"));
                if (!value.isDouble() || !(value.toDouble() >= 1.0) ||
                    !(value.toDouble() <= 10.0)) {
                    return mcp::ToolResult::Error("turbidity must be a number in [1, 10]");
                }
                turbidity = static_cast<float>(value.toDouble());
            }
            if (args.contains(QStringLiteral("dataset"))) {
                after.prague.datasetPath =
                    args.value(QStringLiteral("dataset")).toString().trimmed().toStdString();
            }
            if (args.contains(QStringLiteral("visibility_km"))) {
                after.prague.visibilityKm =
                    static_cast<float>(args.value(QStringLiteral("visibility_km")).toDouble());
            }
            // A number in range, or "auto" -- which PragueSkyParams spells as
            // any negative value, so a negative number is accepted as "auto" too.
            const auto readAuto = [&args](const char* key, double high, float& field,
                                          mcp::ToolResult& failure) {
                const QString name = QString::fromLatin1(key);
                if (!args.contains(name)) return true;
                const QJsonValue value = args.value(name);
                if (value.isString() && value.toString() == QLatin1String("auto")) {
                    field = -1.0f;
                    return true;
                }
                if (!value.isDouble() || !std::isfinite(value.toDouble()) ||
                    value.toDouble() > high) {
                    failure = mcp::ToolResult::Error(
                        std::string(key) + " must be 'auto', a negative number (auto) or a "
                        "number up to " + std::to_string(high));
                    return false;
                }
                field = value.toDouble() < 0.0 ? -1.0f : static_cast<float>(value.toDouble());
                return true;
            };
            if (!readAuto("altitude_m", 15000.0, after.prague.observerAltitudeM, error) ||
                !readAuto("albedo", 1.0, after.prague.groundAlbedo, error)) {
                return error;
            }

            // Through the history, like every other route into these settings:
            // one entry for the call, through the two dispatchers the panel
            // and the menu use. The Prague inputs first, so switching to
            // Prague with a new dataset builds the sky once, from that dataset.
            pushSettingCommand(CommandId::ModifySkyDistribution, tr("Sky distribution"), before,
                               after, [this](const SkyToolState& v) {
                                   if (!(v.prague == m_viewport->pragueSky())) {
                                       applyPragueSky(v.prague);
                                   }
                                   if (v.sky.distribution != m_viewport->skyDistribution() ||
                                       v.sky.turbidity != m_viewport->skyTurbidity()) {
                                       applySkyDistribution(v.sky.distribution, v.sky.turbidity);
                                   }
                               });

            QJsonObject out;
            out["distribution"] = skynames::skyDistributionName(m_viewport->skyDistribution());
            out["turbidity"] = static_cast<double>(m_viewport->skyTurbidity());
            out["prague"] = WritePragueSky(m_viewport->pragueSky());
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_path_controls";
        tool.description =
            "How the path tracer estimates a path: its depth, which radiance terms the "
            "primary vertex keeps, how a vertex owes the sky, and two variance reductions. Give "
            "any subset; what is left out keeps its current value.\n"
            "\n"
            "max_path_depth is the most scattering events one camera ray carries, 0 to 8; 0 "
            "shades the primary hit with its local terms only, and what lies past the cut is "
            "the analytic sky, not black. radiance_terms is an array of names -- emission, sun, "
            "sky, indirect, background, path (the NN atmosphere's view path), other -- or the "
            "string 'all' for the normal image; keeping some takes the render apart. "
            "sky_estimator is 'residual' (an analytic sky term plus a traced occlusion "
            "residual, the default) or 'traced' (no analytic term: a plain path tracer). These "
            "three change the image on purpose. sky_visibility (on by default) scales the sky's "
            "control variate by each triangle's measured visibility, and sky_portals (off by "
            "default) aims part of an indoor bounce through the scene's panes of glass, about "
            "10-15% slower: both keep the mean and only move noise, and portals pay for "
            "themselves in a room lit through windows.\n"
            "\n"
            "RGB mode has no term split and no traced estimator, so it renders every term with "
            "the residual estimator whatever is set here; the values are kept for when the mode "
            "changes. Undoable, as one step. Resets accumulation. The result is the controls as "
            "applied.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "max_path_depth": {"type": "integer", "minimum": 0, "maximum": 8},
    "radiance_terms": {"description": "An array of term names (emission, sun, sky, indirect, background, path, other) or the string 'all'."},
    "sky_estimator": {"type": "string", "enum": ["residual", "traced"]},
    "sky_visibility": {"type": "boolean"},
    "sky_portals": {"type": "boolean"}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            const quantiloom::PathControls before = m_viewport->pathControls();
            quantiloom::PathControls after = before;
            if (args.contains(QStringLiteral("max_path_depth"))) {
                const QJsonValue value = args.value(QStringLiteral("max_path_depth"));
                const double depth = value.toDouble(-1.0);
                if (!value.isDouble() || depth != std::floor(depth) || depth < 0.0 ||
                    depth > static_cast<double>(quantiloom::kMaxPathDepthLimit)) {
                    return mcp::ToolResult::Error("max_path_depth must be an integer in [0, 8]");
                }
                after.maxPathDepth = static_cast<quantiloom::u32>(depth);
            }
            if (args.contains(QStringLiteral("radiance_terms"))) {
                const QJsonValue value = args.value(QStringLiteral("radiance_terms"));
                QStringList names;
                if (value.isString()) {
                    names << value.toString();
                } else if (value.isArray()) {
                    for (const QJsonValue& entry : value.toArray()) {
                        if (!entry.isString()) {
                            return mcp::ToolResult::Error(
                                "radiance_terms entries must be strings");
                        }
                        names << entry.toString();
                    }
                } else {
                    return mcp::ToolResult::Error(
                        "radiance_terms must be an array of names or the string 'all'");
                }
                if (names.isEmpty()) {
                    return mcp::ToolResult::Error(
                        "radiance_terms is empty; give term names, or 'all' for every term");
                }
                QStringList unknown;
                after.radianceTerms = pathcontrolnames::radianceTermMask(names, &unknown);
                if (!unknown.isEmpty()) {
                    return mcp::ToolResult::Error(
                        "unknown radiance term(s): " + unknown.join(QStringLiteral(", ")).toStdString() +
                        "; expected emission, sun, sky, indirect, background, path, other or all");
                }
            }
            if (args.contains(QStringLiteral("sky_estimator"))) {
                const QString name = args.value(QStringLiteral("sky_estimator")).toString();
                if (name != QLatin1String("residual") && name != QLatin1String("traced")) {
                    return mcp::ToolResult::Error("sky_estimator must be 'residual' or 'traced'");
                }
                after.skyEstimator = pathcontrolnames::skyEstimatorFromName(name);
            }
            for (const auto& [key, field] :
                 {std::pair{"sky_visibility", &after.skyVisibility},
                  std::pair{"sky_portals", &after.skyPortals}}) {
                const QString name = QString::fromLatin1(key);
                if (!args.contains(name)) continue;
                if (!args.value(name).isBool()) {
                    return mcp::ToolResult::Error(std::string(key) + " must be a boolean");
                }
                *field = args.value(name).toBool();
            }

            // Through the history, like every other route into these settings.
            requestPathControls(after);

            QJsonObject out;
            WritePathControls(out, m_viewport->pathControls());
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_thermal";
        tool.description =
            "Drive the surface energy balance: whether it runs, what hour of the simulated day "
            "the viewport is showing, and the parameters the trajectory is built from. Give any "
            "subset.\n"
            "\n"
            "The solve replaces the temperatures a scene was told to have with the ones an energy "
            "balance produces, so it needs at least one material with a thermal conductivity -- "
            "otherwise it reports why it did not run and changes nothing. Moving time_h is cheap "
            "and does not rebuild anything; changing any other field rebuilds the trajectory and "
            "the next time query replays it.\n"
            "\n"
            "When the document declares a [timeline], time_h is the hour at the timeline's START "
            "and which hour is rendered comes from the transport: read ql_get_timeline and move "
            "the clock with ql_set_timeline_time. Setting time_h then shifts the whole mapping "
            "and re-renders the current tick.\n"
            "\n"
            "forcing_file is a CSV of time_h, air_k, direct normal irradiance, sun azimuth and "
            "elevation in degrees, sky_k, and optionally diffuse irradiance, relative "
            "humidity, a measured convection coefficient and a wind speed. The measured "
            "coefficient wins over convection_model, which wins over the material's own "
            "number. With more than one row the shadows track the day; without one the "
            "constant values here are used at a fixed sun.\n"
            "\n"
            "Undoable. Resets accumulation. Read the outcome from the returned status rather "
            "than assuming it ran.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "enabled": {"type": "boolean", "description": "Whether the solve drives the scene's temperatures."},
    "time_h": {"type": "number", "description": "Hour of the simulated day to show. Cheap to move. With a [timeline] it is the hour at the timeline's start instead; the transport picks the hour shown."},
    "start_time_h": {"type": "number", "description": "Hour the trajectory starts from."},
    "timestep_s": {"type": "number", "description": "Solver timestep, seconds. Compare against the shortest time constant in the status."},
    "layers": {"type": "integer", "description": "Nodes through the slab, 2-32. Above 32 the GPU stepper falls back to the CPU."},
    "sun_irradiance_w_m2": {"type": "number", "description": "Direct normal irradiance."},
    "diffuse_irradiance_w_m2": {"type": "number", "description": "Diffuse horizontal irradiance -- the sky dome rather than the disc, and the whole of it under overcast."},
    "exchange_rays": {"type": "integer", "description": "Hemisphere rays per element for the view factors."},
    "exchange_top_k": {"type": "integer", "description": "View-factor entries kept per element."},
    "checkpoint_stride_h": {"type": "number", "description": "Simulated hours between stored states. Shorter is more memory and a cheaper replay."},
    "forcing_file": {"type": "string", "description": "Path to a forcing CSV, or empty for constant forcing. Under an NN atmosphere the network replaces its sky column (unless a sky is stated) and, with a solar LUT that has an extraterrestrial column, its dni and diffuse columns."},
    "convection_model": {"type": "string", "enum": ["constant", "wind", "stability"],
                         "description": "Where h comes from when the forcing does not state one. constant is the material's own number all day; wind is a + b U off the forcing's wind column; stability adds the free-convection floor that carries the exchange on a calm night. Anything but constant is solved on the CPU stepper."},
    "convection_wind_a": {"type": "number", "description": "The intercept in h = a + b U, W/m2K. McAdams 5.7."},
    "convection_wind_b": {"type": "number", "description": "The slope in h = a + b U, W s/m3K. McAdams 3.8."},
    "convection_free_c": {"type": "number", "description": "The free-convection coefficient C in C |T_s - T_air|^(1/3). Read only under stability."},
    "convection_reference_height_m": {"type": "number", "description": "Height the stability damping is referred to. Read only under stability."},
    "convection_stable_damping": {"type": "number", "description": "Louis damping applied when the surface is colder than the air. Read only under stability."},
    "lateral_conduction": {"type": "boolean", "description": "Let heat cross the edge between two triangles of one object. Turning it on rebuilds the mesh, not just a flag, because the shared edges are only carried when asked for. CPU stepper."},
    "sun_memory_lags": {"type": "integer", "description": "How many of the sun's recent columns carry a tangent of their own, so a shading pass can trace a shadow at the hour it was cast instead of assuming it looked like now. Each slot costs a state vector and a ray per shaded pixel. CPU stepper."},
    "sun_correction": {"type": "boolean", "description": "Carry dT/dv, so a shadow edge is resolved inside a triangle rather than at its border. Off gives one temperature per triangle, which is what the correction has to be measured against; it sizes the tangent out of the state rather than hiding it at the shader. Ignored while sun_occlusion is false."},
    "sun_occlusion": {"type": "boolean", "description": "Whether the scene's geometry shades the sun. False: every element's sun visibility is its facing alone, as in an open field, and sun_correction is ignored (it would restore the shadows). A change re-measures the geometry."},
    "sky_occlusion": {"type": "boolean", "description": "Whether neighbouring surfaces and the scene block the sky. False: no view-factor exchange with neighbours and every sky fraction is 1, an open facet under the whole sky. A change re-measures the geometry."},
    "parameter_sensitivities": {"type": "array", "items": {"type": "string", "enum": ["h", "epsilon", "alpha", "k", "rhoc"]},
                                "description": "Material parameters to differentiate the trajectory with respect to. Empty costs nothing. What they are for is a fit, and the viewport's what-if preview. CPU stepper."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            const ThermalToolState before{m_thermalEnabled, m_thermalTimeH,
                                          currentThermalParams()};
            ThermalToolState after = before;

            const auto number = [&args](const QString& key, double& target) {
                if (args.contains(key)) target = args.value(key).toDouble(target);
            };
            if (args.contains(QStringLiteral("enabled"))) {
                after.enabled = args.value(QStringLiteral("enabled")).toBool();
            }
            number(QStringLiteral("time_h"), after.time_h);
            number(QStringLiteral("start_time_h"), after.params.startTime_h);
            number(QStringLiteral("timestep_s"), after.params.timestep_s);
            number(QStringLiteral("sun_irradiance_w_m2"), after.params.sunIrradiance_W_m2);
            number(QStringLiteral("diffuse_irradiance_w_m2"),
                   after.params.diffuseIrradiance_W_m2);
            number(QStringLiteral("checkpoint_stride_h"), after.params.checkpointStride_h);
            if (args.contains(QStringLiteral("layers"))) {
                after.params.layerCount = static_cast<quantiloom::u32>(
                    args.value(QStringLiteral("layers")).toInt(
                        static_cast<int>(after.params.layerCount)));
            }
            if (args.contains(QStringLiteral("exchange_rays"))) {
                after.params.exchangeRays = static_cast<quantiloom::u32>(
                    args.value(QStringLiteral("exchange_rays")).toInt(
                        static_cast<int>(after.params.exchangeRays)));
            }
            if (args.contains(QStringLiteral("exchange_top_k"))) {
                after.params.exchangeTopK = static_cast<quantiloom::u32>(
                    args.value(QStringLiteral("exchange_top_k")).toInt(
                        static_cast<int>(after.params.exchangeTopK)));
            }
            if (args.contains(QStringLiteral("forcing_file"))) {
                after.params.forcingFile =
                    args.value(QStringLiteral("forcing_file")).toString().toStdString();
            }
            if (args.contains(QStringLiteral("convection_model"))) {
                after.params.convectionModel = thermalnames::convectionModelFromName(
                    args.value(QStringLiteral("convection_model")).toString());
            }
            number(QStringLiteral("convection_wind_a"), after.params.convectionWindA_W_m2K);
            number(QStringLiteral("convection_wind_b"), after.params.convectionWindB_W_s_m3K);
            number(QStringLiteral("convection_free_c"), after.params.convectionFreeC);
            number(QStringLiteral("convection_reference_height_m"),
                   after.params.convectionReferenceHeight_m);
            number(QStringLiteral("convection_stable_damping"),
                   after.params.convectionStableDamping);
            if (args.contains(QStringLiteral("lateral_conduction"))) {
                after.params.lateralConduction =
                    args.value(QStringLiteral("lateral_conduction")).toBool();
            }
            if (args.contains(QStringLiteral("sun_correction"))) {
                after.params.sunCorrection =
                    args.value(QStringLiteral("sun_correction")).toBool();
            }
            if (args.contains(QStringLiteral("sun_occlusion"))) {
                after.params.sunOcclusion =
                    args.value(QStringLiteral("sun_occlusion")).toBool();
            }
            if (args.contains(QStringLiteral("sky_occlusion"))) {
                after.params.skyOcclusion =
                    args.value(QStringLiteral("sky_occlusion")).toBool();
            }
            if (args.contains(QStringLiteral("sun_memory_lags"))) {
                after.params.sunMemoryLags = static_cast<quantiloom::u32>(
                    args.value(QStringLiteral("sun_memory_lags")).toInt(
                        static_cast<int>(after.params.sunMemoryLags)));
            }
            if (args.contains(QStringLiteral("parameter_sensitivities"))) {
                QStringList names;
                for (const QJsonValue& v :
                     args.value(QStringLiteral("parameter_sensitivities")).toArray()) {
                    names << v.toString();
                }
                after.params.parameterSensitivities = thermalnames::sensitivitiesFromNames(names);
            }

            // Through the history, like every other route into these settings.
            // One entry for the whole call, however many fields it touched.
            //
            // Parameters, then the hour, then whether it runs: enabling last
            // means the solve happens once, at the time that was asked for,
            // rather than once at the old time and again at the new one.
            pushSettingCommand(CommandId::ModifyThermal, tr("Thermal solve"), before, after,
                               [this](const ThermalToolState& v) {
                                   // Only when they actually moved: applying
                                   // the same parameters rebuilds the
                                   // trajectory and throws away every
                                   // checkpoint, which would make scrubbing
                                   // time through this tool cost a full day of
                                   // stepping every call.
                                   if (!settingsEqual(v.params, currentThermalParams())) {
                                       applyThermalParams(v.params);
                                   }
                                   applyThermalTime(v.time_h);
                                   applyThermalEnabled(v.enabled);
                               });

            return Json(ThermalStatusJson(m_thermalEnabled, m_thermalTimeH,
                                          currentThermalParams(),
                                          m_viewport->thermalSolveStatus()));
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_get_thermal_status";
        tool.description =
            "What the surface energy balance is doing: whether it is running, the hour it is "
            "showing, how many elements it is solving, the temperatures it produced, how many "
            "steps and checkpoints the last query cost, and which stepper ran.\n"
            "\n"
            "Read error first. An empty error means the numbers are real; anything else says why "
            "there are none -- most often that no material in the scene has a thermal "
            "conductivity, which is what opts a material into the solve.\n"
            "\n"
            "shortest_time_constant_s is the scale the timestep should stay under: the radiative "
            "coupling is explicit, so a longer step is smoothed rather than unstable. "
            "sun_samples is 1 for a fixed sun and one per forcing row otherwise -- if it is 1 "
            "with a forcing file set, the shadows are not tracking the day.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String&) {
            return Json(ThermalStatusJson(m_thermalEnabled, m_thermalTimeH,
                                          currentThermalParams(),
                                          m_viewport->thermalSolveStatus()));
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_get_timeline";
        tool.description =
            "The global clock: the span it covers, its tick rate, where the transport stands, "
            "and what it drives.\n"
            "\n"
            "Read `present` first. False means the open document declares no [timeline] and "
            "nothing in it moves -- every other field is then meaningless rather than zero.\n"
            "\n"
            "Seconds are what everything is stated in; a tick is a frame of the grid those "
            "seconds are sampled on, and ticks_per_second relates them (it is a real number, so "
            "a month-long timeline sampled every 150 s is 0.006667). thermal_mapped says the "
            "hour follows the clock: thermal.time_h then means the hour at the START of the "
            "timeline, and current_thermal_hour is what is being rendered. thermal_epoch_count "
            "is how many piecewise-static spans the thermal solve was cut into -- one means "
            "nothing moved far enough to matter.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.readOnly = true;
        tool.handler = [this](const quantiloom::String&) {
            return Json(TimelineJson(m_viewport->timelineInfo()));
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_timeline_time";
        tool.description =
            "Move the global clock. Give either time_s or tick, not both.\n"
            "\n"
            "Puts every animated node where its trajectory says, refits the acceleration "
            "structure and -- when the hour follows the clock -- re-solves the thermal field at "
            "the hour that second maps to. Cheap enough to scrub: no view factors are "
            "recomputed, because the trajectory the geometry epochs were measured from has not "
            "changed.\n"
            "\n"
            "NOT undoable, and it does not mark the document modified: where the transport "
            "stands is what you are looking at rather than an edit to the scene. A save records "
            "it either way. A document with no [timeline] accepts this and does nothing; read "
            "the returned state rather than assuming it moved.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "time_s": {"type": "number", "description": "Where to put the clock, in timeline seconds. Clamped to the span."},
    "tick": {"type": "integer", "description": "The same thing said in frames of the tick grid. Ignored when time_s is given."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            const quantiloom::TimelineInfo info = m_viewport->timelineInfo();
            if (!info.present) {
                return Json(TimelineJson(info));
            }

            double target = info.current_s;
            if (args.contains(QStringLiteral("time_s"))) {
                target = args.value(QStringLiteral("time_s")).toDouble(target);
            } else if (args.contains(QStringLiteral("tick"))) {
                target = info.TimeOfTick(
                    static_cast<long long>(args.value(QStringLiteral("tick")).toInt(0)));
            }
            target = std::clamp(target, info.start_s, std::max(info.end_s, info.start_s));

            // Straight to the dispatcher rather than through an undo command:
            // moving the clock is deliberately not an edit, and playback would
            // otherwise push twenty commands a second onto the stack.
            applyTimelineTime(target);
            return Json(TimelineJson(m_viewport->timelineInfo()));
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_spectral";
        tool.description =
            "Change what the renderer integrates: spectral mode, single wavelength, target sample "
            "count and sampling seed. Give any subset.\n"
            "\n"
            "mode takes an identifier, not a display name: rgb, single, vis_hero, vis_fused, "
            "nir_fused, swir_fused, mwir_fused, lwir_fused, multispectral -- the same spellings a "
            "scene configuration uses. The two visible modes estimate one integral: vis_hero draws "
            "wavelengths and converges, vis_fused sweeps a fixed grid and has no variance in "
            "wavelength, which is what makes it worth comparing against. wavelength_nm is read only by the modes that render at one "
            "wavelength. Changing the mode or the wavelength resets accumulation; raising "
            "target_samples does not, so the render carries on from where it is.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "mode": {"type": "string",
             "enum": ["rgb", "single", "vis_hero", "vis_fused", "nir_fused", "swir_fused", "mwir_fused", "lwir_fused", "multispectral"]},
    "wavelength_nm": {"type": "number", "minimum": 100, "maximum": 20000},
    "target_samples": {"type": "integer", "minimum": 1},
    "seed": {"type": "integer", "minimum": 0,
             "description": "Nonzero reproduces the same noise every time; 0 varies per frame."},
    "lambda_min_nm": {"type": "number", "description": "Hyperspectral cube range start. Document state, used when the cube is rendered."},
    "lambda_max_nm": {"type": "number"},
    "delta_lambda_nm": {"type": "number", "minimum": 0.1}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            if (args.contains(QStringLiteral("mode"))) {
                const quantiloom::String id =
                    args.value(QStringLiteral("mode")).toString().toStdString();
                const auto parsed = quantiloom::ParseSpectralMode(id);
                if (!parsed.has_value()) {
                    return mcp::ToolResult::Error("Not a spectral mode: " + id);
                }
                pushSettingCommand(CommandId::ModifySpectralMode, tr("Spectral mode"),
                                   m_viewport->spectralMode(), parsed.value(),
                                   [this](const quantiloom::SpectralMode& v) {
                                       applySpectralMode(v);
                                   });
            }
            if (args.contains(QStringLiteral("wavelength_nm"))) {
                const float wavelength =
                    static_cast<float>(args.value(QStringLiteral("wavelength_nm")).toDouble());
                requestWavelength(wavelength);
            }
            if (args.contains(QStringLiteral("target_samples"))) {
                const int spp = args.value(QStringLiteral("target_samples")).toInt(1);
                applyTargetSpp(static_cast<uint32_t>(std::max(1, spp)));
            }
            if (args.contains(QStringLiteral("seed"))) {
                m_viewport->setSamplingSeed(
                    static_cast<uint32_t>(args.value(QStringLiteral("seed")).toInt()));
                setSceneModified(true);
            }
            if (args.contains(QStringLiteral("lambda_min_nm")) ||
                args.contains(QStringLiteral("lambda_max_nm")) ||
                args.contains(QStringLiteral("delta_lambda_nm"))) {
                // Document state the panel owns: nothing in the interactive
                // renderer reads it, the hyperspectral cube does at render
                // time, and the export reads it back from this panel.
                const float lo = static_cast<float>(
                    args.value(QStringLiteral("lambda_min_nm"))
                        .toDouble(m_spectralConfigPanel->lambdaMin()));
                const float hi = static_cast<float>(
                    args.value(QStringLiteral("lambda_max_nm"))
                        .toDouble(m_spectralConfigPanel->lambdaMax()));
                const float step = static_cast<float>(
                    args.value(QStringLiteral("delta_lambda_nm"))
                        .toDouble(m_spectralConfigPanel->deltaLambda()));
                m_spectralConfigPanel->setWavelengthRange(lo, hi, step);
                setSceneModified(true);
            }

            QJsonObject out;
            out["mode"] = catalog::spectralModeId(m_viewport->spectralMode());
            out["wavelength_nm"] = m_viewport->wavelength();
            out["target_samples"] = static_cast<qint64>(m_viewport->targetSPP());
            out["seed"] = static_cast<qint64>(m_viewport->samplingSeed());
            out["lambda_min_nm"] = m_spectralConfigPanel->lambdaMin();
            out["lambda_max_nm"] = m_spectralConfigPanel->lambdaMax();
            out["delta_lambda_nm"] = m_spectralConfigPanel->deltaLambda();
            out["accumulated_samples"] =
                static_cast<qint64>(m_viewport->currentSampleCount());
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_vertex_colors";
        tool.description =
            "Whether the model's vertex colours (glTF COLOR_0) tint its surfaces -- the scene's "
            "[scene] vertex_colors key. auto lets them through only when the scene carries "
            "COLOR_0 and reads as a Minecraft export, where they hold the biome tint of grass, "
            "leaves and water; on and off force it.\n"
            "\n"
            "Accepted only for a Minecraft export that carries COLOR_0 -- the same rule that "
            "enables the Render panel's combo -- and refused for any other scene. "
            "ql_get_scene's vertex_colors says which a scene is. The document is re-applied to "
            "take it, so the scene reloads and accumulation restarts. Undoable.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "mode": {"type": "string", "enum": ["auto", "on", "off"]}
  },
  "required": ["mode"]
})";
        // Runs from the event loop rather than from the pump, like
        // ql_apply_config: re-applying the document reloads the scene, which
        // runs an event loop of its own.
        tool.venue = mcp::ToolVenue::HostDispatch;
        static constexpr int kReloadTimeoutMs = 900000;
        tool.timeoutMs = kReloadTimeoutMs;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const QString mode = args.value(QStringLiteral("mode")).toString();
            if (!catalog::vertexColorModeIds().contains(mode)) {
                return mcp::ToolResult::Error("mode must be auto, on or off, not '" +
                                              mode.toStdString() + "'.");
            }
            const quantiloom::Scene* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error(
                    "No scene is loaded. Open one with ql_apply_config first.");
            }
            if (!m_renderSettingsPanel->vertexColorsSelectable()) {
                return mcp::ToolResult::Error(
                    scene->vertexColors.minecraftExport
                        ? "This Minecraft scene carries no vertex colours (COLOR_0), so there "
                          "is nothing for vertex_colors to switch."
                        : "vertex_colors can only be set on a Minecraft export; this scene "
                          "is not one.");
            }

            m_lastSceneLoadSucceeded.reset();
            m_openFailuresGoToCaller = true;
            requestVertexColorMode(mode);
            m_openFailuresGoToCaller = false;
            // The same mode again changes nothing and reloads nothing.
            if (m_lastSceneLoadSucceeded.has_value() && !*m_lastSceneLoadSucceeded) {
                return mcp::ToolResult::Error("Reloading the scene with vertex_colors = " +
                                              mode.toStdString() + " failed: " +
                                              m_lastSceneLoadMessage.toStdString());
            }

            const quantiloom::Scene* reloaded = m_viewport->getScene();
            QJsonObject out = reloaded ? VertexColorsJson(reloaded->vertexColors) : QJsonObject{};
            out["requested"] = mode;
            out["unsaved_changes"] = documentModified();
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_debug_mode";
        tool.description =
            "Switch the viewport to a debug visualisation, or back to normal rendering with "
            "'none'.\n"
            "\n"
            "This is how you ask the renderer what it thinks rather than what it draws: normals, "
            "albedo, roughness, the BRDF terms, temperature, emissivity. Pair it with "
            "ql_read_pixel, which reports the value under the current mode's own reading. Session "
            "state -- not part of the document, and not saved.\n"
            "\n"
            "Call ql_list_debug_modes for the identifiers.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "mode": {"type": "string", "description": "Identifier from ql_list_debug_modes, or 'none'."}
  },
  "required": ["mode"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const QString id = args.value(QStringLiteral("mode")).toString();
            if (id.isEmpty()) {
                return mcp::ToolResult::Error("mode is required.");
            }

            const auto parsed = catalog::debugModeFromId(id.toStdString());
            if (!parsed.has_value()) {
                return mcp::ToolResult::Error(
                    "Not a debug mode: " + id.toStdString() +
                    ". Call ql_list_debug_modes for the list.");
            }
            applyDebugMode(parsed.value());

            QJsonObject out;
            out["mode"] = catalog::debugModeId(m_viewport->debugMode());
            out["shows"] = catalog::debugModeDescription(m_viewport->debugMode());
            out["session_only"] = true;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_material";
        tool.description =
            "Change one material. index comes from ql_get_scene; give any subset of the "
            "parameters.\n"
            "\n"
            "The infrared trio matters only in the thermal modes: emissivity and transmittance "
            "are 0-1 fractions, temperature is in kelvin. Undoable with ql_undo, and written to "
            "the document as a [[materials]] entry so it survives a save and renders the same "
            "way from the command line.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "index": {"type": "integer", "minimum": 0},
    "base_color": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "metallic": {"type": "number", "minimum": 0, "maximum": 1},
    "roughness": {"type": "number", "minimum": 0, "maximum": 1},
    "emissive": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "emissive_curve": {"type": "string", "description":
      "The spectrum this surface emits. A built-in token (d65, illuminant_a, halogen, cie_f1..cie_f12, cie_f3.1..cie_f3.15, blackbody_<T>k, equal_energy) or a path to a table; \"\" clears it. Without one the emissive RGB is expanded through D65, which is a convention rather than a measurement and means nothing outside 380-780 nm -- the infrared bands read no emissive RGB at all, so a light is invisible to them until a spectrum is bound. Binding one also REPLACES emissive with the colour the spectrum integrates to, so the two cannot disagree."},
    "ir_emissivity": {"type": "number", "minimum": 0, "maximum": 1},
    "ir_transmittance": {"type": "number", "minimum": 0, "maximum": 1},
    "ir_temperature_k": {"type": "number", "minimum": 0, "description": "Kelvin."}
  },
  "required": ["index"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const quantiloom::Scene* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }
            if (!args.contains(QStringLiteral("index"))) {
                return mcp::ToolResult::Error("index is required.");
            }
            const int index = args.value(QStringLiteral("index")).toInt(-1);
            if (index < 0 || static_cast<size_t>(index) >= scene->materials.size()) {
                return mcp::ToolResult::Error(
                    "No material with index " + std::to_string(index) + "; the scene has " +
                    std::to_string(scene->materials.size()) + ".");
            }

            quantiloom::Material material = scene->materials[static_cast<size_t>(index)];
            glm::vec3 baseColor(material.baseColorFactor);
            if (!ReadVec3(args, "base_color", baseColor, error) ||
                !ReadVec3(args, "emissive", material.emissiveFactor, error)) {
                return error;
            }
            if (args.contains(QStringLiteral("base_color"))) {
                material.baseColorFactor = glm::vec4(baseColor, material.baseColorFactor.a);
            }
            if (args.contains(QStringLiteral("metallic"))) {
                material.metallicFactor =
                    static_cast<float>(args.value(QStringLiteral("metallic")).toDouble());
            }
            if (args.contains(QStringLiteral("roughness"))) {
                material.roughnessFactor =
                    static_cast<float>(args.value(QStringLiteral("roughness")).toDouble());
            }

            // Same conversion the material editor does, from the same function:
            // the infrared trio is stored as curves and the reflectance is
            // derived from the other two rather than given.
            const float emissivity = static_cast<float>(
                args.value(QStringLiteral("ir_emissivity"))
                    .toDouble(IrScalar(material.irEmissivityCurve)));
            const float transmittance = static_cast<float>(
                args.value(QStringLiteral("ir_transmittance"))
                    .toDouble(IrScalar(material.irTransmittanceCurve)));
            const float temperatureK = static_cast<float>(
                args.value(QStringLiteral("ir_temperature_k")).toDouble(material.irTemperature_K));
            MaterialEditorPanel::applyIrScalars(material, emissivity, transmittance, temperatureK);

            // Carried onto the material and resolved by applyMaterial, which
            // routes it through the core -- binding a lamp is a load, a
            // resample, a levelling and a colour rewrite, not an assignment.
            if (args.contains(QStringLiteral("emissive_curve"))) {
                material.emissiveCurveSource =
                    args.value(QStringLiteral("emissive_curve")).toString().toStdString();
            }

            applyMaterial(index, material);

            QJsonObject out;
            out["index"] = index;
            out["name"] = QString::fromStdString(material.name);
            out["base_color"] = WriteVec3(glm::vec3(material.baseColorFactor));
            out["metallic"] = material.metallicFactor;
            out["roughness"] = material.roughnessFactor;
            out["ir_emissivity"] = IrScalar(material.irEmissivityCurve);
            out["ir_transmittance"] = IrScalar(material.irTransmittanceCurve);
            out["ir_temperature_k"] = material.irTemperature_K;
            // Read back rather than echoed: binding a spectrum replaces the
            // emissive triple with the colour that spectrum integrates to, and
            // reporting the requested value would hide that.
            if (const auto* refreshed = m_viewport->getScene();
                refreshed && index >= 0 &&
                static_cast<size_t>(index) < refreshed->materials.size()) {
                const auto& applied = refreshed->materials[static_cast<size_t>(index)];
                out["emissive"] = WriteVec3(applied.emissiveFactor);
                out["emissive_curve"] = QString::fromStdString(applied.emissiveCurveSource);
            }
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_node_transform";
        tool.description =
            "Move, rotate or scale one object. index comes from ql_get_scene.\n"
            "\n"
            "Give translation, rotation_euler_degrees and scale to build the transform, or give "
            "matrix directly as 16 column-major numbers. The transform is absolute, not relative "
            "to where the model file put the node -- read the current one from ql_get_scene with "
            "response_format 'detailed' if you mean to compose with it.\n"
            "\n"
            "Rebuilds the acceleration structure and resets accumulation. Undoable with ql_undo, "
            "and written to the document as a [[nodes]] entry, so it survives a save and renders "
            "the same way from the command line. A node the scene file left unnamed cannot be "
            "written down.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "index": {"type": "integer", "minimum": 0},
    "translation": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "rotation_euler_degrees": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3,
                               "description": "Applied X, then Y, then Z."},
    "scale": {"type": "array", "items": {"type": "number"}, "minItems": 3, "maxItems": 3},
    "matrix": {"type": "array", "items": {"type": "number"}, "minItems": 16, "maxItems": 16,
               "description": "Column-major 4x4. Use instead of the three above, not as well as."}
  },
  "required": ["index"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const quantiloom::Scene* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }
            if (!args.contains(QStringLiteral("index"))) {
                return mcp::ToolResult::Error("index is required.");
            }
            const int index = args.value(QStringLiteral("index")).toInt(-1);
            if (index < 0 || static_cast<size_t>(index) >= scene->nodes.size()) {
                return mcp::ToolResult::Error(
                    "No node with index " + std::to_string(index) + "; the scene has " +
                    std::to_string(scene->nodes.size()) + ".");
            }

            // The transform is absolute, so a call with no component would
            // reset the node to the identity and report success.
            if (!args.contains(QStringLiteral("matrix")) &&
                !args.contains(QStringLiteral("translation")) &&
                !args.contains(QStringLiteral("rotation_euler_degrees")) &&
                !args.contains(QStringLiteral("scale"))) {
                return mcp::ToolResult::Error(
                    "Give matrix, or at least one of translation, rotation_euler_degrees "
                    "and scale.");
            }

            glm::mat4 transform(1.0f);
            if (args.contains(QStringLiteral("matrix"))) {
                const QJsonArray m = args.value(QStringLiteral("matrix")).toArray();
                if (m.size() != 16) {
                    return mcp::ToolResult::Error("matrix needs exactly 16 numbers.");
                }
                for (int c = 0; c < 4; ++c) {
                    for (int r = 0; r < 4; ++r) {
                        transform[c][r] = static_cast<float>(m[c * 4 + r].toDouble());
                    }
                }
            } else {
                glm::vec3 translation(0.0f);
                glm::vec3 euler(0.0f);
                glm::vec3 scale(1.0f);
                if (!ReadVec3(args, "translation", translation, error) ||
                    !ReadVec3(args, "rotation_euler_degrees", euler, error) ||
                    !ReadVec3(args, "scale", scale, error)) {
                    return error;
                }

                // Degrees in, radians out. The renderer works in radians and
                // writing degrees into it has shipped as a bug here before.
                transform = glm::translate(glm::mat4(1.0f), translation);
                transform = glm::rotate(transform, glm::radians(euler.x), glm::vec3(1, 0, 0));
                transform = glm::rotate(transform, glm::radians(euler.y), glm::vec3(0, 1, 0));
                transform = glm::rotate(transform, glm::radians(euler.z), glm::vec3(0, 0, 1));
                transform = glm::scale(transform, scale);
            }

            applyNodeTransform(index, transform);

            QJsonObject out;
            out["index"] = index;
            out["name"] = QString::fromStdString(scene->nodes[static_cast<size_t>(index)].name);
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_display_mapping";
        tool.description =
            "How the render reaches the screen: a tone operator and a colour palette, with "
            "their parameters. Give any subset; what is not named stays as it is.\n"
            "\n"
            "A display transform, not a physical one -- it changes what the viewport, "
            "ql_capture_viewport view 'display' and the PNG written beside every EXR show, and "
            "never the radiance underneath: the EXR and every pixel readout keep the physical "
            "values. It is the ONLY tone mapping there is, so an infrared render (radiance "
            "around 1e-2) is black until it is mapped. Part of the document ([renderer] "
            "preview_*), saved with it, and undoable.\n"
            "\n"
            "tone decides the contrast, and the difference that matters is whether the whole "
            "image is mapped the same way:\n"
            "  auto      local for a colour image (rgb, vis modes), scale for a band (nir, swir, "
            "mwir, lwir, single wavelength). With the camera simulation on, the camera's own "
            "display product, unmapped.\n"
            "  scale     a band is stretched linearly between the two percentiles; a colour image "
            "is only scaled down so its high percentile is 1. Globally monotone.\n"
            "  fixed     radiance times exposure. Globally monotone, and the same for every frame.\n"
            "  local     local tone mapping: the large-scale range is compressed to at most "
            "contrast:1 for a colour image, a detail enhancement for a band. NOT monotone.\n"
            "  equalize  equalise over the whole image, clipped at clip_limit. Globally monotone.\n"
            "  clahe     equalise per tile. Best local detail, NOT monotone; the PNG writes it as "
            "equalize.\n"
            "Do not read a radiance or a temperature off a local or clahe view.\n"
            "\n"
            "palette only colours the result and changes no contrast; anything but grey replaces "
            "the image's own colour.\n"
            "\n"
            "The reply gives the mapping as applied, resolved_tone (what auto means in the "
            "current spectral mode, or camera_display) and globally_monotone (false for local "
            "and clahe).";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "tone": {"type": "string", "enum": ["auto", "scale", "fixed", "local", "equalize", "clahe"],
             "description": "Tone operator. scale, fixed and equalize are globally monotone; local and clahe are not."},
    "palette": {"type": "string", "enum": ["grey", "grey_inverted", "ironbow", "rainbow", "viridis"],
                "description": "Colour stage. grey is white-hot and leaves a colour image alone; viridis is perceptually uniform."},
    "exposure": {"type": "number", "exclusiveMinimum": 0, "description": "fixed only: the multiplier on radiance. Default 1."},
    "contrast": {"type": "number", "exclusiveMinimum": 1, "description": "local, colour image only: the brightest-to-darkest large-scale ratio kept. Default 800."},
    "clip_limit": {"type": "number", "minimum": 1, "maximum": 100, "description": "equalize and clahe only. Typically 2 to 4."},
    "tiles": {"type": "integer", "minimum": 1, "maximum": 64, "description": "clahe only: tiles per axis. Default 8."},
    "luminance_only": {"type": "boolean", "description": "equalize and clahe on a colour image: true maps the luminance and keeps colour; false maps each channel."},
    "percentile_low": {"type": "number", "minimum": 0, "maximum": 100, "description": "Low end of the range window, in percent. Default 1. Scale, equalize and clahe."},
    "percentile_high": {"type": "number", "minimum": 0, "maximum": 100, "description": "High end of the range window, in percent. Default 99. Must be above percentile_low."}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            quantiloom::DisplayMappingParams params = m_viewport->displayMapping();
            if (args.contains(QStringLiteral("tone"))) {
                const auto tone = quantiloom::DisplayMapToneFromName(
                    args.value(QStringLiteral("tone")).toString().toStdString());
                if (!tone) {
                    return mcp::ToolResult::Error(
                        "tone must be auto, scale, fixed, local, equalize or clahe");
                }
                params.tone = *tone;
            }
            if (args.contains(QStringLiteral("palette"))) {
                const auto palette = quantiloom::DisplayPaletteFromName(
                    args.value(QStringLiteral("palette")).toString().toStdString());
                if (!palette) {
                    return mcp::ToolResult::Error(
                        "palette must be grey, grey_inverted, ironbow, rainbow or viridis");
                }
                params.palette = *palette;
            }
            if (args.contains(QStringLiteral("exposure"))) {
                params.exposure = static_cast<float>(
                    args.value(QStringLiteral("exposure")).toDouble(params.exposure));
                if (!(params.exposure > 0.0f)) {
                    return mcp::ToolResult::Error("exposure must be above 0");
                }
            }
            if (args.contains(QStringLiteral("contrast"))) {
                params.contrast = static_cast<float>(
                    args.value(QStringLiteral("contrast")).toDouble(params.contrast));
                if (!(params.contrast > 1.0f)) {
                    return mcp::ToolResult::Error("contrast must be above 1");
                }
            }
            if (args.contains(QStringLiteral("clip_limit"))) {
                params.clipLimit = static_cast<float>(
                    args.value(QStringLiteral("clip_limit")).toDouble(params.clipLimit));
                if (!(params.clipLimit >= 1.0f)) {
                    return mcp::ToolResult::Error("clip_limit must be at least 1");
                }
            }
            if (args.contains(QStringLiteral("tiles"))) {
                params.tileSize = args.value(QStringLiteral("tiles")).toInt(params.tileSize);
                if (params.tileSize < 1 || params.tileSize > 64) {
                    return mcp::ToolResult::Error("tiles must be between 1 and 64");
                }
            }
            if (args.contains(QStringLiteral("luminance_only"))) {
                params.luminanceOnly = args.value(QStringLiteral("luminance_only")).toBool();
            }
            if (args.contains(QStringLiteral("percentile_low"))) {
                params.percentileLow = static_cast<float>(
                    args.value(QStringLiteral("percentile_low")).toDouble(params.percentileLow));
            }
            if (args.contains(QStringLiteral("percentile_high"))) {
                params.percentileHigh = static_cast<float>(
                    args.value(QStringLiteral("percentile_high")).toDouble(params.percentileHigh));
            }
            if (!(params.percentileLow >= 0.0f && params.percentileLow < params.percentileHigh &&
                  params.percentileHigh <= 100.0f)) {
                return mcp::ToolResult::Error(
                    "the percentile window must satisfy 0 <= percentile_low < percentile_high <= 100");
            }

            requestDisplayMapping(params);

            const quantiloom::DisplayMappingParams now = m_viewport->displayMapping();
            const QString resolved = resolvedDisplayToneName(
                now, m_viewport->spectralMode(), m_viewport->sensorEnabled());
            QJsonObject out;
            out["tone"] = QString::fromStdString(quantiloom::DisplayMapToneName(now.tone));
            out["resolved_tone"] = resolved;
            out["palette"] = QString::fromStdString(quantiloom::DisplayPaletteName(now.palette));
            out["exposure"] = now.exposure;
            out["contrast"] = now.contrast;
            out["clip_limit"] = now.clipLimit;
            out["tiles"] = now.tileSize;
            out["luminance_only"] = now.luminanceOnly;
            out["percentile_low"] = now.percentileLow;
            out["percentile_high"] = now.percentileHigh;
            out["globally_monotone"] =
                resolved != QLatin1String("local") && resolved != QLatin1String("clahe");
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_resolution";
        tool.description =
            "Choose what the render is made at, and how it is shown. Give any subset.\n"
            "\n"
            "mode 'fixed' renders at exactly width x height, whatever the viewport's size; "
            "resizing the viewport then never changes the render or restarts it. Giving width or "
            "height without a mode selects 'fixed'. mode 'viewport' renders at the viewport's "
            "device-pixel size times scale (1, 0.75, 0.5 or 0.25) and leaves the document's "
            "fixed size as it was. Opening a scene enters 'fixed' at its width and height.\n"
            "\n"
            "fit_to_view true scales the render to fit the viewport, up or down, aspect kept; "
            "false shows one render pixel per screen pixel, centred when smaller and "
            "scrollable when larger. A presentation preference: it never restarts the render.\n"
            "\n"
            "A change of render size resets the accumulation and, if it changes the fixed "
            "size, marks the document modified (a save writes it as width and height). The "
            "extent takes effect on the next frame: poll ql_get_status for render_width, "
            "render_height and display_zoom.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "mode": {"type": "string", "enum": ["fixed", "viewport"]},
    "width": {"type": "integer", "minimum": 16, "maximum": 8192, "description": "Fixed width in pixels."},
    "height": {"type": "integer", "minimum": 16, "maximum": 8192, "description": "Fixed height in pixels."},
    "scale": {"type": "number", "enum": [1, 0.75, 0.5, 0.25], "description": "Follow-viewport scale."},
    "fit_to_view": {"type": "boolean"}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            using Mode = viewport::ResolutionPolicy::Mode;
            viewport::ResolutionPolicy policy = m_resolution;
            if (args.contains(QStringLiteral("mode"))) {
                const QString mode = args.value(QStringLiteral("mode")).toString();
                if (mode == QLatin1String("fixed")) {
                    policy.mode = Mode::Fixed;
                } else if (mode == QLatin1String("viewport")) {
                    policy.mode = Mode::Follow;
                } else {
                    return mcp::ToolResult::Error("mode must be 'fixed' or 'viewport'");
                }
            }
            const auto readSide = [&args](const QString& key, int& side, bool& given,
                                          mcp::ToolResult& failure) {
                if (!args.contains(key)) return true;
                const int value = args.value(key).toInt(-1);
                if (value < viewport::kMinRenderSide || value > viewport::kMaxRenderSide) {
                    failure = mcp::ToolResult::Error(
                        key.toStdString() + " must be an integer in [" +
                        std::to_string(viewport::kMinRenderSide) + ", " +
                        std::to_string(viewport::kMaxRenderSide) + "]");
                    return false;
                }
                side = value;
                given = true;
                return true;
            };
            int width = policy.fixed.width();
            int height = policy.fixed.height();
            bool sizeGiven = false;
            if (!readSide(QStringLiteral("width"), width, sizeGiven, error) ||
                !readSide(QStringLiteral("height"), height, sizeGiven, error)) {
                return error;
            }
            if (sizeGiven) {
                policy.fixed = QSize(width, height);
                if (!args.contains(QStringLiteral("mode"))) policy.mode = Mode::Fixed;
            }
            if (args.contains(QStringLiteral("scale"))) {
                const float scale =
                    static_cast<float>(args.value(QStringLiteral("scale")).toDouble(-1.0));
                const bool offered =
                    std::any_of(std::begin(viewport::kFollowScales),
                                std::end(viewport::kFollowScales),
                                [scale](float s) { return qFuzzyCompare(s, scale); });
                if (!offered) {
                    return mcp::ToolResult::Error("scale must be one of 1, 0.75, 0.5, 0.25");
                }
                policy.followScale = scale;
            }

            applyRenderResolution(policy);
            if (args.contains(QStringLiteral("fit_to_view"))) {
                applyFitToView(args.value(QStringLiteral("fit_to_view")).toBool());
            }

            QJsonObject out;
            out["resolution_mode"] =
                m_resolution.mode == Mode::Fixed ? QStringLiteral("fixed")
                                                  : QStringLiteral("viewport");
            out["fixed_width"] = m_resolution.fixed.width();
            out["fixed_height"] = m_resolution.fixed.height();
            out["follow_scale"] = static_cast<double>(m_resolution.followScale);
            out["fit_to_view"] = m_fitToView;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_render_scale";
        tool.description =
            "Force the fraction of the viewport extent that is actually traced.\n"
            "\n"
            "A test hook for the motion-adaptive resolution path, which normally only engages "
            "while a camera or gizmo gesture is in progress -- and no tool call can hold a drag "
            "open. Setting a scale below 1 makes every frame from now on trace at that fraction "
            "and magnify on present, exactly as a drag would; ql_capture_viewport then returns "
            "an image of the reduced size.\n"
            "\n"
            "Session state, and not sticky: the next camera or gizmo gesture chooses its own "
            "scale and restores 1.0 when it ends. Resets the accumulation, like any change of "
            "extent.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "scale": {"type": "number", "minimum": 0.25, "maximum": 1, "description": "Must be in [0.25, 1]. 1 traces at the full viewport extent."}
  },
  "required": ["scale"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            m_viewport->overrideRenderScale(
                static_cast<float>(args.value(QStringLiteral("scale")).toDouble(1.0)));

            // Deliberately no extent here: it changes on the next frame, and
            // reading it now would report the extent being replaced. Poll
            // ql_get_status for render_width and render_height.
            QJsonObject out;
            out["render_scale"] = m_viewport->currentRenderScale();
            out["session_only"] = true;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_atmosphere";
        tool.description =
            "Configure the neural MODTRAN-surrogate atmosphere. Give any subset.\n"
            "\n"
            "preset is the coarse control -- clear, haze, fog, rain, overcast and friends, or "
            "'disabled' -- and the named weather features override on top of whichever preset is "
            "in effect: vis_km is visibility [0.5, 50], rainrt_mm_h is rain rate [0, 50], "
            "t_ground_k is ground temperature [253, 328], rh is relative humidity [0.05, 1], "
            "p_hpa is pressure [950, 1040], h2o_scale scales water vapour [0.5, 2].\n"
            "\n"
            "Enabling it needs a model pack on disk; if the scene's configuration named one it is "
            "already set. The spectral LUT rebakes lazily before the next frame, so the first "
            "frame after a change is slower.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "preset": {"type": "string",
               "enum": ["disabled", "clear", "haze", "humid", "fog", "rain", "storm", "overcast", "desert"],
               "description": "Applied first; the features below override on top."},
    "enabled": {"type": "boolean"},
    "vis_km": {"type": "number", "minimum": 0.5, "maximum": 50},
    "rainrt_mm_h": {"type": "number", "minimum": 0, "maximum": 50},
    "t_ground_k": {"type": "number", "minimum": 253, "maximum": 328},
    "rh": {"type": "number", "minimum": 0.05, "maximum": 1},
    "p_hpa": {"type": "number", "minimum": 950, "maximum": 1040},
    "h2o_scale": {"type": "number", "minimum": 0.5, "maximum": 2}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            // Preset first, through the panel's own flow -- its combo owns the
            // preset, and its onPresetChanged re-derives the config -- and only
            // then the explicit overrides on top. The other order let the
            // preset flow re-derive the config after the overrides and quietly
            // undo them.
            if (args.contains(QStringLiteral("preset"))) {
                const QString presetName = args.value(QStringLiteral("preset")).toString();
                quantiloom::AtmosphereNNConfig probe;
                if (!probe.ApplyPreset(presetName.toStdString()) &&
                    presetName != QLatin1String("disabled")) {
                    return mcp::ToolResult::Error("Not a preset: " + presetName.toStdString());
                }
                m_atmosphericPanel->setPreset(presetName);
            }

            quantiloom::AtmosphereNNConfig config =
                m_atmosphericPanel->getAtmosphericConfig();
            if (args.contains(QStringLiteral("enabled"))) {
                config.enabled = args.value(QStringLiteral("enabled")).toBool();
            }
            if (args.contains(QStringLiteral("vis_km"))) {
                config.visKm = args.value(QStringLiteral("vis_km")).toDouble();
            }
            if (args.contains(QStringLiteral("rainrt_mm_h"))) {
                config.rainrtMmH = args.value(QStringLiteral("rainrt_mm_h")).toDouble();
            }
            if (args.contains(QStringLiteral("t_ground_k"))) {
                config.tGroundK = args.value(QStringLiteral("t_ground_k")).toDouble();
            }
            if (args.contains(QStringLiteral("rh"))) {
                config.rh = args.value(QStringLiteral("rh")).toDouble();
            }
            if (args.contains(QStringLiteral("p_hpa"))) {
                config.pHPa = args.value(QStringLiteral("p_hpa")).toDouble();
            }
            if (args.contains(QStringLiteral("h2o_scale"))) {
                config.h2oScale = args.value(QStringLiteral("h2o_scale")).toDouble();
            }

            // No model-pack guard here: the renderer resolves an empty
            // directory against QUANTILOOM_ATMOS_MODELS and the executable's
            // own assets, and disables the atmosphere with a logged warning if
            // nothing is found. Refusing earlier would refuse configurations
            // that path would have served.
            pushSettingCommand(CommandId::ModifyAtmosphere, tr("Atmosphere"),
                               m_viewport->atmosphericConfig(), config,
                               [this](const quantiloom::AtmosphereNNConfig& v) {
                                   applyAtmosphere(v);
                               });

            const auto now = m_atmosphericPanel->getAtmosphericConfig();
            QJsonObject out;
            out["enabled"] = now.enabled;
            out["note"] =
                "If no atmosphere model pack is installed the renderer logs a warning and "
                "renders without one; check ql_capture_viewport if the effect matters.";
            out["preset"] = m_atmosphericPanel->preset();
            out["vis_km"] = now.visKm;
            out["rainrt_mm_h"] = now.rainrtMmH;
            out["t_ground_k"] = now.tGroundK;
            out["rh"] = now.rh;
            out["p_hpa"] = now.pHPa;
            out["h2o_scale"] = now.h2oScale;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_set_sensor";
        tool.description =
            "Configure the physical camera simulation -- the imaging chain between the radiance and "
            "the displayed pixel: optics, readout, detector noise and ADC. Give any subset; keys "
            "match the legacy [sensor] section of a scene configuration and land on the versioned "
            "camera's photon chain.\n"
            "\n"
            "This is what makes the viewport look like a camera instead of a path tracer. It "
            "applies in real time, so ql_capture_viewport view 'display' shows its effect; view "
            "'raw' never does.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "enabled": {"type": "boolean"},
    "focal_length_mm": {"type": "number", "minimum": 0.1},
    "f_number": {"type": "number", "minimum": 0.5},
    "pixel_pitch_um": {"type": "number", "minimum": 0.1},
    "psf_sigma_px": {"type": "number", "minimum": -1, "description": "Gaussian PSF width in pixels. Negative derives it from aperture and wavelength; 0 disables the blur."},
    "quantum_efficiency": {"type": "number", "minimum": 0, "maximum": 1, "description": "Flat QE applied to the first photon channel's response curve."},
    "well_capacity_e": {"type": "number", "minimum": 1},
    "integration_time_s": {"type": "number", "minimum": 0},
    "bit_depth": {"type": "integer", "minimum": 1, "maximum": 32},
    "gain": {"type": "number", "minimum": 0, "description": "Electrons per digital number."},
    "read_noise_e_rms": {"type": "number", "minimum": 0},
    "dark_current_e_s": {"type": "number", "minimum": 0},
    "enable_poisson_noise": {"type": "boolean"},
    "enable_read_noise": {"type": "boolean"},
    "enable_dark_current": {"type": "boolean"},
    "enable_fpn": {"type": "boolean"}
  }
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            quantiloom::camera::CameraConfig camera = m_sensorPanel->getCameraConfig();
            const auto setD = [&args](const char* key, double& field) {
                if (args.contains(QLatin1String(key))) {
                    field = args.value(QLatin1String(key)).toDouble();
                }
            };
            const auto setB = [&args](const char* key, bool& field) {
                if (args.contains(QLatin1String(key))) {
                    field = args.value(QLatin1String(key)).toBool();
                }
            };
            setD("focal_length_mm", camera.optics.focalLengthMm);
            setD("f_number", camera.optics.fNumber);
            setD("pixel_pitch_um", camera.optics.pixelPitchUm);
            setD("psf_sigma_px", camera.optics.psfSigmaPixelsOverride);
            if (args.contains(QStringLiteral("quantum_efficiency")) &&
                !camera.device.channels.empty()) {
                // A scalar QE rewrites the first photon channel's response as
                // a flat curve over the band it already covers.
                auto& response = camera.device.channels.front().response;
                if (response.quantumEfficiency &&
                    response.quantumEfficiency->wavelengthNm.size() >= 2) {
                    auto& curve = *response.quantumEfficiency;
                    const double value = args.value(QStringLiteral("quantum_efficiency")).toDouble();
                    std::fill(curve.value.begin(), curve.value.end(), value);
                }
            }
            setD("well_capacity_e", camera.photon.fullWellElectrons);
            setD("integration_time_s", camera.readout.exposureSeconds);
            if (args.contains(QStringLiteral("bit_depth"))) {
                const auto bits = static_cast<quantiloom::u32>(
                    args.value(QStringLiteral("bit_depth")).toInt());
                camera.readout.adcBits = bits;
                camera.readout.outputBits = bits;
            }
            setD("gain", camera.readout.electronsPerDn);
            setD("read_noise_e_rms", camera.photon.readNoiseElectronsRms);
            setD("dark_current_e_s", camera.photon.darkCurrentElectronsPerSecond);
            setB("enable_poisson_noise", camera.photon.enableShotNoise);
            setB("enable_read_noise", camera.photon.enableReadNoise);
            setB("enable_dark_current", camera.photon.enableDarkCurrent);
            camera.photon.enableDarkShotNoise = camera.photon.enableDarkCurrent;
            setB("enable_fpn", camera.photon.enableFpn);

            pushSettingCommand(CommandId::ModifyCamera, tr("Camera parameters"),
                               m_viewport->cameraConfig(), camera,
                               [this](const quantiloom::camera::CameraConfig& v) {
                                   applyCameraConfig(v);
                               });
            if (args.contains(QStringLiteral("enabled"))) {
                const bool enabled = args.value(QStringLiteral("enabled")).toBool();
                pushSettingCommand(CommandId::ModifySensor, tr("Camera simulation"),
                                   m_viewport->sensorEnabled(), enabled,
                                   [this](const bool& v) { applySensorEnabled(v); });
            }

            const auto now = m_sensorPanel->getCameraConfig();
            QJsonObject out;
            out["enabled"] = m_sensorPanel->isCameraEnabled();
            out["focal_length_mm"] = now.optics.focalLengthMm;
            out["f_number"] = now.optics.fNumber;
            out["gain"] = now.readout.electronsPerDn;
            out["integration_time_s"] = now.readout.exposureSeconds;
            out["bit_depth"] = static_cast<qint64>(now.readout.adcBits);
            out["enable_poisson_noise"] = now.photon.enableShotNoise;
            out["enable_fpn"] = now.photon.enableFpn;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_load_environment_map";
        tool.description =
            "Load an equirectangular HDR environment map (.exr or .hdr) for image-based "
            "lighting, or turn the loaded one off with enabled=false -- off stops it "
            "contributing light but keeps it resident, so turning it back on is instant.\n"
            "\n"
            "Conversion to a prefiltered cubemap happens on load, so the call takes a moment for "
            "a large map. Resets accumulation.";
        tool.description += kMcpPathPolicy;
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "path": {"type": "string", "description": "Path to an .exr or .hdr equirectangular image."},
    "enabled": {"type": "boolean", "description": "Default true. False keeps the current map but stops it lighting the scene."}
  }
})";
        tool.timeoutMs = 120000;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }

            const QString requestedPath = args.value(QStringLiteral("path")).toString();
            const bool enabled = args.value(QStringLiteral("enabled")).toBool(true);
            QString path;
            if (!requestedPath.isEmpty()) {
                QString problem;
                if (!resolveMcpPath(requestedPath, true,
                                    {QStringLiteral("exr"), QStringLiteral("hdr")}, path,
                                    problem)) {
                    return mcp::ToolResult::Error(problem.toStdString());
                }
            }
            // No path means "the map the document already names". With none,
            // enabling would switch on a map that does not exist and report
            // it as on.
            const QString map = path.isEmpty() && m_lastConfig ? m_lastConfig->environmentMap
                                                               : path;
            if (enabled && map.isEmpty()) {
                return mcp::ToolResult::Error(
                    "No environment map is loaded; give path, or pass enabled=false.");
            }

            // The enable flag rides on LightingParams; set it the way the
            // lighting panel would, then load the map the way it would.
            quantiloom::LightingParams params = *m_lightingParams;
            params.enableEnvironmentMap = enabled ? 1 : 0;
            applyLightingParams(params);
            applyEnvironmentMap(map, enabled);

            QJsonObject out;
            out["environment_map"] = m_lastConfig ? m_lastConfig->environmentMap : QString();
            out["enabled"] = enabled;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_reset_accumulation";
        tool.description =
            "Throw away the accumulated samples and start the progressive render again from zero. "
            "Every change made through the other tools does this already; call it when you want a "
            "clean count without changing anything.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.handler = [this](const quantiloom::String&) {
            onResetAccumulation();
            QJsonObject out;
            out["accumulated_samples"] =
                static_cast<qint64>(m_viewport->currentSampleCount());
            return Json(out);
        };
        add(tool);
    }

    // ========================================================================
    // Taking it back
    // ========================================================================

    {
        mcp::ToolDef tool;
        tool.name = "ql_undo";
        tool.description =
            "Undo the last change. Covers node transforms, material edits, paste and delete, "
            "and the settings panels -- lighting, atmosphere, sensor, spectral mode and "
            "wavelength -- whether they were made from here or by hand in the window. One "
            "history, shared.\n"
            "\n"
            "Camera moves and the document itself are not in the history: opening a "
            "configuration clears it, and moving the camera is not treated as an edit. Put "
            "those back by setting them again.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.handler = [this](const quantiloom::String&) {
            if (!m_undoStack->canUndo()) {
                return mcp::ToolResult::Error("Nothing to undo.");
            }
            const QString description = m_undoStack->undoText();
            m_undoStack->undo();
            updatePanelsFromScene();

            QJsonObject out;
            out["undone"] = description;
            out["can_undo_more"] = m_undoStack->canUndo();
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_redo";
        tool.description = "Redo the change ql_undo took back.";
        tool.inputSchemaJson = R"({"type":"object","properties":{}})";
        tool.handler = [this](const quantiloom::String&) {
            if (!m_undoStack->canRedo()) {
                return mcp::ToolResult::Error("Nothing to redo.");
            }
            const QString description = m_undoStack->redoText();
            m_undoStack->redo();
            updatePanelsFromScene();

            QJsonObject out;
            out["redone"] = description;
            out["can_redo_more"] = m_undoStack->canRedo();
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_select";
        tool.description =
            "Select a scene node the way a viewport click does -- the scene tree, the "
            "properties panel and the transform gizmo all follow. index -1 clears the "
            "selection. Optionally switch the gizmo's mode and coordinate space in the "
            "same call, like pressing G/R/T and Space in the viewport.";
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "index": {
      "type": "integer",
      "minimum": -1,
      "description": "Node index from ql_get_scene; -1 clears the selection."
    },
    "add": {
      "type": "boolean",
      "description": "Add to the current selection instead of replacing it (Ctrl-click)."
    },
    "gizmo_mode": {
      "type": "string",
      "enum": ["translate", "rotate", "scale"],
      "description": "Optional: also switch the transform gizmo's mode."
    },
    "space": {
      "type": "string",
      "enum": ["world", "local"],
      "description": "Optional: also switch the gizmo's coordinate space."
    }
  },
  "required": ["index"]
})";
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const auto* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }

            const QString mode = args.value(QStringLiteral("gizmo_mode")).toString();
            if (mode == QLatin1String("translate")) {
                m_transformGizmo->setMode(TransformGizmo::Mode::Translate);
            } else if (mode == QLatin1String("rotate")) {
                m_transformGizmo->setMode(TransformGizmo::Mode::Rotate);
            } else if (mode == QLatin1String("scale")) {
                m_transformGizmo->setMode(TransformGizmo::Mode::Scale);
            }
            const QString space = args.value(QStringLiteral("space")).toString();
            if (space == QLatin1String("world")) {
                m_transformGizmo->setSpace(TransformGizmo::Space::World);
            } else if (space == QLatin1String("local")) {
                m_transformGizmo->setSpace(TransformGizmo::Space::Local);
            }

            const int index = args.value(QStringLiteral("index")).toInt(-1);
            if (index < 0) {
                m_selectionManager->clearSelection();
            } else {
                if (static_cast<size_t>(index) >= scene->nodes.size()) {
                    return mcp::ToolResult::Error("index is out of range.");
                }
                m_selectionManager->select(
                    index, args.value(QStringLiteral("add")).toBool(false));
            }

            QJsonObject out;
            QJsonArray selected;
            for (int node : m_selectionManager->selectedNodes()) {
                selected.append(node);
            }
            out["selected"] = selected;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_duplicate";
        tool.description =
            "Duplicate the selected nodes the way Edit > Duplicate (Ctrl+D) does: "
            "shallow copies sharing geometry and materials with their sources, nudged "
            "sideways in the view plane (a screen-proportional offset, so the copy is "
            "visible beside the original), selected, and undoable as one step. Select "
            "first with ql_select. Returns the new node indices.";
        tool.inputSchemaJson = R"({"type": "object", "properties": {}})";
        tool.handler = [this](const quantiloom::String&) {
            if (!m_viewport->getScene()) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }
            if (!m_selectionManager->hasSelection()) {
                return mcp::ToolResult::Error("Nothing is selected; call ql_select first.");
            }
            onDuplicateNodes();
            QJsonObject out;
            QJsonArray created;
            for (int node : m_selectionManager->selectedNodes()) {
                created.append(node);  // the copies become the selection
            }
            out["created"] = created;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_delete";
        tool.description =
            "Delete the selected nodes the way Edit > Delete does: tombstoned (their "
            "indices stay reserved), removed from the render and the scene tree, "
            "undoable as one step. Refuses to empty the scene.";
        tool.inputSchemaJson = R"({"type": "object", "properties": {}})";
        tool.handler = [this](const quantiloom::String&) {
            const auto* scene = m_viewport->getScene();
            if (!scene) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }
            if (!m_selectionManager->hasSelection()) {
                return mcp::ToolResult::Error("Nothing is selected; call ql_select first.");
            }
            const int before = m_selectionManager->selectionCount();
            onDeleteNodes();
            if (m_selectionManager->hasSelection()) {
                // onDeleteNodes clears the selection when it deletes;
                // a surviving selection means the whole-scene guard refused
                return mcp::ToolResult::Error(
                    "Deletion refused: it would remove every object in the scene.");
            }
            QJsonObject out;
            out["deleted"] = before;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_save_config";
        tool.description =
            "Write the current document to a TOML config file, with everything File > "
            "Save writes: [[nodes]] transform edits, [[duplicates]] pastes, "
            "scene.removed_nodes deletions, camera, lighting, sensor. An export -- the "
            "open document keeps its own path. save_path must be absolute.";
        tool.description += kMcpPathPolicy;
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "save_path": {"type": "string", "description": "Absolute path for the .toml file."}
  },
  "required": ["save_path"]
})";
        // Overwrites the file at save_path.
        tool.destructive = true;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            if (!m_viewport->getScene()) {
                return mcp::ToolResult::Error("No scene is loaded.");
            }
            const QString requestedPath = args.value(QStringLiteral("save_path")).toString();
            if (requestedPath.isEmpty()) {
                return mcp::ToolResult::Error("save_path is required.");
            }
            QString path;
            QString problem;
            if (!resolveMcpPath(requestedPath, false, {QStringLiteral("toml")}, path, problem)) {
                return mcp::ToolResult::Error(problem.toStdString());
            }
            SceneConfig config;
            collectCurrentConfig(config);
            if (!m_configManager->exportConfig(path, config)) {
                return mcp::ToolResult::Error(
                    ("Save failed: " + m_configManager->lastError()).toStdString());
            }
            QJsonObject out;
            out["saved"] = path;
            return Json(out);
        };
        add(tool);
    }

    {
        mcp::ToolDef tool;
        tool.name = "ql_capture_composited";
        tool.description =
            "A what-you-see screenshot: the viewport's rendered frame, at the extent it is "
            "rendered at, with the grid and transform gizmo overlays composited, which "
            "ql_capture_viewport's "
            "SDK-side captures cannot show. Asynchronous -- the PNG lands at save_path a "
            "few frames after this returns; poll the file. Grid and gizmo visibility "
            "follow the current UI state (View menu, ql_select).";
        tool.description += kMcpPathPolicy;
        tool.inputSchemaJson = R"({
  "type": "object",
  "properties": {
    "save_path": {
      "type": "string",
      "description": "Where to write the PNG."
    }
  },
  "required": ["save_path"]
})";
        // Writes a PNG at save_path.
        tool.destructive = true;
        tool.handler = [this](const quantiloom::String& argumentsJson) {
            QJsonObject args;
            mcp::ToolResult error;
            if (!ParseArgs(argumentsJson, args, error)) {
                return error;
            }
            const QString requestedPath = args.value(QStringLiteral("save_path")).toString();
            if (requestedPath.isEmpty()) {
                return mcp::ToolResult::Error("save_path is required.");
            }
            QString savePath;
            QString problem;
            if (!resolveMcpPath(requestedPath, false, {QStringLiteral("png")}, savePath, problem)) {
                return mcp::ToolResult::Error(problem.toStdString());
            }
            if (!m_viewport->hasRenderer()) {
                return mcp::ToolResult::Error("The viewport is not rendering yet.");
            }
            m_viewport->requestCompositedCapture(savePath);
            m_viewport->requestUpdate();

            QJsonObject out;
            out["scheduled"] = true;
            out["save_path"] = savePath;
            out["note"] = QStringLiteral(
                "Written a few frames from now; poll the file for existence.");
            return Json(out);
        };
        add(tool);
    }

    QL_LOG_INFO("MCP: Studio registered {} tools", registered);
}
