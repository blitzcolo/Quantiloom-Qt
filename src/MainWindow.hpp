/**
 * @file MainWindow.hpp
 * @brief Main application window with Vulkan viewport and parameter panels
 *
 * @author blitzcolo
 */

#pragma once

#include "ui/UiStyle.hpp"
#include "ui/HoverReadbackState.hpp"
#include "editing/Commands.hpp"
#include "viewport/ResolutionPolicy.hpp"
// For IlluminantChoice, held by value below.
#include "panels/LightingPanel.hpp"

#include <QMainWindow>
#include <QHash>
#include <QHash>
#include <QMap>
#include <QPointer>
#include <QSet>
#include <QStringList>
#include <concepts>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <type_traits>
#include <vector>

#include <atmos/AtmosphereNNConfig.hpp>
#include <core/Types.hpp>
#include <mcp/McpServer.hpp>
#include <postprocess/CameraPipeline.hpp>
#include <postprocess/Thermography.hpp>
#include <renderer/DisplayControl.hpp>
#include <renderer/Pick.hpp>
#include <renderer/DisplayControl.hpp>
#include <renderer/PathControls.hpp>
#include <renderer/ThermalControl.hpp>

#include <optional>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

QT_BEGIN_NAMESPACE
class QActionGroup;
class QVulkanInstance;
class QComboBox;
class QDockWidget;
class QDragEnterEvent;
class QDropEvent;
class QMimeData;
class QTabWidget;
class QStatusBar;
class QProgressBar;
class QLabel;
class QAction;
class QMenu;
class QMenuBar;
class QScrollArea;
class QToolBar;
class QTimer;
QT_END_NAMESPACE

namespace quantiloom {
class ExternalRenderContext;
class Config;
struct LightingParams;
struct Material;
struct ComplexRefractiveIndex;
}

class ViewportWindow;
class PanelBase;
class PropertiesPanel;
class CameraPanel;
class SceneTreePanel;
class MaterialEditorPanel;
class LightingPanel;
class RenderSettingsPanel;
class SpectralConfigPanel;
class SpectralLibraryPanel;
class DebugVisualizationPanel;
class AtmosphericPanel;
class SensorPanel;
class DisplayMappingPanel;
class SpectralMaterialGenPanel;
class ComparisonPanel;
class ThermalPanel;
class TimelinePanel;
class HyperspectralExportDialog;
class SequenceRenderDialog;
class ConfigManager;
class ViewportFrame;
class ViewportHost;
class BusyOverlay;
class TitleBar;
class WindowChrome;
class WorkspaceManager;
class SelectionManager;
class TransformGizmo;
class UndoStack;
struct SceneConfig;
struct MaterialThermalProps;

/**
 * @class MainWindow
 * @brief Main application window with 3D viewport and parameter panels
 *
 * Layout:
 * - Center: Vulkan 3D viewport (ViewportWindow)
 * - Left: Parameter panels in tabbed dock widget
 * - Bottom: Status bar with render info
 *
 * The document this window edits is the TOML scene configuration: File ▸ Open
 * accepts a config or a bare model, and Save writes a config back. There is
 * deliberately no second "import/export configuration" pair — two entries
 * differing only in wording for the same file is what the previous menu had.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QVulkanInstance* vulkanInstance, QWidget* parent = nullptr);
    ~MainWindow() override;

    /// Open a path given on the command line, exactly as File ▸ Open would.
    void openFromCommandLine(const QString& filePath);

    /// Start the MCP server at launch, as --mcp asks. Same path as the Tools
    /// menu entry, so the menu shows it running.
    /// @param port Zero to use the configured one.
    void startMcpServerFromCommandLine(quint16 port);

protected:
    void closeEvent(QCloseEvent* event) override;
    void changeEvent(QEvent* event) override;
    /// Routes Windows' non-client messages to WindowChrome, which is what
    /// removes the system caption and answers the hit test.
    bool nativeEvent(const QByteArray& eventType, void* message, qintptr* result) override;
    /// Routes the viewport's transform keys into the same QActions the menu
    /// uses, so there is one dispatcher rather than two.
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    // File menu actions
    void onOpenScene();
    bool onSaveScene();
    bool onSaveSceneAs();
    void onExportImage();
    /// Offline cube render, in a dialog of its own.
    void onExportHyperspectralCube();
    void onExportFusionDataset();
    void onRenderSequence();
    void onDumpThermalElements();
    /// Commit one explicit device acquisition and write every enabled camera
    /// product (RAW DN, corrected signal, band measurement, apparent
    /// temperature, display) next to a chosen base name.
    void onExportCameraProducts();

    // Render menu actions
    void onStartRender();
    void onStopRender();
    /// Unpause without discarding what has accumulated.
    void onResumeRender();

    // View menu actions
    void onResetCamera();
    /// Orbit around the selection, or the whole scene when nothing is picked.
    void onFrameSelected();
    void onFrameAll();

protected:
    // Dropping a .toml opens it. Models and images are not accepted: see
    // droppedConfigPath().
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private slots:
    void onResetLayout();
    void onTakeScreenshot();

    // Help menu actions
    void onAbout();
    void onShowShortcuts();
    void onShowDebugReference();

    // Edit menu actions
    void onPreferences();
    void onSelectAll();
    void onInvertSelection();
    void onCopyNodes();
    void onPasteNodes();
    void onDuplicateNodes();
    void onDeleteNodes();

    // Status updates
    void onFrameRendered(float frameTimeMs, uint32_t sampleCount);

    // Panel signals
    void onMaterialSelected(int materialIndex);
    void onMaterialChanged(int index, const quantiloom::Material& material);
    void onLightingChanged(const quantiloom::LightingParams& params);
    void onEnvironmentMapChanged(const QString& path, bool enabled);
    void onSppChanged(uint32_t spp);
    void onSpectralModeChanged(quantiloom::SpectralMode mode);
    void onWavelengthChanged(float wavelength_nm);
    void onDebugModeChanged(quantiloom::DebugVisualizationMode mode);
    void onResetAccumulation();

    // Editing slots
    void onNodeTransformEdited(int nodeIndex, const glm::mat4& transform);
    void onMaterialWithCriChanged(int index, const quantiloom::Material& material,
                                  const quantiloom::ComplexRefractiveIndex& cri);
    void onCameraChanged();
    /// The spectral library asked to see a curve, or to assign one. Panels do
    /// not touch the SDK; these do the reconstruction and the upload.
    void onSpectralPreviewRequested(const QString& databaseId,
                                    const QString& materialName, const QString& band);
    void onSpectralMaterialAssigned(const QString& databaseId, const QString& materialName);
    void onSpectralEndmemberAdded(const QString& databaseId, const QString& materialName);
    void onSpectralEndmemberRemoved(int slot);
    void onViewportClicked(const QPointF& screenPos, Qt::KeyboardModifiers modifiers);
    void onSelectionChanged(const QSet<int>& selectedNodes);
    void onGizmoDragStarted();
    void onGizmoDragCancelled();
    void onGizmoTransformChanged(const glm::vec3& translation,
                                  const glm::quat& rotation,
                                  const glm::vec3& scale);
    void onGizmoTransformFinished();
    void onUndoRedoChanged();

    // Debug hover slot
    void onViewportHovered(int x, int y);
    /// The hover readback pump, driven by m_hoverReadTimer: submits the
    /// pending pixel request, polls the SDK's completed reads and reports
    /// what HoverReadbackState accepts as current.
    void processHoverReadback();

private:
    void setupUi();
    void setupMenus();
    void setupToolBar();
    void setupDockWidgets();
    void setupStatusBar();
    void setupConnections();
    void setupEditingSystem();
    void updatePanelsFromScene();
    /// Re-read the selected node's transform into the properties panel after
    /// the scene changed under it (undo/redo).
    void refreshSelectionPanels();
    /// After a paste, delete, or their undo: repopulate the scene tree
    /// (tombstoned nodes leave it) and drop inactive nodes from the
    /// selection. Records the topology so refreshTopologyIfChanged() can
    /// tell an undo that moved a node from one that removed it.
    void refreshAfterTopologyChange();
    void refreshTopologyIfChanged();
    /// Rebuild m_pastedNodes from the loaded document's [[duplicates]].
    /// Called from the sceneLoaded path only -- updatePanelsFromScene is
    /// also a panel-refresh helper for the MCP undo tools and must not
    /// clear session state.
    void seedPastedNodesFromDocument();
    /// Blender-style unique name for a pasted node: base.001, base.002...
    /// `taken` holds names claimed earlier in the same paste batch.
    [[nodiscard]] QString makeUniqueNodeName(const QString& base,
                                             QSet<QString>& taken) const;
    /// Where a paste lands relative to its source: a nudge along the camera's
    /// right axis, sized as a fraction of what the viewport shows at the
    /// sources' distance -- so the copy is visibly beside the original at any
    /// zoom, instead of hidden exactly inside it.
    [[nodiscard]] glm::vec3 pasteOffset(
        const std::vector<PasteNodesCommand::Spec>& specs) const;
    /// Build and run one PasteNodesCommand: names resolved, copies selected,
    /// the paste registered for [[duplicates]] persistence.
    void executePaste(const std::vector<PasteNodesCommand::Spec>& specs,
                      const QHash<QString, QString>& sourceByName);
    void retranslateUi();

    // --- single application points --------------------------------------
    // Menu entry, toolbar control and panel widget all funnel through these,
    // so a mode can never be switched by two paths that do different things.
    void applyDebugMode(quantiloom::DebugVisualizationMode mode);
    void applySpectralMode(quantiloom::SpectralMode mode);
    void applyTargetSpp(uint32_t spp);
    /// A user's request for a mode or a target, from any of the three routes:
    /// recorded in the history, then applied through the dispatcher.
    void requestSpectralMode(quantiloom::SpectralMode mode);
    void requestTargetSpp(uint32_t spp);
    void requestWavelength(float wavelength_nm);
    void requestThermalEnabled(bool enabled);
    /// [scene] vertex_colors -- "auto", "on" or "off". The Render menu, the
    /// Render panel's combo and ql_set_vertex_colors all come through
    /// request*, which records it; apply* syncs both controls and re-applies
    /// the document with the new key, because the SDK reads it at scene load.
    void applyVertexColorMode(const QString& mode);
    void requestVertexColorMode(const QString& mode);
    /// Export EXR when the target is reached: the menu entry and the panel's
    /// box both come here, and the choice is remembered across sessions.
    void applyAutoExport(bool enabled);
    void updateEditModeLabel();
    void applyGridVisible(bool visible);
    void applySunDiskVisible(bool visible);
    void applyMotionAdaptiveResolution(bool enabled);
    /// What the render extent follows: a fixed size or the viewport's. The
    /// Render menu, the panel's controls and ql_set_resolution all come
    /// through here. A changed fixed size is an edit of the document (it is
    /// what a save writes as width and height); the mode and the scale are
    /// ways of looking and are not. @p editsDocument is false for the
    /// document's own size arriving with an open.
    void applyRenderResolution(const viewport::ResolutionPolicy& policy,
                               bool editsDocument = true);
    /// Fitted to the view, or one render pixel per screen pixel with
    /// scrollbars. A viewing preference, remembered across sessions.
    void applyFitToView(bool fit);
    /// A document was opened: Fixed at its own size, whatever the viewport
    /// was doing before.
    void enterFixedResolution(const QSize& size);
    void buildResolutionMenu(QMenu* menu);
    void promptCustomResolution();
    /// Ticks and enables every control that shows the policy, from m_resolution.
    void syncResolutionUi();
    /// The true render extent and the zoom, into the panel's read-only line,
    /// and the scrollbars from the renderer's presentation.
    void refreshPresentation();
    /// Shown size over traced size; 1.0 is one traced pixel per screen pixel.
    [[nodiscard]] double displayZoom() const;
    /// Scope the scene-editing tools to the Layout workspace: grid, gizmo and
    /// the transform shortcuts exist there and nowhere else. The grid menu
    /// entry follows the workspace; the user's on/off preference survives.
    void applyWorkspaceEditingScope(const QString& workspaceId);
    void applyTheme(const QString& themeId);
    void applyWavelength(float wavelength_nm);
    void applyLightingParams(const quantiloom::LightingParams& params);
    /// The single place the virtual ground and the sky's directional model are
    /// applied: renderer and panel, and so what a load, an undo or a tool call
    /// shows. The menu, the panel and the MCP tools all enter through the
    /// edit* wrappers, which add the history entry.
    void applyGround(const quantiloom::GroundParams& ground);
    void applySkyDistribution(quantiloom::SkyDistribution distribution, float turbidity);
    void editGround(const quantiloom::GroundParams& ground);
    void editSkyDistribution(quantiloom::SkyDistribution distribution, float turbidity);
    /// The Prague sky model's dataset and inputs: a setting of its own, apart
    /// from the distribution, so the panel's group, the menu's dataset entry
    /// and ql_set_sky_distribution all land in this one dispatcher.
    void applyPragueSky(const quantiloom::PragueSkyParams& params);
    void editPragueSky(const quantiloom::PragueSkyParams& params);
    /// The single place the five path-estimation keys are applied: renderer and
    /// Render panel, and so what a load, an undo or a tool call shows. The
    /// Render ▸ Path Tracing menu, the panel's group and ql_set_path_controls
    /// all enter through requestPathControls(), which adds the history entry.
    void applyPathControls(const quantiloom::PathControls& controls);
    void requestPathControls(const quantiloom::PathControls& controls);
    void applyEnvironmentMap(const QString& path, bool enabled);
    void applyAtmosphere(const quantiloom::AtmosphereNNConfig& config);
    void applySensorEnabled(bool enabled);
    /// The two camera dispatchers, matching the panel's two change signals.
    /// Structural edits (detector, optics, readout, noise, AE/AWB) re-measure
    /// through SetCameraConfig; display-only edits (white balance, denoise,
    /// sharpen, HSV, IR tone/palette) reprocess the display over the last
    /// acquisition without advancing its history. Both are document state and
    /// undoable.
    void applyCameraConfig(const quantiloom::camera::CameraConfig& config);
    void applyCameraDisplay(const quantiloom::camera::CameraConfig& config);
    /// What the virtual camera is told about the surface. Changes what a
    /// measurement is reported as, never what is measured, so it is a reading
    /// of the render rather than an edit of the scene.
    void applyThermographyParams(bool enabled,
                                 const quantiloom::ThermographyParams& params);
    /// The three ways the thermal solve is driven. Dispatchers rather than
    /// lambdas on the panel's signals because the MCP tools drive the same
    /// state, and a tool that went straight to the renderer would leave the
    /// panel showing what the user last typed rather than what is running.
    void applyThermalEnabled(bool enabled);
    void applyThermalParams(const quantiloom::ThermalSolveParams& incoming);

    /// Point the thermal probe at whatever a click landed on, or say why it
    /// could not. Every path through it leaves the panel saying something,
    /// because a chart that silently keeps the previous element is worse than
    /// an empty one.
    void updateThermalProbe(const std::optional<quantiloom::PickResult>& hit);

    /// Preview what moving a material parameter would do. Adds the parameter
    /// to the solve's sensitivity list the first time it is asked about, which
    /// costs one re-solve; every later move of the slider costs a re-render.
    void applyThermalWhatIf(quantiloom::ThermalSensitivityParameter parameter,
                            double fraction);
    void applyThermalTime(double time_h);

    /// Move the global clock. The one route: the panel's transport, the
    /// &Timeline menu and the MCP tool all end here.
    ///
    /// Deliberately not an edit. It does not enter the undo stack and does not
    /// mark the document modified: playback would push twenty commands a
    /// second, and `time_s` is where you are looking rather than something you
    /// changed. A save still records the tick the transport is on.
    void applyTimelineTime(double time_s);
    /// Write the default [timeline] the TimelinePanel's create button
    /// advertises into the document and re-parse it, so renderer and
    /// ConfigManager hold one configuration rather than a hand-set one and a
    /// serialized one.
    void createDefaultTimeline();
    /// Serialize `config`, parse it back and hand that one document to both
    /// the ConfigManager and the renderer, as a file open would. For edits
    /// the SDK only reads when it loads a scene. A parse failure is shown
    /// under `title` and leaves everything as it was; returns whether the
    /// document was applied.
    bool reapplyDocument(const SceneConfig& config, const QString& title);
    /// Push the current TimelineInfo into the panel and the thermal readout.
    /// Called after anything that could have changed what the clock is.
    void refreshTimelineInfo();
    /// Push one material's thermal properties into the running solve, so a
    /// wetness or a thickness edit moves the viewport rather than only the
    /// file that gets saved.
    void applyThermalMaterial(const QString& name, const MaterialThermalProps& props);
    /// The thermal properties the material panel shows for a material: the
    /// document's, with a derived absorptivity filled in from the SDK.
    [[nodiscard]] MaterialThermalProps thermalPropertiesForPanel(const QString& name) const;
    [[nodiscard]] quantiloom::ThermalSolveParams currentThermalParams() const;
    /// The sky the surfaces radiate against for air at @p airTemperatureK, in
    /// the order ResolveRenderConfig decides it.
    [[nodiscard]] double derivedSkyTemperatureK(double airTemperatureK) const;
    /// The single place the display mapping -- tone operator, palette and their
    /// parameters -- is applied: renderer, Display Mapping panel and status
    /// line. Document state ([renderer] preview_*), because the PNG beside every
    /// EXR is written with it too. The panel, the View ▸ Display Mapping menu
    /// and ql_set_display_mapping all enter through requestDisplayMapping(),
    /// which adds the history entry.
    void applyDisplayMapping(const quantiloom::DisplayMappingParams& params);
    void requestDisplayMapping(const quantiloom::DisplayMappingParams& params);
    /// What Auto resolves to, and which controls apply, follow the spectral
    /// mode and the camera simulation; both dispatchers call this.
    void updateDisplayMappingContext();
    void applyCameraPose(const glm::vec3& position, const glm::vec3& target);
    void applyCameraFov(float fovYDegrees);
    void applyMaterial(int index, const quantiloom::Material& material);
    /// Bind @p source as the spectrum of material @p index, levelled by that
    /// material's emissive scale. Shows the failure or warnings itself; false
    /// means nothing was bound.
    bool bindEmissionSpectrum(int index, const std::string& source);
    /// Bind a material to a set of measured spectra, replacing whatever it had.
    ///
    /// The single point every route goes through: the panel's two buttons, the
    /// two menu entries, and the removal path all end here with the list they
    /// want. An empty list unbinds. Reconstructs each curve in the band being
    /// rendered, uploads them, unmixes the base colour into weights so the
    /// mixture varies across the surface, and applies the result through
    /// applyMaterial so it is undoable and saved.
    void applySpectralEndmembers(int materialIndex, const QString& databaseId,
                                 const QStringList& refs);
    /// The endmembers the selected material currently carries, and the
    /// database they came from. Read back off the Material rather than kept
    /// beside it, so an undo cannot leave the two disagreeing.
    [[nodiscard]] QStringList currentSpectralRefs() const;
    [[nodiscard]] QString currentSpectralDatabaseId() const;
    /// Push the selection's current bindings back into the library panel and
    /// the menu, after anything that could have changed them.
    void refreshSpectralLibraryTarget();
    void updateSpectralMenuState();
    void applyNodeTransform(int nodeIndex, const glm::mat4& transform);

    // --- MCP -------------------------------------------------------------
    // The server runs a transport thread; nothing it receives touches this
    // window until pumpMcp() runs a queued call on this thread.
    void setMcpServerRunning(bool running);
    void pumpMcp();
    /// Runs a HostDispatch tool, one at a time: its handler may run an event
    /// loop of its own, inside which a second one would otherwise start.
    void runMcpHostWork(std::function<void()> work);
    /// Defined in McpTools.cpp -- the tool catalogue is long enough to live
    /// beside itself rather than in the middle of the shell.
    void registerMcpTools();
    /// Confines a path an MCP caller chose to the directories it may use (see
    /// McpTools.cpp). `resolved` is the canonical path to read or write; false
    /// leaves the reason in `problem`. `suffixes` are the allowed extensions,
    /// lower case and without the dot.
    [[nodiscard]] bool resolveMcpPath(const QString& requested, bool mustExist,
                                      const QStringList& suffixes, QString& resolved,
                                      QString& problem) const;
    void updateMcpStatusLabel();

    void buildThemeMenu(QMenu* menu);

    /// Re-apply the shell's own theme-derived styling. The panels look after
    /// themselves through PanelBase; this is the window's share.
    void restyleUi();
    /// Invalidate the cursor version and clear any value tied to the previous
    /// scene, mode, time or pointer position.
    void resetHoverReadback();

    void buildDebugMenu(QMenu* menu, QComboBox* combo);
    void buildSpectralMenu(QMenu* menu, QComboBox* combo);
    void buildQualityMenu(QMenu* menu);
    void buildCameraMenu(QMenu* menu);
    void buildTransformMenu(QMenu* menu);

    // --- document state -------------------------------------------------
    /// Load a config or a model file, whichever the extension says it is.
    bool openPath(const QString& filePath);
    /// Write the current parameter set to @p filePath as TOML.
    bool writeConfig(const QString& filePath);
    void setCurrentDocument(const QString& filePath);
    void setSceneModified(bool modified);
    /// Record the current document as the saved state the modified flag is
    /// measured against: serializes it once, marks the undo stack clean and
    /// clears the flag.
    void markDocumentClean();
    /// The modified flag with any scheduled refresh flushed first, so a
    /// caller deciding something (Save? unsaved_changes?) never reads it
    /// mid-coalesce.
    [[nodiscard]] bool documentModified();
    /// The modified comparison serializes the whole document, and a drag
    /// fires it per slider tick; this coalesces the work to once per
    /// event-loop turn, which is enough because nothing reads the flag in
    /// between except through documentModified().
    void scheduleDocumentModifiedRefresh();
    /// Ask about unsaved work; false means the caller should abort.
    bool confirmDiscardChanges();
    void updateWindowTitle();

    // --- recent files ----------------------------------------------------
    void rememberRecentFile(const QString& filePath);
    /// What the user asked to open, held until the load reports back: only a
    /// file that actually opened belongs in the recent list.
    QString m_pendingOpenPath;
    /// The parsed document beside m_pendingOpenPath, produced by a
    /// ConfigManager of its own so that a file which fails to load never
    /// reaches the open document, its panels or its undo history.
    std::unique_ptr<SceneConfig> m_pendingDocumentConfig;
    /// The same file as the SDK parsed it, for applyConfig(); kept with the
    /// SceneConfig so the two cannot disagree about which file they describe.
    std::shared_ptr<const quantiloom::Config> m_pendingRawConfig;
    /// How the most recent load reported back through sceneLoaded, and what it
    /// said. ql_apply_config clears it before opening and reads it afterwards:
    /// a failed open leaves the previous scene loaded, so "is there a scene"
    /// cannot tell a success from a failure.
    std::optional<bool> m_lastSceneLoadSucceeded;
    QString m_lastSceneLoadMessage;
    /// Set while ql_apply_config drives an open, or ql_set_vertex_colors the
    /// reload that takes its mode. Its caller is a program
    /// waiting on the tool's answer, so a failure goes there (through the two
    /// fields above) and to the status line, not into a modal box that holds
    /// the call until somebody at the screen dismisses it.
    bool m_openFailuresGoToCaller = false;
    void rebuildRecentMenu();
    void openRecentFile(const QString& path);
    [[nodiscard]] QStringList recentFiles() const;

    // --- persistence -----------------------------------------------------
    void saveWindowState() const;
    void restoreWindowState();
    /// Initial size and minimum size, clamped to what the screen can show.
    void applyScreenAwareGeometry();

    // --- status bar ------------------------------------------------------
    /// Transient feedback: cleared automatically so a stale message cannot
    /// masquerade as the current state.
    void showStatusMessage(const QString& message, int timeoutMs = 6000);
    void updateRenderProgress();

    /// Start/Stop/Resume enablement in one place: which of the three is
    /// available is a function of one bit plus whether there is anything to
    /// resume from.
    void setRenderActionsRunning(bool running);
    /// Mark the start of a run for the ETA, which is measured rather than
    /// predicted. Called by Start, Resume, and anything that resets.
    void beginRenderTiming();
    void updateRenderEta(uint32_t sampleCount, uint32_t target);

    /// Recomputes the status bar's sample rate from m_sampleRateWindow and
    /// repaints the label. Driven both by arriving frames and by a timer,
    /// because a render that has stopped delivers no more frames to report
    /// its own stopping with.
    void refreshSampleRateLabel();
    /// Fires once when the target sample count is met.
    void onRenderReachedTarget(uint32_t sampleCount);
    void autoExportRender(uint32_t sampleCount);
    /// The path of a single dropped .toml, or empty for anything else.
    [[nodiscard]] static QString droppedConfigPath(const QMimeData* mime);
    /// Locate one of the baked NMF databases, or an empty path when the
    /// assets are not installed.
    [[nodiscard]] static std::filesystem::path spectralDatabasePath(
        const QString& databaseId, bool basisFile);
    /// World-space AABB over every live node. False when there is nothing.
    /// @p contentOnly leaves out a backdrop -- the largest few nodes when they
    /// are an order of magnitude larger than the rest, as a ground plane run
    /// out to the horizon is -- so it bounds what is looked at.
    [[nodiscard]] bool computeSceneBounds(glm::vec3& outMin, glm::vec3& outMax,
                                          bool contentOnly = false) const;
    /// Push the scene's content and full extents to the renderer, which
    /// derives the zoom limits from them.
    void updateSceneScale();
    /// The single place the projection is switched: menu, config load and any
    /// future toolbar entry all come through here.
    void applyCameraProjection(bool orthographic);

    /// The single place the illuminant is applied: panel, menu and config load
    /// all come through here. Hands a SolarLutSpec to the core, which does the
    /// reading -- this shell never decides what a spectrum file means.
    void applyIlluminant(const LightingPanel::IlluminantChoice& choice);
    /// assets/luts/astmg173.csv, or empty when it is not installed.
    [[nodiscard]] static QString resolveBundledIlluminant();

    /// Record a settings change in the undo history, applied through its own
    /// dispatcher. A no-op when the value did not actually change, so that
    /// re-emitting the same value (which panels do) leaves no entry.
    ///
    /// The dispatchers stay the single place each setting is applied: this
    /// wraps one, it does not replace it. Loading a config and reading panels
    /// back still call apply* directly and correctly leave no history.
    /// `Apply` is a separate parameter because a lambda does not deduce T
    /// through std::function.
    template <typename T, typename Apply>
    void pushSettingCommand(CommandId id, const QString& description,
                            const T& before, const T& after, Apply&& apply);

    // Vulkan instance (owned by main())
    QVulkanInstance* m_vulkanInstance = nullptr;

    // Vulkan viewport, wrapped in the frame that carries the mode strip, the
    // empty state and the non-modal progress line.
    ViewportWindow* m_viewport = nullptr;
    QWidget* m_viewportContainer = nullptr;
    ViewportHost* m_viewportHost = nullptr;
    ViewportFrame* m_viewportFrame = nullptr;

    // Workspaces: one preset dock arrangement per stage of the work.
    WorkspaceManager* m_workspaces = nullptr;
    QMenu* m_workspaceMenu = nullptr;
    QList<QAction*> m_workspaceActions;
    void setupWorkspaces();

    // One dock per panel, keyed by the panel's own id. The ten panels used to
    // be ten tabs of a single dock, so only one could ever be on screen and
    // "select a node, adjust its material, look at the result" meant cycling
    // through tabs.
    QMap<QString, QDockWidget*> m_docks;
    QDockWidget* createPanelDock(PanelBase* panel, Qt::DockWidgetArea area);

    // Parameter panels
    PropertiesPanel* m_propertiesPanel = nullptr;
    CameraPanel* m_cameraPanel = nullptr;
    SceneTreePanel* m_sceneTreePanel = nullptr;
    MaterialEditorPanel* m_materialEditorPanel = nullptr;
    LightingPanel* m_lightingPanel = nullptr;
    RenderSettingsPanel* m_renderSettingsPanel = nullptr;
    SpectralConfigPanel* m_spectralConfigPanel = nullptr;
    SpectralLibraryPanel* m_spectralLibraryPanel = nullptr;
    /// The material a spectral-library assignment would land on. Separate from
    /// the node selection: a material is picked in the scene tree or by
    /// clicking geometry, and stays picked while the library is browsed.
    int m_currentMaterialIndex = -1;
    /// The wavelength when a slider drag began; set only while one is in
    /// progress.
    std::optional<float> m_wavelengthBeforeGesture;
    /// The modeless offline-render dialogs, one of each at a time. Owned by
    /// Qt (WA_DeleteOnClose); the pointers go null when they close.
    QPointer<HyperspectralExportDialog> m_cubeDialog;
    QPointer<SequenceRenderDialog> m_sequenceDialog;
    /// The last (n,k) table the material generator uploaded and the slot it
    /// took, so applying the same curves again reuses it.
    std::unique_ptr<quantiloom::ComplexRefractiveIndex> m_lastCri;
    int m_lastCriIndex = -1;
    /// The illuminant the document is using, for export and for the panel.
    LightingPanel::IlluminantChoice m_illuminant;
    /// The choice as the document was loaded, so collectCurrentConfig() can
    /// tell an untouched illuminant from a re-picked one and preserve the
    /// document's own keys verbatim in the first case.
    LightingPanel::IlluminantChoice m_loadedIlluminant;
    /// The lighting block as loaded, for the same purpose: an untouched one
    /// is left out of the export rather than rewritten by the widgets.
    std::unique_ptr<quantiloom::LightingParams> m_loadedLighting;
    /// The document as it was last saved, serialized; the modified flag is
    /// the comparison of a fresh collectCurrentConfig() against this.
    QString m_cleanDocument;
    /// Set while a modified-refresh sits in the event queue; coalesces the
    /// whole-document comparison to one per event-loop turn.
    bool m_modifiedRefreshPending = false;
    /// The one place the modified flag is recomputed: serializes the current
    /// document and diffs it against m_cleanDocument.
    void refreshDocumentModified();
    /// Push the mode into every control that can show it -- menu checks, the
    /// toolbar combo, the panel and the viewport strip -- so a mode set by
    /// config load or by any dispatcher reads the same everywhere.
    void syncSpectralModeUi(quantiloom::SpectralMode mode);
    /// The same for the vertex-colour mode: the Render menu's check and the
    /// Render panel's combo.
    void syncVertexColorModeUi(const QString& mode);
    /// Re-read what the loaded scene offers (scene->vertexColors) into the
    /// Render panel, and enable Render ▸ Vertex Colours by the panel's rule.
    void refreshVertexColorAvailability();
    DebugVisualizationPanel* m_debugVisualizationPanel = nullptr;
    AtmosphericPanel* m_atmosphericPanel = nullptr;
    SensorPanel* m_sensorPanel = nullptr;
    DisplayMappingPanel* m_displayMappingPanel = nullptr;
    SpectralMaterialGenPanel* m_spectralMaterialGenPanel = nullptr;
    ComparisonPanel* m_comparisonPanel = nullptr;
    ThermalPanel* m_thermalPanel = nullptr;
    TimelinePanel* m_timelinePanel = nullptr;

    /// The analytic sky's humidity, which LightingParams has no room for: it
    /// carries the derived emissivity instead. Held here so a save can write
    /// what the file said and a reload can put it back.
    /// Thermal properties by material name. They are not on the Material --
    /// that header is a layout contract with no room for solver inputs -- so
    /// the shell is where they live between being read and being written.
    QHash<QString, MaterialThermalProps> m_thermalProperties;
    /// `emissive_scale` by material name, for the same reason: the Material has
    /// no field for it. Absent means the file did not say, and the core's
    /// default ("match_luminance") applies.
    QHash<QString, QString> m_emissiveScales;
    /// The document's [[models]] names: a material the core prefixed with one of
    /// them still takes the two tables above from an entry under its bare name.
    QStringList m_modelNames;
    /// The [thermal] block as the file gave it, so a config that has one
    /// survives being opened and saved. No panel edits it yet; the sequence
    /// dialog overrides the hour per frame. Held as the individual values
    /// rather than as a whole SceneConfig, which is only forward declared here.
    bool m_thermalEnabled = false;
    double m_thermalTimeH = 12.0;

    /// Where the global clock stands, in timeline seconds. Session state as
    /// far as the undo stack is concerned, document state as far as a save is:
    /// `timeline.time_s` is written from here.
    double m_timelineTimeS = 0.0;
    /// The last camera-history epoch the renderer reported. A new one means
    /// the acquisition's temporal state (auto-exposure and the like) was
    /// reset, which the status bar says aloud rather than leaving the frames
    /// to change unexplained.
    quint64 m_lastCameraHistoryEpoch = 0;
    double m_thermalStartTimeH = 0.0;
    double m_thermalTimestepS = 60.0;
    int m_thermalLayers = 10;
    QString m_thermalInitial = QStringLiteral("steady");
    double m_thermalInitialTemperatureK = 288.15;
    double m_thermalSunIrradiance = 0.0;
    double m_thermalDiffuseIrradiance = 0.0;
    int m_thermalExchangeRays = 256;
    int m_thermalExchangeTopK = 32;
    double m_thermalCheckpointStrideH = 1.0;
    QString m_thermalForcingFile;
    /// The shadow-edge correction. A panel checkbox owns it now, and this is
    /// where a document's answer is kept between the load that read it and the
    /// panel that shows it.
    bool m_thermalSunCorrection = true;
    /// The two occlusion switches, owned by checkboxes on the thermal panel in
    /// the same way: where a document's answer is kept between the load that
    /// read it and the panel that shows it.
    bool m_thermalSunOcclusion = true;
    bool m_thermalSkyOcclusion = true;
    /// Where a dump would go. Carried rather than driven: the write is an
    /// explicit menu action, because a viewport re-solves on every scrub of
    /// the hour slider and a parameter that wrote a file each time would turn
    /// dragging a slider into hundreds of writes.
    QString m_thermalDumpElements;

    /// The convection law and the two features that size the solve state.
    /// Held in the SDK's own spellings so currentThermalParams() is a copy
    /// rather than a conversion, and converted once at the config boundary.
    quantiloom::ThermalConvectionModel m_thermalConvectionModel =
        quantiloom::ThermalConvectionModel::Constant;
    double m_thermalConvectionWindA = 5.7;
    double m_thermalConvectionWindB = 3.8;
    double m_thermalConvectionFreeC = 1.52;
    double m_thermalConvectionReferenceHeightM = 2.0;
    double m_thermalConvectionStableDamping = 10.0;
    bool m_thermalLateralConduction = false;
    int m_thermalSunMemoryLags = 0;
    /// thermal.sky_temperature_k as the document states it; 0 derives it.
    double m_thermalSkyTemperatureK = 0.0;
    /// True while nobody has stated the air the surfaces exchange with -- not
    /// the document (thermal.air_temperature_k), not the user in the
    /// atmosphere panel. Then it is the atmosphere's, and follows an
    /// atmosphere edit the way reopening the document would.
    bool m_thermalAirFollowsAtmosphere = false;
    quantiloom::Vector<quantiloom::ThermalSensitivityParameter> m_thermalParameterSensitivities;

    bool m_skyClearModel = false;
    float m_skyRelativeHumidity = 50.0f;

    bool m_thermographyEnabled = false;
    quantiloom::ThermographyParams m_thermographyParams;

    // Status bar widgets
    QLabel* m_statusLabel = nullptr;
    QLabel* m_sampleRateLabel = nullptr;
    QLabel* m_etaLabel = nullptr;

    /// Lighting as it stood when a slider drag began, so the whole drag
    /// becomes one undo entry rather than one per tick. Held by pointer for
    /// the same reason m_lightingParams is: the struct is only forward
    /// declared here.
    std::unique_ptr<quantiloom::LightingParams> m_lightingBeforeGesture;
    std::optional<double> m_thermalTimeBeforeGesture;

    /// True while widgets are being driven by the shell rather than by the
    /// user, so pushSettingCommand() records nothing. Nesting-safe: a scene
    /// load runs syncPanelsFromRenderer() inside applyConfig()'s scope.
    int m_suppressHistory = 0;

    /// RAII counter for m_suppressHistory -- an early return in the middle of
    /// applyConfig() must not leave the history switched off for good.
    class HistorySuppressor {
    public:
        explicit HistorySuppressor(int& counter) : m_counter(counter) { ++m_counter; }
        ~HistorySuppressor() { --m_counter; }
        HistorySuppressor(const HistorySuppressor&) = delete;
        HistorySuppressor& operator=(const HistorySuppressor&) = delete;
    private:
        int& m_counter;
    };

    // Render-run timing. The ETA comes from measured milliseconds per
    // accumulated sample, because how long a sample takes depends on the
    // scene, the spectral mode and the window size.
    qint64 m_renderStartedAt = 0;
    uint32_t m_renderStartSamples = 0;
    double m_msPerSample = 0.0;
    float m_smoothedFrameTimeMs = 0.0f;

    /// Wall clock paired with the accumulated sample count, one entry per
    /// frame, trimmed to the last second. The rate in the status bar is the
    /// slope across the window rather than a per-frame division: samples
    /// arrive in whatever batch the SDK chose, and dividing one batch by one
    /// frame would swing with the batching instead of with the render. The
    /// lifetime average in m_msPerSample stays separate -- an ETA wants the
    /// stabler figure, a throughput readout wants the current one.
    struct SampleRatePoint {
        qint64 wallClockMs = 0;
        uint32_t samples = 0;
    };
    std::deque<SampleRatePoint> m_sampleRateWindow;
    class QTimer* m_sampleRateTimer = nullptr;
    /// Guards the completion message and the auto-export against a frame that
    /// was already in flight when the target was met.
    bool m_renderCompleteReported = false;
    QLabel* m_sampleCountLabel = nullptr;
    QLabel* m_editModeLabel = nullptr;    // Shows current transform mode
    QLabel* m_debugValueLabel = nullptr;  // Shows debug value at mouse position
    /// Ticks processHoverReadback() while a read is pending or in flight;
    /// stopped when there is nothing to wait for, so an idle cursor costs no
    /// polling.
    QTimer* m_hoverReadTimer = nullptr;
    /// Latest-wins request state for the asynchronous hover readback --
    /// see HoverReadbackState for why it is a class of its own.
    HoverReadbackState m_hoverReadback;
    QProgressBar* m_renderProgress = nullptr;
    class QTimer* m_statusTimer = nullptr;

    // Menus and actions kept as members: the Help ▸ Shortcuts page is built
    // from them, and retranslateUi() has to reach every one of them.
    QMenu* m_fileMenu = nullptr;
    QMenu* m_recentMenu = nullptr;
    QMenu* m_editMenu = nullptr;
    QMenu* m_viewMenu = nullptr;
    QMenu* m_panelsMenu = nullptr;
    QMenu* m_renderMenu = nullptr;
    QMenu* m_toolsMenu = nullptr;
    QMenu* m_helpMenu = nullptr;

    QAction* m_openAction = nullptr;
    QAction* m_saveAction = nullptr;
    QAction* m_saveAsAction = nullptr;
    QAction* m_exportImageAction = nullptr;
    QAction* m_screenshotAction = nullptr;
    QAction* m_exitAction = nullptr;
    QAction* m_undoAction = nullptr;
    QAction* m_redoAction = nullptr;
    QAction* m_selectAllAction = nullptr;
    QAction* m_invertSelectionAction = nullptr;
    QAction* m_copyAction = nullptr;
    QAction* m_pasteAction = nullptr;
    QAction* m_duplicateAction = nullptr;
    QAction* m_deleteAction = nullptr;
    QAction* m_preferencesAction = nullptr;
    QAction* m_resetCameraAction = nullptr;
    QAction* m_frameSelectedAction = nullptr;
    QAction* m_frameAllAction = nullptr;
    QAction* m_orthographicAction = nullptr;
    QAction* m_resetLayoutAction = nullptr;
    QAction* m_startRenderAction = nullptr;
    QAction* m_stopRenderAction = nullptr;
    QAction* m_resumeRenderAction = nullptr;
    QAction* m_exportCubeAction = nullptr;
    QAction* m_exportFusionAction = nullptr;
    QAction* m_renderSequenceAction = nullptr;
    QAction* m_dumpThermalElementsAction = nullptr;
    QAction* m_exportCameraProductsAction = nullptr;
    QAction* m_resetAccumulationAction = nullptr;
    QAction* m_spectralGenAction = nullptr;
    QAction* m_assignSpectrumAction = nullptr;
    QAction* m_addEndmemberAction = nullptr;
    QAction* m_removeEndmemberAction = nullptr;
    QMenu* m_lightingMenu = nullptr;
    QAction* m_envBrowseAction = nullptr;
    QAction* m_envEnabledAction = nullptr;
    QAction* m_envClearAction = nullptr;
    QMenu* m_illuminantMenu = nullptr;
    QActionGroup* m_illuminantGroup = nullptr;
    QAction* m_groundAction = nullptr;
    QMenu* m_skyDistributionMenu = nullptr;
    QActionGroup* m_skyDistributionGroup = nullptr;
    QAction* m_pragueDatasetAction = nullptr;
    QMenu* m_pathTracingMenu = nullptr;
    QMenu* m_pathDepthMenu = nullptr;
    QActionGroup* m_pathDepthGroup = nullptr;
    QMenu* m_skyEstimatorMenu = nullptr;
    QActionGroup* m_skyEstimatorGroup = nullptr;
    QAction* m_skyVisibilityAction = nullptr;
    QAction* m_skyPortalsAction = nullptr;
    QMenu* m_radianceTermsMenu = nullptr;
    QAction* m_allTermsAction = nullptr;
    QList<QAction*> m_radianceTermActions;   // one per RadianceTerm bit, in bit order
    QAction* m_cameraSimulationAction = nullptr;
    QAction* m_thermalSolveAction = nullptr;
    QAction* m_autoExportAction = nullptr;
    QAction* m_compareLoadAction = nullptr;
    QAction* m_compareAction = nullptr;
    QAction* m_shortcutsAction = nullptr;
    QAction* m_debugReferenceAction = nullptr;
    QAction* m_aboutAction = nullptr;
    QAction* m_aboutQtAction = nullptr;
    QMenu* m_displayMappingMenu = nullptr;
    QActionGroup* m_displayToneGroup = nullptr;
    QActionGroup* m_displayPaletteGroup = nullptr;
    QAction* m_showGridAction = nullptr;
    QAction* m_showSunDiskAction = nullptr;
    QAction* m_motionAdaptiveResolutionAction = nullptr;

    // Mode submenus. Each holds one exclusive action group, and each group is
    // mirrored by a toolbar combo box showing the same selection.
    QMenu* m_cameraMenu = nullptr;
    QMenu* m_transformMenu = nullptr;
    QMenu* m_debugMenu = nullptr;
    QMenu* m_spectralMenu = nullptr;

    // The &Timeline menu. Every entry is a shortcut to a public slot on
    // TimelinePanel, because the menu bar is the complete catalogue and a
    // panel is never the only route.
    QMenu* m_timelineMenu = nullptr;
    QAction* m_timelinePlayAction = nullptr;
    QAction* m_timelinePrevAction = nullptr;
    QAction* m_timelineNextAction = nullptr;
    QAction* m_timelineStartAction = nullptr;
    QAction* m_timelineEndAction = nullptr;
    QAction* m_timelineLoopAction = nullptr;
    QAction* m_timelineCreateAction = nullptr;
    QAction* m_cameraCaptureKeyAction = nullptr;
    QAction* m_cameraAddKeyAction = nullptr;
    QAction* m_cameraUpdateKeyAction = nullptr;
    QAction* m_cameraDeleteKeyAction = nullptr;
    QMenu* m_qualityMenu = nullptr;
    QMenu* m_resolutionMenu = nullptr;
    QMenu* m_followMenu = nullptr;
    /// One exclusive group over the presets, Custom and the follow scales: the
    /// tick says which of them the policy is.
    QActionGroup* m_resolutionGroup = nullptr;
    QAction* m_resolutionCustomAction = nullptr;
    QAction* m_fitToViewAction = nullptr;
    QMenu* m_themeMenu = nullptr;

    QActionGroup* m_debugGroup = nullptr;
    QActionGroup* m_spectralGroup = nullptr;
    QActionGroup* m_qualityGroup = nullptr;
    QActionGroup* m_transformModeGroup = nullptr;
    QActionGroup* m_themeGroup = nullptr;
    QMenu* m_vertexColorMenu = nullptr;
    QActionGroup* m_vertexColorGroup = nullptr;

    QHash<QString, QAction*> m_themeActions;  ///< keyed by theme id

    QHash<int, QAction*> m_debugActions;      ///< keyed by DebugVisualizationMode
    QHash<int, QAction*> m_spectralActions;   ///< keyed by SpectralMode
    QList<QMenu*> m_debugCategoryMenus;       ///< retranslated as a set

    QAction* m_translateAction = nullptr;
    QAction* m_rotateAction = nullptr;
    QAction* m_scaleAction = nullptr;
    QAction* m_localSpaceAction = nullptr;

    QList<QAction*> m_viewPresetActions;      ///< front/back/left/right/top/bottom

    // Toolbar
    QToolBar* m_mainToolBar = nullptr;
    QComboBox* m_spectralCombo = nullptr;
    QComboBox* m_debugCombo = nullptr;
    QLabel* m_spectralComboLabel = nullptr;
    QLabel* m_debugComboLabel = nullptr;

    // Configuration manager
    ConfigManager* m_configManager = nullptr;

    /// The authoritative lighting parameters. The lighting panel owns the sun
    /// and sky halves and the atmosphere panel owns the two atmospheric terms;
    /// merging them here is what stops one panel's emit from resetting the
    /// other panel's values, and gives config export something to read back.
    std::unique_ptr<quantiloom::LightingParams> m_lightingParams;
    void pushLightingParams();

    // Current scene file
    QString m_currentSceneFile;   ///< model actually loaded into the renderer
    QString m_currentConfigFile;  ///< document being edited, written by Save
    bool m_sceneModified = false;

    // Helper methods
    void applyConfig(const SceneConfig& config);
    void collectCurrentConfig(SceneConfig& config);

    /// Nodes and materials changed since the document was opened, by index.
    /// collectCurrentConfig() writes [[nodes]] and the PBR half of
    /// [[materials]] for these and no others: a scene with a thousand nodes
    /// does not want a thousand transform blocks describing where the model
    /// file already put them.
    QSet<int> m_editedNodes;
    QSet<int> m_editedMaterials;

    /// One copied node: identified by name for persistence and for pasting
    /// after a reload, by index as the in-session fast path.
    struct NodeClipboardEntry {
        QString sourceName;
        int sourceIndex = -1;
        glm::mat4 transform{1.0f};
    };
    QVector<NodeClipboardEntry> m_nodeClipboard;

    /// Pasted node index -> the source name its [[duplicates]] entry cites.
    /// Entries are never erased on delete or undo; whether one is written at
    /// save time follows the node's live active flag, so the undo history
    /// and the document can never disagree.
    QHash<int, QString> m_pastedNodes;

    /// (node count, active count) after the last topology refresh, so an
    /// undo/redo can cheaply tell whether it changed the node set.
    QPair<int, int> m_lastTopology{0, 0};

    // MCP server, when the user has started one
    std::unique_ptr<quantiloom::mcp::Server> m_mcpServer;
    QAction* m_mcpAction = nullptr;
    QLabel* m_mcpStatusLabel = nullptr;
    class QTimer* m_mcpPumpTimer = nullptr;
    /// Guards against pumping from inside a pump. The pump also stands down
    /// while the renderer is busy on its worker (isRendererBusy()): a tool run
    /// then would find no render context to work on.
    bool m_mcpPumping = false;
    /// A HostDispatch tool is running. Its handler can sit in a nested event
    /// loop for minutes, and the pump's timer keeps firing inside it, so the
    /// pump stands down for the duration rather than start a second handler
    /// inside the first.
    bool m_mcpHostWorkRunning = false;
    /// The card up while the renderer is busy; created on first use.
    BusyOverlay* m_busyOverlay = nullptr;

    // Editing system
    SelectionManager* m_selectionManager = nullptr;
    TransformGizmo* m_transformGizmo = nullptr;
    UndoStack* m_undoStack = nullptr;

    // Transform state for undo
    struct TransformState {
        int nodeIndex;
        glm::mat4 originalTransform;
    };
    std::vector<TransformState> m_transformStartStates;
    // Bumped per gizmo drag; commands stamped with it merge only within one
    // drag, so each drag stays its own undo step
    int m_transformGestureId = 0;

    // The user's grid on/off preference. What the renderer shows is this AND
    // the Layout workspace being active -- the preference survives visits to
    // the other workspaces, where the grid never draws.
    bool m_gridUserVisible = true;
    bool m_sunDiskVisible = true;

    // Whether a camera or gizmo gesture may trace at a reduced extent. Mirrors
    // the renderer's own flag so the status bar can say so without reaching
    // through a renderer that may not exist yet.
    bool m_motionAdaptiveResolution = true;

    // The shell's copy of the render resolution policy; the viewport holds the
    // same value and the panel and menu show it. Fixed at the document's
    // width and height from every open on.
    viewport::ResolutionPolicy m_resolution;
    bool m_fitToView = true;
    /// The extent last shown in the panel's line, to notice a motion-adaptive
    /// change that no resize announces.
    QSize m_tracedExtent;
    /// Taken when an open starts so a load that fails puts the previous
    /// document's resolution back.
    std::optional<viewport::ResolutionPolicy> m_resolutionBeforeOpen;

    // Last configuration seen by applyConfig(), used as the base for
    // collectCurrentConfig(). Not every field has a panel behind it -- the
    // sampling seed, the hyperspectral range, the USD path, world scale -- and
    // rebuilding the struct from panels alone silently reset all of those to
    // their defaults on export. Held by pointer to keep SceneConfig, and with
    // it the SDK headers it pulls in, out of this header.
    std::unique_ptr<SceneConfig> m_lastConfig;

    // Show what the renderer resolved from the config, rather than what this
    // repo read from it. The SDK does the reading now (ExternalRenderContext::
    // ApplyConfig), so the panels are populated from the renderer once a scene
    // reports loaded -- a widget disagreeing with the render is the bug class
    // the shared reading removes.
    void syncPanelsFromRenderer();

    uistyle::StyleBindings m_styling;

    // The window draws its own caption; see ui/chrome/WindowChrome.hpp.
    QMenuBar* m_menuBar = nullptr;
    TitleBar* m_titleBar = nullptr;
    std::unique_ptr<WindowChrome> m_chrome;
};

/// The sky's directional model and its turbidity, which undo as one setting.
struct SkyDistributionSetting {
    quantiloom::SkyDistribution distribution = quantiloom::SkyDistribution::Isotropic;
    float turbidity = 3.0f;
    bool operator==(const SkyDistributionSetting&) const = default;
};

/// GroundParams mixes a bool with floats, so comparing its bytes would compare
/// padding. Defined in MainWindow.cpp.
[[nodiscard]] bool settingsEqual(const quantiloom::GroundParams& a,
                                 const quantiloom::GroundParams& b);

/// "Nothing changed" for the two settings that hold strings or arrays, where
/// comparing bytes compares the heap pointers inside them and every re-emit of
/// an identical value used to read as a change. Defined in MainWindow.cpp.
[[nodiscard]] bool settingsEqual(const quantiloom::AtmosphereNNConfig& a,
                                 const quantiloom::AtmosphereNNConfig& b);
[[nodiscard]] bool settingsEqual(const quantiloom::camera::CameraConfig& a,
                                 const quantiloom::camera::CameraConfig& b);
[[nodiscard]] bool settingsEqual(const quantiloom::ThermalSolveParams& a,
                                 const quantiloom::ThermalSolveParams& b);

// Defined here rather than in the .cpp: McpTools.cpp instantiates it too, and
// a template used from more than one translation unit needs its definition
// visible in all of them.
template <typename T, typename Apply>
void MainWindow::pushSettingCommand(CommandId id, const QString& description,
                                    const T& before, const T& after, Apply&& apply) {
    // Loading a document and reading the renderer back both drive the panels,
    // and neither is something the user should be able to undo.
    if (m_suppressHistory) {
        return;
    }
    // The point is only to notice "nothing changed" and leave the history
    // alone. operator== where the type has one; settingsEqual() for the SDK
    // structs that hold strings or arrays; and bytewise only for what is left,
    // which has to be a plain aggregate of floats and enums for that to mean
    // anything -- the static_assert keeps a new string member from quietly
    // turning the comparison into a pointer comparison again.
    if constexpr (std::equality_comparable<T>) {
        if (before == after) {
            return;
        }
    } else if constexpr (requires { settingsEqual(before, after); }) {
        if (settingsEqual(before, after)) {
            return;
        }
    } else {
        static_assert(std::is_trivially_copyable_v<T>,
                      "compare this setting with operator== or settingsEqual()");
        if (std::memcmp(&before, &after, sizeof(T)) == 0) {
            return;
        }
    }
    // -1: these are whole-gesture snapshots already, so there is nothing left
    // to merge. Consecutive changes are genuinely separate steps.
    m_undoStack->push(std::make_unique<SettingCommand<T>>(
        id, /*gestureId=*/-1, description, before, after,
        std::function<void(const T&)>(std::forward<Apply>(apply))));
}
