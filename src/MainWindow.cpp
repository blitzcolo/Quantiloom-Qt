/**
 * @file MainWindow.cpp
 * @brief Main application window implementation
 *
 * @author blitzcolo
 */

#include "MainWindow.hpp"
#include "viewport/GpuBackend.hpp"
#include "viewport/ViewportWindow.hpp"
#include "panels/SceneTreePanel.hpp"
#include "panels/MaterialEditorPanel.hpp"
#include "panels/LightingPanel.hpp"
#include "panels/RenderSettingsPanel.hpp"
#include "panels/SpectralConfigPanel.hpp"
#include "panels/SpectralLibraryPanel.hpp"
#include "panels/DebugVisualizationPanel.hpp"
#include "panels/AtmosphericPanel.hpp"
#include "panels/SensorPanel.hpp"
#include "panels/ThermalPanel.hpp"
#include "panels/TimelinePanel.hpp"
#include "panels/DisplayMappingPanel.hpp"
#include "panels/SpectralMaterialGenPanel.hpp"
#include "panels/PropertiesPanel.hpp"
#include "panels/CameraPanel.hpp"
#include "ThermalNames.hpp"
#include "PathControlNames.hpp"
#include "AssetPaths.hpp"
#include "panels/ComparisonPanel.hpp"
#include "config/ConfigManager.hpp"
#include "editing/SelectionManager.hpp"
#include "editing/TransformGizmo.hpp"
#include "editing/UndoStack.hpp"
#include "editing/Commands.hpp"
#include "dialogs/PreferencesDialog.hpp"
#include "dialogs/HyperspectralExportDialog.hpp"
#include "dialogs/SequenceRenderDialog.hpp"
#include "dialogs/FusionExportDialog.hpp"
#include "dialogs/HelpDialog.hpp"
#include "dialogs/OfflineExport.hpp"
#include "i18n/LanguageManager.hpp"
#include "ui/BusyOverlay.hpp"
#include "ui/ModeCatalog.hpp"
#include "ui/UiStyle.hpp"
#include "ui/ViewportFrame.hpp"
#include "ui/ViewportHost.hpp"
#include "ui/theme/ThemeManager.hpp"
#include "ui/chrome/TitleBar.hpp"
#include "ui/chrome/WindowChrome.hpp"
#include "ui/WorkspaceManager.hpp"

#include <QApplication>
#include <QGuiApplication>
#include <QClipboard>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QUrl>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include <QComboBox>
#include <QKeyEvent>
#include <QToolBar>
#include <QStyle>
#include <QDockWidget>
#include <QScreen>
#include <QScrollArea>
#include <QSpinBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QTabWidget>
#include <QStatusBar>
#include <QProgressBar>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QMouseEvent>
#include <QScopedValueRollback>
#include <QTimer>
#include <QVBoxLayout>
#include <QFileInfo>
#include <QSettings>
#include <QDebug>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>

#include <core/Types.hpp>
#include <core/Config.hpp>
#include <core/Image.hpp>
#include <io/ImageIO.hpp>
#include <io/SpectralIO.hpp>
#include <renderer/ExternalRenderContext.hpp>
#include <core/Log.hpp>
#include <scene/Material.hpp>
#include <core/SpectralData.hpp>
#include <postprocess/CameraConfigIO.hpp>
#include <scene/Scene.hpp>
#include <renderer/LightingParams.hpp>
#include "SkyNames.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

namespace {

constexpr auto kRecentFilesKey = "recent_files";
constexpr auto kMcpPortKey = "mcp_port";
constexpr int  kMaxRecentFiles = 8;
constexpr auto kGeometryKey    = "window/geometry";
constexpr auto kStateVersionKey = "window/state_version";
constexpr auto kShowGridKey    = "viewport/show_grid";
constexpr auto kShowSunDiskKey = "viewport/show_sun_disk";
constexpr auto kMotionAdaptiveResolutionKey = "viewport/motion_adaptive_resolution";
constexpr auto kFitToViewKey = "viewport/fit_to_view";

/// Bumped whenever the dock inventory changes, so a layout written by an older
/// build is discarded instead of restored into a window that no longer has the
/// same docks.
constexpr int kWindowStateVersion = 1;

/// Every panel goes into a scroll area. A minimum window size only bounds the
/// window; it does nothing about a dock that is shorter than the panel inside
/// it, which is how the taller panels ended up with squashed, unreachable
/// controls at modest window heights.
QScrollArea* wrapScrollable(QWidget* panel) {
    auto* area = new QScrollArea();
    area->setWidget(panel);
    area->setWidgetResizable(true);
    area->setFrameShape(QFrame::NoFrame);
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    return area;
}

} // namespace

MainWindow::MainWindow(QVulkanInstance* vulkanInstance, QWidget* parent)
    : QMainWindow(parent)
    , m_vulkanInstance(vulkanInstance)
{
    applyScreenAwareGeometry();

    // Create configuration manager
    m_configManager = new ConfigManager(this);
    m_lightingParams = std::make_unique<quantiloom::LightingParams>(
        quantiloom::CreateDefaultLightingParams());

    // The editing objects come first: the Edit ▸ Transform actions built in
    // setupMenus() drive the gizmo directly.
    m_styling.attach(this);

    m_selectionManager = new SelectionManager(this);
    m_transformGizmo = new TransformGizmo(this);
    m_undoStack = new UndoStack(this);

    setupUi();
    setupMenus();
    setupDockWidgets();
    setupToolBar();
    setupWorkspaces();
    setupStatusBar();
    setupEditingSystem();
    setupConnections();

    // Dropping a configuration onto the window opens it.
    setAcceptDrops(true);

    // Progressive accumulation is already running when the window opens, so
    // "start" is the entry that has nothing to do yet.
    m_startRenderAction->setEnabled(false);

    retranslateUi();
    // A menu hides its entries' tooltips unless told otherwise, which left
    // every description written for them -- the debug modes included --
    // unread. Set after every menu exists, submenus too.
    for (QMenu* menu : findChildren<QMenu*>()) {
        menu->setToolTipsVisible(true);
    }
    restoreWindowState();
    m_workspaces->activateInitial();
    updateWindowTitle();

    // The grid ships on: a scene-layout viewport without a ground reference
    // is the exception, not the default. Queued if the renderer is not up yet.
    // Then settle the editing scope for whichever workspace activateInitial
    // landed on -- the preference had not been read when its signal fired.
    {
        QSettings settings;
        applyGridVisible(settings.value(kShowGridKey, true).toBool());
        applySunDiskVisible(settings.value(kShowSunDiskKey, true).toBool());
        applyMotionAdaptiveResolution(
            settings.value(kMotionAdaptiveResolutionKey, true).toBool());
        applyFitToView(settings.value(kFitToViewKey, true).toBool());
        applyWorkspaceEditingScope(m_workspaces->currentWorkspace());
    }

    // Last, and after restoreWindowState(): taking over the non-client area
    // forces a frame recalculation, so it wants the window at its final size.
    if (m_titleBar) {
        m_chrome = std::make_unique<WindowChrome>(this, m_titleBar);
        m_chrome->install();
        m_titleBar->setWindowMaximized(isMaximized());
    }

    m_viewportFrame->setRecentFiles(recentFiles());

    // Make QMainWindowLayout re-read the dock separator width from the shell
    // style sheet, which it has not done at any point above.
    //
    // That width is a style pixel metric, PM_DockWidgetSeparatorExtent, and
    // QMainWindowLayout reads it exactly once -- from its own constructor,
    // which runs inside the QMainWindow base constructor, before this body has
    // set any style sheet. The only thing that refreshes it afterwards is
    // QMainWindow::event() seeing a QEvent::StyleChange. At startup no such
    // event arrives after the sheet is in place: ThemeManager calls
    // QApplication::setStyle() from main(), before this window exists, and the
    // StyleChange that setStyleSheet() itself sends lands while the window is
    // still unpolished, so the style sheet rule does not resolve and the metric
    // falls back to the plain Fusion default.
    //
    // So the width was silently ignored for the whole first session and only
    // took effect once the user switched themes, which calls setStyle() again
    // with the window up. Every theme had this; it stayed invisible because the
    // seven that leave Accents::separator unset ask for 4px and the unstyled
    // default is close enough to pass. Print Friendly asks for 1px against a
    // white ground, where a four-pixel black band is not something you miss.
    //
    // Queued rather than sent here, because "here" is still inside the
    // constructor and the window is not polished yet -- the same condition that
    // defeated the event setStyleSheet() already sent. One shot, not bound into
    // m_styling: a theme switch re-reads the metric on its own, and rescheduling
    // this from the setter it provokes would not terminate.
    QTimer::singleShot(0, this, [this] {
        QEvent styleChange(QEvent::StyleChange);
        QApplication::sendEvent(this, &styleChange);
    });
}

MainWindow::~MainWindow() = default;

bool settingsEqual(const quantiloom::GroundParams& a, const quantiloom::GroundParams& b) {
    return a.enabled == b.enabled && a.heightAuto == b.heightAuto && a.height == b.height &&
           a.albedo == b.albedo && a.emissivity == b.emissivity &&
           a.temperatureK == b.temperatureK;
}

bool settingsEqual(const quantiloom::AtmosphereNNConfig& a,
                   const quantiloom::AtmosphereNNConfig& b) {
    return a.enabled == b.enabled && a.modelPackDir == b.modelPackDir &&
           a.preset == b.preset && a.atmosModel == b.atmosModel && a.ihaze == b.ihaze &&
           a.icld == b.icld && a.visKm == b.visKm && a.rainrtMmH == b.rainrtMmH &&
           a.tGroundK == b.tGroundK && a.rh == b.rh && a.pHPa == b.pHPa &&
           a.h2oScale == b.h2oScale && a.sunFromLighting == b.sunFromLighting &&
           a.sunZenithDeg == b.sunZenithDeg && a.sunAzimuthDeg == b.sunAzimuthDeg &&
           a.h1FromCamera == b.h1FromCamera && a.h1Km == b.h1Km &&
           a.solarScatterScale == b.solarScatterScale && a.lutASamples == b.lutASamples &&
           a.lutAzSamples == b.lutAzSamples;
}

/// Written out because ThermalSolveParams has none, and the byte-wise
/// fallback pushSettingCommand would use instead compares the innards of a
/// std::string. Also what decides whether a tool call has to rebuild the
/// trajectory: applying identical parameters would throw away every
/// checkpoint and re-solve from the start of the day.
bool settingsEqual(const quantiloom::ThermalSolveParams& a,
                   const quantiloom::ThermalSolveParams& b) {
    return a.startTime_h == b.startTime_h && a.timestep_s == b.timestep_s &&
           a.layerCount == b.layerCount && a.initial == b.initial &&
           a.initialTemperature_K == b.initialTemperature_K &&
           a.exchangeRays == b.exchangeRays && a.exchangeTopK == b.exchangeTopK &&
           a.airTemperature_K == b.airTemperature_K &&
           a.sunIrradiance_W_m2 == b.sunIrradiance_W_m2 &&
           a.diffuseIrradiance_W_m2 == b.diffuseIrradiance_W_m2 &&
           a.skyTemperature_K == b.skyTemperature_K &&
           a.relativeHumidity == b.relativeHumidity &&
           a.forcingFile == b.forcingFile &&
           a.checkpointStride_h == b.checkpointStride_h &&
           a.convectionModel == b.convectionModel &&
           a.convectionWindA_W_m2K == b.convectionWindA_W_m2K &&
           a.convectionWindB_W_s_m3K == b.convectionWindB_W_s_m3K &&
           a.convectionFreeC == b.convectionFreeC &&
           a.convectionReferenceHeight_m == b.convectionReferenceHeight_m &&
           a.convectionStableDamping == b.convectionStableDamping &&
           // The three that size the state rather than being read later. A
           // change to any of them rebuilds the timeline, so a comparison that
           // missed one would report "already applied" and leave the viewport
           // showing a field solved under the old ones.
           a.lateralConduction == b.lateralConduction &&
           a.sunMemoryLags == b.sunMemoryLags &&
           a.sunCorrection == b.sunCorrection &&
           a.sunOcclusion == b.sunOcclusion && a.skyOcclusion == b.skyOcclusion &&
           a.parameterSensitivities == b.parameterSensitivities &&
           // Not a solver input at all -- it records where a dump would go --
           // but a set that differs only here is still a different set, and
           // reporting it as identical would silently drop the path.
           a.dumpElementsFile == b.dumpElementsFile;
}

bool settingsEqual(const quantiloom::camera::CameraConfig& a,
                   const quantiloom::camera::CameraConfig& b) {
    // The SDK's own serialisation covers every field, motion keys included,
    // and grows with the struct; a field list here would not.
    return a.motion == b.motion &&
           quantiloom::CameraConfigToToml(a) == quantiloom::CameraConfigToToml(b);
}

void MainWindow::applyScreenAwareGeometry() {
    // 1280x720 as a hard minimum is a logical size, and on a small laptop at
    // 125% the logical desktop can be smaller than that -- the window would be
    // larger than the screen and its buttons unreachable. Bound both the
    // minimum and the initial size by what is actually available.
    QSize available(1280, 720);
    if (QScreen* screen = QGuiApplication::primaryScreen()) {
        available = screen->availableGeometry().size();
    }

    const QSize minimum(std::min(1024, available.width()  - 40),
                        std::min(640,  available.height() - 60));
    setMinimumSize(minimum.expandedTo(QSize(720, 480)));

    const QSize initial(std::min(1600, available.width()  - 40),
                        std::min(900,  available.height() - 60));
    resize(initial.expandedTo(minimum));
}

void MainWindow::setupUi() {
    // Create Vulkan window
    m_viewport = new ViewportWindow();
    // The window's surface and QRhi come from this instance. The device is the
    // viewport's own, chosen on first exposure by what the GPUs can do.
    viewport::attachHostInstance(m_viewport, m_vulkanInstance);

    // Wrap in QWidget container for use as central widget
    m_viewportContainer = QWidget::createWindowContainer(m_viewport);
    m_viewportContainer->setMinimumSize(320, 240);
    m_viewportContainer->setFocusPolicy(Qt::StrongFocus);
    m_viewportContainer->setMouseTracking(true);

    // The transform keys are QActions now; this filter is what lets them keep
    // working while the native render surface has focus, without the viewport
    // owning a second copy of the logic.
    m_viewport->installEventFilter(this);

    // Visible boundaries between the docked regions; without this the docks,
    // the viewport and the window background are all the same colour with a
    // one-pixel gap between them. Bound rather than set, because the colours
    // come from the palette and the palette changes with the theme.
    m_styling.bind([this] { setStyleSheet(uistyle::shellStyleSheet()); });

    // The selection box is drawn by the overlay, not by a stylesheet, so the
    // colour has to be pushed to it on every theme switch. Converted to
    // linear here because the overlay writes into an sRGB target.
    m_styling.bind([this] {
        const QColor accent = palette().color(QPalette::Highlight);
        auto toLinear = [](float c) {
            return (c <= 0.04045f) ? (c / 12.92f)
                                   : std::pow((c + 0.055f) / 1.055f, 2.4f);
        };
        m_viewport->setSelectionBoxColor(glm::vec4(
            toLinear(static_cast<float>(accent.redF())),
            toLinear(static_cast<float>(accent.greenF())),
            toLinear(static_cast<float>(accent.blueF())),
            0.85f));
    });

    // The container sits beside two scrollbars that show only while a render
    // shown 1:1 overflows the view. The wheel stays the camera's.
    m_viewportHost = new ViewportHost(m_viewportContainer, this);
    connect(m_viewportHost, &ViewportHost::scrollChanged,
            this, [this](const QPoint& offset) { m_viewport->setScrollOffset(offset); });
    // Queued: it is emitted from inside the frame loop and the swapchain
    // rebuild, and showing a scrollbar resizes the view that is rebuilding.
    connect(m_viewport, &ViewportWindow::presentationChanged,
            this, &MainWindow::refreshPresentation, Qt::QueuedConnection);

    m_viewportFrame = new ViewportFrame(m_viewportHost, this);
    connect(m_viewportFrame, &ViewportFrame::openSceneRequested,
            this, &MainWindow::onOpenScene);
    connect(m_viewportFrame, &ViewportFrame::openRecentRequested,
            this, &MainWindow::openRecentFile);

    setCentralWidget(m_viewportFrame);
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    if (watched != m_viewport || event->type() != QEvent::KeyPress) {
        return QMainWindow::eventFilter(watched, event);
    }

    auto* keyEvent = static_cast<QKeyEvent*>(event);
    if (keyEvent->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) {
        return QMainWindow::eventFilter(watched, event);
    }

    QAction* action = nullptr;
    switch (keyEvent->key()) {
        case Qt::Key_G:     action = m_translateAction;  break;
        case Qt::Key_R:     action = m_rotateAction;     break;
        case Qt::Key_T:     action = m_scaleAction;      break;
        case Qt::Key_Space: action = m_localSpaceAction; break;
        // The only pair here that Shift distinguishes rather than modifies.
        case Qt::Key_F:
            action = (keyEvent->modifiers() & Qt::ShiftModifier)
                ? m_frameAllAction : m_frameSelectedAction;
            break;
        default: break;
    }

    if (!action) {
        return QMainWindow::eventFilter(watched, event);
    }

    // Reached only when Qt's shortcut system did not already consume the key
    // (it does when a widget outside the render surface has focus), so the
    // action runs exactly once either way. trigger() flips a checkable action
    // itself, which is why the check state is not touched here.
    action->trigger();
    return true;
}

// ============================================================================
// Menus
// ============================================================================

void MainWindow::setupMenus() {
    // The menu bar lives inside a container with the title bar above it, and
    // the pair is installed as the window's menu widget. Built explicitly
    // rather than through menuBar(): that accessor creates and installs a menu
    // bar of its own, which setMenuWidget() would then have to displace, and
    // QMainWindow deletes whichever of the two it is holding.
    m_menuBar = new QMenuBar();

    auto* topArea = new QWidget(this);
    auto* topLayout = new QVBoxLayout(topArea);
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->setSpacing(0);

    if (WindowChrome::isSupported()) {
        m_titleBar = new TitleBar(topArea);
        topLayout->addWidget(m_titleBar);
        connect(m_titleBar, &TitleBar::minimiseRequested, this, &MainWindow::showMinimized);
        connect(m_titleBar, &TitleBar::maximiseRequested, this, [this]() {
            // Not toggling a flag: isMaximized() is the state Windows itself
            // reports, and a maximise triggered by Aero Snap never went
            // through this button.
            if (isMaximized()) {
                showNormal();
            } else {
                showMaximized();
            }
        });
        connect(m_titleBar, &TitleBar::closeRequested, this, &MainWindow::close);
    }
    topLayout->addWidget(m_menuBar);
    setMenuWidget(topArea);

    // --- File -----------------------------------------------------------
    m_fileMenu = m_menuBar->addMenu(QString());

    m_openAction = m_fileMenu->addAction(QString(), this, &MainWindow::onOpenScene);
    m_openAction->setShortcut(QKeySequence::Open);

    m_recentMenu = m_fileMenu->addMenu(QString());

    m_fileMenu->addSeparator();

    m_saveAction = m_fileMenu->addAction(QString(), this, [this]() { onSaveScene(); });
    m_saveAction->setShortcut(QKeySequence::Save);

    m_saveAsAction = m_fileMenu->addAction(QString(), this, [this]() { onSaveSceneAs(); });
    // Spelled out: QKeySequence::SaveAs, Quit and Preferences are empty on
    // Windows, so all three had no shortcut on the platform this ships for.
    m_saveAsAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S));

    m_fileMenu->addSeparator();

    m_exportImageAction = m_fileMenu->addAction(QString(), this, &MainWindow::onExportImage);
    // The cube the viewport cannot show. An offline render on a device of its
    // own, so it is a File action rather than anything under Render.
    m_exportFusionAction = m_fileMenu->addAction(QString(), this, &MainWindow::onExportFusionDataset);
    m_exportCubeAction = m_fileMenu->addAction(QString(), this,
                                               &MainWindow::onExportHyperspectralCube);
    // A sequence is many offline renders rather than one, and for the same
    // reason lives beside the cube rather than under Render: neither is
    // something the viewport can show.
    m_renderSequenceAction = m_fileMenu->addAction(QString(), this,
                                                   &MainWindow::onRenderSequence);
    // The temperature field under the image rather than the image: the numbers
    // the solver produced, before the per-pixel sun correction and the radiance
    // inversion the render puts on top. A File action because what it writes is
    // a file the viewport cannot show, like the two above it.
    m_dumpThermalElementsAction = m_fileMenu->addAction(
        QString(), this, &MainWindow::onDumpThermalElements);
    // The device's own products -- RAW DN, corrected signal, band measurement,
    // apparent temperature, display -- each with its units and calibration
    // metadata, beside the chosen file name. A File action because what it
    // writes is files the viewport does not show.
    m_exportCameraProductsAction = m_fileMenu->addAction(
        QString(), this, &MainWindow::onExportCameraProducts);
    m_exportImageAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_E));

    m_screenshotAction = m_fileMenu->addAction(QString(), this, &MainWindow::onTakeScreenshot);
    // Not Ctrl+Shift+S, which is Save As everywhere else.
    m_screenshotAction->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_S));

    m_fileMenu->addSeparator();

    m_exitAction = m_fileMenu->addAction(QString(), this, &QWidget::close);
    m_exitAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Q));
    m_exitAction->setMenuRole(QAction::QuitRole);

    // --- Edit -----------------------------------------------------------
    m_editMenu = m_menuBar->addMenu(QString());

    m_undoAction = m_editMenu->addAction(QString());
    m_undoAction->setShortcut(QKeySequence::Undo);
    m_undoAction->setEnabled(false);

    m_redoAction = m_editMenu->addAction(QString());
    m_redoAction->setShortcut(QKeySequence::Redo);
    m_redoAction->setEnabled(false);

    m_editMenu->addSeparator();

    // The transform vocabulary — mode, axis constraint, coordinate space —
    // was the most used part of the editor and appeared in no menu at all.
    m_transformMenu = m_editMenu->addMenu(QString());
    buildTransformMenu(m_transformMenu);

    m_editMenu->addSeparator();

    // Selection, not editing: picking objects to inspect them is useful in
    // every workspace, so unlike the transform vocabulary above these are
    // not gated by applyWorkspaceEditingScope. Ctrl+I matches both Blender
    // and Unreal for invert.
    m_selectAllAction = m_editMenu->addAction(QString(), this, &MainWindow::onSelectAll);
    m_selectAllAction->setShortcut(QKeySequence::SelectAll);

    m_invertSelectionAction = m_editMenu->addAction(QString(), this, &MainWindow::onInvertSelection);
    m_invertSelectionAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_I));

    m_editMenu->addSeparator();

    // Copy/paste of scene objects. A focused text field keeps these keys for
    // its own editing: Qt's ShortcutOverride gives the line edit first
    // refusal, so Ctrl+C in a name box copies text, not nodes. Copy is
    // harmless everywhere; paste, duplicate and delete change the scene and
    // follow the Layout workspace (applyWorkspaceEditingScope).
    m_copyAction = m_editMenu->addAction(QString(), this, &MainWindow::onCopyNodes);
    m_copyAction->setShortcut(QKeySequence::Copy);

    m_pasteAction = m_editMenu->addAction(QString(), this, &MainWindow::onPasteNodes);
    m_pasteAction->setShortcut(QKeySequence::Paste);

    // Ctrl+D, the key Unreal ships and Blender users remap to: one step
    // instead of copy-then-paste, without touching the clipboard
    m_duplicateAction = m_editMenu->addAction(QString(), this, &MainWindow::onDuplicateNodes);
    m_duplicateAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_D));

    m_deleteAction = m_editMenu->addAction(QString(), this, &MainWindow::onDeleteNodes);
    m_deleteAction->setShortcut(QKeySequence::Delete);

    m_editMenu->addSeparator();

    m_preferencesAction = m_editMenu->addAction(QString(), this, &MainWindow::onPreferences);
    m_preferencesAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Comma));
    m_preferencesAction->setMenuRole(QAction::PreferencesRole);

    // --- View -----------------------------------------------------------
    m_viewMenu = m_menuBar->addMenu(QString());

    // Panel visibility. Every dock contributes its own toggleViewAction, which
    // is two-way bound to the dock by Qt: closing a panel with its × ticks the
    // entry off, and the entry is how it comes back. The old menu had a
    // checkable "Parameter Panel" item wired to nothing at all, so a closed
    // dock could only be recovered through a side effect of the Tools menu.
    m_panelsMenu = m_viewMenu->addMenu(QString());

    m_resetLayoutAction = m_viewMenu->addAction(QString(), this, &MainWindow::onResetLayout);

    m_viewMenu->addSeparator();

    m_cameraMenu = m_viewMenu->addMenu(QString());
    buildCameraMenu(m_cameraMenu);

    m_viewMenu->addSeparator();

    // 45 debug modes used to live in a single combo box inside one panel,
    // grouped by fake "-- Geometry --" entries that had to be skipped over in
    // code when selected. They are real submenus now, exclusive, and reachable
    // without hunting for the panel that owned them.
    m_debugMenu = m_viewMenu->addMenu(QString());

    // The display mapping: the Display Mapping panel is a shortcut to this,
    // never the only route; both end in requestDisplayMapping().
    m_displayMappingMenu = m_viewMenu->addMenu(QString());
    const auto editMapping =
        [this](const std::function<void(quantiloom::DisplayMappingParams&)>& change) {
            quantiloom::DisplayMappingParams params = m_viewport->displayMapping();
            change(params);
            requestDisplayMapping(params);
        };
    m_displayToneGroup = new QActionGroup(this);
    m_displayToneGroup->setExclusive(true);
    for (const quantiloom::DisplayMapTone tone : catalog::displayMapTones()) {
        QAction* action = m_displayMappingMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(tone));
        m_displayToneGroup->addAction(action);
        connect(action, &QAction::triggered, this, [editMapping, tone]() {
            editMapping([tone](quantiloom::DisplayMappingParams& p) { p.tone = tone; });
        });
    }
    m_displayMappingMenu->addSeparator();
    m_displayPaletteGroup = new QActionGroup(this);
    m_displayPaletteGroup->setExclusive(true);
    for (const quantiloom::DisplayPalette palette : catalog::displayPalettes()) {
        QAction* action = m_displayMappingMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(palette));
        m_displayPaletteGroup->addAction(action);
        connect(action, &QAction::triggered, this, [editMapping, palette]() {
            editMapping([palette](quantiloom::DisplayMappingParams& p) { p.palette = palette; });
        });
    }
    // The ticks are read from the renderer when the menu opens rather than
    // pushed from every path that can change them.
    connect(m_displayMappingMenu, &QMenu::aboutToShow, this, [this]() {
        const quantiloom::DisplayMappingParams mapping = m_viewport->displayMapping();
        for (QAction* action : m_displayToneGroup->actions()) {
            action->setChecked(action->data().toInt() == static_cast<int>(mapping.tone));
        }
        for (QAction* action : m_displayPaletteGroup->actions()) {
            action->setChecked(action->data().toInt() == static_cast<int>(mapping.palette));
        }
    });

    m_showGridAction = m_viewMenu->addAction(QString());
    m_showGridAction->setCheckable(true);
    // Ctrl+`, the overlay-toggle corner of the keyboard; the bare letters
    // near it are taken by the transform gizmo (G/R/T, X/Y/Z).
    m_showGridAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_QuoteLeft));
    connect(m_showGridAction, &QAction::triggered,
            this, &MainWindow::applyGridVisible);

    m_showSunDiskAction = m_viewMenu->addAction(QString());
    m_showSunDiskAction->setCheckable(true);
    connect(m_showSunDiskAction, &QAction::triggered,
            this, &MainWindow::applySunDiskVisible);

    m_motionAdaptiveResolutionAction = m_viewMenu->addAction(QString());
    m_motionAdaptiveResolutionAction->setCheckable(true);
    connect(m_motionAdaptiveResolutionAction, &QAction::triggered,
            this, &MainWindow::applyMotionAdaptiveResolution);

    m_viewMenu->addSeparator();

    // The theme is also reachable from Edit ▸ Preferences. It is here too
    // because the menu bar is the complete catalogue: a setting that only
    // exists inside a dialog is a setting with no shortcut and no discovery.
    m_themeMenu = m_viewMenu->addMenu(QString());
    buildThemeMenu(m_themeMenu);

    // --- Render ---------------------------------------------------------
    m_renderMenu = m_menuBar->addMenu(QString());

    m_startRenderAction = m_renderMenu->addAction(QString(), this, &MainWindow::onStartRender);
    m_startRenderAction->setShortcut(QKeySequence(Qt::Key_F5));

    // Not Escape. Escape already means "cancel the gizmo drag / clear the
    // selection" inside the viewport, and which of the two ran depended on
    // where the focus happened to be.
    m_stopRenderAction = m_renderMenu->addAction(QString(), this, &MainWindow::onStopRender);
    m_stopRenderAction->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F5));

    // The third verb. Start has always reset first, so stopping at 900 of
    // 1024 samples and pressing it again threw away the 900 -- there was no
    // way to say "carry on from here".
    m_resumeRenderAction = m_renderMenu->addAction(QString(), this, &MainWindow::onResumeRender);
    m_resumeRenderAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_F5));
    m_resumeRenderAction->setEnabled(false);

    m_renderMenu->addSeparator();

    m_resetAccumulationAction = m_renderMenu->addAction(QString(), this,
                                                        &MainWindow::onResetAccumulation);
    m_resetAccumulationAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_R));

    m_renderMenu->addSeparator();

    m_qualityMenu = m_renderMenu->addMenu(QString());
    buildQualityMenu(m_qualityMenu);

    // What the render is made at, and how it is shown. The Render panel's
    // Resolution group is a shortcut to this, never the only route.
    m_resolutionMenu = m_renderMenu->addMenu(QString());
    buildResolutionMenu(m_resolutionMenu);

    // The spectral mode decides what the rendered numbers physically are, and
    // reaching it meant finding one panel among ten.
    m_spectralMenu = m_renderMenu->addMenu(QString());

    // [scene] vertex_colors. The Render panel's combo is a shortcut to this,
    // and both are enabled by the panel's one rule (a Minecraft export that
    // carries COLOR_0), so the menu never offers what the panel refuses.
    m_vertexColorMenu = m_renderMenu->addMenu(QString());
    m_vertexColorGroup = new QActionGroup(this);
    m_vertexColorGroup->setExclusive(true);
    for (const QString& id : catalog::vertexColorModeIds()) {
        QAction* action = m_vertexColorMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(id);
        action->setChecked(id == QLatin1String("auto"));
        m_vertexColorGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, id]() { requestVertexColorMode(id); });
    }
    m_vertexColorMenu->menuAction()->setEnabled(false);   // no scene yet

    // The five path-estimation keys. The Render panel's Path tracing group is a
    // shortcut to this, never the only route; both end in requestPathControls().
    m_pathTracingMenu = m_renderMenu->addMenu(QString());
    const auto editPath =
        [this](const std::function<void(quantiloom::PathControls&)>& change) {
            quantiloom::PathControls controls = m_viewport->pathControls();
            change(controls);
            requestPathControls(controls);
        };

    m_pathDepthMenu = m_pathTracingMenu->addMenu(QString());
    m_pathDepthGroup = new QActionGroup(this);
    m_pathDepthGroup->setExclusive(true);
    for (quantiloom::u32 depth = 0; depth <= quantiloom::kMaxPathDepthLimit; ++depth) {
        QAction* action = m_pathDepthMenu->addAction(QString::number(depth));
        action->setCheckable(true);
        action->setData(static_cast<int>(depth));
        m_pathDepthGroup->addAction(action);
        connect(action, &QAction::triggered, this, [editPath, depth]() {
            editPath([depth](quantiloom::PathControls& c) { c.maxPathDepth = depth; });
        });
    }

    m_skyEstimatorMenu = m_pathTracingMenu->addMenu(QString());
    m_skyEstimatorGroup = new QActionGroup(this);
    m_skyEstimatorGroup->setExclusive(true);
    for (const quantiloom::SkyEstimator estimator :
         {quantiloom::kSkyEstimatorResidual, quantiloom::kSkyEstimatorTraced}) {
        QAction* action = m_skyEstimatorMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(estimator));
        m_skyEstimatorGroup->addAction(action);
        connect(action, &QAction::triggered, this, [editPath, estimator]() {
            editPath([estimator](quantiloom::PathControls& c) { c.skyEstimator = estimator; });
        });
    }

    m_skyVisibilityAction = m_pathTracingMenu->addAction(QString());
    m_skyVisibilityAction->setCheckable(true);
    connect(m_skyVisibilityAction, &QAction::triggered, this, [editPath](bool on) {
        editPath([on](quantiloom::PathControls& c) { c.skyVisibility = on; });
    });
    m_skyPortalsAction = m_pathTracingMenu->addAction(QString());
    m_skyPortalsAction->setCheckable(true);
    connect(m_skyPortalsAction, &QAction::triggered, this, [editPath](bool on) {
        editPath([on](quantiloom::PathControls& c) { c.skyPortals = on; });
    });

    m_radianceTermsMenu = m_pathTracingMenu->addMenu(QString());
    m_allTermsAction = m_radianceTermsMenu->addAction(QString());
    connect(m_allTermsAction, &QAction::triggered, this, [editPath]() {
        editPath([](quantiloom::PathControls& c) { c.radianceTerms = 0; });
    });
    m_radianceTermsMenu->addSeparator();
    for (const quantiloom::u32 bit :
         {quantiloom::kRadianceTermEmission, quantiloom::kRadianceTermSun,
          quantiloom::kRadianceTermSky, quantiloom::kRadianceTermIndirect,
          quantiloom::kRadianceTermBackground, quantiloom::kRadianceTermPath,
          quantiloom::kRadianceTermOther}) {
        QAction* action = m_radianceTermsMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<uint>(bit));
        m_radianceTermActions.append(action);
        connect(action, &QAction::triggered, this, [editPath, bit](bool on) {
            editPath([bit, on](quantiloom::PathControls& c) {
                const quantiloom::u32 kept =
                    c.radianceTerms == 0 ? quantiloom::kRadianceTermAll : c.radianceTerms;
                const quantiloom::u32 next = on ? (kept | bit) : (kept & ~bit);
                // Nothing kept has no spelling (0 means every term), so the last
                // term cannot be unticked.
                if (next == 0) return;
                c.radianceTerms = next == quantiloom::kRadianceTermAll ? 0u : next;
            });
        });
    }

    // The ticks are read from the renderer when the menu opens rather than
    // pushed from every path that can change them.
    connect(m_pathTracingMenu, &QMenu::aboutToShow, this, [this]() {
        const quantiloom::PathControls controls = m_viewport->pathControls();
        for (QAction* action : m_pathDepthGroup->actions()) {
            action->setChecked(action->data().toInt() == static_cast<int>(controls.maxPathDepth));
        }
        for (QAction* action : m_skyEstimatorGroup->actions()) {
            action->setChecked(action->data().toInt() == static_cast<int>(controls.skyEstimator));
        }
        m_skyVisibilityAction->setChecked(controls.skyVisibility);
        m_skyPortalsAction->setChecked(controls.skyPortals);
        const quantiloom::u32 kept =
            controls.radianceTerms == 0 ? quantiloom::kRadianceTermAll : controls.radianceTerms;
        for (QAction* action : m_radianceTermActions) {
            action->setChecked((kept & action->data().toUInt()) != 0);
        }
        m_allTermsAction->setEnabled(controls.radianceTerms != 0);
        // RGB has no term split and no traced estimator; the values are kept.
        const bool split = m_viewport->spectralMode() != quantiloom::SpectralMode::RGB;
        m_skyEstimatorMenu->setEnabled(split);
        m_radianceTermsMenu->setEnabled(split);
    });

    // Binding a measured spectrum is a menu verb like any other. The library
    // panel's two buttons are a shortcut to these, never the only route.
    m_renderMenu->addSeparator();

    m_assignSpectrumAction = m_renderMenu->addAction(QString(), this, [this]() {
        const auto entry = m_spectralLibraryPanel->highlightedEntry();
        if (!entry.first.isEmpty()) {
            applySpectralEndmembers(m_currentMaterialIndex, entry.first, {entry.second});
        }
    });
    m_assignSpectrumAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_A));
    m_assignSpectrumAction->setEnabled(false);

    m_addEndmemberAction = m_renderMenu->addAction(QString(), this, [this]() {
        const auto entry = m_spectralLibraryPanel->highlightedEntry();
        if (!entry.first.isEmpty()) {
            onSpectralEndmemberAdded(entry.first, entry.second);
        }
    });
    m_addEndmemberAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_E));
    m_addEndmemberAction->setEnabled(false);

    m_removeEndmemberAction = m_renderMenu->addAction(QString(), this, [this]() {
        m_spectralLibraryPanel->removeSelectedEndmember();
    });
    m_removeEndmemberAction->setEnabled(false);

    // Lighting. The panel's environment-map and illuminant buttons used to be
    // the only route to either; they are shortcuts to these now.
    m_renderMenu->addSeparator();
    m_lightingMenu = m_renderMenu->addMenu(QString());
    m_envBrowseAction = m_lightingMenu->addAction(QString(), this, [this]() {
        m_lightingPanel->onBrowseEnvironmentMap();
    });
    m_envEnabledAction = m_lightingMenu->addAction(QString());
    m_envEnabledAction->setCheckable(true);
    connect(m_envEnabledAction, &QAction::triggered, this,
            [this](bool enabled) { m_lightingPanel->requestEnvironmentEnabled(enabled); });
    m_envClearAction = m_lightingMenu->addAction(QString(), this, [this]() {
        m_lightingPanel->onClearEnvironmentMap();
    });
    m_lightingMenu->addSeparator();
    m_illuminantMenu = m_lightingMenu->addMenu(QString());
    m_illuminantGroup = new QActionGroup(this);
    m_illuminantGroup->setExclusive(true);
    for (const char* kind : {"none", "equal_energy", "astm", "file"}) {
        QAction* action = m_illuminantMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(QString::fromLatin1(kind));
        m_illuminantGroup->addAction(action);
        const QString id = QString::fromLatin1(kind);
        connect(action, &QAction::triggered, this,
                [this, id]() { m_lightingPanel->requestIlluminantKind(id); });
    }
    // The virtual ground and the sky's directional model: the panel's group
    // boxes are shortcuts to these, and both routes end in the same edit.
    m_lightingMenu->addSeparator();
    m_groundAction = m_lightingMenu->addAction(QString());
    m_groundAction->setCheckable(true);
    connect(m_groundAction, &QAction::triggered, this, [this](bool enabled) {
        quantiloom::GroundParams ground = m_viewport->ground();
        ground.enabled = enabled;
        editGround(ground);
    });
    m_skyDistributionMenu = m_lightingMenu->addMenu(QString());
    m_skyDistributionGroup = new QActionGroup(this);
    m_skyDistributionGroup->setExclusive(true);
    for (const auto distribution : {quantiloom::SkyDistribution::Isotropic,
                                    quantiloom::SkyDistribution::HosekWilkie,
                                    quantiloom::SkyDistribution::Prague}) {
        QAction* action = m_skyDistributionMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(distribution));
        m_skyDistributionGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, distribution]() {
            editSkyDistribution(distribution, m_viewport->skyTurbidity());
        });
    }
    // The Prague model's one input that is not a number: the panel's Browse
    // button is a shortcut to this, through the same handler. Not gated on
    // Prague being the sky, so a dataset can be chosen before switching.
    m_skyDistributionMenu->addSeparator();
    m_pragueDatasetAction = m_skyDistributionMenu->addAction(QString(), this, [this]() {
        m_lightingPanel->browsePragueDataset();
    });
    // The ticks are read from the panel when the menu opens rather than
    // pushed from every path that can change them.
    connect(m_lightingMenu, &QMenu::aboutToShow, this, [this]() {
        m_envEnabledAction->setChecked(m_lightingPanel->environmentEnabled());
        m_envEnabledAction->setEnabled(m_lightingPanel->hasEnvironmentMap());
        m_envClearAction->setEnabled(m_lightingPanel->hasEnvironmentMap());
        m_groundAction->setChecked(m_viewport->ground().enabled);
        const int distribution = static_cast<int>(m_viewport->skyDistribution());
        for (QAction* action : m_skyDistributionGroup->actions()) {
            action->setChecked(action->data().toInt() == distribution);
        }
        const QString kind = m_lightingPanel->illuminantKind();
        for (QAction* action : m_illuminantGroup->actions()) {
            const QString actionKind = action->data().toString();
            // The entries the panel lists for this mode, and no others, under
            // the panel's labels: "None" reads differently in RGB.
            action->setVisible(m_lightingPanel->showsIlluminantKind(actionKind));
            action->setText(m_lightingPanel->illuminantKindText(actionKind));
            action->setChecked(actionKind == kind);
        }
    });

    // Switches that live on panels, catalogued here.
    m_renderMenu->addSeparator();
    m_cameraSimulationAction = m_renderMenu->addAction(QString());
    m_cameraSimulationAction->setCheckable(true);
    connect(m_cameraSimulationAction, &QAction::triggered, this, [this](bool enabled) {
        pushSettingCommand(CommandId::ModifySensor, tr("Camera simulation"),
                           m_viewport->sensorEnabled(), enabled,
                           [this](const bool& v) { applySensorEnabled(v); });
    });
    m_thermalSolveAction = m_renderMenu->addAction(QString());
    m_thermalSolveAction->setCheckable(true);
    connect(m_thermalSolveAction, &QAction::triggered, this,
            [this](bool enabled) { requestThermalEnabled(enabled); });
    m_autoExportAction = m_renderMenu->addAction(QString());
    m_autoExportAction->setCheckable(true);
    connect(m_autoExportAction, &QAction::triggered, this,
            [this](bool enabled) { applyAutoExport(enabled); });
    connect(m_renderMenu, &QMenu::aboutToShow, this, [this]() {
        m_cameraSimulationAction->setChecked(m_viewport->sensorEnabled());
        m_thermalSolveAction->setChecked(m_thermalEnabled);
        m_autoExportAction->setChecked(m_renderSettingsPanel->autoExportOnComplete());
        m_removeEndmemberAction->setEnabled(m_currentMaterialIndex >= 0 &&
                                            m_spectralLibraryPanel->canRemoveEndmember());
    });

    // --- Timeline -------------------------------------------------------
    // The menu bar is the complete catalogue: everything the transport panel
    // does has an entry here with its shortcut, and both routes end at the
    // same slot on the panel.
    m_timelineMenu = m_menuBar->addMenu(QString());
    m_timelineCreateAction = m_timelineMenu->addAction(
        QString(), this, &MainWindow::createDefaultTimeline);
    m_timelineMenu->addSeparator();

    // Not Space: the bare key already toggles the gizmo between local and
    // world space. Not Ctrl+Space either, which is the input-method switch on
    // a Chinese Windows desktop -- the shortcut never reached the window.
    // Alt+P sits with the other Alt transport keys.
    m_timelinePlayAction = m_timelineMenu->addAction(QString());
    m_timelinePlayAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_P));

    m_timelineMenu->addSeparator();

    m_timelinePrevAction = m_timelineMenu->addAction(QString());
    m_timelinePrevAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_Left));
    m_timelineNextAction = m_timelineMenu->addAction(QString());
    m_timelineNextAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_Right));
    m_timelineStartAction = m_timelineMenu->addAction(QString());
    m_timelineStartAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_Home));
    m_timelineEndAction = m_timelineMenu->addAction(QString());
    m_timelineEndAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_End));

    m_timelineMenu->addSeparator();

    m_timelineLoopAction = m_timelineMenu->addAction(QString());
    m_timelineLoopAction->setCheckable(true);
    m_timelineMenu->addSeparator();
    m_cameraCaptureKeyAction = m_timelineMenu->addAction(QString());
    m_cameraCaptureKeyAction->setShortcut(QKeySequence(Qt::ALT | Qt::Key_K));
    m_cameraAddKeyAction = m_timelineMenu->addAction(QString());
    m_cameraUpdateKeyAction = m_timelineMenu->addAction(QString());
    // Apart from the three that add or change a key: the one that destroys
    // one should not be a slip of the pointer away from Update.
    m_timelineMenu->addSeparator();
    m_cameraDeleteKeyAction = m_timelineMenu->addAction(QString());
    // Until a key is selected there is nothing to update or delete.
    m_cameraUpdateKeyAction->setEnabled(false);
    m_cameraDeleteKeyAction->setEnabled(false);

    // Nothing to drive until a document with a clock is open.
    for (QAction* action : {m_timelinePlayAction, m_timelinePrevAction, m_timelineNextAction,
                            m_timelineStartAction, m_timelineEndAction, m_timelineLoopAction}) {
        action->setEnabled(false);
    }

    // --- Tools ----------------------------------------------------------
    m_toolsMenu = m_menuBar->addMenu(QString());
    m_spectralGenAction = m_toolsMenu->addAction(QString(), this, [this]() {
        QDockWidget* dock = m_docks.value(QStringLiteral("spectralgen"), nullptr);
        if (!dock) {
            return;
        }
        // Reopen where it was left; a first use gets the floating window.
        dock->show();
        dock->raise();
        if (dock->isFloating()) {
            dock->activateWindow();
        }
    });

    // The comparison panel's two buttons, here so they are in the catalogue.
    // Each shows the panel too: the result is read there.
    const auto showComparison = [this]() {
        if (QDockWidget* dock = m_docks.value(QStringLiteral("comparison"), nullptr)) {
            dock->show();
            dock->raise();
        }
    };
    m_compareLoadAction = m_toolsMenu->addAction(QString(), this, [this, showComparison]() {
        showComparison();
        m_comparisonPanel->loadReference();
    });
    m_compareAction = m_toolsMenu->addAction(QString(), this, [this, showComparison]() {
        showComparison();
        m_comparisonPanel->compare();
    });

    m_toolsMenu->addSeparator();
    m_mcpAction = m_toolsMenu->addAction(QString());
    m_mcpAction->setCheckable(true);
    connect(m_mcpAction, &QAction::toggled, this, &MainWindow::setMcpServerRunning);

    // --- Help -----------------------------------------------------------
    m_helpMenu = m_menuBar->addMenu(QString());
    m_shortcutsAction = m_helpMenu->addAction(QString(), this, &MainWindow::onShowShortcuts);
    m_shortcutsAction->setShortcut(QKeySequence::HelpContents);
    m_debugReferenceAction = m_helpMenu->addAction(QString(), this,
                                                   &MainWindow::onShowDebugReference);
    m_helpMenu->addSeparator();
    m_aboutAction = m_helpMenu->addAction(QString(), this, &MainWindow::onAbout);
    m_aboutQtAction = m_helpMenu->addAction(QString(), qApp, &QApplication::aboutQt);
    // Explicit roles: Cocoa's text heuristic keeps "About Qt" apart from "About" only
    // when the caption ends in "Qt", which "关于 Qt(&Q)" does not, so both would merge
    // into the application menu's single About slot.
    m_aboutAction->setMenuRole(QAction::AboutRole);
    m_aboutQtAction->setMenuRole(QAction::AboutQtRole);
}

void MainWindow::buildCameraMenu(QMenu* menu) {
    m_resetCameraAction = menu->addAction(QString(), this, &MainWindow::onResetCamera);

    // The most-used viewport command in every DCC tool, and the orbit pivot
    // had no way to reach the selection at all: it stayed wherever the config
    // put it, so after panning across a scene, orbiting spun about a point
    // nowhere near what was being looked at.
    m_frameSelectedAction = menu->addAction(QString(), this, &MainWindow::onFrameSelected);
    m_frameSelectedAction->setShortcut(QKeySequence(Qt::Key_F));
    m_frameAllAction = menu->addAction(QString(), this, &MainWindow::onFrameAll);
    m_frameAllAction->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F));

    // Beside the view presets, because it is what makes them worth having:
    // a front or top view with convergence measures nothing.
    m_orthographicAction = menu->addAction(QString());
    m_orthographicAction->setCheckable(true);
    m_orthographicAction->setShortcut(QKeySequence(Qt::Key_5));
    connect(m_orthographicAction, &QAction::triggered,
            this, [this](bool orthographic) { applyCameraProjection(orthographic); });

    menu->addSeparator();

    // Direction the camera sits in relative to its target. Y is up.
    struct Preset { const char* id; glm::vec3 direction; };
    static const Preset presets[] = {
        {"front",  { 0.0f,  0.0f,  1.0f}},
        {"back",   { 0.0f,  0.0f, -1.0f}},
        {"right",  { 1.0f,  0.0f,  0.0f}},
        {"left",   {-1.0f,  0.0f,  0.0f}},
        {"top",    { 0.0f,  1.0f,  0.0f}},
        {"bottom", { 0.0f, -1.0f,  0.0f}},
    };

    m_viewPresetActions.clear();
    for (const Preset& preset : presets) {
        QAction* action = menu->addAction(QString());
        action->setData(QString::fromLatin1(preset.id));
        const glm::vec3 direction = preset.direction;
        connect(action, &QAction::triggered, this, [this, direction]() {
            m_viewport->setViewDirection(direction);
        });
        m_viewPresetActions.append(action);
    }
}

void MainWindow::buildTransformMenu(QMenu* menu) {
    m_transformModeGroup = new QActionGroup(this);
    m_transformModeGroup->setExclusive(true);

    auto addMode = [&](TransformGizmo::Mode mode, const QKeySequence& shortcut) {
        QAction* action = menu->addAction(QString());
        action->setCheckable(true);
        action->setShortcut(shortcut);
        m_transformModeGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, mode]() {
            m_transformGizmo->setMode(mode);
        });
        return action;
    };

    m_translateAction = addMode(TransformGizmo::Mode::Translate, QKeySequence(Qt::Key_G));
    m_rotateAction    = addMode(TransformGizmo::Mode::Rotate,    QKeySequence(Qt::Key_R));
    m_scaleAction     = addMode(TransformGizmo::Mode::Scale,     QKeySequence(Qt::Key_T));
    m_translateAction->setChecked(true);

    // "Constrain to X/Y/Z" used to sit here on X/Y/Z. The state it set was read
    // by nothing -- a drag is constrained by the handle it grabs, not by this
    // -- so the entries ticked and did nothing. Removed rather than left
    // lying: restoring them means building modal transforms (press G, then X,
    // then move the mouse), which is a feature, not a reconnection.

    menu->addSeparator();

    m_localSpaceAction = menu->addAction(QString());
    m_localSpaceAction->setCheckable(true);
    m_localSpaceAction->setShortcut(QKeySequence(Qt::Key_Space));
    connect(m_localSpaceAction, &QAction::triggered, this, [this](bool local) {
        m_transformGizmo->setSpace(local ? TransformGizmo::Space::Local
                                         : TransformGizmo::Space::World);
    });
}

void MainWindow::buildQualityMenu(QMenu* menu) {
    m_qualityGroup = new QActionGroup(this);
    m_qualityGroup->setExclusive(true);

    for (const catalog::QualityPreset& preset : catalog::qualityPresets()) {
        if (preset.spp == 0) menu->addSeparator();
        QAction* action = menu->addAction(QString());
        action->setCheckable(true);
        action->setData(preset.spp);
        m_qualityGroup->addAction(action);
        const uint32_t spp = preset.spp;
        connect(action, &QAction::triggered, this, [this, spp]() { requestTargetSpp(spp); });
    }
}

void MainWindow::buildSpectralMenu(QMenu* menu, QComboBox* combo) {
    m_spectralGroup = new QActionGroup(this);
    m_spectralGroup->setExclusive(true);

    for (quantiloom::SpectralMode mode : catalog::spectralModes()) {
        QAction* action = menu->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(mode));
        m_spectralGroup->addAction(action);
        m_spectralActions.insert(static_cast<int>(mode), action);
        connect(action, &QAction::triggered, this, [this, mode]() { requestSpectralMode(mode); });

        combo->addItem(QString(), static_cast<int>(mode));
    }
    // A document can be in a mode the list leaves out (multispectral, which
    // the viewport cannot show). Then nothing is ticked and the combo says so,
    // rather than both claiming the previous mode.
    m_spectralGroup->setExclusionPolicy(QActionGroup::ExclusionPolicy::ExclusiveOptional);

    connect(combo, &QComboBox::currentIndexChanged, this, [this, combo](int index) {
        if (index < 0) return;
        requestSpectralMode(static_cast<quantiloom::SpectralMode>(combo->itemData(index).toInt()));
    });

    m_spectralActions.value(static_cast<int>(quantiloom::SpectralMode::RGB))->setChecked(true);
}

void MainWindow::buildDebugMenu(QMenu* menu, QComboBox* combo) {
    m_debugGroup = new QActionGroup(this);
    m_debugGroup->setExclusive(true);

    auto addMode = [&](QMenu* target, quantiloom::DebugVisualizationMode mode) {
        QAction* action = target->addAction(QString());
        action->setCheckable(true);
        action->setData(static_cast<int>(mode));
        m_debugGroup->addAction(action);
        m_debugActions.insert(static_cast<int>(mode), action);
        connect(action, &QAction::triggered, this, [this, mode]() { applyDebugMode(mode); });
        combo->addItem(QString(), static_cast<int>(mode));
    };

    addMode(menu, quantiloom::DebugVisualizationMode::None);
    menu->addSeparator();

    m_debugCategoryMenus.clear();
    for (catalog::DebugCategory category : catalog::debugCategories()) {
        QMenu* categoryMenu = menu->addMenu(QString());
        categoryMenu->setProperty("debugCategory", static_cast<int>(category));
        m_debugCategoryMenus.append(categoryMenu);
        combo->insertSeparator(combo->count());
        for (quantiloom::DebugVisualizationMode mode : catalog::debugModesIn(category)) {
            addMode(categoryMenu, mode);
        }
    }

    connect(combo, &QComboBox::currentIndexChanged, this, [this, combo](int index) {
        if (index < 0) return;
        const QVariant itemData = combo->itemData(index);
        if (!itemData.isValid()) return;   // separator
        applyDebugMode(static_cast<quantiloom::DebugVisualizationMode>(itemData.toInt()));
    });

    m_debugActions.value(static_cast<int>(quantiloom::DebugVisualizationMode::None))
        ->setChecked(true);
}

// ============================================================================
// Toolbar
// ============================================================================

void MainWindow::setupToolBar() {
    m_mainToolBar = addToolBar(QString());
    m_mainToolBar->setObjectName(QStringLiteral("toolbar_main"));
    m_mainToolBar->setMovable(true);
    // Icon-only, but a QToolButton falls back to the action's text when the
    // action has no icon -- which is how the transform buttons read as G/R/T
    // without inventing glyphs for them. The icons that are used come from the
    // active style, so they stay legible under both light and dark themes
    // instead of being one fixed bitmap set.
    m_mainToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);

    // Bound rather than set: the themes switch between styles, and an icon
    // taken from the style at startup stayed the old style's after a switch.
    m_styling.bind([this] {
        QStyle* s = style();
        m_openAction->setIcon(s->standardIcon(QStyle::SP_DialogOpenButton));
        m_saveAction->setIcon(s->standardIcon(QStyle::SP_DialogSaveButton));
        m_undoAction->setIcon(s->standardIcon(QStyle::SP_ArrowBack));
        m_redoAction->setIcon(s->standardIcon(QStyle::SP_ArrowForward));
        m_startRenderAction->setIcon(s->standardIcon(QStyle::SP_MediaPlay));
        // Pause, not stop: the samples are kept and Resume carries on.
        m_stopRenderAction->setIcon(s->standardIcon(QStyle::SP_MediaPause));
        m_resumeRenderAction->setIcon(s->standardIcon(QStyle::SP_MediaSeekForward));
        m_resetAccumulationAction->setIcon(s->standardIcon(QStyle::SP_BrowserReload));
        m_screenshotAction->setIcon(s->standardIcon(QStyle::SP_DialogSaveAllButton));
    });

    // The gap around each caption is layout, not text: it used to be spaces
    // inside the translatable string, which a translator had to preserve.
    m_spectralComboLabel = new QLabel(this);
    m_spectralComboLabel->setContentsMargins(6, 0, 4, 0);
    m_spectralCombo = new QComboBox(this);
    m_spectralCombo->setMinimumContentsLength(10);
    m_spectralCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_mainToolBar->addWidget(m_spectralComboLabel);
    m_mainToolBar->addWidget(m_spectralCombo);

    m_debugComboLabel = new QLabel(this);
    m_debugComboLabel->setContentsMargins(6, 0, 4, 0);
    m_debugCombo = new QComboBox(this);
    m_debugCombo->setMinimumContentsLength(12);
    m_debugCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_mainToolBar->addWidget(m_debugComboLabel);
    m_mainToolBar->addWidget(m_debugCombo);

    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_openAction);
    m_mainToolBar->addAction(m_saveAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_undoAction);
    m_mainToolBar->addAction(m_redoAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_translateAction);
    m_mainToolBar->addAction(m_rotateAction);
    m_mainToolBar->addAction(m_scaleAction);
    m_mainToolBar->addAction(m_localSpaceAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_startRenderAction);
    m_mainToolBar->addAction(m_resumeRenderAction);
    m_mainToolBar->addAction(m_stopRenderAction);
    m_mainToolBar->addAction(m_resetAccumulationAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_screenshotAction);

    // The submenus are filled here so that each mode is registered once, into
    // the menu action group and the combo box together.
    buildSpectralMenu(m_spectralMenu, m_spectralCombo);
    buildDebugMenu(m_debugMenu, m_debugCombo);

    m_panelsMenu->addSeparator();
    m_panelsMenu->addAction(m_mainToolBar->toggleViewAction());
}

// ============================================================================
// Single application points for the shared modes
// ============================================================================

void MainWindow::applyDebugMode(quantiloom::DebugVisualizationMode mode) {
    m_viewport->setDebugMode(mode);

    if (QAction* action = m_debugActions.value(static_cast<int>(mode), nullptr)) {
        action->setChecked(true);
    }
    if (m_debugCombo) {
        const QSignalBlocker blocker(m_debugCombo);
        m_debugCombo->setCurrentIndex(m_debugCombo->findData(static_cast<int>(mode)));
    }
    m_debugVisualizationPanel->setDebugMode(mode);
    m_viewportFrame->setDebugMode(mode);

    showStatusMessage(tr("Debug mode: %1").arg(catalog::debugModeName(mode)));
}

void MainWindow::applySpectralMode(quantiloom::SpectralMode mode) {
    // The illuminant notices are about this: a quantitative mode with no
    // spectrum renders black, ASTM G-173 must keep its absolute scale in one
    // and lose it in another, and a spectrum that stops at 4000 nm says nothing
    // about the thermal bands. The panel works all three out from the mode.
    if (m_lightingPanel) {
        m_lightingPanel->setSpectralMode(mode);
    }
    m_viewport->setSpectralMode(mode);

    // After the mode is in force, not before: re-picking loads the spectrum
    // again, and the core writes its coverage diagnostic against whatever mode
    // is current when it does. Deliberately here rather than inside the panel's
    // setter -- this is the *user* switching mode, which may move the setting,
    // and applyConfig's call to the same setter must not.
    if (m_lightingPanel) {
        m_lightingPanel->repickForSpectralMode();
    }

    syncSpectralModeUi(mode);

    setSceneModified(true);
    showStatusMessage(tr("Spectral mode: %1").arg(catalog::spectralModeName(mode)));
}

void MainWindow::requestSpectralMode(quantiloom::SpectralMode mode) {
    // The menu, the toolbar combo and the panel all come through here, so a
    // mode change is undoable whichever of them made it. It used to be from
    // the panel only.
    pushSettingCommand(CommandId::ModifySpectralMode, tr("Spectral mode"),
                       m_viewport->spectralMode(), mode,
                       [this](const quantiloom::SpectralMode& v) { applySpectralMode(v); });
}

void MainWindow::requestTargetSpp(uint32_t spp) {
    pushSettingCommand(CommandId::ModifyTargetSamples, tr("Target samples"),
                       m_viewport->targetSPP(), spp,
                       [this](const uint32_t& v) { applyTargetSpp(v); });
}

void MainWindow::requestWavelength(float wavelength_nm) {
    // Recorded like the mode and the sample target above, so the panel and
    // ql_set_spectral share one undoable route.
    pushSettingCommand(CommandId::ModifyWavelength, tr("Wavelength"),
                       m_viewport->wavelength(), wavelength_nm,
                       [this](const float& v) { applyWavelength(v); });
}

void MainWindow::requestVertexColorMode(const QString& mode) {
    // Refused where the panel would be disabled, so no route can set what
    // the panel and the menu do not offer. Undo replays apply* directly.
    if (!m_renderSettingsPanel->vertexColorsSelectable()) return;
    pushSettingCommand(CommandId::ModifyVertexColors, tr("Vertex colours"),
                       m_renderSettingsPanel->vertexColorMode(), mode,
                       [this](const QString& v) { applyVertexColorMode(v); });
}

void MainWindow::applyVertexColorMode(const QString& mode) {
    syncVertexColorModeUi(mode);
    if (!m_viewport->getScene()) return;

    // The SDK reads the key when it loads a scene, so the document is
    // re-applied with it rather than a renderer setter being called. The
    // sceneLoaded that follows refreshes the panel's hint from what the SDK
    // resolved.
    SceneConfig config;
    collectCurrentConfig(config);
    config.vertexColors = mode;
    if (!reapplyDocument(config, tr("Vertex colours"))) return;

    setSceneModified(true);
    showStatusMessage(tr("Vertex colours: %1").arg(catalog::vertexColorModeLabel(mode)));
}

void MainWindow::syncVertexColorModeUi(const QString& mode) {
    for (QAction* action : m_vertexColorGroup->actions()) {
        action->setChecked(action->data().toString() == mode);
    }
    m_renderSettingsPanel->setVertexColorMode(mode);
}

void MainWindow::refreshVertexColorAvailability() {
    const quantiloom::Scene* scene = m_viewport->getScene();
    m_renderSettingsPanel->setVertexColorState(scene ? &scene->vertexColors : nullptr);
    m_vertexColorMenu->menuAction()->setEnabled(m_renderSettingsPanel->vertexColorsSelectable());
}

void MainWindow::syncSpectralModeUi(quantiloom::SpectralMode mode) {
    if (QAction* action = m_spectralActions.value(static_cast<int>(mode), nullptr)) {
        action->setChecked(true);
    } else if (m_spectralGroup && m_spectralGroup->checkedAction()) {
        m_spectralGroup->checkedAction()->setChecked(false);
    }
    if (m_spectralCombo) {
        const QSignalBlocker blocker(m_spectralCombo);
        m_spectralCombo->setCurrentIndex(m_spectralCombo->findData(static_cast<int>(mode)));
    }
    m_spectralConfigPanel->setSpectralMode(mode);
    m_viewportFrame->setSpectralMode(mode);
    m_renderSettingsPanel->setPathSplitAvailable(mode != quantiloom::SpectralMode::RGB);
    updateDisplayMappingContext();
}

void MainWindow::applyTargetSpp(uint32_t spp) {
    m_viewport->setSPP(spp);
    m_renderSettingsPanel->setTargetSPP(spp);

    if (m_qualityGroup) {
        for (QAction* action : m_qualityGroup->actions()) {
            action->setChecked(action->data().toUInt() == spp);
        }
    }

    setSceneModified(true);
    updateRenderProgress();

    // Raising the target restarts the render loop from the samples already
    // accumulated (setSPP does not reset), so this is the start of a new run
    // as far as the completion message and the ETA are concerned. Without
    // this, a render that reported "complete" at 16 reached 64 in silence.
    const uint32_t current = m_viewport->currentSampleCount();
    if (spp == 0 || current < spp) {
        beginRenderTiming();
        setRenderActionsRunning(!m_viewport->isRenderPaused());
    }

    if (spp == 0)
        showStatusMessage(tr("Target samples: infinite"));
    else
        showStatusMessage(tr("Target samples: %1").arg(spp));
}

void MainWindow::applyWavelength(float wavelength_nm) {
    m_viewport->setWavelength(wavelength_nm);
    m_spectralConfigPanel->setWavelength(wavelength_nm);

    setSceneModified(true);
    showStatusMessage(tr("Wavelength: %1 nm").arg(wavelength_nm, 0, 'g', 6));
}

void MainWindow::applyLightingParams(const quantiloom::LightingParams& params) {
    // Takes the whole struct, for a caller that has one -- the panels do not.
    // They each own half of it and edit their half in place, which is what
    // pushLightingParams() is for; this is the entry point for anything that
    // arrives with the finished article.
    if (&params != m_lightingParams.get()) {
        *m_lightingParams = params;
    }
    pushLightingParams();

    // Both halves of the struct are shown back, since the caller was neither
    // panel. The lighting panel is not written back from pushLightingParams()
    // because that path *is* the lighting panel: its azimuth and elevation come
    // back out of the direction vector through asin and atan2, and rounding
    // that to the slider's integer degrees mid-drag would fight the drag.
    m_lightingPanel->setLightingParams(*m_lightingParams);
    m_atmosphericPanel->setAnalyticSky(m_skyClearModel,
                                       m_lightingParams->atmosphereTemperature_K,
                                       m_skyRelativeHumidity);
}

void MainWindow::applyGround(const quantiloom::GroundParams& ground) {
    m_viewport->setGround(ground);
    m_lightingPanel->setGround(ground);
    setSceneModified(true);
    showStatusMessage(ground.enabled ? tr("Virtual ground on") : tr("Virtual ground off"));
}

void MainWindow::applySkyDistribution(quantiloom::SkyDistribution distribution,
                                      float turbidity) {
    m_viewport->setSkyDistribution(distribution, turbidity);
    m_lightingPanel->setSkyDistribution(distribution, turbidity);
    setSceneModified(true);
    switch (distribution) {
    case quantiloom::SkyDistribution::HosekWilkie:
        showStatusMessage(tr("Sky distribution: Hosek-Wilkie"));
        break;
    case quantiloom::SkyDistribution::Prague:
        showStatusMessage(tr("Sky distribution: Prague (2021)"));
        break;
    default:
        showStatusMessage(tr("Sky distribution: isotropic"));
        break;
    }
}

void MainWindow::applyPragueSky(const quantiloom::PragueSkyParams& params) {
    m_viewport->setPragueSky(params);
    m_lightingPanel->setPragueSky(params);
    setSceneModified(true);
    const QString dataset = params.datasetPath.empty()
                                ? tr("default dataset")
                                : QFileInfo(QString::fromStdString(params.datasetPath)).fileName();
    showStatusMessage(tr("Prague sky: %1, visibility %2 km")
                          .arg(dataset)
                          .arg(static_cast<double>(params.visibilityKm), 0, 'g', 4));
}

void MainWindow::editGround(const quantiloom::GroundParams& ground) {
    pushSettingCommand(CommandId::ModifyGround, tr("Virtual ground"),
                       m_viewport->ground(), ground,
                       [this](const quantiloom::GroundParams& v) { applyGround(v); });
}

void MainWindow::editSkyDistribution(quantiloom::SkyDistribution distribution,
                                     float turbidity) {
    pushSettingCommand(CommandId::ModifySkyDistribution, tr("Sky distribution"),
                       SkyDistributionSetting{m_viewport->skyDistribution(),
                                              m_viewport->skyTurbidity()},
                       SkyDistributionSetting{distribution, turbidity},
                       [this](const SkyDistributionSetting& v) {
                           applySkyDistribution(v.distribution, v.turbidity);
                       });
}

void MainWindow::editPragueSky(const quantiloom::PragueSkyParams& params) {
    pushSettingCommand(CommandId::ModifyPragueSky, tr("Prague sky"),
                       m_viewport->pragueSky(), params,
                       [this](const quantiloom::PragueSkyParams& v) { applyPragueSky(v); });
}

void MainWindow::applyPathControls(const quantiloom::PathControls& controls) {
    m_viewport->setPathControls(controls);
    m_renderSettingsPanel->setPathControls(controls);
    setSceneModified(true);
    const QString terms = controls.radianceTerms == 0
                              ? tr("all")
                              : QString::fromStdString(
                                    quantiloom::RadianceTermNames(controls.radianceTerms));
    showStatusMessage(tr("Path tracing: max depth %1, %2 sky estimator, radiance terms: %3")
                          .arg(controls.maxPathDepth)
                          .arg(pathcontrolnames::skyEstimatorName(controls.skyEstimator))
                          .arg(terms));
}

void MainWindow::requestPathControls(const quantiloom::PathControls& controls) {
    pushSettingCommand(CommandId::ModifyPathControls, tr("Path tracing"),
                       m_viewport->pathControls(), controls,
                       [this](const quantiloom::PathControls& v) { applyPathControls(v); });
}

void MainWindow::applyEnvironmentMap(const QString& path, bool enabled) {
    // The enable flag rides on LightingParams and has already been pushed by
    // onLightingChanged(); what is left is loading a map the shell has not
    // loaded yet. Turning one off does not unload it -- the flag stops the
    // shader sampling it, and keeping it resident makes the checkbox instant.
    if (enabled && !path.isEmpty()) {
        if (!m_viewport->loadEnvironmentMap(path)) {
            showStatusMessage(tr("Failed to load environment map: %1")
                                  .arg(QFileInfo(path).fileName()));
        }
    }

    // Remember it for export, since no getter on the renderer carries the path.
    if (m_lastConfig) {
        m_lastConfig->environmentMap = path;
        m_lastConfig->environmentMapEnabled = enabled;
    }
    m_lightingPanel->setEnvironmentMap(path, enabled);
    setSceneModified(true);

    if (path.isEmpty()) {
        showStatusMessage(tr("Environment map cleared"));
    } else {
        showStatusMessage(enabled
            ? tr("Lighting from %1").arg(QFileInfo(path).fileName())
            : tr("Environment map off — it contributes no light"));
    }
}

void MainWindow::applyIlluminant(const LightingPanel::IlluminantChoice& choice) {
    // "none" is no spectrum at all, so the one bound is unbound rather than
    // left in place: the spectral modes then take no light from the sun or
    // the sky, as the CLI renders a file naming no solar_lut. RGB reads the
    // sun and sky as RGB radiance and is unaffected.
    if (choice.kind == QLatin1String("none")) {
        m_viewport->clearSolarLut();
        m_illuminant = choice;
        m_lightingPanel->setIlluminant(choice);
        setSceneModified(true);
        showStatusMessage(tr("Illuminant: RGB radiance only"));
        return;
    }

    quantiloom::SolarLutSpec spec;
    spec.normaliseUnitLuminance = choice.normaliseUnitLuminance;
    QString baseDir;

    if (choice.kind == QLatin1String("equal_energy")) {
        spec.pathOrEqualEnergy = "equal_energy";
    } else if (choice.kind == QLatin1String("astm")) {
        // ASTM G-173's column 3 is global irradiance -- direct included -- so
        // using it as the diffuse sky would count the sun twice. The core
        // documents this layout; the panel should not have to know it.
        const QString bundled = resolveBundledIlluminant();
        if (bundled.isEmpty()) {
            QMessageBox::warning(this, tr("Illuminant Not Found"),
                tr("assets/luts/astmg173.csv was not found beside the application "
                   "or in the working directory."));
            return;
        }
        spec.pathOrEqualEnergy = QDir::toNativeSeparators(bundled).toStdString();
        spec.directColumn = 4;
        spec.diffuseColumn = 3;
        spec.diffuseIsGlobal = true;
    } else {
        if (choice.path.isEmpty()) {
            return;
        }
        spec.pathOrEqualEnergy = QDir::toNativeSeparators(choice.path).toStdString();
        baseDir = m_lastConfig ? m_lastConfig->baseDir : QDir::currentPath();
        if (m_lastConfig && choice.path == m_loadedIlluminant.path) {
            if (m_lastConfig->solarLutColumns.size() >= 2) {
                spec.directColumn = m_lastConfig->solarLutColumns[0];
                spec.diffuseColumn = m_lastConfig->solarLutColumns[1];
            }
            spec.diffuseIsGlobal = m_lastConfig->solarLutDiffuseIsGlobal;
        }
    }

    if (const auto error = m_viewport->setSolarLutFromSpec(spec, baseDir)) {
        QMessageBox::warning(this, tr("Illuminant Failed"),
            tr("Could not load the illuminant:\n%1").arg(*error));
        return;
    }

    m_illuminant = choice;
    m_lightingPanel->setIlluminant(choice);
    // The core derived sun and sky RGB from the spectrum so that both halves
    // of the renderer describe one sun; take that back into the shell's copy
    // and the panel, or they would keep showing the values it replaced.
    *m_lightingParams = m_viewport->lightingParams();
    m_lightingPanel->setLightingParams(*m_lightingParams);

    setSceneModified(true);
    showStatusMessage(tr("Illuminant loaded"));
}

QString MainWindow::resolveBundledIlluminant() {
    // Beside the executable first, then the working directory: assetpaths::bundled.
    return assetpaths::bundled(QStringLiteral("assets/luts/astmg173.csv"));
}

void MainWindow::applyAtmosphere(const quantiloom::AtmosphereNNConfig& config) {
    const quantiloom::ThermalSolveParams before = currentThermalParams();
    m_viewport->setAtmosphericConfig(config);
    // The viewport stamps the document's render_solar_scale onto the sky's
    // share of the sun; the panel holding the unstamped copy would make the
    // next comparison against the viewport see an edit that was not made.
    quantiloom::AtmosphereNNConfig shown = config;
    shown.solarScatterScale = m_viewport->atmosphericConfig().solarScatterScale;
    m_atmosphericPanel->setAtmosphericConfig(shown);
    // The network's sky is the sky the surfaces radiate against too, and
    // unless someone stated it the air they exchange with is the atmosphere's
    // -- an enabled NN atmosphere's t_ground_K, else the document's
    // lighting.atmosphere_temperature_k, in ResolveRenderConfig's order -- so
    // either moving is a change to the solve, as reopening would make it.
    quantiloom::ThermalSolveParams thermal = currentThermalParams();
    if (m_thermalAirFollowsAtmosphere) {
        const bool network = config.enabled && config.preset != "disabled";
        thermal.airTemperature_K =
            network ? config.tGroundK
            : m_lastConfig ? static_cast<double>(m_lastConfig->lighting.atmosphereTemperature_K)
                           : thermal.airTemperature_K;
        thermal.skyTemperature_K = derivedSkyTemperatureK(thermal.airTemperature_K);
    }
    if (thermal.skyTemperature_K != before.skyTemperature_K ||
        thermal.airTemperature_K != before.airTemperature_K) {
        if (m_thermalEnabled) {
            applyThermalParams(thermal);
        } else {
            // Carried for when the solve is switched on.
            const QSignalBlocker block(m_thermalPanel);
            m_thermalPanel->setParams(thermal);
        }
    }
    setSceneModified(true);
}

void MainWindow::applySensorEnabled(bool enabled) {
    resetHoverReadback();
    m_viewport->setSensorEnabled(enabled);
    m_sensorPanel->setCameraEnabled(enabled);
    updateDisplayMappingContext();
    setSceneModified(true);
    showStatusMessage(enabled ? tr("Camera simulation enabled")
                              : tr("Camera simulation disabled"));
}

void MainWindow::applyCameraConfig(const quantiloom::camera::CameraConfig& config) {
    resetHoverReadback();
    const bool wasAnimated = !m_viewport->cameraConfig().motion.keys.empty();
    const bool willAnimate = !config.motion.keys.empty();
    const auto applied = m_viewport->setCameraConfig(config);
    if (!applied) {
        m_sensorPanel->setCameraConfig(m_viewport->cameraConfig());
        m_cameraPanel->setMotion(m_viewport->cameraConfig().motion);
        showStatusMessage(tr("Camera configuration failed: %1")
                              .arg(QString::fromStdString(applied.error())));
        return;
    }
    if (!wasAnimated && willAnimate && m_lastConfig) {
        // The viewport pose becomes a temporary preview once motion is
        // authored. Preserve its static baseline before the first seek.
        glm::vec3 position, target, up;
        float fov = 45.0f;
        m_viewport->getCameraState(position, target, up, fov);
        const glm::vec3 viewUp = m_viewport->viewUp();
        for (int axis = 0; axis < 3; ++axis) {
            m_lastConfig->cameraPosition[axis] = position[axis];
            m_lastConfig->cameraLookAt[axis] = target[axis];
            m_lastConfig->cameraUp[axis] = up[axis];
            m_lastConfig->cameraViewUp[axis] = viewUp[axis];
        }
        m_lastConfig->cameraFovY = fov;
    }
    m_sensorPanel->setCameraConfig(config);
    m_cameraPanel->setMotion(config.motion);
    // The camera config carries its own enabled flag, which decides what Auto
    // shows; the panel's "Auto:" line follows it here too.
    updateDisplayMappingContext();
    if (willAnimate) {
        applyTimelineTime(m_timelineTimeS);
    } else if (wasAnimated && m_lastConfig) {
        m_viewport->setCamera(
            glm::vec3(m_lastConfig->cameraPosition[0],
                      m_lastConfig->cameraPosition[1],
                      m_lastConfig->cameraPosition[2]),
            glm::vec3(m_lastConfig->cameraLookAt[0],
                      m_lastConfig->cameraLookAt[1],
                      m_lastConfig->cameraLookAt[2]),
            glm::vec3(m_lastConfig->cameraUp[0],
                      m_lastConfig->cameraUp[1],
                      m_lastConfig->cameraUp[2]),
            m_lastConfig->cameraFovY,
            glm::vec3(m_lastConfig->cameraViewUp[0],
                      m_lastConfig->cameraViewUp[1],
                      m_lastConfig->cameraViewUp[2]));
    }
    setSceneModified(true);
    showStatusMessage(tr("Camera configuration updated"));
}

void MainWindow::applyCameraDisplay(const quantiloom::camera::CameraConfig& config) {
    resetHoverReadback();
    // Display-only tier: the SDK re-runs the display half of the ISP over the
    // last completed acquisition. No ray is retraced and the acquisition
    // history never advances.
    const auto applied = m_viewport->reprocessCameraDisplay(config);
    if (!applied) {
        m_sensorPanel->setCameraConfig(m_viewport->cameraConfig());
        showStatusMessage(tr("Camera display reprocess failed: %1")
                              .arg(QString::fromStdString(applied.error())));
    } else {
        m_sensorPanel->setCameraConfig(config);
        setSceneModified(true);
        showStatusMessage(tr("Camera display updated"));
    }
}

void MainWindow::applyThermographyParams(bool enabled,
                                         const quantiloom::ThermographyParams& params) {
    resetHoverReadback();
    m_thermographyEnabled = enabled;
    m_thermographyParams = params;
    m_viewport->setThermographyParams(params);
    setSceneModified(true);
}

// ---------------------------------------------------------------------------
// The thermal solve
// ---------------------------------------------------------------------------
// Three dispatchers and one material push, all of which end by reading the
// status back out of the renderer. The panel shows what is running rather than
// what was asked for, which matters most when the answer is "it did not run" --
// a scene with no thermal materials, or a solve that fell back to the CPU.

quantiloom::ThermalSolveParams MainWindow::currentThermalParams() const {
    quantiloom::ThermalSolveParams params;
    params.startTime_h = m_thermalStartTimeH;
    params.timestep_s = m_thermalTimestepS;
    params.layerCount = static_cast<quantiloom::u32>(m_thermalLayers);
    params.initial = m_thermalInitial == QLatin1String("steady")
                         ? quantiloom::ThermalInitialCondition::Steady
                         : quantiloom::ThermalInitialCondition::Uniform;
    params.initialTemperature_K = m_thermalInitialTemperatureK;
    params.exchangeRays = static_cast<quantiloom::u32>(m_thermalExchangeRays);
    params.exchangeTopK = static_cast<quantiloom::u32>(m_thermalExchangeTopK);
    params.sunIrradiance_W_m2 = m_thermalSunIrradiance;
    params.diffuseIrradiance_W_m2 = m_thermalDiffuseIrradiance;
    params.checkpointStride_h = m_thermalCheckpointStrideH;
    params.forcingFile = m_thermalForcingFile.toStdString();
    params.sunCorrection = m_thermalSunCorrection;
    params.sunOcclusion = m_thermalSunOcclusion;
    params.skyOcclusion = m_thermalSkyOcclusion;
    params.dumpElementsFile = m_thermalDumpElements.toStdString();
    params.convectionModel = m_thermalConvectionModel;
    params.convectionWindA_W_m2K = m_thermalConvectionWindA;
    params.convectionWindB_W_s_m3K = m_thermalConvectionWindB;
    params.convectionFreeC = m_thermalConvectionFreeC;
    params.convectionReferenceHeight_m = m_thermalConvectionReferenceHeightM;
    params.convectionStableDamping = m_thermalConvectionStableDamping;
    params.lateralConduction = m_thermalLateralConduction;
    params.sunMemoryLags = static_cast<quantiloom::u32>(m_thermalSunMemoryLags);
    params.parameterSensitivities = m_thermalParameterSensitivities;
    // The air the surfaces convect with and the humidity a wet one evaporates
    // into belong to the atmosphere rather than to the thermal panel. Studio
    // carries them rather than deciding them: they are seeded from the
    // document and only move when the atmosphere panel moves them, so building
    // a params struct here cannot quietly reset the air to a default.
    const quantiloom::ThermalSolveParams carried = m_thermalPanel->params();
    params.airTemperature_K = carried.airTemperature_K;
    params.relativeHumidity = carried.relativeHumidity;

    params.skyTemperature_K = derivedSkyTemperatureK(params.airTemperature_K);
    return params;
}

double MainWindow::derivedSkyTemperatureK(double airTemperatureK) const {
    // The sky they radiate against is not carried unless the document states
    // it (thermal.sky_temperature_k), because otherwise it is not an
    // independent number: it is decided in the order ResolveRenderConfig
    // takes -- the clear-sky model's emissivity ([thermal] sky_model) for that
    // air; else, under an NN atmosphere, the sky its broadband network gives,
    // clear or cloudy alike; else the air temperature. Carrying a default here
    // instead would send 268 K over the top of it, and a surface under a sky
    // six degrees too cold runs about two degrees too cool.
    if (m_thermalSkyTemperatureK > 0.0) {
        return m_thermalSkyTemperatureK;
    }
    if (m_skyClearModel) {
        const double emissivity = quantiloom::ClearSkyEmissivity(quantiloom::DewPointC(
            static_cast<double>(m_atmosphericPanel->atmosphereTemperatureK()) - 273.15,
            static_cast<double>(m_skyRelativeHumidity)));
        if (emissivity > 0.0) {
            return quantiloom::EffectiveSkyTemperatureK(airTemperatureK, emissivity);
        }
    }
    // The network's sky is asked of the SDK (GetNNBalanceSkyTemperature), for
    // the atmosphere the context actually holds. It used to be approximated
    // here by a Berdahl-Martin emissivity, which every thermal edit then sent
    // over the network's answer. Nothing means the context has no network --
    // off, or a pack that could not answer, which the viewport has logged --
    // and the balance takes the air, as the resolver does without one.
    if (const auto network = m_viewport->nnBalanceSkyTemperatureK()) {
        return *network;
    }
    return m_lightingParams ? static_cast<double>(m_lightingParams->atmosphereTemperature_K)
                            : airTemperatureK;
}

void MainWindow::updateEditModeLabel() {
    if (!m_editModeLabel) {
        return;
    }
    const TransformGizmo::Mode mode =
        m_transformGizmo ? m_transformGizmo->mode() : TransformGizmo::Mode::Translate;
    switch (mode) {
        case TransformGizmo::Mode::Translate: m_editModeLabel->setText(tr("[G] Translate")); break;
        case TransformGizmo::Mode::Rotate:    m_editModeLabel->setText(tr("[R] Rotate")); break;
        case TransformGizmo::Mode::Scale:     m_editModeLabel->setText(tr("[T] Scale")); break;
    }
}

void MainWindow::applyAutoExport(bool enabled) {
    // A preference, not document state: it is about this machine's habit of
    // writing files, so it is remembered here rather than saved in the scene.
    m_renderSettingsPanel->setAutoExportOnComplete(enabled);
    {
        const QSignalBlocker blocker(m_autoExportAction);
        m_autoExportAction->setChecked(enabled);
    }
    QSettings settings;
    settings.setValue(QStringLiteral("render/auto_export"), enabled);
    showStatusMessage(enabled ? tr("Will export an EXR when the target is reached")
                              : tr("Automatic export off"));
}

void MainWindow::requestThermalEnabled(bool enabled) {
    pushSettingCommand(CommandId::ModifyThermalSolve, tr("Thermal solve"), m_thermalEnabled,
                       enabled, [this](const bool& v) { applyThermalEnabled(v); });
}

void MainWindow::applyThermalEnabled(bool enabled) {
    m_thermalEnabled = enabled;
    m_viewport->setThermalSolveEnabled(enabled);
    if (enabled) {
        m_viewport->setThermalTime(m_thermalTimeH);
    }
    {
        const QSignalBlocker block(m_thermalPanel);
        m_thermalPanel->setSolveEnabled(enabled);
    }
    m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    // A probe of a solve that is off is a chart of nothing. Cleared rather
    // than left standing, because a stale curve beside a switched-off solve is
    // the kind of thing a reader believes.
    if (!enabled) {
        m_thermalPanel->clearProbe(tr("The thermal solve is off."));
    }
    setSceneModified(true);
}

void MainWindow::applyThermalParams(const quantiloom::ThermalSolveParams& incoming) {
    // The panel builds a fresh struct from its widgets, so anything it does not
    // show or carry would arrive at its default -- which for sunCorrection was
    // true, silently undoing a config that asked for the uncorrected field the
    // moment a user nudged the timestep. It has a checkbox now and carries the
    // rest, so what arrives here is the whole set and this end records it
    // instead of overriding it. The dump path is the exception: no widget owns
    // it, so this window remains its carrier.
    quantiloom::ThermalSolveParams params = incoming;
    params.dumpElementsFile = m_thermalDumpElements.toStdString();

    m_thermalSunCorrection = params.sunCorrection;
    m_thermalSunOcclusion = params.sunOcclusion;
    m_thermalSkyOcclusion = params.skyOcclusion;
    m_thermalConvectionModel = params.convectionModel;
    m_thermalConvectionWindA = params.convectionWindA_W_m2K;
    m_thermalConvectionWindB = params.convectionWindB_W_s_m3K;
    m_thermalConvectionFreeC = params.convectionFreeC;
    m_thermalConvectionReferenceHeightM = params.convectionReferenceHeight_m;
    m_thermalConvectionStableDamping = params.convectionStableDamping;
    m_thermalLateralConduction = params.lateralConduction;
    m_thermalSunMemoryLags = static_cast<int>(params.sunMemoryLags);
    m_thermalParameterSensitivities = params.parameterSensitivities;

    m_thermalStartTimeH = params.startTime_h;
    m_thermalTimestepS = params.timestep_s;
    m_thermalLayers = static_cast<int>(params.layerCount);
    m_thermalInitial = params.initial == quantiloom::ThermalInitialCondition::Steady
                           ? QStringLiteral("steady")
                           : QStringLiteral("uniform");
    m_thermalInitialTemperatureK = params.initialTemperature_K;
    m_thermalSunIrradiance = params.sunIrradiance_W_m2;
    m_thermalDiffuseIrradiance = params.diffuseIrradiance_W_m2;
    m_thermalExchangeRays = static_cast<int>(params.exchangeRays);
    m_thermalExchangeTopK = static_cast<int>(params.exchangeTopK);
    m_thermalCheckpointStrideH = params.checkpointStride_h;
    m_thermalForcingFile = QString::fromStdString(params.forcingFile);

    m_viewport->setThermalSolveParams(params);
    {
        const QSignalBlocker block(m_thermalPanel);
        m_thermalPanel->setParams(params);
    }
    if (m_thermalEnabled) {
        m_viewport->setThermalTime(m_thermalTimeH);
    }
    m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    setSceneModified(true);
}

void MainWindow::applyThermalWhatIf(
    const quantiloom::ThermalSensitivityParameter parameter, const double fraction) {
    if (!m_thermalEnabled) {
        return;
    }

    // The step is a fraction of the parameter, and the parameter's own value
    // lives on a material rather than here. A representative one is enough for
    // a preview: the tangent is per element, so a scene with two materials
    // gets the right shape and a step scaled by one of them. Which is the
    // honest limit of one slider for a whole scene, and the caption says the
    // preview is a linearisation anyway.
    double magnitude = 0.0;
    switch (parameter) {
        case quantiloom::ThermalSensitivityParameter::Convection:   magnitude = 10.0; break;
        case quantiloom::ThermalSensitivityParameter::Emissivity:   magnitude = 0.9; break;
        case quantiloom::ThermalSensitivityParameter::Absorptivity: magnitude = 0.7; break;
        case quantiloom::ThermalSensitivityParameter::Conductivity: magnitude = 1.4; break;
        case quantiloom::ThermalSensitivityParameter::HeatCapacity: magnitude = 2.0e6; break;
    }
    const double step = fraction * magnitude;

    // Asking for a derivative the solve does not carry is a solve change, and
    // it rebuilds the trajectory -- so it happens once, here, when the user
    // first asks about that parameter, and every later move of the slider is
    // the preview alone.
    if (step != 0.0 &&
        std::find(m_thermalParameterSensitivities.begin(),
                  m_thermalParameterSensitivities.end(),
                  parameter) == m_thermalParameterSensitivities.end()) {
        m_thermalParameterSensitivities.push_back(parameter);
        applyThermalParams(currentThermalParams());
    }

    const auto applied = m_viewport->setThermalWhatIf(parameter, step);
    if (!applied.has_value()) {
        showStatusMessage(QString::fromStdString(applied.error()));
    }
}

void MainWindow::applyThermalTime(double time_h) {
    m_thermalTimeH = time_h;

    // With a clock, the hour is not a thing to set directly: `thermal.time_h`
    // means the hour at the timeline's START, and where the render is comes
    // from the transport. Setting the mapping and re-applying the current
    // second is the same operation said the right way round.
    const quantiloom::TimelineInfo info = m_viewport->timelineInfo();
    if (info.present) {
        m_viewport->setTimelineThermalMapping(time_h, info.thermalTimeScale);
        applyTimelineTime(m_timelineTimeS);
    } else if (m_thermalEnabled) {
        m_viewport->setThermalTime(time_h);
    }

    {
        const QSignalBlocker block(m_thermalPanel);
        m_thermalPanel->setTime(time_h);
    }
    m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    setSceneModified(true);
}

void MainWindow::applyTimelineTime(double time_s) {
    // A playback tick while the renderer is busy: dropped, and the next one
    // after it moves the clock. Applied, it would read back a timeline the
    // renderer cannot report and stop the transport.
    if (m_viewport->isRendererBusy()) {
        return;
    }
    m_timelineTimeS = time_s;
    m_viewport->setTimelineTime(time_s);
    if (m_viewport->cameraHistoryStatus().historyReset)
        showStatusMessage(tr("Camera history will reset on the next frame"));
    refreshTimelineInfo();
    const auto info = m_viewport->timelineInfo();
    m_cameraPanel->setCurrentTime(info.present ? info.TimeOfTick(info.TickOf(time_s)) : time_s);
    const auto& motion = m_viewport->cameraConfig().motion;
    if (!motion.keys.empty()) {
        const auto pose = quantiloom::camera::CameraPoseAt(motion, time_s);
        if (pose) {
            glm::vec3 staticPosition, staticTarget, up;
            float fov = 45.0f;
            m_viewport->getCameraState(staticPosition, staticTarget, up, fov);
            const auto& key = pose.value();
            // The document's view_up, as the CLI's keyed poses carry it, so a
            // key that looks straight down faces the same way in both.
            const glm::vec3 viewUp = m_lastConfig
                ? glm::vec3(m_lastConfig->cameraViewUp[0], m_lastConfig->cameraViewUp[1],
                            m_lastConfig->cameraViewUp[2])
                : glm::vec3(0.0f);
            m_viewport->setCamera(
                glm::vec3(key.position[0], key.position[1], key.position[2]),
                glm::vec3(key.lookAt[0], key.lookAt[1], key.lookAt[2]), up, fov, viewUp);
        }
    }

    // Deliberately no setSceneModified and no undo command. Playback would
    // push twenty commands a second, and where the transport stands is not an
    // edit to the scene -- a save records it either way.
}

void MainWindow::createDefaultTimeline() {
    if (!m_viewport->getScene()) return;
    if (m_viewport->timelineInfo().present) return;
    // The body is what the TimelinePanel button's label advertises: "0-10 s,
    // 20 ticks/s". It is written into the document and parsed back through the
    // same path a file takes, so the renderer and the ConfigManager end up
    // holding one configuration rather than two readings of it.
    SceneConfig config;
    collectCurrentConfig(config);
    config.timeline.present = true;
    config.timeline.body = QStringLiteral(
        "start_s = 0\nend_s = 10\nticks_per_second = 20\n");
    config.timeline.timeS = 0.0;
    if (!reapplyDocument(config, tr("Timeline"))) return;
    m_timelineTimeS = 0.0;
    setSceneModified(true);
}

bool MainWindow::reapplyDocument(const SceneConfig& config, const QString& title) {
    const QString toml = m_configManager->exportConfigToString(config);
    auto parsed = quantiloom::Config::Parse(toml.toStdString());
    if (!parsed) {
        QMessageBox::warning(this, title, QString::fromStdString(parsed.error()));
        return false;
    }
    m_lastConfig = std::make_unique<SceneConfig>(config);
    auto document = std::make_shared<quantiloom::Config>(std::move(parsed.value()));
    m_configManager->adoptRawConfig(document);
    m_viewport->applyConfig(document, config.baseDir);
    return true;
}

void MainWindow::refreshTimelineInfo() {
    const quantiloom::TimelineInfo info = m_viewport->timelineInfo();
    if (m_timelineCreateAction)
        m_timelineCreateAction->setEnabled(!info.present && m_viewport->getScene());
    m_cameraPanel->setCurrentTime(
        info.present ? info.TimeOfTick(info.TickOf(info.current_s)) : info.current_s);
    {
        const QSignalBlocker block(m_timelinePanel);
        m_timelinePanel->setInfo(info);
    }
    // With a clock the hour is not the thermal panel's to set: it follows the
    // transport, and the panel says so rather than showing a slider that does
    // nothing.
    m_thermalPanel->setMappedHour(info.thermalMapped
                                      ? std::optional<double>(info.currentThermalHour)
                                      : std::nullopt);
    if (info.present) {
        m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    }
    for (QAction* action : {m_timelinePlayAction, m_timelineNextAction, m_timelinePrevAction,
                            m_timelineStartAction, m_timelineEndAction, m_timelineLoopAction}) {
        if (action != nullptr) {
            action->setEnabled(info.present);
        }
    }
}

namespace {

/// The key a document states a material's properties under: the material's own
/// name, or -- for a copy the core prefixed with its model's, "post1/Material"
/// -- the bare name an entry for every copy is written as. The core reaches
/// such a copy from a bare [[materials]] entry (scene::AddressMaterial), so a
/// panel looking the copy up by its own name alone shows defaults where the
/// render has the document's values.
template <typename Table>
QString documentKey(const Table& table, const QString& name, const QStringList& modelNames) {
    if (table.contains(name)) return name;
    for (const QString& model : modelNames) {
        if (name.size() > model.size() + 1 && name.startsWith(model) &&
            name.at(model.size()) == u'/') {
            const QString bare = name.mid(model.size() + 1);
            if (table.contains(bare)) return bare;
        }
    }
    return name;
}

} // namespace

MaterialThermalProps MainWindow::thermalPropertiesForPanel(const QString& name) const {
    MaterialThermalProps props =
        m_thermalProperties.value(documentKey(m_thermalProperties, name, m_modelNames));
    // A derived absorptivity is shown as the number the solve uses.
    if (!props.absorptivityExplicit) {
        if (const auto derived = m_viewport->derivedShortwaveAbsorptivity(name)) {
            props.shortwaveAbsorptivity = *derived;
        }
    }
    return props;
}

void MainWindow::applyThermalMaterial(const QString& name,
                                      const MaterialThermalProps& props) {
    quantiloom::ThermalMaterialParams mp;
    mp.conductivity_W_mK = props.conductivity;
    mp.density_kg_m3 = props.density;
    mp.specificHeat_J_kgK = props.specificHeat;
    mp.thickness_m = props.thickness;
    mp.convection_W_m2K = props.convection;
    // Not written by hand: the value the reflectance gives, as the SDK derived it.
    mp.shortwaveAbsorptivity =
        props.absorptivityExplicit
            ? props.shortwaveAbsorptivity
            : m_viewport->derivedShortwaveAbsorptivity(name).value_or(props.shortwaveAbsorptivity);
    mp.wetnessFactor = props.wetness;
    mp.internalHeat_W_m2 = props.internalHeat;
    mp.isShell = props.isShell;
    // Three boundaries, two flags: pinned wins, then convecting to the
    // interior, then insulated. A panel over a bay rather than a wall is the
    // "ambient" one, and it is the only one that reads the coefficient below.
    mp.interiorFixedTemperature = props.interiorBoundary == QLatin1String("fixed");
    mp.interiorAmbient = props.interiorBoundary == QLatin1String("ambient");
    mp.interiorTemperature_K = props.interiorTemperature;
    mp.interiorConvection_W_m2K = props.interiorConvection;
    m_viewport->setThermalMaterial(name, mp);

    // The trajectory is rebuilt from the new properties, so the viewport has to
    // be replayed to the hour it is showing. A material edit is a rare enough
    // gesture to pay for that.
    if (m_thermalEnabled) {
        m_viewport->setThermalTime(m_thermalTimeH);
        m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    }
}

void MainWindow::applyDisplayMapping(const quantiloom::DisplayMappingParams& params) {
    m_viewport->setDisplayMapping(params);
    m_displayMappingPanel->setParams(params);
    setSceneModified(true);
    showStatusMessage(tr("Display mapping: %1, %2")
                          .arg(catalog::displayMapToneLabel(params.tone),
                               catalog::displayPaletteLabel(params.palette)));
}

void MainWindow::requestDisplayMapping(const quantiloom::DisplayMappingParams& params) {
    pushSettingCommand(CommandId::ModifyDisplayMapping, tr("Display mapping"),
                       m_viewport->displayMapping(), params,
                       [this](const quantiloom::DisplayMappingParams& v) { applyDisplayMapping(v); });
}

void MainWindow::updateDisplayMappingContext() {
    m_displayMappingPanel->setDisplayContext(m_viewport->spectralMode(),
                                             m_viewport->sensorEnabled());
}

void MainWindow::applyCameraPose(const glm::vec3& position, const glm::vec3& target) {
    glm::vec3 currentPosition;
    glm::vec3 currentTarget;
    glm::vec3 up;
    float fovY = 45.0f;
    m_viewport->getCameraState(currentPosition, currentTarget, up, fovY);
    // The up on screen as the hint, so moving to a straight-down pose keeps
    // the heading the view had instead of turning to the SDK's fallback.
    m_viewport->setCamera(position, target, up, fovY, m_viewport->viewUp());
    // No write-back: the renderer emits cameraChanged() when it adopts a pose,
    // and onCameraChanged() is the single point that shows it.
    if (m_viewport->cameraConfig().motion.keys.empty())
        setSceneModified(true);
}

void MainWindow::applyCameraFov(float fovYDegrees) {
    m_viewport->setCameraFovY(fovYDegrees);
    // An undo arrives here too, and the panel has to show what it set.
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    float fovY = fovYDegrees;
    m_viewport->getCameraState(position, target, up, fovY);
    m_cameraPanel->setCameraState(position, target, fovYDegrees);
    setSceneModified(true);
}

bool MainWindow::bindEmissionSpectrum(int index, const std::string& source) {
    const auto* scene = m_viewport->getScene();
    if (!scene || index < 0 || static_cast<size_t>(index) >= scene->materials.size()) {
        return false;
    }
    // The level is the editor's (or the file's) choice for this material; a
    // lamp is levelled when it is bound, so it has to be given here.
    const QString level = m_emissiveScales.value(
        documentKey(m_emissiveScales,
                    QString::fromStdString(scene->materials[static_cast<size_t>(index)].name),
                    m_modelNames),
        QStringLiteral("match_luminance"));
    const QString baseDir =
        m_currentConfigFile.isEmpty() ? QString()
                                      : QFileInfo(m_currentConfigFile).absolutePath();
    auto bound = m_viewport->setMaterialEmissionSpectrum(
        static_cast<uint32_t>(index), source, level.toStdString(), baseDir);
    if (!bound) {
        QMessageBox::warning(
            this, tr("Emission spectrum"),
            tr("Could not bind '%1':\n\n%2")
                .arg(QString::fromStdString(source),
                     QString::fromStdString(bound.error())));
        return false;
    }
    // Not errors. Emission is zero outside a curve's measured span rather
    // than held flat, so the commonest one says this lamp will be dark in
    // the band on screen -- which the user needs to see now, not infer from
    // a black image.
    if (!bound.value().empty()) {
        showStatusMessage(QString::fromStdString(bound.value().front()));
    }
    return true;
}

void MainWindow::applyMaterial(int index, const quantiloom::Material& material) {
    const auto* scene = m_viewport->getScene();
    if (!scene || index < 0 || static_cast<size_t>(index) >= scene->materials.size()) {
        return;
    }

    const quantiloom::Material previous = scene->materials[static_cast<size_t>(index)];

    // Binding a lamp's spectrum is not an assignment, so it cannot ride along
    // inside a Material the way a colour does: the curve has to be loaded,
    // resampled onto the band being rendered, levelled against this material's
    // own emissive triple, uploaded, and then that triple REPLACED by the
    // colour the spectrum integrates to. The core owns all of that -- doing any
    // of it here would be a second reading of the same rule, and the viewport
    // and the CLI would end up on different lamps.
    //
    // Done before the undo command is built so the command records the material
    // the core actually produced, colour and curve index included, rather than
    // the half-set one the panel emitted.
    quantiloom::Material applied = material;
    if (material.emissiveCurveSource != previous.emissiveCurveSource) {
        if (!bindEmissionSpectrum(index, material.emissiveCurveSource)) {
            return;
        }
        // Re-read what the core produced. It rewrote emissiveFactor from the
        // spectrum and assigned the curve index, and the undo entry has to
        // record that rather than the half-set material the panel emitted --
        // otherwise undo restores a lamp with a colour that never existed.
        if (const auto* refreshed = m_viewport->getScene()) {
            applied = refreshed->materials[static_cast<size_t>(index)];
        }
    }

    // ModifyMaterialCommand has existed since the undo stack was written and
    // was never pushed, so every material edit was silently outside the
    // history -- Ctrl+Z after changing a colour undid whatever move came
    // before it instead.
    auto command = std::make_unique<ModifyMaterialCommand>(
        m_viewport, index, previous, applied);
    m_undoStack->push(std::move(command));

    m_editedMaterials.insert(index);
    // Refresh the editor if it is already showing this material; do not switch
    // it to one the user did not pick.
    if (m_materialEditorPanel->currentMaterialIndex() == index) {
        m_materialEditorPanel->setMaterial(index, &scene->materials[static_cast<size_t>(index)]);
        // The thermal half comes from the config rather than the material,
        // which does not carry it.
        m_materialEditorPanel->setThermalProperties(thermalPropertiesForPanel(
            QString::fromStdString(scene->materials[static_cast<size_t>(index)].name)));
        m_materialEditorPanel->setEmissiveScale(m_emissiveScales.value(documentKey(
            m_emissiveScales,
            QString::fromStdString(scene->materials[static_cast<size_t>(index)].name),
            m_modelNames)));
    }
    setSceneModified(true);
    showStatusMessage(tr("Material modified"));
}

void MainWindow::applyNodeTransform(int nodeIndex, const glm::mat4& transform) {
    const auto* scene = m_viewport->getScene();
    if (!scene || nodeIndex < 0 || static_cast<size_t>(nodeIndex) >= scene->nodes.size()) {
        return;
    }

    const glm::mat4 previous = scene->nodes[static_cast<size_t>(nodeIndex)].transform;
    if (previous == transform) {
        return;
    }

    // Same command the gizmo pushes, so the undo history does not care which
    // way the node was moved.
    auto command = std::make_unique<TransformNodeCommand>(
        m_viewport, nodeIndex, previous, transform);
    m_undoStack->push(std::move(command));

    m_editedNodes.insert(nodeIndex);
    // The properties panel shows the *selected* node; writing some other
    // node's transform into it would display a pose that belongs to nothing
    // on screen.
    if (m_selectionManager->primarySelection() == nodeIndex) {
        m_propertiesPanel->updateNodeTransform(transform);
    }
    setSceneModified(true);
}

// ============================================================================
// MCP
// ============================================================================

void MainWindow::setMcpServerRunning(bool running) {
    if (running == (m_mcpServer != nullptr)) {
        return;
    }

    if (!running) {
        m_mcpServer.reset();
        if (m_mcpPumpTimer) {
            m_mcpPumpTimer->stop();
        }
        updateMcpStatusLabel();
        showStatusMessage(tr("MCP server stopped"));
        return;
    }

    // Where a start that cannot proceed ends up: a box with the reason, and
    // the menu entry back to unticked.
    const auto failToStart = [this](const QString& reason) {
        QL_LOG_ERROR("MCP: {}", reason.toStdString());
        QMessageBox::warning(this, tr("MCP Server"),
                             tr("Could not start the MCP server.\n\n%1").arg(reason));
        if (m_mcpAction) {
            const QSignalBlocker blocker(m_mcpAction);
            m_mcpAction->setChecked(false);
        }
    };

    // The stored value is only ever written by --mcp=PORT, but the store is a
    // plain preferences file: a value outside 1-65535 is refused here rather
    // than wrapped into some other port by a narrowing cast.
    QSettings settings;
    bool portIsNumber = false;
    const qlonglong storedPort = settings.value(kMcpPortKey, 8600).toLongLong(&portIsNumber);
    if (!portIsNumber || storedPort < 1 || storedPort > 65535) {
        failToStart(tr("The stored MCP port (%1) is not a port number from 1 to 65535. "
                       "Start Studio with --mcp=PORT to set it.")
                        .arg(settings.value(kMcpPortKey).toString()));
        return;
    }
    const auto port = static_cast<quantiloom::u16>(storedPort);

    quantiloom::mcp::ServerOptions options;
    options.port = port;
    options.serverName = "quantiloom-studio";
    options.serverVersion = QCoreApplication::applicationVersion().toStdString();

    // Called on the transport thread. Nothing here may touch the renderer or a
    // widget -- it posts, and pumpMcp() does the work on this thread.
    //
    // Both callbacks hold a QPointer rather than a bare this: they run on a
    // thread this window does not own, and the installed Server header does
    // not promise that Stop() has joined it before the window's teardown
    // proceeds. A callback that fires late then finds a null pointer instead of
    // a destroyed window.
    const QPointer<MainWindow> self(this);
    options.onCommandQueued = [self] {
        if (self) {
            QMetaObject::invokeMethod(self.data(), &MainWindow::pumpMcp, Qt::QueuedConnection);
        }
    };

    // A tool that reloads the document runs here instead of inside Pump(),
    // because opening a scene pumps Qt events of its own while shaders compile
    // and doing that from within the pump would nest one inside the other.
    options.hostDispatch = [self](std::function<void()> work) {
        if (self) {
            QMetaObject::invokeMethod(
                self.data(),
                [self, work = std::move(work)]() mutable {
                    self->runMcpHostWork(std::move(work));
                },
                Qt::QueuedConnection);
        }
    };

    auto created = quantiloom::mcp::Server::Create(options);
    if (!created.has_value()) {
        failToStart(QString::fromStdString(created.error()));
        return;
    }
    m_mcpServer = std::move(created.value());

    registerMcpTools();

    // The posted wake is the fast path; this is the backstop for anything it
    // could not deliver -- a wake that arrived while a long operation was in
    // progress, or while a pump was already running.
    if (!m_mcpPumpTimer) {
        m_mcpPumpTimer = new QTimer(this);
        m_mcpPumpTimer->setInterval(250);
        connect(m_mcpPumpTimer, &QTimer::timeout, this, &MainWindow::pumpMcp);
    }
    m_mcpPumpTimer->start();

    updateMcpStatusLabel();
    showStatusMessage(tr("MCP server on 127.0.0.1:%1").arg(m_mcpServer->Port()));
    QL_LOG_INFO("MCP: Studio serving on port {}", m_mcpServer->Port());
}

void MainWindow::startMcpServerFromCommandLine(quint16 port) {
    if (port != 0) {
        QSettings settings;
        settings.setValue(kMcpPortKey, port);
    }
    // Through the action, not through setMcpServerRunning() directly: the
    // menu entry has to end up ticked, and the action's toggled signal is what
    // does that.
    if (m_mcpAction) {
        m_mcpAction->setChecked(true);
    } else {
        setMcpServerRunning(true);
    }
}

void MainWindow::pumpMcp() {
    if (!m_mcpServer || m_mcpPumping || m_mcpHostWorkRunning || m_viewport->isRendererBusy()) {
        return;
    }
    m_mcpPumping = true;
    m_mcpServer->Pump();
    m_mcpPumping = false;
}

void MainWindow::runMcpHostWork(std::function<void()> work) {
    if (m_mcpHostWorkRunning) {
        // Posted while another was mid-flight, so it was delivered by that
        // one's own event loop. Run it once that has returned, not inside it.
        QTimer::singleShot(100, this, [this, work = std::move(work)]() mutable {
            runMcpHostWork(std::move(work));
        });
        return;
    }
    // Restored on every exit, so a handler that throws cannot leave the pump
    // standing down for the rest of the session.
    const QScopedValueRollback hostWorkRunning(m_mcpHostWorkRunning, true);
    work();
}

void MainWindow::updateMcpStatusLabel() {
    if (!m_mcpStatusLabel) {
        return;
    }
    if (m_mcpServer) {
        m_mcpStatusLabel->setText(tr("MCP :%1").arg(m_mcpServer->Port()));
        m_mcpStatusLabel->setVisible(true);
    } else {
        m_mcpStatusLabel->setVisible(false);
    }
    if (m_mcpAction) {
        const QSignalBlocker blocker(m_mcpAction);
        m_mcpAction->setChecked(m_mcpServer != nullptr);
    }
}

void MainWindow::buildThemeMenu(QMenu* menu) {
    m_themeGroup = new QActionGroup(this);
    m_themeGroup->setExclusive(true);

    for (const auto& theme : ThemeManager::availableThemes()) {
        QAction* action = menu->addAction(QString());
        action->setCheckable(true);
        action->setData(theme.id);
        m_themeGroup->addAction(action);
        m_themeActions.insert(theme.id, action);
        connect(action, &QAction::triggered, this, [this, id = theme.id]() {
            applyTheme(id);
        });
    }

    if (QAction* current = m_themeActions.value(ThemeManager::instance().currentThemeId())) {
        current->setChecked(true);
    }
}

void MainWindow::applyTheme(const QString& themeId) {
    // The single application point for the theme: the View menu entry and the
    // Preferences combo both land here, so the two cannot drift into doing
    // slightly different things.
    if (!ThemeManager::instance().switchTo(themeId)) {
        return;
    }
    if (QAction* action = m_themeActions.value(themeId)) {
        action->setChecked(true);
    }
}

void MainWindow::restyleUi() {
    m_styling.reapply();
}

void MainWindow::applyGridVisible(bool visible) {
    // Single application point for the grid overlay. Display-only: the scene
    // is unchanged, only what is composited over the frame -- so this is the
    // deliberate exception to src/viewport/AGENTS.md's "every setter resets
    // accumulation" rule, and toggling it must not restart convergence.
    //
    // What the renderer shows is the preference gated by the workspace: the
    // grid belongs to Layout, and a toggle made there survives a round trip
    // through the other workspaces.
    m_gridUserVisible = visible;
    const bool layoutActive =
        m_workspaces && m_workspaces->currentWorkspace() == QLatin1String("layout");
    m_viewport->setGridVisible(visible && layoutActive);
    if (m_showGridAction) {
        const QSignalBlocker blocker(m_showGridAction);
        m_showGridAction->setChecked(visible);
    }
    QSettings settings;
    settings.setValue(kShowGridKey, visible);
}

void MainWindow::applySunDiskVisible(bool visible) {
    // Single application point for the sun disk overlay. Display-only like the
    // grid: the render is unchanged, so toggling it must not restart
    // convergence. Unlike the grid it is not tied to a workspace -- where the
    // sun is in the picture matters in every one of them.
    m_sunDiskVisible = visible;
    m_viewport->setSunDiskVisible(visible);
    if (m_showSunDiskAction) {
        const QSignalBlocker blocker(m_showSunDiskAction);
        m_showSunDiskAction->setChecked(visible);
    }
    QSettings settings;
    settings.setValue(kShowSunDiskKey, visible);
}

void MainWindow::applyMotionAdaptiveResolution(bool enabled) {
    // Single application point for the motion-adaptive render extent. Nothing
    // about the estimator changes either way -- this only decides whether a
    // camera or gizmo gesture is allowed to trace fewer pixels for its
    // duration -- so it is display-side, like the grid, and its own setter
    // deals with restoring full scale when it is turned off mid-gesture.
    m_motionAdaptiveResolution = enabled;
    m_viewport->setMotionAdaptiveResolution(enabled);
    if (m_motionAdaptiveResolutionAction) {
        const QSignalBlocker blocker(m_motionAdaptiveResolutionAction);
        m_motionAdaptiveResolutionAction->setChecked(enabled);
    }
    QSettings settings;
    settings.setValue(kMotionAdaptiveResolutionKey, enabled);
    refreshSampleRateLabel();
}

void MainWindow::buildResolutionMenu(QMenu* menu) {
    using Mode = viewport::ResolutionPolicy::Mode;
    m_resolutionGroup = new QActionGroup(this);
    m_resolutionGroup->setExclusive(true);

    int group = -1;
    for (const viewport::ResolutionPreset& preset : viewport::kResolutionPresets) {
        if (group >= 0 && preset.group != group) menu->addSeparator();
        group = preset.group;
        const QSize size(preset.width, preset.height);
        QAction* action =
            menu->addAction(QStringLiteral("%1 x %2").arg(size.width()).arg(size.height()));
        action->setCheckable(true);
        action->setData(size);
        m_resolutionGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, size] {
            viewport::ResolutionPolicy policy = m_resolution;
            policy.mode = Mode::Fixed;
            policy.fixed = size;
            applyRenderResolution(policy);
        });
    }
    menu->addSeparator();
    m_resolutionCustomAction = menu->addAction(QString());
    m_resolutionCustomAction->setCheckable(true);
    m_resolutionGroup->addAction(m_resolutionCustomAction);
    connect(m_resolutionCustomAction, &QAction::triggered,
            this, &MainWindow::promptCustomResolution);

    menu->addSeparator();
    m_followMenu = menu->addMenu(QString());
    for (const float scale : viewport::kFollowScales) {
        QAction* action =
            m_followMenu->addAction(QString::number(qRound(scale * 100)) + QLatin1Char('%'));
        action->setCheckable(true);
        action->setData(scale);
        m_resolutionGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, scale] {
            viewport::ResolutionPolicy policy = m_resolution;
            policy.mode = Mode::Follow;
            policy.followScale = scale;
            applyRenderResolution(policy);
        });
    }

    menu->addSeparator();
    m_fitToViewAction = menu->addAction(QString());
    m_fitToViewAction->setCheckable(true);
    connect(m_fitToViewAction, &QAction::triggered, this, &MainWindow::applyFitToView);
}

void MainWindow::promptCustomResolution() {
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Custom Resolution"));
    auto* form = new QFormLayout(&dialog);
    auto* width = new QSpinBox(&dialog);
    auto* height = new QSpinBox(&dialog);
    for (QSpinBox* spin : {width, height}) {
        spin->setRange(viewport::kMinRenderSide, viewport::kMaxRenderSide);
    }
    width->setValue(m_resolution.fixed.width());
    height->setValue(m_resolution.fixed.height());
    form->addRow(tr("Width:"), width);
    form->addRow(tr("Height:"), height);
    auto* buttons =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);

    if (dialog.exec() != QDialog::Accepted) {
        // The click already ticked Custom; put the tick back on what is in effect.
        syncResolutionUi();
        return;
    }
    viewport::ResolutionPolicy policy = m_resolution;
    policy.mode = viewport::ResolutionPolicy::Mode::Fixed;
    policy.fixed = QSize(width->value(), height->value());
    applyRenderResolution(policy);
}

void MainWindow::applyRenderResolution(const viewport::ResolutionPolicy& requested,
                                       bool editsDocument) {
    // Single application point for the render resolution: the Render menu,
    // the panel's controls and ql_set_resolution all end here.
    viewport::ResolutionPolicy policy = requested;
    policy.fixed = viewport::clampedRenderSize(policy.fixed);
    const bool changed = !(policy == m_resolution);
    const bool fixedChanged = policy.fixed != m_resolution.fixed;
    m_resolution = policy;
    m_viewport->setResolutionPolicy(policy);
    syncResolutionUi();
    if (!editsDocument || !changed) {
        return;
    }
    // Only the fixed size is the document's (a save writes it as width and
    // height); the mode and the scale are how the user looks at it.
    if (fixedChanged) setSceneModified(true);
    // A new extent restarts the accumulation, which is a new run as far as
    // the completion message and the ETA are concerned.
    beginRenderTiming();
    setRenderActionsRunning(!m_viewport->isRenderPaused());
    updateRenderProgress();
}

void MainWindow::enterFixedResolution(const QSize& size) {
    viewport::ResolutionPolicy policy = m_resolution;
    policy.mode = viewport::ResolutionPolicy::Mode::Fixed;
    policy.fixed = size;
    applyRenderResolution(policy, /*editsDocument=*/false);
}

void MainWindow::applyFitToView(bool fit) {
    // A way of looking at the render, like the grid: it re-presents the
    // accumulation and never restarts it.
    m_fitToView = fit;
    m_viewport->setFitToView(fit);
    syncResolutionUi();
    QSettings settings;
    settings.setValue(kFitToViewKey, fit);
}

void MainWindow::syncResolutionUi() {
    m_renderSettingsPanel->setResolutionPolicy(m_resolution);
    m_renderSettingsPanel->setFitToView(m_fitToView);

    const bool follow = m_resolution.mode == viewport::ResolutionPolicy::Mode::Follow;
    QAction* match = m_resolutionCustomAction;
    for (QAction* action : m_resolutionGroup->actions()) {
        const QVariant value = action->data();
        if (!value.isValid()) continue;   // Custom: the fallback above
        const bool isScale = value.typeId() == QMetaType::Float;
        if (follow ? (isScale && qFuzzyCompare(value.toFloat(), m_resolution.followScale))
                   : (!isScale && value.toSize() == m_resolution.fixed)) {
            match = action;
        }
    }
    match->setChecked(true);
    m_fitToViewAction->setChecked(m_fitToView);
}

void MainWindow::refreshPresentation() {
    const viewport::Presentation presentation = m_viewport->presentation();
    m_viewportHost->setPresentation(presentation, m_fitToView);
    m_tracedExtent = m_viewport->currentRenderSize();
    m_renderSettingsPanel->setRenderExtent(m_tracedExtent, displayZoom());
}

double MainWindow::displayZoom() const {
    // Against the extent being traced, which is below the render's while a
    // gesture is in progress, so it says how magnified the picture on screen
    // really is.
    const QSize traced = m_viewport->currentRenderSize();
    if (traced.isEmpty()) {
        return 1.0;
    }
    return static_cast<double>(m_viewport->presentation().content.width()) / traced.width();
}

void MainWindow::applyWorkspaceEditingScope(const QString& workspaceId) {
    // Layout is the scene-editing workspace; the others are parameter rooms.
    // Grid, gizmo and the transform shortcuts exist in Layout and nowhere
    // else -- panels stay freely rearrangeable everywhere, but the editing
    // tools follow the workspace, not the panel set. Viewport click-to-select
    // stays active everywhere: picking an object to inspect its material or
    // its debug values is not a scene edit.
    const bool layout = workspaceId == QLatin1String("layout");

    m_viewport->setEditingToolsEnabled(layout);
    m_viewport->setGridVisible(m_gridUserVisible && layout);

    // The grid entry leaves the menu entirely outside Layout (and its
    // shortcut with it): showing a toggle that could not take effect would
    // misreport what the viewport is doing.
    if (m_showGridAction) {
        m_showGridAction->setVisible(layout);
        m_showGridAction->setEnabled(layout);
    }

    // Grey the whole transform vocabulary, shortcuts included -- a disabled
    // submenu entry alone would still let G/R/T fire
    if (m_transformMenu) {
        m_transformMenu->menuAction()->setEnabled(layout);
    }
    for (QAction* action : {m_translateAction, m_rotateAction, m_scaleAction,
                            m_localSpaceAction}) {
        if (action) {
            action->setEnabled(layout);
        }
    }

    // Paste, duplicate and delete change the scene, so they follow Layout
    // like the transform vocabulary. Copy stays live everywhere -- taking a
    // snapshot of a selection is inspection, not an edit.
    for (QAction* action : {m_pasteAction, m_duplicateAction, m_deleteAction}) {
        if (action) {
            action->setEnabled(layout);
        }
    }
}

// ============================================================================
// Docks
// ============================================================================

QDockWidget* MainWindow::createPanelDock(PanelBase* panel, Qt::DockWidgetArea area) {
    auto* dock = new QDockWidget(this);
    // The object name is what QMainWindow::saveState keys the layout on, so it
    // has to be stable and language-independent -- hence the panel's id rather
    // than its title.
    dock->setObjectName(QStringLiteral("dock_") + panel->panelId());
    dock->setWidget(wrapScrollable(panel));
    dock->setWindowTitle(panel->panelTitle());
    addDockWidget(area, dock);

    // The panel names itself, so the dock title and the View ▸ Panels entry
    // follow its language automatically. This is the fix for panels whose
    // contents were fully translated while their tab label stayed English.
    connect(panel, &PanelBase::panelTitleChanged, dock, [dock, panel]() {
        dock->setWindowTitle(panel->panelTitle());
    });

    m_docks.insert(panel->panelId(), dock);
    m_panelsMenu->addAction(dock->toggleViewAction());
    return dock;
}

void MainWindow::setupDockWidgets() {
    // Create panel instances
    m_sceneTreePanel = new SceneTreePanel();
    m_materialEditorPanel = new MaterialEditorPanel();
    m_propertiesPanel = new PropertiesPanel(m_materialEditorPanel);
    m_cameraPanel = new CameraPanel();
    m_lightingPanel = new LightingPanel();
    m_renderSettingsPanel = new RenderSettingsPanel();
    m_spectralConfigPanel = new SpectralConfigPanel();
    m_spectralLibraryPanel = new SpectralLibraryPanel();
    m_debugVisualizationPanel = new DebugVisualizationPanel();
    m_atmosphericPanel = new AtmosphericPanel();
    m_sensorPanel = new SensorPanel();
    m_displayMappingPanel = new DisplayMappingPanel();
    m_thermalPanel = new ThermalPanel();
    m_timelinePanel = new TimelinePanel();
    m_spectralMaterialGenPanel = new SpectralMaterialGenPanel();
    m_comparisonPanel = new ComparisonPanel();

    // The display mapping is a handful of parameters; it is a group inside the
    // render panel rather than a top-level dock of its own.
    m_renderSettingsPanel->setDisplayMappingWidget(m_displayMappingPanel);

    createPanelDock(m_sceneTreePanel, Qt::LeftDockWidgetArea);
    createPanelDock(m_cameraPanel, Qt::LeftDockWidgetArea);
    createPanelDock(m_propertiesPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_lightingPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_atmosphericPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_sensorPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_renderSettingsPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_spectralConfigPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_spectralLibraryPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_debugVisualizationPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_thermalPanel, Qt::RightDockWidgetArea);
    createPanelDock(m_comparisonPanel, Qt::RightDockWidgetArea);
    // Along the bottom, under the viewport, the way a transport goes.
    createPanelDock(m_timelinePanel, Qt::BottomDockWidgetArea);

    // The generator is a full offline workflow -- table, chart, file import and
    // export -- and wants width. It lives as a floating tool window opened from
    // the Tools menu rather than as a docked panel: along the bottom edge it
    // spent every session taking vertical space from the panels it is used
    // beside. Floating a dock is also what its old hand-rolled "Detach" button
    // was imitating, so nothing is lost. It can still be docked by dragging.
    QDockWidget* generatorDock =
        createPanelDock(m_spectralMaterialGenPanel, Qt::BottomDockWidgetArea);
    generatorDock->setFloating(true);
    generatorDock->resize(920, 620);
    generatorDock->hide();

    // Connect panel signals
    connect(m_sceneTreePanel, &SceneTreePanel::nodesSelected,
            this, [this](const QSet<int>& nodes) {
                // A multi-selection made in the tree replaces the current one
                // wholesale; the tree's own Ctrl/Shift handling has already
                // decided what it should be. Empty means the last node was
                // Ctrl-clicked off.
                if (nodes.isEmpty()) {
                    m_selectionManager->clearSelection();
                } else {
                    m_selectionManager->selectMultiple(nodes);
                }
            });
    connect(m_sceneTreePanel, &SceneTreePanel::contextMenuRequested,
            this, [this](const QPoint& globalPos) {
                // The same actions as the Edit menu, so there is one
                // definition of what each does and the shortcuts show through.
                QMenu menu(this);
                menu.addAction(m_frameSelectedAction);
                menu.addSeparator();
                menu.addAction(m_copyAction);
                menu.addAction(m_pasteAction);
                menu.addAction(m_duplicateAction);
                menu.addAction(m_deleteAction);
                menu.exec(globalPos);
            });
    connect(m_sceneTreePanel, &SceneTreePanel::materialSelected,
            this, &MainWindow::onMaterialSelected);

    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::previewRequested,
            this, &MainWindow::onSpectralPreviewRequested);
    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::assignRequested,
            this, &MainWindow::onSpectralMaterialAssigned);
    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::endmemberAddRequested,
            this, &MainWindow::onSpectralEndmemberAdded);
    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::endmemberRemoveRequested,
            this, &MainWindow::onSpectralEndmemberRemoved);
    // The menu entries act on whatever row is highlighted, so their enabled
    // state has to follow the highlight as well as the selection.
    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::previewRequested,
            this, [this](const QString&, const QString&, const QString&) {
                updateSpectralMenuState();
            });
    connect(m_spectralLibraryPanel, &SpectralLibraryPanel::actionStateChanged,
            this, &MainWindow::updateSpectralMenuState);

    connect(m_materialEditorPanel, &MaterialEditorPanel::materialChanged,
            this, &MainWindow::onMaterialChanged);

    // Typed transforms take the same route as a gizmo drag, down to the undo
    // command, so Ctrl+Z means one thing regardless of how the node was moved.
    connect(m_propertiesPanel, &PropertiesPanel::nodeTransformEdited,
            this, &MainWindow::onNodeTransformEdited);
    connect(m_propertiesPanel, &PropertiesPanel::materialRequested,
            this, &MainWindow::onMaterialSelected);

    connect(m_cameraPanel, &CameraPanel::cameraEdited,
            this, &MainWindow::applyCameraPose);
    connect(m_cameraPanel, &CameraPanel::fovEdited, this, [this](float fovYDegrees) {
        glm::vec3 position;
        glm::vec3 target;
        glm::vec3 up;
        float current = fovYDegrees;
        m_viewport->getCameraState(position, target, up, current);
        pushSettingCommand(CommandId::ModifyCameraFov, tr("Field of view"), current,
                           fovYDegrees, [this](const float& v) { applyCameraFov(v); });
    });
    connect(m_cameraPanel, &CameraPanel::resetRequested, this, &MainWindow::onResetCamera);
    connect(m_cameraPanel, &CameraPanel::viewDirectionRequested,
            this, [this](const glm::vec3& direction) {
                m_viewport->setViewDirection(direction);
            });
    connect(m_cameraPanel, &CameraPanel::captureRequested, this, [this] {
        glm::vec3 position, target, up;
        float fov = 45.0f;
        m_viewport->getCameraState(position, target, up, fov);
        m_cameraPanel->capturePose(position, target);
    });
    connect(m_timelinePanel, &TimelinePanel::createTimelineRequested,
            this, &MainWindow::createDefaultTimeline);
    connect(m_cameraPanel, &CameraPanel::previewTimeRequested,
            this, &MainWindow::applyTimelineTime);
    connect(m_cameraPanel, &CameraPanel::motionEdited, this,
            [this](const quantiloom::camera::CameraMotionConfig& motion) {
        m_timelinePanel->setPlaying(false);
        if (const auto valid = quantiloom::camera::ValidateCameraMotion(motion); !valid) {
            m_cameraPanel->setMotion(m_viewport->cameraConfig().motion);
            QMessageBox::warning(this, tr("Camera trajectory"),
                                 QString::fromStdString(valid.error()));
            return;
        }
        auto next = m_viewport->cameraConfig();
        next.motion = motion;
        pushSettingCommand(CommandId::ModifyCamera, tr("Camera keyframe"),
                           m_viewport->cameraConfig(), next,
                           [this](const quantiloom::camera::CameraConfig& value) {
                               applyCameraConfig(value);
                           });
    });

    connect(m_spectralMaterialGenPanel, &SpectralMaterialGenPanel::materialChanged,
            this, &MainWindow::onMaterialChanged);
    connect(m_spectralMaterialGenPanel, &SpectralMaterialGenPanel::materialWithCriChanged,
            this, &MainWindow::onMaterialWithCriChanged);

    connect(m_lightingPanel, &LightingPanel::lightingChanged,
            this, &MainWindow::onLightingChanged);
    connect(m_lightingPanel, &LightingPanel::environmentMapChanged,
            this, &MainWindow::onEnvironmentMapChanged);
    connect(m_lightingPanel, &LightingPanel::illuminantChanged,
            this, &MainWindow::applyIlluminant);
    connect(m_lightingPanel, &LightingPanel::groundChanged,
            this, &MainWindow::editGround);
    connect(m_lightingPanel, &LightingPanel::skyDistributionChanged,
            this, &MainWindow::editSkyDistribution);
    connect(m_lightingPanel, &LightingPanel::pragueSkyChanged,
            this, &MainWindow::editPragueSky);

    // A slider drag applies live but enters the history once, as one entry
    // from where the drag started to where it ended. Snapshot on press,
    // push on release.
    connect(m_lightingPanel, &LightingPanel::editGestureStarted,
            this, [this] {
                m_lightingBeforeGesture =
                    std::make_unique<quantiloom::LightingParams>(*m_lightingParams);
            });
    connect(m_lightingPanel, &LightingPanel::editGestureFinished,
            this, [this] {
                if (!m_lightingBeforeGesture) {
                    return;   // release without a press: nothing was dragged
                }
                pushSettingCommand(CommandId::ModifyLighting, tr("Lighting"),
                                   *m_lightingBeforeGesture, *m_lightingParams,
                                   [this](const quantiloom::LightingParams& v) {
                                       applyLightingParams(v);
                                   });
                m_lightingBeforeGesture.reset();
            });

    connect(m_renderSettingsPanel, &RenderSettingsPanel::sppChanged,
            this, &MainWindow::onSppChanged);
    connect(m_renderSettingsPanel, &RenderSettingsPanel::resetAccumulationRequested,
            this, &MainWindow::onResetAccumulation);
    // The panel's export button used to raise a save dialog and then do
    // nothing at all -- its signal had no receiver anywhere. It now runs the
    // one export path, the same one File ▸ Export Image uses.
    connect(m_renderSettingsPanel, &RenderSettingsPanel::exportRequested,
            this, &MainWindow::onExportImage);
    connect(m_renderSettingsPanel, &RenderSettingsPanel::pathControlsRequested,
            this, &MainWindow::requestPathControls);
    connect(m_renderSettingsPanel, &RenderSettingsPanel::vertexColorModeRequested,
            this, &MainWindow::requestVertexColorMode);
    connect(m_renderSettingsPanel, &RenderSettingsPanel::resolutionRequested,
            this, [this](const viewport::ResolutionPolicy& policy) {
                applyRenderResolution(policy);
            });
    connect(m_renderSettingsPanel, &RenderSettingsPanel::fitToViewToggled,
            this, &MainWindow::applyFitToView);

    // Each of these routes through its dispatcher as before; the difference is
    // that the change is now recorded, so Ctrl+Z no longer skips silently past
    // a spectral mode or a sensor setting to whatever transform came before it.
    connect(m_spectralConfigPanel, &SpectralConfigPanel::spectralModeChanged,
            this, &MainWindow::requestSpectralMode);
    connect(m_spectralConfigPanel, &SpectralConfigPanel::wavelengthChanged,
            this, [this](float wavelength_nm) {
                // Mid-drag the value applies live and the history waits for
                // the release; one drag used to be dozens of undo steps.
                if (m_wavelengthBeforeGesture) {
                    applyWavelength(wavelength_nm);
                    return;
                }
                requestWavelength(wavelength_nm);
            });
    connect(m_spectralConfigPanel, &SpectralConfigPanel::wavelengthGestureStarted,
            this, [this] { m_wavelengthBeforeGesture = m_viewport->wavelength(); });
    connect(m_spectralConfigPanel, &SpectralConfigPanel::wavelengthGestureFinished,
            this, [this] {
                if (!m_wavelengthBeforeGesture) {
                    return;
                }
                const float before = *m_wavelengthBeforeGesture;
                m_wavelengthBeforeGesture.reset();
                pushSettingCommand(CommandId::ModifyWavelength, tr("Wavelength"), before,
                                   m_viewport->wavelength(),
                                   [this](const float& v) { applyWavelength(v); });
            });

    connect(m_spectralConfigPanel, &SpectralConfigPanel::wavelengthRangeChanged,
            this, [this](const SpectralConfigPanel::WavelengthRange& before,
                         const SpectralConfigPanel::WavelengthRange& after) {
                // Nothing in the viewport reads the cube range; it is document
                // state the export starts from, so the edit is a modification
                // and an undo step but not a re-render.
                pushSettingCommand(CommandId::ModifyWavelengthRange,
                                   tr("Hyperspectral cube range"), before, after,
                                   [this](const SpectralConfigPanel::WavelengthRange& v) {
                                       m_spectralConfigPanel->setWavelengthRange(v[0], v[1],
                                                                                 v[2]);
                                       setSceneModified(true);
                                   });
            });

    connect(m_debugVisualizationPanel, &DebugVisualizationPanel::debugParameterChanged,
            this, [this](quantiloom::u32 value) {
                // No dispatcher and no history entry: this selects which of a
                // debug view's numbers to look at, which is a way of looking
                // rather than a change to the document.
                m_viewport->setDebugParameter(value);
            });
    connect(m_debugVisualizationPanel, &DebugVisualizationPanel::debugModeChanged,
            this, &MainWindow::onDebugModeChanged);

    // Atmospheric panel signals
    connect(m_atmosphericPanel, &AtmosphericPanel::presetChanged,
            this, [this](const QString& preset) {
                showStatusMessage(tr("Atmospheric preset: %1")
                                      .arg(AtmosphericPanel::presetDisplayName(preset)));
            });
    connect(m_atmosphericPanel, &AtmosphericPanel::configChanged,
            this, [this](const quantiloom::AtmosphereNNConfig& config) {
                pushSettingCommand(CommandId::ModifyAtmosphere, tr("Atmosphere"),
                                   m_viewport->atmosphericConfig(), config,
                                   [this](const quantiloom::AtmosphereNNConfig& v) {
                                       applyAtmosphere(v);
                                   });
            });
    // The air temperature is the render's isotropic thermal sky without the
    // network, so it is merged into the LightingParams the shell holds rather
    // than sent on its own. The clear sky is the energy balance's alone.
    connect(m_atmosphericPanel, &AtmosphericPanel::analyticSkyChanged,
            this, [this](bool clearSky, float airTemperatureK, float relativeHumidity) {
                m_skyClearModel = clearSky;
                m_skyRelativeHumidity = relativeHumidity;
                // The user has now said what the air is; an atmosphere edit no
                // longer moves it, and a save records it.
                m_thermalAirFollowsAtmosphere = false;
                m_lightingParams->atmosphereTemperature_K = airTemperatureK;
                pushLightingParams();
                // The same air the surfaces convect with, and the same
                // humidity a wet one evaporates into. This is the one place
                // Studio decides them rather than carrying them: the user just
                // typed them.
                if (m_thermalEnabled) {
                    quantiloom::ThermalSolveParams thermal = currentThermalParams();
                    thermal.airTemperature_K = static_cast<double>(airTemperatureK);
                    thermal.relativeHumidity = static_cast<double>(relativeHumidity);
                    thermal.skyTemperature_K = derivedSkyTemperatureK(thermal.airTemperature_K);
                    applyThermalParams(thermal);
                }
            });

    // Sensor panel signals
    connect(m_sensorPanel, &SensorPanel::enabledChanged,
            this, [this](bool enabled) {
                pushSettingCommand(CommandId::ModifySensor, tr("Camera simulation"),
                                   m_viewport->sensorEnabled(), enabled,
                                   [this](const bool& v) { applySensorEnabled(v); });
            });
    connect(m_sensorPanel, &SensorPanel::cameraConfigChanged,
            this, [this](const quantiloom::camera::CameraConfig& config) {
                pushSettingCommand(CommandId::ModifyCamera, tr("Camera configuration"),
                                   m_viewport->cameraConfig(), config,
                                   [this](const quantiloom::camera::CameraConfig& v) {
                                       applyCameraConfig(v);
                                   });
            });
    connect(m_sensorPanel, &SensorPanel::cameraDisplayChanged,
            this, [this](const quantiloom::camera::CameraConfig& config) {
                pushSettingCommand(CommandId::ModifyCamera, tr("Camera display"),
                                   m_viewport->cameraConfig(), config,
                                   [this](const quantiloom::camera::CameraConfig& v) {
                                       applyCameraDisplay(v);
                                   });
            });

    // Thermography: what the camera is told, which changes what a measurement
    // is reported as and never what is measured. Not an undoable scene edit
    // for the same reason CLAHE is not -- it is a reading of the render.
    connect(m_sensorPanel, &SensorPanel::thermographyChanged,
            this, &MainWindow::applyThermographyParams);

    // Thermal properties do not live on the Material, so they cannot ride the
    // materialChanged path with everything else: they are held here, by name,
    // written into the config on save, and pushed into the running solve.
    connect(m_materialEditorPanel, &MaterialEditorPanel::thermalPropertiesChanged,
            this, [this](int index, const MaterialThermalProps& props) {
                const auto* scene = m_viewport->getScene();
                if (!scene || index < 0 ||
                    static_cast<size_t>(index) >= scene->materials.size()) {
                    return;
                }
                const QString name = QString::fromStdString(scene->materials[index].name);
                m_thermalProperties[name] = props;
                m_editedMaterials.insert(index);
                applyThermalMaterial(name, props);
                setSceneModified(true);
            });

    // The emissive "Level" is held the same way: by name, written on save.
    connect(m_materialEditorPanel, &MaterialEditorPanel::emissiveScaleChanged,
            this, [this](int index, const QString& scale) {
                const auto* scene = m_viewport->getScene();
                if (!scene || index < 0 ||
                    static_cast<size_t>(index) >= scene->materials.size()) {
                    return;
                }
                const QString name =
                    QString::fromStdString(scene->materials[static_cast<size_t>(index)].name);
                const QString previousScale =
                    m_emissiveScales.value(documentKey(m_emissiveScales, name, m_modelNames),
                                           QStringLiteral("match_luminance"));
                if (name.isEmpty() || previousScale == scale) {
                    return;
                }
                const bool hadScale = m_emissiveScales.contains(name);
                m_emissiveScales[name] = scale;

                // A lamp is levelled when it is bound, so the viewport follows
                // the choice only if the bound curve is bound again. Without a
                // curve there is nothing to level and nothing to redo.
                const std::string curve =
                    scene->materials[static_cast<size_t>(index)].emissiveCurveSource;
                if (!curve.empty()) {
                    if (!bindEmissionSpectrum(index, curve)) {
                        if (hadScale) {
                            m_emissiveScales[name] = previousScale;
                        } else {
                            m_emissiveScales.remove(name);
                        }
                        m_materialEditorPanel->setEmissiveScale(previousScale);
                        return;
                    }
                    // The core rewrote emissiveFactor from the re-levelled
                    // spectrum; the editor has to show it, or its next edit
                    // would write the stale colour back.
                    if (m_materialEditorPanel->currentMaterialIndex() == index) {
                        if (const auto* refreshed = m_viewport->getScene()) {
                            m_materialEditorPanel->setMaterial(
                                index, &refreshed->materials[static_cast<size_t>(index)]);
                            m_materialEditorPanel->setThermalProperties(
                                thermalPropertiesForPanel(name));
                            m_materialEditorPanel->setEmissiveScale(scale);
                        }
                    }
                }
                m_editedMaterials.insert(index);
                setSceneModified(true);
            });

    // Thermal solve panel signals
    // Through the history like the sensor and lighting settings beside them;
    // these used to mark the document modified and leave Ctrl+Z to skip them.
    connect(m_thermalPanel, &ThermalPanel::thermalEnabledChanged,
            this, &MainWindow::requestThermalEnabled);
    connect(m_thermalPanel, &ThermalPanel::thermalParamsChanged,
            this, [this](const quantiloom::ThermalSolveParams& params) {
                pushSettingCommand(CommandId::ModifyThermalSolve, tr("Thermal parameters"),
                                   currentThermalParams(), params,
                                   [this](const quantiloom::ThermalSolveParams& v) {
                                       applyThermalParams(v);
                                   });
            });
    connect(m_thermalPanel, &ThermalPanel::thermalTimeChanged,
            this, [this](double time_h) {
                // A slider drag applies live and is recorded once, on release
                // (editGestureFinished below). A typed hour is an edit by itself.
                if (m_thermalTimeBeforeGesture) {
                    applyThermalTime(time_h);
                    return;
                }
                pushSettingCommand(CommandId::ModifyThermal, tr("Thermal time"),
                                   m_thermalTimeH, time_h,
                                   [this](const double& v) { applyThermalTime(v); });
            });
    connect(m_thermalPanel, &ThermalPanel::whatIfChanged,
            this, &MainWindow::applyThermalWhatIf);

    // Timeline transport. The panel computes which tick; the dispatcher is the
    // only thing that tells the renderer about it.
    connect(m_timelinePanel, &TimelinePanel::timelineTimeChanged,
            this, &MainWindow::applyTimelineTime);

    // The panel asks for a frame rather than reading one every time it wants
    // to: a path-traced image is still moving while it accumulates, and
    // statistics against a moving image are statistics about the noise.
    connect(m_comparisonPanel, &ComparisonPanel::frameRequested, this, [this] {
        auto frame = m_viewport->captureScreenshot();
        if (!frame) {
            showStatusMessage(tr("Could not read the current frame."));
            return;
        }
        m_comparisonPanel->setRenderedImage(std::move(frame));
    });
    connect(m_thermalPanel, &ThermalPanel::editGestureStarted,
            this, [this] {
                m_thermalTimeBeforeGesture = m_thermalTimeH;
            });
    connect(m_thermalPanel, &ThermalPanel::editGestureFinished,
            this, [this] {
                if (!m_thermalTimeBeforeGesture) return;
                pushSettingCommand(CommandId::ModifyThermal, tr("Thermal time"),
                                   *m_thermalTimeBeforeGesture, m_thermalTimeH,
                                   [this](const double& v) {
                                       m_thermalPanel->setTime(v);
                                       applyThermalTime(v);
                                   });
                m_thermalTimeBeforeGesture.reset();
            });

    // Display mapping panel signals
    connect(m_displayMappingPanel, &DisplayMappingPanel::mappingChanged,
            this, &MainWindow::requestDisplayMapping);
}

void MainWindow::setupWorkspaces() {
    m_workspaces = new WorkspaceManager(this, this);
    for (auto it = m_docks.constBegin(); it != m_docks.constEnd(); ++it) {
        m_workspaces->registerDock(it.key(), it.value());
    }

    // The tab bar rides in its own immovable toolbar above the main one, so it
    // reads as part of the window chrome rather than as a floating widget.
    auto* workspaceBar = new QToolBar(this);
    workspaceBar->setObjectName(QStringLiteral("toolbar_workspaces"));
    workspaceBar->setMovable(false);
    workspaceBar->setFloatable(false);
    workspaceBar->addWidget(m_workspaces->tabBar());
    insertToolBar(m_mainToolBar, workspaceBar);
    addToolBarBreak();

    // Same switch from the View menu, with a shortcut each.
    m_workspaceMenu = new QMenu(this);
    auto* group = new QActionGroup(this);
    group->setExclusive(true);
    int index = 0;
    for (const QString& id : WorkspaceManager::workspaceIds()) {
        QAction* action = m_workspaceMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(id);
        action->setShortcut(QKeySequence(Qt::CTRL | static_cast<Qt::Key>(Qt::Key_1 + index)));
        group->addAction(action);
        connect(action, &QAction::triggered, this, [this, id]() {
            m_workspaces->setCurrentWorkspace(id);
        });
        m_workspaceActions.append(action);
        ++index;
    }
    // Placed above the panel list: choosing a workspace is the coarse move,
    // toggling one panel the fine one.
    m_viewMenu->insertMenu(m_panelsMenu->menuAction(), m_workspaceMenu);

    connect(m_workspaces, &WorkspaceManager::workspaceChanged, this,
            [this](const QString& id) {
                for (QAction* action : std::as_const(m_workspaceActions)) {
                    action->setChecked(action->data().toString() == id);
                }
                applyWorkspaceEditingScope(id);
                showStatusMessage(tr("Workspace: %1")
                                      .arg(WorkspaceManager::workspaceDisplayName(id)));
            });
}


// ============================================================================
// Status bar
// ============================================================================

void MainWindow::setupStatusBar() {
    m_statusLabel = new QLabel();
    m_sampleRateLabel = new QLabel();
    m_sampleCountLabel = new QLabel();
    m_editModeLabel = new QLabel();
    m_styling.bind([this] { uistyle::applyChipStyle(m_editModeLabel, uistyle::ChipTone::Accent); });
    m_debugValueLabel = new QLabel();
    m_debugValueLabel->setMinimumWidth(250);
    m_styling.bind([this] { uistyle::applyMonospaceStyle(m_debugValueLabel); });
    m_hoverReadTimer = new QTimer(this);
    m_hoverReadTimer->setInterval(50);
    connect(m_hoverReadTimer, &QTimer::timeout,
            this, &MainWindow::processHoverReadback);
    // Time left at the measured rate, next to the bar that says how far along
    // it is. Hidden unless there is a target to count down to.
    m_etaLabel = new QLabel();
    m_etaLabel->setVisible(false);
    m_renderProgress = new QProgressBar();
    m_renderProgress->setMaximumWidth(200);
    m_renderProgress->setRange(0, 100);
    m_renderProgress->setValue(0);

    statusBar()->addWidget(m_statusLabel, 1);
    m_mcpStatusLabel = new QLabel();
    m_mcpStatusLabel->setVisible(false);

    statusBar()->addPermanentWidget(m_mcpStatusLabel);
    statusBar()->addPermanentWidget(m_debugValueLabel);
    statusBar()->addPermanentWidget(m_editModeLabel);
    statusBar()->addPermanentWidget(m_sampleCountLabel);
    statusBar()->addPermanentWidget(m_sampleRateLabel);
    statusBar()->addPermanentWidget(m_etaLabel);
    statusBar()->addPermanentWidget(m_renderProgress);

    // The sample rate has to fall to zero when accumulation stops, and it
    // cannot learn that from a frame: past the target, or while paused, the
    // render loop stops asking for frames, so the last one ever delivered
    // would leave its rate standing on screen indefinitely. Ticking drains the
    // window whether or not anything is rendering.
    m_sampleRateTimer = new QTimer(this);
    m_sampleRateTimer->setInterval(250);
    connect(m_sampleRateTimer, &QTimer::timeout,
            this, &MainWindow::refreshSampleRateLabel);
    m_sampleRateTimer->start();

    // Transient messages expire. Around thirty call sites used to write into
    // this label with no timeout, so whatever happened last stayed there
    // looking like the current state of the application.
    m_statusTimer = new QTimer(this);
    m_statusTimer->setSingleShot(true);
    connect(m_statusTimer, &QTimer::timeout, this, [this]() {
        m_statusLabel->setText(tr("Ready"));
        m_statusLabel->setToolTip(QString());
    });
}

void MainWindow::showStatusMessage(const QString& message, int timeoutMs) {
    // A message may carry detail after its first line -- every warning a
    // scene load raised -- which goes in the tooltip rather than stretching
    // the bar, and is given longer than a transient "Lighting updated".
    const qsizetype detail = message.indexOf(QLatin1Char('\n'));
    m_statusLabel->setText(detail < 0 ? message : message.left(detail));
    m_statusLabel->setToolTip(detail < 0 ? QString() : message.mid(detail + 1));
    if (detail >= 0 && timeoutMs > 0) {
        timeoutMs = std::max(timeoutMs, 30000);
    }
    if (timeoutMs > 0) {
        m_statusTimer->start(timeoutMs);
    } else {
        m_statusTimer->stop();
    }
}

void MainWindow::updateRenderProgress() {
    const uint32_t target = m_viewport ? m_viewport->targetSPP() : 0;
    const uint32_t samples = m_viewport ? m_viewport->currentSampleCount() : 0;
    if (target == 0) {
        // Infinite mode: pulsing indeterminate bar while accumulating.
        m_renderProgress->setRange(0, 0);
        return;
    }
    if (m_renderProgress->maximum() != 100) {
        m_renderProgress->setRange(0, 100);
    }
    const int percent = static_cast<int>(
        std::min<uint32_t>(100u, (samples * 100u) / target));
    m_renderProgress->setValue(percent);
}

void MainWindow::setupConnections() {
    // The menu is built before the docks, so panel receivers exist only now.
    connect(m_timelinePlayAction, &QAction::triggered, m_timelinePanel, &TimelinePanel::togglePlay);
    connect(m_timelinePrevAction, &QAction::triggered, m_timelinePanel, &TimelinePanel::stepBack);
    connect(m_timelineNextAction, &QAction::triggered, m_timelinePanel, &TimelinePanel::stepForward);
    connect(m_timelineStartAction, &QAction::triggered, m_timelinePanel, &TimelinePanel::goToStart);
    connect(m_timelineEndAction, &QAction::triggered, m_timelinePanel, &TimelinePanel::goToEnd);
    connect(m_timelineLoopAction, &QAction::toggled, m_timelinePanel, &TimelinePanel::setLoop);
    connect(m_cameraCaptureKeyAction, &QAction::triggered, m_cameraPanel,
            &CameraPanel::captureRequested);
    connect(m_cameraAddKeyAction, &QAction::triggered, m_cameraPanel, &CameraPanel::addKeyframe);
    connect(m_cameraUpdateKeyAction, &QAction::triggered, m_cameraPanel,
            &CameraPanel::updateKeyframe);
    connect(m_cameraDeleteKeyAction, &QAction::triggered, m_cameraPanel,
            &CameraPanel::deleteKeyframe);
    // Both ways: the panel's own Loop box used to leave the menu's tick
    // saying the opposite.
    connect(m_timelinePanel, &TimelinePanel::loopChanged, this, [this](bool loop) {
        const QSignalBlocker blocker(m_timelineLoopAction);
        m_timelineLoopAction->setChecked(loop);
    });
    connect(m_cameraPanel, &CameraPanel::keySelectionChanged, this, [this](bool has) {
        m_cameraUpdateKeyAction->setEnabled(has);
        m_cameraDeleteKeyAction->setEnabled(has);
    });
    m_cameraUpdateKeyAction->setEnabled(m_cameraPanel->hasSelectedKey());
    m_cameraDeleteKeyAction->setEnabled(m_cameraPanel->hasSelectedKey());

    connect(m_renderSettingsPanel, &RenderSettingsPanel::autoExportToggled,
            this, &MainWindow::applyAutoExport);
    {
        QSettings settings;
        const bool autoExport = settings.value(QStringLiteral("render/auto_export"), false).toBool();
        m_renderSettingsPanel->setAutoExportOnComplete(autoExport);
        m_autoExportAction->setChecked(autoExport);
    }

    // Connect Vulkan window signals
    connect(m_viewport, &ViewportWindow::frameRendered,
            this, &MainWindow::onFrameRendered);

    // Connect scene loaded signal to update panels
    // Queued for the same reason the sceneLoaded failure branch below is: it
    // is emitted from inside initResources(), and a modal dialog there would
    // run a nested event loop in the middle of Qt creating device resources.
    connect(m_viewport, &ViewportWindow::renderContextFailed,
            this, [this](const QString& message) {
                showStatusMessage(tr("The renderer failed to start"));
                QMessageBox::critical(this, tr("Renderer Unavailable"), message);
            }, Qt::QueuedConnection);
    connect(m_viewport, &ViewportWindow::renderingStopped,
            this, [this] {
                showStatusMessage(tr("Rendering stopped"));
                QMessageBox::warning(
                    this, tr("Rendering Stopped"),
                    tr("Recording a frame failed, so the viewport has stopped rendering "
                       "this scene. The log has the reason. Reopen the scene to "
                       "render it again."));
            }, Qt::QueuedConnection);

    connect(m_viewport, &ViewportWindow::sceneLoaded,
            this, [this](bool success, const QString& message) {
                resetHoverReadback();
                m_lastSceneLoadSucceeded = success;
                m_lastSceneLoadMessage = message;
                if (success) {
                    // The open is only now known to have worked, which is the
                    // first point at which the file is worth remembering.
                    const bool openedDocument = !m_pendingOpenPath.isEmpty();
                    const HistorySuppressor noHistory(m_suppressHistory);
                    // A reloaded scene starts with a fresh CRI buffer, so a slot
                    // remembered from the previous one would point at nothing.
                    m_lastCriIndex = -1;
                    m_lastCri.reset();
                    if (openedDocument) {
                        // A material index picked in the previous document names
                        // some other material in this one; Assign Spectrum must
                        // not land on it.
                        m_currentMaterialIndex = -1;
                        if (m_pendingDocumentConfig) {
                            applyConfig(*m_pendingDocumentConfig);
                            m_currentConfigFile = m_pendingOpenPath;
                            m_configManager->adoptRawConfig(
                                std::make_shared<quantiloom::Config>(*m_pendingRawConfig));
                        } else {
                            // A bare model has no configuration behind it, so
                            // there is no document to save over -- Save asks
                            // for a destination the first time -- and the
                            // previous document's configuration must go: the
                            // manager would otherwise keep offering the TOML
                            // opened earlier as this model's raw config.
                            m_lastConfig.reset();
                            m_loadedLighting.reset();
                            m_currentConfigFile.clear();
                            m_currentSceneFile = m_pendingOpenPath;
                            m_configManager->clearLoadedConfig();
                            m_editedNodes.clear();
                            m_editedMaterials.clear();
                            m_illuminant = {};
                            m_illuminant.kind = QStringLiteral("none");
                            m_lightingPanel->setIlluminant(m_illuminant);
                        }
                        setCurrentDocument(m_pendingOpenPath);
                        rememberRecentFile(m_pendingOpenPath);
                    }
                    m_pendingOpenPath.clear();
                    m_pendingDocumentConfig.reset();
                    m_pendingRawConfig.reset();
                    m_resolutionBeforeOpen.reset();
                    updatePanelsFromScene();
                    if (openedDocument) seedPastedNodesFromDocument();
                    syncPanelsFromRenderer();
                    if (openedDocument) {
                        m_loadedLighting = std::make_unique<quantiloom::LightingParams>(*m_lightingParams);
                        m_undoStack->clear();
                        markDocumentClean();
                    }
                    showStatusMessage(message);
                } else {
                    // The whole failure branch runs a turn later, because none
                    // of it can safely run where this signal is emitted from.
                    //
                    // Returning to the guidance page hides the window container
                    // holding the Vulkan surface, and Qt answers that by
                    // releasing the renderer's resources -- which destroys the
                    // render context from inside a signal that context's own
                    // loadScene() emitted. For a scene named on the command
                    // line it is worse still: that load runs from
                    // initResources(), so the teardown re-enters Qt while it is
                    // creating the very resources being destroyed. The dialog
                    // then exec()ed a nested event loop in the middle of it,
                    // which is why it came up empty and took the window with
                    // it.
                    if (!m_pendingOpenPath.isEmpty() && m_resolutionBeforeOpen) {
                        applyRenderResolution(*m_resolutionBeforeOpen, /*editsDocument=*/false);
                    }
                    m_resolutionBeforeOpen.reset();
                    m_pendingOpenPath.clear();
                    m_pendingDocumentConfig.reset();
                    m_pendingRawConfig.reset();

                    // Read now, not in the turn below: ql_apply_config clears
                    // it as soon as its open returns, and the message it
                    // reports came from the two fields set above.
                    const bool toCaller = m_openFailuresGoToCaller;
                    QMetaObject::invokeMethod(this, [this, message, toCaller]() {
                        // Deliberately *not* returning to the guidance page.
                        //
                        // openPath() shows the render surface before asking for
                        // the load, because the Vulkan window only builds its
                        // renderer once it is exposed. Hiding it again is
                        // therefore not a page change: Qt releases the
                        // renderer's resources, the render context is destroyed,
                        // and the application does not survive that. Going out
                        // and back is destructive in a way the guidance page is
                        // not worth.
                        //
                        // What that page was here for was to explain an empty
                        // viewport. The dialog below and the status line say
                        // more than it would, and File > Open is still one
                        // menu away.
                        showStatusMessage(tr("Failed to load scene"));
                        if (!toCaller) {
                            QMessageBox::warning(this, tr("Scene Load Failed"), message);
                        }
                    }, Qt::QueuedConnection);
                }
            });

    // Connect viewport click for selection
    connect(m_viewport, &ViewportWindow::viewportClicked,
            this, &MainWindow::onViewportClicked);

    // Connect viewport hover for debug value display
    connect(m_viewport, &ViewportWindow::mouseHovered,
            this, &MainWindow::onViewportHovered);
    connect(m_viewport, &ViewportWindow::mouseHoverLeft,
            this, &MainWindow::resetHoverReadback);
    connect(m_viewport, &ViewportWindow::pixelReadbackInvalidated,
            this, &MainWindow::resetHoverReadback);

    // Keep the camera panel in step with orbit, pan, zoom and fly.
    connect(m_viewport, &ViewportWindow::cameraChanged,
            this, &MainWindow::onCameraChanged);

    // A scene opening, a pipeline building, a thermal solve: the renderer runs
    // them on a worker and keeps this thread's event loop turning, and says so
    // once one has outlasted a moment. The card is modal because nothing on
    // the window can reach the renderer until it is done.
    connect(m_viewport, &ViewportWindow::longOperationStarted,
            this, [this](const QString& description) {
                if (!m_busyOverlay) {
                    m_busyOverlay = new BusyOverlay(m_viewportFrame);
                }
                m_busyOverlay->start(description);
                if (!m_pendingOpenPath.isEmpty()) {
                    m_busyOverlay->setDetail(QFileInfo(m_pendingOpenPath).fileName());
                }
                showStatusMessage(description, 0);
            });
    connect(m_viewport, &ViewportWindow::longOperationFinished,
            this, [this]() {
                if (m_busyOverlay) {
                    m_busyOverlay->finish();
                }
                showStatusMessage(tr("Ready"));
            });

    // The epoch build runs inside the SDK call that asked for the hour, which
    // is usually on the renderer's worker -- then the card shows the count.
    // When it is not, the event loop is not turning: the label is painted by
    // hand or not until the build is over, when it stops being useful.
    connect(m_viewport, &ViewportWindow::thermalEpochBuilding,
            this, [this](int epoch, int count) {
                const QString progress =
                    tr("Building thermal epoch %1 of %2\u2026").arg(epoch + 1).arg(count);
                if (m_busyOverlay && m_busyOverlay->isVisible()) {
                    m_busyOverlay->setDetail(progress);
                }
                showStatusMessage(progress, 5000);
                m_statusLabel->repaint();
            });
}

void MainWindow::setupEditingSystem() {
    // Pass to Vulkan window
    m_viewport->setEditingComponents(m_selectionManager, m_transformGizmo, m_undoStack);

    // Connect undo/redo actions
    connect(m_undoAction, &QAction::triggered, m_undoStack, &UndoStack::undo);
    connect(m_redoAction, &QAction::triggered, m_undoStack, &UndoStack::redo);

    // Connect undo stack state changes
    connect(m_undoStack, &UndoStack::canUndoChanged, this, &MainWindow::onUndoRedoChanged);
    connect(m_undoStack, &UndoStack::canRedoChanged, this, &MainWindow::onUndoRedoChanged);
    connect(m_undoStack, &UndoStack::cleanChanged, this,
            [this](bool) { scheduleDocumentModifiedRefresh(); });
    // Fires after every push, undo and redo: undo/redo move node transforms
    // under the panels, which otherwise showed the pre-undo values until the
    // node was deselected and reselected.
    connect(m_undoStack, &UndoStack::indexChanged, this,
            [this](int) {
                // Topology first: if the undo removed or restored nodes, the
                // tree and the selection must reflect that before the panels
                // re-read the selection
                refreshTopologyIfChanged();
                refreshSelectionPanels();
                scheduleDocumentModifiedRefresh();
            });

    // Connect selection changes
    connect(m_selectionManager, &SelectionManager::selectionChanged,
            this, &MainWindow::onSelectionChanged);

    // Connect gizmo transform changes
    connect(m_transformGizmo, &TransformGizmo::dragStarted,
            this, &MainWindow::onGizmoDragStarted);
    connect(m_transformGizmo, &TransformGizmo::transformChanged,
            this, &MainWindow::onGizmoTransformChanged);
    connect(m_transformGizmo, &TransformGizmo::transformFinished,
            this, &MainWindow::onGizmoTransformFinished);
    connect(m_transformGizmo, &TransformGizmo::dragCancelled,
            this, &MainWindow::onGizmoDragCancelled);

    // Keep the status chip, the Edit ▸ Transform entries and the toolbar
    // buttons showing the gizmo's actual state, whichever of them changed it.
    connect(m_transformGizmo, &TransformGizmo::modeChanged,
            this, [this](TransformGizmo::Mode mode) {
                switch (mode) {
                    case TransformGizmo::Mode::Translate: m_translateAction->setChecked(true); break;
                    case TransformGizmo::Mode::Rotate:    m_rotateAction->setChecked(true); break;
                    case TransformGizmo::Mode::Scale:     m_scaleAction->setChecked(true); break;
                }
                updateEditModeLabel();
            });

    connect(m_transformGizmo, &TransformGizmo::spaceChanged,
            this, [this](TransformGizmo::Space space) {
                const bool local = space == TransformGizmo::Space::Local;
                const QSignalBlocker blocker(m_localSpaceAction);
                m_localSpaceAction->setChecked(local);
                showStatusMessage(local ? tr("Local space") : tr("World space"));
            });

    // Sync selection with scene tree panel (highlight selected items)
    connect(m_selectionManager, &SelectionManager::selectionChanged,
            m_sceneTreePanel, &SceneTreePanel::setSelectedNodes);

    connect(m_selectionManager, &SelectionManager::selectionCleared,
            m_sceneTreePanel, &SceneTreePanel::clearSelectionHighlight);
}

// ============================================================================
// Translation
// ============================================================================

void MainWindow::changeEvent(QEvent* event) {
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    } else if (uistyle::isThemeChangeEvent(event)) {
        restyleUi();
    } else if (event->type() == QEvent::WindowStateChange && m_titleBar) {
        // Covers every route into and out of maximised, including the ones the
        // button never sees: Aero Snap, Win+Up, double-clicking the caption.
        m_titleBar->setWindowMaximized(isMaximized());
    }
    QMainWindow::changeEvent(event);
}

bool MainWindow::nativeEvent(const QByteArray& eventType, void* message, qintptr* result) {
    if (m_chrome && m_chrome->handleNativeEvent(message, result)) {
        return true;
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::retranslateUi() {
    m_fileMenu->setTitle(tr("&File"));
    m_openAction->setText(tr("&Open..."));
    m_recentMenu->setTitle(tr("Open &Recent"));
    m_saveAction->setText(tr("&Save"));
    m_saveAsAction->setText(tr("Save &As..."));
    m_exportImageAction->setText(tr("Export &Image (raw render)..."));
    m_exportFusionAction->setText(tr("Export Fusion Dataset..."));
    m_exportCubeAction->setText(tr("Render Hyperspectral &Cube..."));
    m_exportCubeAction->setToolTip(
        tr("Trace every band to completion and stream the cube to disk"));
    m_renderSequenceAction->setText(tr("Render Se&quence..."));
    m_renderSequenceAction->setToolTip(
        tr("Render this scene once per step of a temperature sweep"));
    m_dumpThermalElementsAction->setText(tr("Export Thermal &Elements (CSV)..."));
    m_dumpThermalElementsAction->setToolTip(
        tr("Write the solved temperature per triangle at the hour on screen, "
           "with the material properties the solve actually used."));
    m_exportCameraProductsAction->setText(tr("Export Camera &Products..."));
    m_exportCameraProductsAction->setToolTip(
        tr("Commit one device acquisition and write every enabled product "
           "(RAW DN, corrected signal, band measurement, apparent temperature, "
           "display) with its units and calibration status."));
    m_exportImageAction->setToolTip(
        tr("Write the accumulated render without display mapping."));
    m_screenshotAction->setText(tr("Save Screensho&t (as displayed)"));
    m_screenshotAction->setToolTip(
        tr("Write what the viewport shows, display mapping included."));
    m_exitAction->setText(tr("E&xit"));

    m_editMenu->setTitle(tr("&Edit"));
    m_transformMenu->setTitle(tr("&Transform"));
    m_translateAction->setText(tr("&Translate"));
    m_rotateAction->setText(tr("&Rotate"));
    m_scaleAction->setText(tr("&Scale"));
    m_localSpaceAction->setText(tr("&Local Space"));
    m_localSpaceAction->setToolTip(tr("Transform along the object's own axes instead of the world's"));
    m_selectAllAction->setText(tr("Select &All"));
    m_invertSelectionAction->setText(tr("&Invert Selection"));
    m_copyAction->setText(tr("&Copy"));
    m_pasteAction->setText(tr("&Paste"));
    m_pasteAction->setToolTip(
        tr("Paste as instances: geometry and materials stay shared with the source."));
    m_duplicateAction->setText(tr("D&uplicate"));
    m_deleteAction->setText(tr("De&lete"));
    m_preferencesAction->setText(tr("&Preferences..."));

    m_viewMenu->setTitle(tr("&View"));
    if (m_workspaceMenu) {
        m_workspaceMenu->setTitle(tr("&Workspace"));
        for (QAction* action : std::as_const(m_workspaceActions)) {
            action->setText(WorkspaceManager::workspaceTitle(action->data().toString()));
        }
        m_workspaces->retranslateUi();
    }
    if (m_viewportFrame) {
        m_viewportFrame->retranslateUi();
    }
    if (m_titleBar) {
        m_titleBar->retranslateUi();
    }
    m_panelsMenu->setTitle(tr("&Panels"));
    m_resetLayoutAction->setText(tr("&Reset Layout"));
    if (m_themeMenu) {
        m_themeMenu->setTitle(tr("&Theme"));
        for (auto it = m_themeActions.cbegin(); it != m_themeActions.cend(); ++it) {
            it.value()->setText(ThemeManager::displayName(it.key()));
        }
    }
    m_cameraMenu->setTitle(tr("&Camera"));
    m_resetCameraAction->setText(tr("&Reset View"));
    m_frameSelectedAction->setText(tr("&Frame Selected"));
    m_frameSelectedAction->setToolTip(
        tr("Orbit around the selection and pull back to fit it"));
    m_frameAllAction->setText(tr("Frame &All"));
    m_orthographicAction->setText(tr("&Orthographic"));
    m_orthographicAction->setToolTip(
        tr("Parallel projection: edges stay parallel and two things the same size "
           "measure the same at any depth"));
    for (QAction* action : std::as_const(m_viewPresetActions)) {
        const QString id = action->data().toString();
        if (id == QLatin1String("front"))       action->setText(tr("&Front"));
        else if (id == QLatin1String("back"))   action->setText(tr("&Back"));
        else if (id == QLatin1String("right"))  action->setText(tr("Ri&ght"));
        else if (id == QLatin1String("left"))   action->setText(tr("&Left"));
        else if (id == QLatin1String("top"))    action->setText(tr("&Top"));
        else if (id == QLatin1String("bottom")) action->setText(tr("Botto&m"));
    }

    m_debugMenu->setTitle(tr("&Debug Visualization"));
    for (QMenu* categoryMenu : std::as_const(m_debugCategoryMenus)) {
        const auto category =
            static_cast<catalog::DebugCategory>(categoryMenu->property("debugCategory").toInt());
        categoryMenu->setTitle(catalog::debugCategoryName(category));
    }
    for (auto it = m_debugActions.constBegin(); it != m_debugActions.constEnd(); ++it) {
        const auto mode = static_cast<quantiloom::DebugVisualizationMode>(it.key());
        it.value()->setText(catalog::debugModeName(mode));
        it.value()->setToolTip(catalog::debugModeDescription(mode));
    }
    m_displayMappingMenu->setTitle(tr("Display &Mapping"));
    for (QAction* action : m_displayToneGroup->actions()) {
        action->setText(catalog::displayMapToneLabel(
            static_cast<quantiloom::DisplayMapTone>(action->data().toInt())));
    }
    for (QAction* action : m_displayPaletteGroup->actions()) {
        action->setText(catalog::displayPaletteLabel(
            static_cast<quantiloom::DisplayPalette>(action->data().toInt())));
    }
    m_showSunDiskAction->setText(tr("Show &Sun Disk"));
    m_showSunDiskAction->setToolTip(
        tr("Draw the sun over the sky as a viewing aid. It is never part of the render: "
           "exports, pixel readings and the comparison never contain it."));
    m_showGridAction->setText(tr("Show &Grid"));
    m_showGridAction->setToolTip(
        tr("Ground grid overlay in the viewport; does not affect renders or accumulation."));
    m_motionAdaptiveResolutionAction->setText(tr("&Adaptive Resolution During Motion"));
    m_motionAdaptiveResolutionAction->setToolTip(
        tr("Trace fewer pixels while the camera or a gizmo is being dragged, for a "
           "smoother viewport. The image sharpens again when the gesture ends; "
           "exported images are never affected."));

    m_renderMenu->setTitle(tr("&Render"));
    m_startRenderAction->setText(tr("&Start Render"));
    m_startRenderAction->setToolTip(tr("Discard the accumulated samples and render from scratch"));
    // What it does: the samples are kept and Resume carries on from them.
    m_stopRenderAction->setText(tr("&Pause Render"));
    m_stopRenderAction->setToolTip(tr("Stop tracing, keeping the samples so far"));
    m_resumeRenderAction->setText(tr("&Resume Render"));
    m_resumeRenderAction->setToolTip(tr("Carry on from the samples already accumulated"));
    m_resetAccumulationAction->setText(tr("Reset &Accumulation"));
    m_qualityMenu->setTitle(tr("&Quality"));
    m_resolutionMenu->setTitle(tr("&Resolution"));
    m_resolutionCustomAction->setText(tr("Custom..."));
    m_resolutionCustomAction->setToolTip(tr("Render at a width and height of your choosing"));
    m_followMenu->setTitle(tr("&Follow Viewport"));
    m_followMenu->setToolTip(
        tr("Render at the viewport's pixel size times the scale, instead of a fixed size"));
    m_fitToViewAction->setText(tr("Fit to &View"));
    m_fitToViewAction->setToolTip(
        tr("On: the render is scaled to fit the viewport, up or down. Off: one render "
           "pixel per screen pixel, with scrollbars when it is larger than the viewport."));
    {
        const auto presets = catalog::qualityPresets();
        const auto actions = m_qualityGroup->actions();
        for (int i = 0; i < actions.size() && i < presets.size(); ++i) {
            actions.at(i)->setText(catalog::qualityPresetLabel(presets.at(i)));
        }
    }
    m_spectralMenu->setTitle(tr("&Spectral Mode"));
    m_vertexColorMenu->setTitle(tr("&Vertex Colours"));
    for (QAction* action : m_vertexColorGroup->actions()) {
        action->setText(catalog::vertexColorModeLabel(action->data().toString()));
    }
    // M, not T: Tools has T.
    m_timelineMenu->setTitle(tr("Ti&meline"));
    m_timelineCreateAction->setText(tr("Create Default Timeline"));
    m_cameraCaptureKeyAction->setText(tr("Capture Camera Keyframe"));
    m_cameraAddKeyAction->setText(tr("Add Camera Keyframe"));
    m_cameraUpdateKeyAction->setText(tr("Update Camera Keyframe"));
    m_cameraDeleteKeyAction->setText(tr("Delete Camera Keyframe"));
    m_cameraCaptureKeyAction->setToolTip(
        tr("Key the viewport's camera at the clock's time; with a key selected, "
           "replace it"));
    m_timelinePlayAction->setText(tr("&Play / Pause"));
    m_timelinePlayAction->setToolTip(
        tr("Run the clock. Which of the two playback modes it uses is the panel's "
           "Mode setting."));
    m_timelinePrevAction->setText(tr("Pre&vious Tick"));
    m_timelineNextAction->setText(tr("&Next Tick"));
    m_timelineStartAction->setText(tr("Go to &Start"));
    m_timelineEndAction->setText(tr("Go to &End"));
    m_timelineLoopAction->setText(tr("&Loop"));
    for (auto it = m_spectralActions.constBegin(); it != m_spectralActions.constEnd(); ++it) {
        const auto mode = static_cast<quantiloom::SpectralMode>(it.key());
        it.value()->setText(catalog::spectralModeLabel(mode));
        it.value()->setToolTip(catalog::spectralModeDescription(mode));
    }

    // Toolbar. Combo boxes are refilled by value, never by position, so the
    // current selection survives the language change instead of being reset
    // to whatever now sits at the old index.
    m_mainToolBar->setWindowTitle(tr("Main Toolbar"));
    m_spectralComboLabel->setText(tr("Spectral:"));
    m_debugComboLabel->setText(tr("Debug:"));
    // A mode the list leaves out (multispectral) shows as this, not as blank.
    m_spectralCombo->setPlaceholderText(tr("Other mode"));
    for (int i = 0; i < m_spectralCombo->count(); ++i) {
        const auto mode = static_cast<quantiloom::SpectralMode>(m_spectralCombo->itemData(i).toInt());
        m_spectralCombo->setItemText(i, catalog::spectralModeLabel(mode));
        m_spectralCombo->setItemData(i, catalog::spectralModeDescription(mode), Qt::ToolTipRole);
    }
    for (int i = 0; i < m_debugCombo->count(); ++i) {
        const QVariant itemData = m_debugCombo->itemData(i);
        if (!itemData.isValid()) continue;   // separator
        const auto mode = static_cast<quantiloom::DebugVisualizationMode>(itemData.toInt());
        m_debugCombo->setItemText(i, catalog::debugModeName(mode));
        m_debugCombo->setItemData(i, catalog::debugModeDescription(mode), Qt::ToolTipRole);
    }

    m_assignSpectrumAction->setText(tr("&Assign Measured Spectrum"));
    m_assignSpectrumAction->setToolTip(
        tr("Bind the material selected in the scene to the spectrum highlighted "
           "in the Spectral Library, replacing anything already bound"));
    m_addEndmemberAction->setText(tr("Add Spectral &Endmember"));
    m_addEndmemberAction->setToolTip(
        tr("Add the highlighted spectrum alongside the ones already bound, so "
           "the surface renders as a mixture of measured materials"));
    m_removeEndmemberAction->setText(tr("&Remove Spectral Endmember"));
    m_removeEndmemberAction->setToolTip(
        tr("Drop the endmember selected in the Spectral Library's list"));

    m_lightingMenu->setTitle(tr("&Lighting"));
    m_envBrowseAction->setText(tr("Choose &Environment Map..."));
    m_envEnabledAction->setText(tr("&Light from Environment Map"));
    m_envClearAction->setText(tr("&Clear Environment Map"));
    m_illuminantMenu->setTitle(tr("&Illuminant"));
    m_groundAction->setText(tr("Virtual &Ground"));
    m_groundAction->setToolTip(
        tr("A grey ground plane below the horizon, lit by the sun and sky"));
    m_skyDistributionMenu->setTitle(tr("Sky &Distribution"));
    for (QAction* action : m_skyDistributionGroup->actions()) {
        switch (static_cast<quantiloom::SkyDistribution>(action->data().toInt())) {
        case quantiloom::SkyDistribution::HosekWilkie:
            action->setText(tr("&Hosek-Wilkie"));
            break;
        case quantiloom::SkyDistribution::Prague:
            action->setText(tr("&Prague (2021)"));
            action->setToolTip(
                tr("The Prague sky model: sky radiance and sun and view-path transmittance "
                   "from a dataset file. With the NN atmosphere on, the NN sky is used "
                   "instead"));
            break;
        default:
            action->setText(tr("&Isotropic"));
            break;
        }
    }
    m_pragueDatasetAction->setText(tr("Prague Sky &Dataset..."));
    m_pragueDatasetAction->setToolTip(
        tr("Choose the Prague sky model's dataset file (.dat), downloaded from the model's "
           "GitHub page"));
    // The entries take the panel's labels when the menu opens; see setupMenus.
    m_cameraSimulationAction->setText(tr("&Camera Simulation"));
    m_cameraSimulationAction->setToolTip(
        tr("Render through the physical camera on the Camera panel"));
    m_thermalSolveAction->setText(tr("&Thermal Solve"));
    m_thermalSolveAction->setToolTip(
        tr("Solve surface temperatures over the simulated day"));
    m_autoExportAction->setText(tr("E&xport EXR When Target Is Reached"));
    m_autoExportAction->setToolTip(
        tr("Writes beside the open configuration, named after it and the sample count. "
           "Has no effect in Infinite mode, which has no target to reach."));

    m_pathTracingMenu->setTitle(tr("&Path Tracing"));
    m_pathDepthMenu->setTitle(tr("Max Path &Depth"));
    m_pathDepthMenu->menuAction()->setToolTip(
        tr("The most scattering events one camera ray carries. 0 shades the primary hit "
           "with its local terms only."));
    m_skyEstimatorMenu->setTitle(tr("Sky &Estimator"));
    for (QAction* action : m_skyEstimatorGroup->actions()) {
        if (static_cast<quantiloom::SkyEstimator>(action->data().toInt()) ==
            quantiloom::kSkyEstimatorTraced) {
            action->setText(tr("&Traced (plain path tracer)"));
        } else {
            action->setText(tr("&Residual (analytic sky + traced residual)"));
        }
    }
    m_skyVisibilityAction->setText(tr("Sky &Visibility"));
    m_skyVisibilityAction->setToolTip(
        tr("Scale the sky's control variate by each triangle's measured sky visibility: "
           "the same mean, less noise indoors"));
    m_skyPortalsAction->setText(tr("Sky P&ortals (Interiors)"));
    m_skyPortalsAction->setToolTip(
        tr("Aim part of an indoor bounce through the scene's thin panes of glass: the same "
           "mean, less noise in a room lit through windows, about 10-15% slower"));
    m_radianceTermsMenu->setTitle(tr("Radiance &Terms"));
    m_allTermsAction->setText(tr("&All Terms"));
    for (QAction* action : m_radianceTermActions) {
        switch (action->data().toUInt()) {
        case quantiloom::kRadianceTermEmission: action->setText(tr("&Emission")); break;
        case quantiloom::kRadianceTermSun: action->setText(tr("&Sun")); break;
        case quantiloom::kRadianceTermSky: action->setText(tr("S&ky")); break;
        case quantiloom::kRadianceTermIndirect: action->setText(tr("&Indirect")); break;
        case quantiloom::kRadianceTermBackground: action->setText(tr("&Background")); break;
        case quantiloom::kRadianceTermPath: action->setText(tr("&View Path")); break;
        default: action->setText(tr("&Other")); break;
        }
    }
    m_radianceTermsMenu->menuAction()->setToolTip(
        tr("Which radiance terms the primary vertex keeps. Unticking some takes the render "
           "apart and changes the image on purpose; RGB mode has no term split"));

    m_toolsMenu->setTitle(tr("&Tools"));
    m_spectralGenAction->setText(tr("Spectral Material &Generator"));
    m_compareLoadAction->setText(tr("Load Comparison &Reference..."));
    m_compareAction->setText(tr("&Compare with Current Frame"));
    m_compareAction->setToolTip(
        tr("Bias, RMSE, 95th percentile and worst pixel of the frame on screen "
           "against the reference, in the Comparison panel"));
    m_mcpAction->setText(tr("&MCP Server"));
    m_mcpAction->setToolTip(tr("Let an agent drive Studio over a local connection"));
    updateMcpStatusLabel();

    m_helpMenu->setTitle(tr("&Help"));
    m_shortcutsAction->setText(tr("&Keyboard Shortcuts"));
    m_debugReferenceAction->setText(tr("Reading &Debug Output"));
    m_aboutAction->setText(tr("&About"));
    m_aboutQtAction->setText(tr("About &Qt"));

    // Dock titles are not set here: each panel names itself and the dock
    // follows, which is what stopped a fully translated panel from sitting
    // under an English label.

    if (m_statusLabel->text().isEmpty() || !m_statusTimer->isActive()) {
        m_statusLabel->setText(tr("Ready"));
    }
    // Repainted from the measurement rather than blanked: a language switch
    // while nothing is rendering has no frame coming along afterwards to put
    // the figure back.
    refreshSampleRateLabel();
    m_sampleCountLabel->setText(tr("Samples: %1").arg(
        m_viewport ? m_viewport->currentSampleCount() : 0));
    m_debugValueLabel->setText(tr("Hover the viewport to inspect"));
    // From the gizmo's mode, not "if empty": a language switch otherwise left
    // the chip in the old language until the next mode change.
    updateEditModeLabel();

    onUndoRedoChanged();
    rebuildRecentMenu();
    updateWindowTitle();
}

// ============================================================================
// Document state
// ============================================================================

void MainWindow::updateWindowTitle() {
    const QString document = m_currentConfigFile.isEmpty() ? m_currentSceneFile
                                                           : m_currentConfigFile;
    const QString name = document.isEmpty() ? tr("Untitled")
                                            : QFileInfo(document).fileName();
    // "[*]" is Qt's placeholder for the modified marker; setWindowModified
    // decides whether it renders.
    setWindowTitle(tr("%1[*] — Quantiloom Studio").arg(name));
    setWindowFilePath(document);
    setWindowModified(m_sceneModified);
}

void MainWindow::setCurrentDocument(const QString& filePath) {
    if (filePath.endsWith(QLatin1String(".toml"), Qt::CaseInsensitive)) {
        m_currentConfigFile = filePath;
    }
    // Deliberately not remembering the file here. This runs when the open is
    // *requested*, and for a model or a config's scene the load is asynchronous
    // -- so a file that turned out to be unopenable was listed under Recent
    // regardless. It is remembered from the sceneLoaded handler instead, where
    // the outcome is known.
    updateWindowTitle();
}

void MainWindow::setSceneModified(bool modified) {
    if (m_suppressHistory) return;
    if (!modified) {
        markDocumentClean();
        return;
    }
    scheduleDocumentModifiedRefresh();
}

void MainWindow::markDocumentClean() {
    SceneConfig config;
    collectCurrentConfig(config);
    m_cleanDocument = m_configManager->exportConfigToString(config);
    m_undoStack->setClean();
    m_sceneModified = false;
    setWindowModified(false);
    m_modifiedRefreshPending = false;
}

void MainWindow::scheduleDocumentModifiedRefresh() {
    if (m_suppressHistory || m_modifiedRefreshPending) return;
    m_modifiedRefreshPending = true;
    QTimer::singleShot(0, this, [this] { refreshDocumentModified(); });
}

void MainWindow::refreshDocumentModified() {
    m_modifiedRefreshPending = false;
    if (m_suppressHistory) return;
    SceneConfig config;
    collectCurrentConfig(config);
    // Compare the persistent document as well as the history position: direct
    // edits (including the camera) must survive an undo back to a clean index.
    m_sceneModified = m_configManager->exportConfigToString(config) != m_cleanDocument;
    setWindowModified(m_sceneModified);
}

bool MainWindow::documentModified() {
    if (m_modifiedRefreshPending) refreshDocumentModified();
    return m_sceneModified;
}

bool MainWindow::confirmDiscardChanges() {
    if (!documentModified()) {
        return true;
    }
    const auto reply = QMessageBox::question(
        this,
        tr("Unsaved Changes"),
        tr("The scene configuration has been modified. Save your changes?"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (reply == QMessageBox::Save) {
        return onSaveScene();
    }
    return reply == QMessageBox::Discard;
}

// ============================================================================
// Recent files
// ============================================================================

QStringList MainWindow::recentFiles() const {
    QSettings settings;
    return settings.value(kRecentFilesKey).toStringList();
}

void MainWindow::rememberRecentFile(const QString& filePath) {
    if (filePath.isEmpty()) {
        return;
    }
    QSettings settings;
    QStringList files = settings.value(kRecentFilesKey).toStringList();
    files.removeAll(filePath);
    files.prepend(filePath);
    while (files.size() > kMaxRecentFiles) {
        files.removeLast();
    }
    settings.setValue(kRecentFilesKey, files);
    rebuildRecentMenu();
}

void MainWindow::openRecentFile(const QString& path) {
    // One route for the menu and the empty-state page, so both check the file
    // is still there and both offer to drop it when it is not.
    if (!QFileInfo::exists(path)) {
        const auto reply = QMessageBox::question(
            this, tr("Open Failed"),
            tr("This file no longer exists:\n%1\n\nRemove it from the recent files?")
                .arg(path),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
        if (reply == QMessageBox::Yes) {
            QSettings settings;
            QStringList files = settings.value(kRecentFilesKey).toStringList();
            files.removeAll(path);
            settings.setValue(kRecentFilesKey, files);
            rebuildRecentMenu();
        }
        return;
    }
    if (confirmDiscardChanges()) {
        openPath(path);
    }
}

void MainWindow::rebuildRecentMenu() {
    if (!m_recentMenu) {
        return;
    }
    m_recentMenu->clear();

    const QStringList files = recentFiles();
    for (const QString& path : files) {
        QAction* action = m_recentMenu->addAction(QFileInfo(path).fileName());
        action->setToolTip(path);
        connect(action, &QAction::triggered, this, [this, path]() { openRecentFile(path); });
    }

    m_recentMenu->setEnabled(!files.isEmpty());
    if (files.isEmpty()) {
        m_recentMenu->addAction(tr("(none)"))->setEnabled(false);
    } else {
        m_recentMenu->addSeparator();
        m_recentMenu->addAction(tr("Clear List"), this, [this]() {
            QSettings settings;
            settings.remove(kRecentFilesKey);
            rebuildRecentMenu();
        });
    }
    // The empty-state page lists the same files; clearing the list or
    // dropping a missing entry has to reach it too.
    if (m_viewportFrame) {
        m_viewportFrame->setRecentFiles(files);
    }
}

// ============================================================================
// Persistence
// ============================================================================

void MainWindow::saveWindowState() const {
    QSettings settings;
    settings.setValue(kGeometryKey, saveGeometry());
    settings.setValue(kStateVersionKey, kWindowStateVersion);
    // Dock arrangements are stored per workspace rather than as one blob, so
    // a personal layout in one workspace does not follow the user into
    // another.
    m_workspaces->save(settings);
}

void MainWindow::restoreWindowState() {
    QSettings settings;
    if (settings.value(kStateVersionKey, 0).toInt() != kWindowStateVersion) {
        // Written by a build with a different dock inventory. Restoring it
        // would produce a window missing panels that now exist, so it is
        // discarded rather than half-applied.
        return;
    }
    const QByteArray geometry = settings.value(kGeometryKey).toByteArray();
    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    }
    m_workspaces->restore(settings);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    // An offline render in flight would hold the exit until its worker
    // returned -- a cube stops only between bands -- with no window left to
    // say why. Qt 6 routes a quit request through these close events too.
    if ((m_cubeDialog && m_cubeDialog->isRunning()) ||
        (m_sequenceDialog && m_sequenceDialog->isRunning())) {
        QMessageBox::information(
            this, tr("Render in Progress"),
            tr("An offline render is still running. Stop it, or wait for it to "
               "finish, before closing Quantiloom Studio."));
        if (m_sequenceDialog && m_sequenceDialog->isRunning()) {
            m_sequenceDialog->raise();
        } else if (m_cubeDialog) {
            m_cubeDialog->raise();
        }
        event->ignore();
        return;
    }
    if (!confirmDiscardChanges()) {
        event->ignore();
        return;
    }
    saveWindowState();
    event->accept();
}

// ============================================================================
// Slots
// ============================================================================

void MainWindow::onOpenScene() {
    if (!confirmDiscardChanges()) {
        return;
    }

    const QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open Scene or Configuration"),
        m_currentConfigFile.isEmpty() ? QString()
                                      : QFileInfo(m_currentConfigFile).absolutePath(),
        tr("Scenes and Configurations (*.toml *.gltf *.glb *.usd *.usda *.usdc *.usdz);;"
           "TOML Configuration (*.toml);;"
           "glTF Files (*.gltf *.glb);;"
           "OpenUSD Files (*.usd *.usda *.usdc *.usdz);;"
           "All Files (*)"));

    if (!fileName.isEmpty()) {
        openPath(fileName);
    }
}

void MainWindow::dragEnterEvent(QDragEnterEvent* event) {
    // Configurations only. A dropped model would have to invent a document
    // around itself -- which file dialog Open does deliberately, with a
    // confirmation -- and a dropped .exr has no unambiguous meaning either
    // (environment map? something to compare against?). Both stay on the
    // routes that ask.
    if (droppedConfigPath(event->mimeData()).isEmpty()) {
        return;
    }
    event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent* event) {
    const QString path = droppedConfigPath(event->mimeData());
    if (path.isEmpty()) {
        return;
    }
    event->acceptProposedAction();
    if (!confirmDiscardChanges()) {
        return;
    }
    openPath(path);
}

QString MainWindow::droppedConfigPath(const QMimeData* mime) {
    if (!mime || !mime->hasUrls()) {
        return {};
    }
    const QList<QUrl> urls = mime->urls();
    // One file. A multi-file drop has no sensible reading when the window
    // holds a single document.
    if (urls.size() != 1 || !urls.first().isLocalFile()) {
        return {};
    }
    const QString path = urls.first().toLocalFile();
    if (!path.endsWith(QLatin1String(".toml"), Qt::CaseInsensitive)) {
        return {};
    }
    return path;
}

void MainWindow::openFromCommandLine(const QString& filePath) {
    if (!QFileInfo::exists(filePath)) {
        showStatusMessage(tr("No such file: %1").arg(filePath));
        return;
    }
    openPath(filePath);
}

bool MainWindow::openPath(const QString& filePath) {
    if (!m_pendingOpenPath.isEmpty()) {
        // Said rather than ignored: a second open while the first is loading
        // used to do nothing at all.
        showStatusMessage(tr("Still opening %1 — try again when it has loaded")
                              .arg(QFileInfo(m_pendingOpenPath).fileName()));
        return false;
    }
    // A refusal here is the open's outcome as much as a failed load is, so it
    // is reported the same way: to an MCP caller through the load report, to
    // a person in a dialog.
    const auto refuseOpen = [this](const QString& reason) {
        if (m_openFailuresGoToCaller) {
            m_lastSceneLoadSucceeded = false;
            m_lastSceneLoadMessage = reason;
            showStatusMessage(reason);
        } else {
            QMessageBox::warning(this, tr("Open Failed"), reason);
        }
    };
    std::unique_ptr<SceneConfig> pending;
    std::shared_ptr<const quantiloom::Config> raw;
    if (filePath.endsWith(QLatin1String(".toml"), Qt::CaseInsensitive)) {
        ConfigManager loader;
        pending = std::make_unique<SceneConfig>();
        if (!loader.loadConfig(filePath, *pending)) {
            refuseOpen(tr("Failed to load configuration: %1").arg(loader.lastError()));
            return false;
        }
        // Any syntactically valid TOML parses, so a successful load says
        // nothing about whether this file is a *scene* configuration.
        // Without a scene there is nothing to render -- which is how opening
        // an unrelated .toml from some other project once reported success
        // and showed an empty viewport. The core rejects the same input for
        // the same reason, and accepts [[models]] as a third way of naming a
        // scene.
        if (pending->gltfPath.isEmpty() && pending->usdPath.isEmpty() && pending->models.isEmpty()) {
            refuseOpen(
                tr("%1 is not a scene configuration: it names no scene.gltf, scene.usd "
                   "or [[models]].").arg(QFileInfo(filePath).fileName()));
            return false;
        }
        raw = loader.sharedRawConfig();
    }
    // The file was parsed by a ConfigManager of its own, and nothing of the
    // open document is replaced until sceneLoaded reports success: a file
    // that fails to load leaves the current document, its panels and its
    // undo history as they were.
    m_pendingOpenPath = filePath;
    m_pendingDocumentConfig = std::move(pending);
    m_pendingRawConfig = raw;
    // Show the render surface *before* asking for the load: the Vulkan window
    // only creates its renderer once it is exposed, so keeping the guidance
    // page up until the scene reports success would wait on a renderer that
    // was itself waiting to be shown.
    m_viewportFrame->setSceneLoaded(true);
    // The load is asynchronous and can take seconds on a large scene; the
    // sceneLoaded handler replaces this with the outcome.
    showStatusMessage(tr("Loading %1...").arg(QFileInfo(filePath).fileName()));
    // The document's own resolution, before the load so the SDK renders it at
    // that size from the first frame. A bare model has no [renderer] section
    // and gets the default. A load that fails puts the previous one back.
    m_resolutionBeforeOpen = m_resolution;
    enterFixedResolution(m_pendingDocumentConfig
                             ? QSize(static_cast<int>(m_pendingDocumentConfig->width),
                                     static_cast<int>(m_pendingDocumentConfig->height))
                             : viewport::ResolutionPolicy{}.fixed);
    const HistorySuppressor noHistory(m_suppressHistory);
    if (raw) m_viewport->applyConfig(raw, m_pendingDocumentConfig->baseDir);
    else m_viewport->loadScene(filePath);
    return true;
}

bool MainWindow::onSaveScene() {
    if (m_currentConfigFile.isEmpty()) {
        return onSaveSceneAs();
    }
    return writeConfig(m_currentConfigFile);
}

bool MainWindow::onSaveSceneAs() {
    const QString suggested = m_currentConfigFile.isEmpty()
        ? QStringLiteral("scene_config.toml")
        : m_currentConfigFile;

    const QString fileName = QFileDialog::getSaveFileName(
        this, tr("Save Configuration As"), suggested, tr("TOML Configuration (*.toml)"));

    if (fileName.isEmpty()) {
        return false;
    }
    return writeConfig(fileName);
}

bool MainWindow::writeConfig(const QString& filePath) {
    SceneConfig config;
    collectCurrentConfig(config);

    if (!m_configManager->exportConfig(filePath, config)) {
        QMessageBox::warning(this, tr("Save Failed"),
            tr("Failed to write configuration: %1").arg(m_configManager->lastError()));
        showStatusMessage(tr("Save failed"));
        return false;
    }

    m_currentConfigFile = filePath;
    setSceneModified(false);
    setCurrentDocument(filePath);
    showStatusMessage(tr("Saved %1").arg(QFileInfo(filePath).fileName()));
    return true;
}

void MainWindow::onExportFusionDataset() {
    if (!m_viewport->getScene()) {
        QMessageBox::information(this, tr("No Scene"),
            tr("Open a scene before exporting a fusion dataset."));
        return;
    }
    SceneConfig config;
    collectCurrentConfig(config);
    // The dialog gets a parsed snapshot of the document as it stands, frozen
    // against edits made while it is open.
    auto snapshot = quantiloom::Config::Parse(
        m_configManager->exportConfigToString(config).toStdString());
    if (!snapshot) {
        QMessageBox::warning(this, tr("Fusion Export"),
                             QString::fromStdString(snapshot.error()));
        return;
    }
    FusionExportDialog dialog(*snapshot, config.baseDir, config.spectralMode,
                              this);
    // A preview temporarily applies a rig camera to the viewport; the
    // document's own camera is put back after exec() returns.
    dialog.preview = [this](const quantiloom::Config& view,
                            const quantiloom::camera::CameraConfig& sensor) {
        const auto camera = quantiloom::Camera::FromConfig(view, 1.0f);
        if (!camera) {
            return;
        }
        const auto applied = m_viewport->setCameraConfig(sensor);
        if (!applied) {
            QMessageBox::warning(this, tr("Camera"),
                                 QString::fromStdString(applied.error()));
            return;
        }
        m_viewport->setCamera(camera.value().GetPosition(),
                                  camera.value().GetLookAt(),
                                  camera.value().GetUpReference(),
                                  camera.value().GetFovY(),
                                  camera.value().GetViewUpHint());
    };
    dialog.exec();
    // The dialog's previews moved the viewport camera; put the document's
    // own back and say so if the renderer refuses, rather than leaving the
    // viewport holding a rig camera the document never described.
    if (const auto restored = m_viewport->setCameraConfig(config.cameraConfig);
        !restored) {
        showStatusMessage(tr("Could not restore the viewport camera: %1")
                              .arg(QString::fromStdString(restored.error())));
    }
    m_viewport->setCamera(
        {config.cameraPosition[0], config.cameraPosition[1], config.cameraPosition[2]},
        {config.cameraLookAt[0], config.cameraLookAt[1], config.cameraLookAt[2]},
        {config.cameraUp[0], config.cameraUp[1], config.cameraUp[2]},
        config.cameraFovY,
        {config.cameraViewUp[0], config.cameraViewUp[1], config.cameraViewUp[2]});
}

void MainWindow::onExportHyperspectralCube() {
    if (!m_viewport->getScene()) {
        QMessageBox::information(this, tr("No Scene"),
            tr("Open a scene before rendering a cube."));
        return;
    }
    // The document as it stands, panels included -- the cube is of what is on
    // screen, not of what the file said when it was opened.
    if (m_cubeDialog) {
        m_cubeDialog->raise();
        m_cubeDialog->activateWindow();
        return;
    }
    SceneConfig config;
    collectCurrentConfig(config);
    // Modeless: a cube takes minutes to hours, and its dialog says the viewport
    // keeps working meanwhile. It reads the document again when Render is
    // pressed, so edits made while it is open are in the cube.
    auto* dialog = new HyperspectralExportDialog(config, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->documentProvider = [this] {
        SceneConfig current;
        collectCurrentConfig(current);
        return current;
    };
    m_cubeDialog = dialog;
    dialog->show();
}

void MainWindow::onRenderSequence() {
    if (m_sequenceDialog) {
        m_sequenceDialog->raise();
        m_sequenceDialog->activateWindow();
        return;
    }
    const auto* scene = m_viewport->getScene();
    if (!scene) {
        QMessageBox::information(this, tr("No Scene"),
            tr("Open a scene before rendering a sequence."));
        return;
    }

    // The document as it stands, panels included, for the same reason the cube
    // takes it that way: the sequence is of what is on screen.
    SceneConfig config;
    collectCurrentConfig(config);

    QStringList materialNames;
    for (const auto& material : scene->materials) {
        if (!material.name.empty()) {
            materialNames << QString::fromStdString(material.name);
        }
    }

    // Modeless, for the cube's reason: a sequence runs for as long as its
    // frames take, and the viewport has no reason to wait for it.
    auto* dialog = new SequenceRenderDialog(config, materialNames,
                                            m_viewport->timelineInfo(), this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->documentProvider = [this] {
        SceneConfig current;
        collectCurrentConfig(current);
        return current;
    };
    m_sequenceDialog = dialog;
    dialog->show();
}

void MainWindow::onDumpThermalElements() {
    if (!m_thermalEnabled) {
        QMessageBox::information(this, tr("No Thermal Solve"),
            tr("Turn the thermal solve on before exporting its elements: this "
               "writes the field the solver produced, and without a solve there "
               "is none. A scene whose temperatures were typed rather than "
               "solved is already in the configuration."));
        return;
    }

    // The document's own dump_elements as the suggestion, so a config written
    // for a study proposes the file that study expects.
    const QString suggested = m_thermalDumpElements.isEmpty()
        ? QStringLiteral("thermal_elements.csv")
        : m_thermalDumpElements;
    const QString fileName = QFileDialog::getSaveFileName(
        this, tr("Export Thermal Elements"), suggested,
        tr("CSV files (*.csv);;All files (*)"));
    if (fileName.isEmpty()) {
        return;
    }

    const auto written = m_viewport->dumpThermalElements(fileName);
    if (!written) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Could not write the thermal elements:\n\n%1")
                .arg(QString::fromStdString(written.error())));
        return;
    }
    showStatusMessage(tr("Wrote the thermal elements at %1 h to %2")
                          .arg(m_thermalTimeH, 0, 'f', 2)
                          .arg(QFileInfo(fileName).fileName()));
}

void MainWindow::onExportCameraProducts() {
    if (!m_viewport->getScene()) {
        QMessageBox::information(this, tr("No Scene"),
            tr("Open a scene before exporting camera products."));
        return;
    }
    if (!m_viewport->sensorEnabled()) {
        QMessageBox::information(this, tr("Camera Disabled"),
            tr("Turn the camera simulation on before exporting its products: "
               "the products are what the device measured, and with the camera "
               "off there is no device."));
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Export Camera Products"),
        QString(),
        tr("EXR Image (*.exr);;All Files (*)"));
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(QLatin1String(".exr"), Qt::CaseInsensitive)) {
        fileName += QStringLiteral(".exr");
    }

    // The product request is export intent, not document state: widen it on
    // the renderer for this capture only, so saving the scene afterwards does
    // not start claiming every product on every render.
    const quantiloom::camera::CameraConfig original = m_viewport->cameraConfig();
    quantiloom::camera::CameraConfig camera = original;
    camera.products.rawDn = true;
    camera.products.correctedDeviceSignal = true;
    camera.products.bandMeasurement = true;
    camera.products.display = true;
    camera.products.apparentTemperature =
        camera.device.detector == quantiloom::camera::DetectorKind::Thermal;
    camera.products.cieLinearSrgb =
        camera.device.detector == quantiloom::camera::DetectorKind::Photon &&
        camera.device.cfa != quantiloom::camera::CfaPattern::Mono;
    if (auto applied = m_viewport->setCameraConfig(camera); !applied) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Could not update the camera product request:\n%1")
                .arg(QString::fromStdString(applied.error())));
        return;
    }

    // The acquisition time: the clock's current tick when the scene has one,
    // else the only instant an unanimated scene has.
    const quantiloom::TimelineInfo timeline = m_viewport->timelineInfo();
    const double timeSeconds = timeline.present ? timeline.current_s : 0.0;

    auto captured = m_viewport->captureCameraProducts(timeSeconds);

    // The widened request belonged to the capture alone: put the document's
    // own back whether it succeeded or not. Left in place it would make every
    // later frame produce every product, and the next camera edit's undo
    // snapshot -- taken from cameraConfig() -- would restore the widening.
    if (const auto restored = m_viewport->setCameraConfig(original); !restored) {
        showStatusMessage(tr("Could not restore the camera product request: %1")
                              .arg(QString::fromStdString(restored.error())));
    }

    if (!captured) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Could not capture the camera products:\n%1")
                .arg(QString::fromStdString(captured.error())));
        return;
    }
    const quantiloom::camera::CameraOutput& products = captured.value();

    // Every product the request enabled, under the same <stem>_<suffix>.exr
    // names and the same _products.txt sidecar the CLI and the sequence
    // dialog emit. Traced radiance is not requested here: it is the
    // renderer's own output, which Export Image already writes, and
    // labelling it a camera product would blur that.
    QString error;
    int written = 0;
    if (!offlineexport::writeCameraProducts(products, fileName, &error,
                                            /*session=*/nullptr, &written)) {
        QMessageBox::warning(this, tr("Export Failed"), error);
        return;
    }

    if (written == 0) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("The acquisition completed but no product was enabled in the "
               "camera's product request."));
        return;
    }

    showStatusMessage(tr("Exported %n camera product(s) to %1", "", written)
                          .arg(QFileInfo(fileName).dir().dirName()));
}

void MainWindow::onExportImage() {
    // Checked before the file dialog, like every other export: asking for a
    // name and then saying there is nothing to write wastes the question.
    if (!m_viewport->getScene()) {
        QMessageBox::information(this, tr("No Scene"),
            tr("Open a scene before exporting an image."));
        return;
    }
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Export Image (raw render)"),
        QString(),
        tr("EXR Image (*.exr);;PNG Image (*.png);;All Files (*)"));

    if (fileName.isEmpty()) return;

    // The accumulated render, without display mapping: an export is meant
    // to carry physical values, and CLAHE is a viewing aid. Screenshots take
    // the other path and say so in their menu entry.
    auto image = m_viewport->captureScreenshot();
    if (!image) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Failed to capture the image. Make sure a scene is loaded."));
        showStatusMessage(tr("Export failed"));
        return;
    }

    // Any extension other than the two we can actually write gets .exr
    // appended rather than kept: "render.jpg" used to pass the no-dot test and
    // receive EXR bytes under a name that promised JPEG.
    bool success = false;
    if (fileName.endsWith(QLatin1String(".exr"), Qt::CaseInsensitive)) {
        success = quantiloom::ImageIO::WriteEXR(fileName.toStdString(), *image);
    } else if (fileName.endsWith(QLatin1String(".png"), Qt::CaseInsensitive)) {
        success = quantiloom::ImageIO::WritePNG(fileName.toStdString(), *image);
    } else {
        fileName += QStringLiteral(".exr");
        success = quantiloom::ImageIO::WriteEXR(fileName.toStdString(), *image);
    }

    if (success) {
        showStatusMessage(tr("Exported %1").arg(QFileInfo(fileName).fileName()));
    } else {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Failed to save the image:\n%1").arg(fileName));
        showStatusMessage(tr("Export failed"));
    }
}

void MainWindow::onStartRender() {
    m_viewport->setRenderPaused(false);
    m_viewport->resetAccumulation();
    beginRenderTiming();
    setRenderActionsRunning(true);
    const uint32_t spp = m_viewport->targetSPP();
    if (spp == 0)
        showStatusMessage(tr("Rendering (infinite)"));
    else
        showStatusMessage(tr("Rendering from scratch to %1 samples").arg(spp));
}

void MainWindow::onResumeRender() {
    // Start's twin without the reset: the samples already accumulated are
    // kept and the render carries on from them.
    const uint32_t already = m_viewport->currentSampleCount();
    m_viewport->setRenderPaused(false);
    beginRenderTiming();
    setRenderActionsRunning(true);
    const uint32_t spp = m_viewport->targetSPP();
    if (spp == 0)
        showStatusMessage(tr("Resuming from %1 samples (infinite)").arg(already));
    else
        showStatusMessage(tr("Resuming from %1 samples to %2").arg(already).arg(spp));
}

void MainWindow::onStopRender() {
    m_viewport->setRenderPaused(true);
    setRenderActionsRunning(false);
    showStatusMessage(tr("Rendering stopped at %1 samples")
                          .arg(m_viewport->currentSampleCount()));
}

void MainWindow::setRenderActionsRunning(bool running) {
    m_startRenderAction->setEnabled(!running);
    m_stopRenderAction->setEnabled(running);
    // Resuming is only meaningful when stopped with something to resume from;
    // at zero samples Start says the same thing without the qualification.
    m_resumeRenderAction->setEnabled(!running && m_viewport->currentSampleCount() > 0);
}

void MainWindow::beginRenderTiming() {
    // The ETA is measured, not predicted from the sample count: how long a
    // sample takes depends on the scene, the mode and the window size, and
    // only this run knows.
    m_renderStartedAt = QDateTime::currentMSecsSinceEpoch();
    m_renderStartSamples = m_viewport->currentSampleCount();
    m_msPerSample = 0.0;
    m_renderCompleteReported = false;
}

void MainWindow::autoExportRender(uint32_t sampleCount) {
    // The raw accumulation, matching what Export Image writes rather than
    // what Save Screenshot does: an automatic export is for the physical
    // values, and display mapping is a viewing aid.
    auto image = m_viewport->captureScreenshot();
    if (!image) {
        showStatusMessage(tr("Render complete, but the image could not be captured"));
        return;
    }

    // Beside the document when there is one, next to the screenshots
    // otherwise -- an automatic write should never have to ask where to go.
    QString directory;
    QString stem;
    if (!m_currentConfigFile.isEmpty()) {
        const QFileInfo info(m_currentConfigFile);
        directory = info.absolutePath();
        stem = info.completeBaseName();
    } else {
        QSettings settings;
        directory = settings.value("screenshot_path").toString();
        if (directory.isEmpty()) {
            directory = PreferencesDialog::defaultScreenshotPath();
        }
        stem = QStringLiteral("render");
    }

    QDir dir(directory);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        showStatusMessage(tr("Render complete, but %1 could not be created").arg(directory));
        return;
    }

    // The sample count is in the name: an auto-export at 256 and one at 4096
    // are different renders and should not overwrite each other.
    const QString path = dir.filePath(
        QStringLiteral("%1_%2spp.exr").arg(stem).arg(sampleCount));

    if (quantiloom::ImageIO::WriteEXR(path.toStdString(), *image)) {
        showStatusMessage(tr("Render complete — %1 samples, exported to %2")
                              .arg(sampleCount)
                              .arg(QFileInfo(path).fileName()));
    } else {
        showStatusMessage(tr("Render complete, but the export to %1 failed").arg(path));
    }
}

void MainWindow::onResetCamera() {
    m_viewport->resetCamera();
    showStatusMessage(tr("Camera reset"));
}

void MainWindow::applyCameraProjection(bool orthographic) {
    m_viewport->setCameraProjection(orthographic, 0.0f);
    {
        const QSignalBlocker blocker(m_orthographicAction);
        m_orthographicAction->setChecked(orthographic);
    }
    setSceneModified(true);
    showStatusMessage(orthographic ? tr("Orthographic projection")
                                   : tr("Perspective projection"));
}

void MainWindow::onFrameSelected() {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene) {
        return;
    }
    // Nothing selected is not an error -- it is the case where "frame what
    // matters" means the whole scene, which is what the user gets.
    if (m_selectionManager->selectedNodes().isEmpty()) {
        onFrameAll();
        return;
    }

    glm::vec3 min, max;
    m_selectionManager->computeSelectionBounds(scene, min, max);
    m_viewport->frameBounds(min, max);
    showStatusMessage(tr("Framed %n object(s)", "", m_selectionManager->selectedNodes().size()));
}

bool MainWindow::computeSceneBounds(glm::vec3& outMin, glm::vec3& outMax,
                                    bool contentOnly) const {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene) {
        return false;
    }

    struct NodeBox {
        glm::vec3 min;
        glm::vec3 max;
        float radius;
    };
    std::vector<NodeBox> boxes;

    // Tombstoned nodes are excluded: a deleted object should not keep the
    // camera pulled back to include where it used to be.
    for (const auto& node : scene->nodes) {
        if (!node.active || node.meshIndex >= scene->meshes.size()) {
            continue;
        }
        glm::vec3 meshMin, meshMax;
        scene->meshes[node.meshIndex].ComputeBounds(meshMin, meshMax);
        const glm::vec3 corners[8] = {
            {meshMin.x, meshMin.y, meshMin.z}, {meshMax.x, meshMin.y, meshMin.z},
            {meshMin.x, meshMax.y, meshMin.z}, {meshMax.x, meshMax.y, meshMin.z},
            {meshMin.x, meshMin.y, meshMax.z}, {meshMax.x, meshMin.y, meshMax.z},
            {meshMin.x, meshMax.y, meshMax.z}, {meshMax.x, meshMax.y, meshMax.z}};
        NodeBox box{glm::vec3(std::numeric_limits<float>::max()),
                    glm::vec3(std::numeric_limits<float>::lowest()), 0.0f};
        for (const auto& corner : corners) {
            const glm::vec3 world(node.transform * glm::vec4(corner, 1.0f));
            box.min = glm::min(box.min, world);
            box.max = glm::max(box.max, world);
        }
        box.radius = glm::length(box.max - box.min) * 0.5f;
        boxes.push_back(box);
    }
    if (boxes.empty()) {
        return false;
    }

    // The content leaves out a backdrop: the few largest nodes when they are
    // an order of magnitude larger than everything else. The natural scenes
    // run their ground and water out to the horizon -- 8 km squares around a
    // car, a 4 km terrain around a 12 m farmhouse -- and framed with them the
    // subject is a speck. The cut is the first step down by more than kGap
    // among the largest few, so a scene of comparable objects keeps them all.
    std::vector<std::size_t> order(boxes.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(),
              [&](std::size_t a, std::size_t b) { return boxes[a].radius > boxes[b].radius; });
    std::size_t firstKept = 0;
    if (contentOnly) {
        constexpr float kGap = 8.0f;
        constexpr std::size_t kMaxBackdrop = 16;
        const std::size_t scan = std::min(kMaxBackdrop, order.size() - 1);
        for (std::size_t i = 0; i < scan; ++i) {
            if (boxes[order[i]].radius > kGap * boxes[order[i + 1]].radius) {
                firstKept = i + 1;
                break;
            }
        }
    }

    outMin = glm::vec3(std::numeric_limits<float>::max());
    outMax = glm::vec3(std::numeric_limits<float>::lowest());
    for (std::size_t i = firstKept; i < order.size(); ++i) {
        outMin = glm::min(outMin, boxes[order[i]].min);
        outMax = glm::max(outMax, boxes[order[i]].max);
    }
    return true;
}

void MainWindow::onFrameAll() {
    glm::vec3 min, max;
    if (!computeSceneBounds(min, max, /*contentOnly=*/true)) {
        return;
    }
    m_viewport->frameBounds(min, max);
    showStatusMessage(tr("Framed the scene"));
}

void MainWindow::updateSceneScale() {
    // The zoom's near end follows what is looked at and its far end the whole
    // scene. Pushed on load and after topology edits, since both can change
    // the extent by orders of magnitude.
    glm::vec3 min, max;
    const float contentRadius = computeSceneBounds(min, max, /*contentOnly=*/true)
        ? glm::length(max - min) * 0.5f : 0.0f;
    const float extentRadius = computeSceneBounds(min, max)
        ? glm::length(max - min) * 0.5f : 0.0f;
    m_viewport->setSceneScale(contentRadius, extentRadius);
}

void MainWindow::onResetLayout() {
    // Per workspace, not globally: a user who has rearranged the debug
    // workspace should not lose their layout work everywhere else.
    m_workspaces->resetCurrentToDefault();
    showStatusMessage(tr("Layout reset for %1")
                          .arg(WorkspaceManager::workspaceDisplayName(
                              m_workspaces->currentWorkspace())));
}

void MainWindow::onTakeScreenshot() {
    // The image as displayed, display mapping included.
    auto image = m_viewport->captureDisplayImage();
    if (!image) {
        QMessageBox::warning(this, tr("Screenshot Failed"),
            tr("Failed to capture the screenshot. Make sure a scene is loaded."));
        showStatusMessage(tr("Screenshot failed"));
        return;
    }

    QSettings settings;
    QString screenshotDir = settings.value("screenshot_path").toString();
    if (screenshotDir.isEmpty()) {
        screenshotDir = PreferencesDialog::defaultScreenshotPath();
    }

    QDir dir(screenshotDir);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        QMessageBox::warning(this, tr("Screenshot Failed"),
            tr("Failed to create the screenshot directory:\n%1").arg(screenshotDir));
        showStatusMessage(tr("Screenshot failed"));
        return;
    }

    const QString timestamp =
        QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd_HH-mm-ss-zzz"));
    const QString baseFilename = dir.filePath(timestamp);
    const QString exrPath = baseFilename + QStringLiteral(".exr");
    const QString pngPath = baseFilename + QStringLiteral(".png");

    if (!quantiloom::ImageIO::WriteEXR(exrPath.toStdString(), *image)) {
        QMessageBox::warning(this, tr("Screenshot Failed"),
            tr("Failed to save the EXR file:\n%1").arg(exrPath));
        showStatusMessage(tr("Screenshot failed (EXR)"));
        return;
    }

    if (!quantiloom::ImageIO::WritePNG(pngPath.toStdString(), *image)) {
        QMessageBox::warning(this, tr("Screenshot Warning"),
            tr("The EXR was saved but the PNG failed:\n%1").arg(pngPath));
        showStatusMessage(tr("Screenshot saved (EXR only): %1").arg(exrPath));
        return;
    }

    showStatusMessage(tr("Screenshot saved: %1.{exr,png}").arg(baseFilename));
}

void MainWindow::onAbout() {
    QMessageBox::about(
        this,
        tr("About Quantiloom"),
        // %1 rather than the number itself: the version used to be spelled out
        // inside this string, so every bump changed the source text and
        // invalidated the Chinese translation of the whole paragraph, which then
        // had to be rewritten to say the same thing. It comes from
        // project(VERSION) through main.cpp.
        tr("<h3>Quantiloom</h3>"
           "<p>Version %1</p>"
           "<p>A spectral renderer with hardware ray tracing support.</p>"
           "<p>Features:</p>"
           "<ul>"
           "<li>Hardware ray tracing</li>"
           "<li>Spectral rendering</li>"
           "<li>PBR materials with spectral extensions</li>"
           "<li>Atmospheric scattering</li>"
           "</ul>"
           "<p>Copyright (c) 2025-2026 blitzcolo</p>")
            .arg(QApplication::applicationVersion()));
}

void MainWindow::onShowShortcuts() {
    auto* dialog = new HelpDialog(this, findChildren<QAction*>(), {
        {tr("Right-drag"),   tr("Orbit the camera")},
        {tr("Middle-drag"),  tr("Pan the camera")},
        {tr("Wheel"),        tr("Zoom")},
        {tr("W / A / S / D"), tr("Fly the camera")},
        {tr("Q / E"),        tr("Move the camera down / up")},
        {tr("Shift"),        tr("Fine control while dragging")},
        {tr("G"),            tr("Translate mode")},
        {tr("R"),            tr("Rotate mode")},
        {tr("T"),            tr("Scale mode")},
        {tr("Space"),        tr("Toggle world / local space")},
        {tr("Escape"),       tr("Cancel the drag, then clear the selection")},
        {tr("Left-drag"),    tr("Transform the selection")},
        {tr("Hover"),        tr("Read the pixel under the cursor in debug modes")},
    });
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->showPage(HelpDialog::Page::Shortcuts);
    dialog->show();
}

void MainWindow::onShowDebugReference() {
    auto* dialog = new HelpDialog(this, findChildren<QAction*>(), {});
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->showPage(HelpDialog::Page::DebugOutput);
    dialog->show();
}

void MainWindow::onPreferences() {
    PreferencesDialog dialog(this);

    QSettings settings;
    dialog.setScreenshotPath(settings.value("screenshot_path").toString());
    dialog.setSelectedLocale(LanguageManager::instance().currentLocale());
    dialog.setSelectedThemeId(ThemeManager::instance().currentThemeId());

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    settings.setValue("screenshot_path", dialog.screenshotPath());

    // Both take effect immediately. Installing the translator makes Qt post a
    // LanguageChange event to every widget, and setting the palette posts a
    // PaletteChange; each widget re-applies its text and its colours in turn.
    LanguageManager::instance().switchTo(dialog.selectedLocale());
    applyTheme(dialog.selectedThemeId());

    showStatusMessage(tr("Preferences saved"));
}

void MainWindow::onSelectAll() {
    const auto* scene = m_viewport->getScene();
    if (!scene || scene->nodes.empty()) {
        return;
    }
    QSet<int> all;
    all.reserve(static_cast<int>(scene->nodes.size()));
    for (int i = 0; i < static_cast<int>(scene->nodes.size()); ++i) {
        all.insert(i);
    }
    m_selectionManager->selectMultiple(all);
}

void MainWindow::onInvertSelection() {
    const auto* scene = m_viewport->getScene();
    if (!scene || scene->nodes.empty()) {
        return;
    }
    const QSet<int>& selected = m_selectionManager->selectedNodes();
    QSet<int> inverted;
    for (int i = 0; i < static_cast<int>(scene->nodes.size()); ++i) {
        if (!selected.contains(i)) {
            inverted.insert(i);
        }
    }
    if (inverted.isEmpty()) {
        m_selectionManager->clearSelection();
    } else {
        m_selectionManager->selectMultiple(inverted);
    }
}

QString MainWindow::makeUniqueNodeName(const QString& base, QSet<QString>& taken) const {
    QString stem = base.isEmpty() ? QStringLiteral("Node") : base;

    // Strip an all-digit .NNN suffix so pasting a paste yields Hull.002
    // rather than Hull.001.001 -- Blender's convention
    const int dot = stem.lastIndexOf(QLatin1Char('.'));
    if (dot > 0) {
        bool allDigits = false;
        stem.mid(dot + 1).toInt(&allDigits);
        if (allDigits) {
            stem = stem.left(dot);
        }
    }

    const auto* scene = m_viewport->getScene();
    if (scene) {
        for (const auto& node : scene->nodes) {
            taken.insert(QString::fromStdString(node.name));
        }
    }

    for (int n = 1; n < 100000; ++n) {
        const QString candidate = QStringLiteral("%1.%2")
            .arg(stem)
            .arg(n, 3, 10, QLatin1Char('0'));
        if (!taken.contains(candidate)) {
            taken.insert(candidate);
            return candidate;
        }
    }
    return stem;  // 99999 copies of one name; not a scene, a fuzzer
}

void MainWindow::refreshAfterTopologyChange() {
    const auto* scene = m_viewport->getScene();

    m_sceneTreePanel->refresh();
    // Pasting or deleting can change the scene's extent, and the navigation
    // limits are derived from it.
    updateSceneScale();

    int active = 0;
    QSet<int> pruned;
    if (scene) {
        for (size_t i = 0; i < scene->nodes.size(); ++i) {
            if (scene->nodes[i].active) {
                ++active;
            }
        }
        for (const int index : m_selectionManager->selectedNodes()) {
            if (index >= 0 && static_cast<size_t>(index) < scene->nodes.size() &&
                scene->nodes[static_cast<size_t>(index)].active) {
                pruned.insert(index);
            }
        }
    }
    m_lastTopology = {scene ? static_cast<int>(scene->nodes.size()) : 0, active};

    if (pruned != m_selectionManager->selectedNodes()) {
        if (pruned.isEmpty()) {
            m_selectionManager->clearSelection();
        } else {
            m_selectionManager->selectMultiple(pruned);
        }
    }
}

void MainWindow::refreshTopologyIfChanged() {
    const auto* scene = m_viewport->getScene();
    int active = 0;
    if (scene) {
        for (const auto& node : scene->nodes) {
            if (node.active) {
                ++active;
            }
        }
    }
    const QPair<int, int> now{scene ? static_cast<int>(scene->nodes.size()) : 0, active};
    if (now != m_lastTopology) {
        refreshAfterTopologyChange();
    }
}

void MainWindow::onCopyNodes() {
    const auto* scene = m_viewport->getScene();
    if (!scene || !m_selectionManager->hasSelection()) {
        showStatusMessage(tr("Nothing selected to copy"));
        return;
    }

    QList<int> indices = m_selectionManager->selectedNodes().values();
    std::sort(indices.begin(), indices.end());

    m_nodeClipboard.clear();
    QString fragment;
    for (const int index : indices) {
        if (index < 0 || static_cast<size_t>(index) >= scene->nodes.size()) {
            continue;
        }
        const auto& node = scene->nodes[static_cast<size_t>(index)];
        NodeClipboardEntry entry;
        entry.sourceName = QString::fromStdString(node.name);
        entry.sourceIndex = index;
        entry.transform = node.transform;
        m_nodeClipboard.append(entry);

        // The OS clipboard gets the same fragment a save would write, so a
        // copied object can be pasted straight into a config file by hand
        if (!entry.sourceName.isEmpty()) {
            fragment += QStringLiteral("[[duplicates]]\nsource = \"%1\"\nname = \"%1.paste\"\nmatrix = [\n")
                            .arg(entry.sourceName);
            for (int c = 0; c < 4; ++c) {
                fragment += QStringLiteral("    ");
                for (int r = 0; r < 4; ++r) {
                    fragment += QString::number(entry.transform[c][r]);
                    if (c != 3 || r != 3) {
                        fragment += QStringLiteral(", ");
                    }
                }
                fragment += QStringLiteral("\n");
            }
            fragment += QStringLiteral("]\n\n");
        }
    }

    if (!fragment.isEmpty()) {
        QGuiApplication::clipboard()->setText(fragment);
    }
    showStatusMessage(tr("Copied %n object(s)", "", m_nodeClipboard.size()));
}

glm::vec3 MainWindow::pasteOffset(
    const std::vector<PasteNodesCommand::Spec>& specs) const {
    if (specs.empty()) {
        return glm::vec3(0.0f);
    }

    // One offset for the whole batch, from the batch's center: a pasted
    // group keeps its internal arrangement and slides as a unit
    glm::vec3 center(0.0f);
    for (const auto& spec : specs) {
        center += glm::vec3(spec.transform[3]);
    }
    center /= static_cast<float>(specs.size());

    glm::vec3 camPos, forward, right, up;
    m_viewport->getCameraInfo(camPos, forward, right, up);
    glm::vec3 statePos, stateTarget, stateUp;
    float fovY = 45.0f;
    m_viewport->getCameraState(statePos, stateTarget, stateUp, fovY);

    // distance * tan(fovY/2) is half the vertical extent the camera sees at
    // the sources' depth, so the nudge is the same fraction of the screen at
    // any zoom -- the gizmo sizes itself with the same product. Along the
    // camera's right axis, i.e. in the view plane: depth-ward would hide the
    // copy inside the original from exactly the viewpoint that matters.
    constexpr float kNudgeFraction = 0.25f;
    const float distance = glm::length(center - camPos);
    const float fovScale = std::tan(glm::radians(fovY) * 0.5f);
    return right * (kNudgeFraction * distance * fovScale);
}

void MainWindow::executePaste(const std::vector<PasteNodesCommand::Spec>& specs,
                              const QHash<QString, QString>& sourceByName) {
    std::vector<PasteNodesCommand::Spec> placed = specs;
    const glm::vec3 nudge = pasteOffset(placed);
    for (auto& spec : placed) {
        spec.transform[3] += glm::vec4(nudge, 0.0f);
    }

    auto command = std::make_unique<PasteNodesCommand>(m_viewport, placed);
    auto* pasted = command.get();
    m_undoStack->push(std::move(command));
    const QVector<int> created = pasted->createdIndices();

    // Register each copy for [[duplicates]] persistence, matched through its
    // unique name so a partial paste cannot misalign the mapping
    const auto* scene = m_viewport->getScene();
    QSet<int> newSelection;
    for (const int index : created) {
        newSelection.insert(index);
        if (scene && static_cast<size_t>(index) < scene->nodes.size()) {
            const QString name =
                QString::fromStdString(scene->nodes[static_cast<size_t>(index)].name);
            const auto source = sourceByName.constFind(name);
            if (source != sourceByName.constEnd()) {
                m_pastedNodes.insert(index, source.value());
            }
        }
    }

    refreshAfterTopologyChange();
    if (!newSelection.isEmpty()) {
        m_selectionManager->selectMultiple(newSelection);
    }
    setSceneModified(true);
    showStatusMessage(tr("Pasted %n object(s)", "", created.size()));
}

void MainWindow::onPasteNodes() {
    const auto* scene = m_viewport->getScene();
    if (!scene) {
        return;
    }
    if (m_nodeClipboard.isEmpty()) {
        showStatusMessage(tr("Nothing to paste"));
        return;
    }

    std::vector<PasteNodesCommand::Spec> specs;
    QHash<QString, QString> sourceByName;
    QSet<QString> taken;
    int skipped = 0;
    for (const auto& entry : m_nodeClipboard) {
        // The index is only trusted while it still names the same node; after
        // a reload (or a copy from an earlier document) the name decides
        int source = entry.sourceIndex;
        const bool indexValid =
            source >= 0 && static_cast<size_t>(source) < scene->nodes.size() &&
            (entry.sourceName.isEmpty() ||
             scene->nodes[static_cast<size_t>(source)].name == entry.sourceName.toStdString());
        if (!indexValid) {
            source = -1;
            if (!entry.sourceName.isEmpty()) {
                const std::string wanted = entry.sourceName.toStdString();
                for (size_t i = 0; i < scene->nodes.size(); ++i) {
                    if (scene->nodes[i].name == wanted) {
                        source = static_cast<int>(i);
                        break;
                    }
                }
            }
        }
        if (source < 0) {
            ++skipped;
            continue;
        }

        PasteNodesCommand::Spec spec;
        spec.sourceIndex = source;
        const QString sourceName =
            entry.sourceName.isEmpty()
                ? QString::fromStdString(scene->nodes[static_cast<size_t>(source)].name)
                : entry.sourceName;
        spec.name = makeUniqueNodeName(sourceName, taken);
        spec.transform = entry.transform;
        specs.push_back(spec);
        sourceByName.insert(spec.name, sourceName);
    }

    if (specs.empty()) {
        showStatusMessage(tr("Clipboard objects no longer exist in this scene"));
        return;
    }
    if (skipped > 0) {
        qWarning() << "Paste: skipped" << skipped
                   << "clipboard entr(ies) whose source no longer exists";
    }
    executePaste(specs, sourceByName);
}

void MainWindow::onDuplicateNodes() {
    const auto* scene = m_viewport->getScene();
    if (!scene || !m_selectionManager->hasSelection()) {
        showStatusMessage(tr("Nothing selected to duplicate"));
        return;
    }

    QList<int> indices = m_selectionManager->selectedNodes().values();
    std::sort(indices.begin(), indices.end());

    std::vector<PasteNodesCommand::Spec> specs;
    QHash<QString, QString> sourceByName;
    QSet<QString> taken;
    for (const int index : indices) {
        if (index < 0 || static_cast<size_t>(index) >= scene->nodes.size()) {
            continue;
        }
        const auto& node = scene->nodes[static_cast<size_t>(index)];
        PasteNodesCommand::Spec spec;
        spec.sourceIndex = index;
        spec.name = makeUniqueNodeName(QString::fromStdString(node.name), taken);
        spec.transform = node.transform;
        specs.push_back(spec);
        sourceByName.insert(spec.name, QString::fromStdString(node.name));
    }
    if (specs.empty()) {
        return;
    }
    executePaste(specs, sourceByName);
}

void MainWindow::onDeleteNodes() {
    const auto* scene = m_viewport->getScene();
    if (!scene || !m_selectionManager->hasSelection()) {
        showStatusMessage(tr("Nothing selected to delete"));
        return;
    }

    QVector<int> indices;
    int activeCount = 0;
    for (size_t i = 0; i < scene->nodes.size(); ++i) {
        if (scene->nodes[i].active) {
            ++activeCount;
        }
    }
    for (const int index : m_selectionManager->selectedNodes()) {
        if (index >= 0 && static_cast<size_t>(index) < scene->nodes.size() &&
            scene->nodes[static_cast<size_t>(index)].active) {
            indices.append(index);
        }
    }
    if (indices.isEmpty()) {
        return;
    }
    if (indices.size() >= activeCount) {
        // The renderer cannot represent an empty scene (and a viewport
        // showing one would just be a sky); the guard lives here, where the
        // user can be told, rather than as a crash in the SDK
        showStatusMessage(tr("Cannot delete every object in the scene"));
        return;
    }
    std::sort(indices.begin(), indices.end());

    auto command = std::make_unique<RemoveNodesCommand>(m_viewport, indices);
    m_undoStack->push(std::move(command));

    refreshAfterTopologyChange();
    setSceneModified(true);
    showStatusMessage(tr("Deleted %n object(s)", "", indices.size()));
}

void MainWindow::onFrameRendered(float frameTimeMs, uint32_t sampleCount) {
    const auto cameraHistory = m_viewport->cameraHistoryStatus();
    if (cameraHistory.epoch > m_lastCameraHistoryEpoch) {
        showStatusMessage(tr("Camera history reset"));
    }
    m_lastCameraHistoryEpoch = cameraHistory.epoch;
    // Motion-adaptive scaling changes the traced extent without any resize.
    if (m_viewport->currentRenderSize() != m_tracedExtent) {
        refreshPresentation();
    }
    // Smoothed, because the per-frame figure jitters too fast to read. The
    // weight is on the history rather than the newest sample for the same
    // reason. An interval longer than a second is the render loop starting up
    // again after it had stopped -- an idle gap, not a frame that took that
    // long -- and averaging it in would poison the figure for several seconds.
    constexpr float kFrameTimeSmoothing = 0.9f;
    constexpr float kMaxPlausibleFrameMs = 1000.0f;
    if (frameTimeMs > 0.0f && frameTimeMs < kMaxPlausibleFrameMs) {
        m_smoothedFrameTimeMs = (m_smoothedFrameTimeMs > 0.0f)
            ? (kFrameTimeSmoothing * m_smoothedFrameTimeMs +
               (1.0f - kFrameTimeSmoothing) * frameTimeMs)
            : frameTimeMs;
    }

    // The label reports samples per second, not frames per second. For a
    // progressive integrator the two are not interchangeable: a frame that
    // re-presents the accumulation costs nothing and a frame that traces a
    // heavy scene costs everything, so a frame rate says nothing about how
    // fast the image is converging. Frames per second survives in the tooltip.
    if (!m_sampleRateWindow.empty() && sampleCount < m_sampleRateWindow.back().samples) {
        // Accumulation was reset. A window straddling the reset would read the
        // drop as an enormous gain, the counts being unsigned.
        m_sampleRateWindow.clear();
    }
    m_sampleRateWindow.push_back({QDateTime::currentMSecsSinceEpoch(), sampleCount});
    refreshSampleRateLabel();

    m_sampleCountLabel->setText(tr("Samples: %1").arg(sampleCount));

    m_renderSettingsPanel->setSampleCount(sampleCount);
    updateRenderProgress();

    const uint32_t target = m_viewport->targetSPP();

    // Milliseconds per accumulated sample, measured over this run's wall
    // clock. frameTimeMs is not a substitute: it times one frame, and a frame
    // carries however many samples per pixel the SPP setting asks for.
    if (m_renderStartedAt > 0 && sampleCount > m_renderStartSamples) {
        const qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - m_renderStartedAt;
        m_msPerSample = static_cast<double>(elapsed) /
                        static_cast<double>(sampleCount - m_renderStartSamples);
    }
    updateRenderEta(sampleCount, target);

    if (target > 0 && sampleCount >= target) {
        onRenderReachedTarget(sampleCount);
    }
}

void MainWindow::refreshSampleRateLabel() {
    // One second of history. Short enough to follow a scene change, long
    // enough that a heavy scene delivering a sample every few hundred
    // milliseconds still has two points to draw a line through.
    constexpr qint64 kRateWindowMs = 1000;

    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    // Everything older than the window goes, except that the oldest survivor
    // is left one step behind the window edge -- otherwise the span shrinks to
    // whatever fraction of the second the newest frames happen to cover, and
    // the rate is computed over a few milliseconds of noise.
    while (m_sampleRateWindow.size() >= 2 &&
           now - m_sampleRateWindow[1].wallClockMs > kRateWindowMs) {
        m_sampleRateWindow.pop_front();
    }

    // A render that has stopped -- paused, at its target, or wedged -- drains
    // to a single point within one window length and reads zero, which is the
    // honest answer: it is producing no samples. Frames that arrive without
    // advancing the count, as they do when the accumulation is only being
    // re-presented, reach the same zero by a shorter route.
    double samplesPerSecond = 0.0;
    if (m_sampleRateWindow.size() >= 2) {
        const qint64 spanMs = m_sampleRateWindow.back().wallClockMs -
                              m_sampleRateWindow.front().wallClockMs;
        const uint32_t gained = m_sampleRateWindow.back().samples -
                                m_sampleRateWindow.front().samples;
        if (spanMs > 0) {
            samplesPerSecond =
                1000.0 * static_cast<double>(gained) / static_cast<double>(spanMs);
        }
    }

    // Two decimals below ten, because a scene slow enough to matter renders at
    // a fraction of a sample per second and one decimal would round it to nil.
    //
    // The unit stays spp/s whatever the render extent is: a sample is still a
    // sample, and the rate is still what it says. What changes is the size of
    // the image those samples are landing in, and a rate quoted against a
    // quarter of the pixels without saying so would read as free speed -- so
    // the scale goes next to it while it is down.
    const float renderScale = m_viewport ? m_viewport->currentRenderScale() : 1.0f;
    const QString rate = m_sampleRateWindow.empty()
        ? tr("-- spp/s")
        : tr("%1 spp/s").arg(samplesPerSecond, 0, 'f', samplesPerSecond < 10.0 ? 2 : 1);
    m_sampleRateLabel->setText(
        renderScale < 1.0f
            ? tr("%1 ×%2").arg(rate).arg(renderScale, 0, 'g', 3)
            : rate);

    // Frame timing in the tooltip rather than the label: it answers a
    // different question -- is the viewport responsive, and is the scene
    // expensive -- and only when asked.
    const float gpuMs = m_viewport ? m_viewport->lastGpuFrameTimeMs() : 0.0f;
    QString tip;
    if (m_smoothedFrameTimeMs <= 0.0f) {
        tip = tr("Samples accumulated per second of wall clock");
    } else if (gpuMs > 0.0f) {
        tip = tr("Samples per second of wall clock. %1 frames/s, %2 ms per frame, "
                 "%3 ms of it on the GPU")
                  .arg(1000.0f / m_smoothedFrameTimeMs, 0, 'f', 1)
                  .arg(m_smoothedFrameTimeMs, 0, 'f', 1)
                  .arg(gpuMs, 0, 'f', 1);
    } else {
        tip = tr("Samples per second of wall clock. %1 frames/s, %2 ms per frame")
                  .arg(1000.0f / m_smoothedFrameTimeMs, 0, 'f', 1)
                  .arg(m_smoothedFrameTimeMs, 0, 'f', 1);
    }
    // Only while the extent is reduced. Saying "rendering at 1920x1080" on
    // every frame of every session would be noise around the one case that
    // needs explaining: why the viewport just went soft.
    if (renderScale < 1.0f) {
        const QSize renderSize = m_viewport->currentRenderSize();
        tip += QLatin1Char('\n');
        tip += tr("Tracing at %1x%2 while the view is moving.")
                   .arg(renderSize.width())
                   .arg(renderSize.height());
    }
    m_sampleRateLabel->setToolTip(tip);
}

void MainWindow::updateRenderEta(uint32_t sampleCount, uint32_t target) {
    if (!m_etaLabel) {
        return;
    }
    // Nothing to estimate against in infinite mode, before the first sample
    // lands, or once the target is met.
    const bool estimable = target > 0 && sampleCount < target &&
                           m_msPerSample > 0.0 && !m_viewport->isRenderPaused();
    m_etaLabel->setVisible(estimable);
    if (!estimable) {
        return;
    }
    const double remainingMs = m_msPerSample * static_cast<double>(target - sampleCount);
    m_etaLabel->setText(
        tr("ETA %1").arg(offlineexport::formatDuration(static_cast<qint64>(remainingMs))));
}

void MainWindow::onRenderReachedTarget(uint32_t sampleCount) {
    // Reached once per run: the frame loop stops requesting updates at the
    // target, but a stray frame in flight can arrive after it.
    if (m_renderCompleteReported) {
        setRenderActionsRunning(false);
        return;
    }
    m_renderCompleteReported = true;
    setRenderActionsRunning(false);

    const qint64 elapsed = (m_renderStartedAt > 0)
        ? QDateTime::currentMSecsSinceEpoch() - m_renderStartedAt : 0;
    showStatusMessage(tr("Render complete — %1 samples in %2")
                          .arg(sampleCount)
                          .arg(offlineexport::formatDuration(elapsed)));

    if (m_renderSettingsPanel->autoExportOnComplete()) {
        autoExportRender(sampleCount);
    }

    // "Step when converged" is exactly this moment: the frame has reached its
    // sample target, so the next tick is worth looking at. Ignored in every
    // other playback mode and when nothing is playing.
    m_timelinePanel->notifyConverged();
}

// ============================================================================
// Panel Slots
// ============================================================================

void MainWindow::onMaterialSelected(int materialIndex) {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (scene && materialIndex >= 0 &&
        static_cast<size_t>(materialIndex) < scene->materials.size()) {
        const auto& material = scene->materials[static_cast<size_t>(materialIndex)];
        m_materialEditorPanel->setMaterial(materialIndex, &material);
        m_materialEditorPanel->setThermalProperties(
            thermalPropertiesForPanel(QString::fromStdString(material.name)));
        m_materialEditorPanel->setEmissiveScale(m_emissiveScales.value(
            documentKey(m_emissiveScales, QString::fromStdString(material.name), m_modelNames)));
        m_propertiesPanel->showMaterial();
        m_spectralMaterialGenPanel->setCurrentMaterialIndex(materialIndex);
        m_currentMaterialIndex = materialIndex;
        refreshSpectralLibraryTarget();
        if (QDockWidget* dock = m_docks.value(QStringLiteral("properties"), nullptr)) {
            dock->show();
            dock->raise();
        }
        showStatusMessage(tr("Material '%1' selected")
                              .arg(QString::fromStdString(material.name)));
    }
}

void MainWindow::onMaterialChanged(int index, const quantiloom::Material& material) {
    applyMaterial(index, material);
}

void MainWindow::onLightingChanged(const quantiloom::LightingParams& params) {
    // Take only what the lighting panel owns. The atmospheric transmittance
    // and temperature belong to the atmosphere panel now, and copying the
    // whole struct here would reset them to that panel's defaults on every
    // slider move.
    m_lightingParams->sunDirection = params.sunDirection;
    m_lightingParams->sunRadiance_spectral = params.sunRadiance_spectral;
    m_lightingParams->sunRadiance_rgb = params.sunRadiance_rgb;
    m_lightingParams->skyRadiance_spectral = params.skyRadiance_spectral;
    m_lightingParams->skyRadiance_rgb = params.skyRadiance_rgb;
    m_lightingParams->chromaR_correction = params.chromaR_correction;
    m_lightingParams->chromaB_correction = params.chromaB_correction;
    m_lightingParams->enableShadowRays = params.enableShadowRays;
    m_lightingParams->enableEnvironmentMap = params.enableEnvironmentMap;

    pushLightingParams();
    showStatusMessage(tr("Lighting updated"));
}

void MainWindow::onEnvironmentMapChanged(const QString& path, bool enabled) {
    applyEnvironmentMap(path, enabled);
}

void MainWindow::pushLightingParams() {
    m_viewport->setLightingParams(*m_lightingParams);
    setSceneModified(true);
}

void MainWindow::onNodeTransformEdited(int nodeIndex, const glm::mat4& transform) {
    applyNodeTransform(nodeIndex, transform);
}

void MainWindow::onMaterialWithCriChanged(int index, const quantiloom::Material& material,
                                          const quantiloom::ComplexRefractiveIndex& cri) {
    const auto* scene = m_viewport->getScene();
    if (!scene || index < 0 || static_cast<size_t>(index) >= scene->materials.size()) {
        showStatusMessage(tr("Material %1 does not exist in this scene").arg(index));
        return;
    }
    // The generator owns the reflectance curve, roughness and metallic and
    // nothing else. Starting from the scene's material keeps its name, base
    // colour, textures, emission and IR transmittance; starting from a default
    // Material would reset them all.
    quantiloom::Material updated = scene->materials[static_cast<size_t>(index)];
    updated.roughnessFactor = material.roughnessFactor;
    updated.metallicFactor = material.metallicFactor;
    updated.irReflectanceCurve = material.irReflectanceCurve;
    updated.spectralSource = material.spectralSource;

    // The generator has no route to the GPU; uploading its (n,k) curves and
    // filling in the index is the shell's job. The same curves applied twice
    // reuse the slot the first upload took instead of growing the buffer.
    if (m_lastCriIndex >= 0 && m_lastCri &&
        m_lastCri->wavelengths_nm == cri.wavelengths_nm && m_lastCri->n == cri.n &&
        m_lastCri->k == cri.k) {
        updated.complexRefractiveIndexIndex = m_lastCriIndex;
    } else {
        const int criIndex = m_viewport->addComplexRefractiveIndex(cri);
        if (criIndex >= 0) {
            updated.complexRefractiveIndexIndex = criIndex;
            m_lastCriIndex = criIndex;
            m_lastCri = std::make_unique<quantiloom::ComplexRefractiveIndex>(cri);
        }
    }
    onMaterialChanged(index, updated);
}

std::filesystem::path MainWindow::spectralDatabasePath(const QString& databaseId,
                                                       bool basisFile) {
    // Beside the executable first, then the working directory: assetpaths::bundled.
    const QString leaf = basisFile
        ? QStringLiteral("quantiloom_basis_v3_%1.qlbin").arg(databaseId)
        : QStringLiteral("quantiloom_materials_%1.json").arg(databaseId);
    const QString candidate =
        assetpaths::bundled(QStringLiteral("assets/spectral/") + leaf);
    if (candidate.isEmpty()) {
        return {};
    }
    return std::filesystem::path(
        QDir::toNativeSeparators(candidate).toStdWString());
}

void MainWindow::onSpectralPreviewRequested(const QString& databaseId,
                                            const QString& materialName,
                                            const QString& band) {
    // The panel names what it wants to see; reconstructing it is the shell's
    // job, through the SDK function the renderer itself uses. A curve drawn
    // from a second implementation would be a preview of something other than
    // what renders.
    const auto basis = spectralDatabasePath(databaseId, /*basisFile=*/true);
    const auto materials = spectralDatabasePath(databaseId, /*basisFile=*/false);
    if (basis.empty() || materials.empty()) {
        m_spectralLibraryPanel->setPreviewCurve({}, QString());
        return;
    }

    auto curve = quantiloom::SpectralIO::ReconstructBasisCurve(
        basis, materials, materialName.toStdString(), band.toStdString());
    if (!curve.has_value()) {
        // Not an error dialog: a database that does not carry this band is a
        // normal thing to click on, and the plot's placeholder says so.
        m_spectralLibraryPanel->setPreviewCurve({}, QString());
        return;
    }

    QVector<QPair<double, double>> points;
    points.reserve(static_cast<int>(curve.value().samples.size()));
    for (const auto& [lambda, value] : curve.value().samples) {
        points.append({static_cast<double>(lambda), static_cast<double>(value)});
    }
    m_spectralLibraryPanel->setPreviewCurve(points, materialName);
}

void MainWindow::onSpectralMaterialAssigned(const QString& databaseId,
                                            const QString& materialName) {
    // Replace: whatever the material was made of, it is this now.
    applySpectralEndmembers(m_currentMaterialIndex, databaseId, {materialName});
}

void MainWindow::onSpectralEndmemberAdded(const QString& databaseId,
                                          const QString& materialName) {
    applySpectralEndmembers(m_currentMaterialIndex, databaseId,
                            currentSpectralRefs() << materialName);
}

void MainWindow::onSpectralEndmemberRemoved(int slot) {
    QStringList refs = currentSpectralRefs();
    if (slot < 0 || slot >= refs.size()) {
        return;
    }
    refs.removeAt(slot);
    applySpectralEndmembers(m_currentMaterialIndex, currentSpectralDatabaseId(), refs);
}

QStringList MainWindow::currentSpectralRefs() const {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene || m_currentMaterialIndex < 0 ||
        static_cast<size_t>(m_currentMaterialIndex) >= scene->materials.size()) {
        return {};
    }
    const auto& material = scene->materials[static_cast<size_t>(m_currentMaterialIndex)];
    QStringList refs;
    if (material.HasQuantiloomRef()) {
        refs << QString::fromStdString(material.quantiloomMaterialRef);
        for (const auto& extra : material.quantiloomExtraRefs) {
            refs << QString::fromStdString(extra);
        }
    }
    return refs;
}

QString MainWindow::currentSpectralDatabaseId() const {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene || m_currentMaterialIndex < 0 ||
        static_cast<size_t>(m_currentMaterialIndex) >= scene->materials.size()) {
        return {};
    }
    // Stored as "quantiloom_usgs"; the panel and the loaders speak "usgs".
    const QString type = QString::fromStdString(
        scene->materials[static_cast<size_t>(m_currentMaterialIndex)].quantiloomMaterialType);
    return type.startsWith(QStringLiteral("quantiloom_")) ? type.mid(11) : type;
}

void MainWindow::applySpectralEndmembers(int materialIndex, const QString& databaseId,
                                         const QStringList& refs) {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene || materialIndex < 0 ||
        static_cast<size_t>(materialIndex) >= scene->materials.size()) {
        showStatusMessage(tr("Select a material in the scene first"));
        return;
    }

    quantiloom::Material updated = scene->materials[static_cast<size_t>(materialIndex)];

    // Unbinding: back to rendering from the material's own colour.
    if (refs.isEmpty()) {
        updated.quantiloomMaterialType.clear();
        updated.quantiloomMaterialRef.clear();
        updated.quantiloomExtraRefs.clear();
        updated.spectralReflectanceCurveIndex = -1;
        updated.endmemberCurveIndex1 = -1;
        updated.endmemberCurveIndex2 = -1;
        updated.endmemberCurveIndex3 = -1;
        updated.weightTextureIndex = -1;
        onMaterialChanged(materialIndex, updated);
        refreshSpectralLibraryTarget();
        showStatusMessage(tr("Removed the measured spectrum from '%1'")
                              .arg(QString::fromStdString(updated.name)));
        return;
    }

    const auto basis = spectralDatabasePath(databaseId, /*basisFile=*/true);
    const auto materials = spectralDatabasePath(databaseId, /*basisFile=*/false);
    if (basis.empty() || materials.empty()) {
        QMessageBox::warning(this, tr("Assign Failed"),
            tr("The %1 spectral database was not found beside the application "
               "or in the working directory.")
                .arg(SpectralLibraryPanel::databaseDisplayName(databaseId)));
        return;
    }

    // The band the viewport is actually rendering, so what appears is what was
    // previewed.
    const QString band = catalog::spectralLibraryBand(m_viewport->spectralMode());

    const int wanted = std::min<int>(refs.size(), quantiloom::Material::MAX_ENDMEMBERS);
    std::vector<int> curveIndices;
    std::vector<glm::vec3> colours;
    QStringList bound;

    for (int i = 0; i < wanted; ++i) {
        auto curve = quantiloom::SpectralIO::ReconstructBasisCurve(
            basis, materials, refs.at(i).toStdString(), band.toStdString());
        if (!curve.has_value()) {
            QMessageBox::warning(this, tr("Assign Failed"),
                tr("Could not reconstruct '%1' in the %2 band:\n%3")
                    .arg(refs.at(i), band, QString::fromStdString(curve.error())));
            return;
        }
        const int curveIndex = m_viewport->addSpectralCurve(curve.value());
        if (curveIndex < 0) {
            QMessageBox::warning(this, tr("Assign Failed"),
                tr("Could not upload the spectrum for '%1'.").arg(refs.at(i)));
            return;
        }
        curveIndices.push_back(curveIndex);
        bound << refs.at(i);

        // The colour each endmember would appear as under D65 -- what the
        // unmixer compares against the base-colour texels. Always the VIS
        // band, whatever is being rendered: a weight is a spatial abundance
        // and the texture that suggests it is a visible-light image.
        auto visCurve = quantiloom::SpectralIO::ReconstructBasisCurve(
            basis, materials, refs.at(i).toStdString(), "VIS");
        colours.push_back(visCurve.has_value()
                              ? quantiloom::ReflectanceToLinearSrgbD65(visCurve.value())
                              : glm::vec3(0.0f));
    }

    updated.quantiloomMaterialType = ("quantiloom_" + databaseId).toStdString();
    updated.quantiloomMaterialRef = bound.first().toStdString();
    updated.quantiloomExtraRefs.clear();
    for (int i = 1; i < bound.size(); ++i) {
        updated.quantiloomExtraRefs.push_back(bound.at(i).toStdString());
    }

    // Curve indices are session-local pool positions; the references above are
    // what the configuration carries, and re-deriving the indices on load is
    // ApplyConfig's job.
    updated.spectralReflectanceCurveIndex = curveIndices[0];
    updated.endmemberCurveIndex1 = curveIndices.size() > 1 ? curveIndices[1] : -1;
    updated.endmemberCurveIndex2 = curveIndices.size() > 2 ? curveIndices[2] : -1;
    updated.endmemberCurveIndex3 = curveIndices.size() > 3 ? curveIndices[3] : -1;

    // The weights that make the mixture vary across the surface. Failing here
    // is not fatal: without a weight map the shader reads the first curve
    // flat, which is what a bound material did before mixing existed -- so say
    // what happened and carry on rather than refusing the assignment.
    updated.weightTextureIndex = -1;
    auto weights = m_viewport->buildEndmemberWeightTexture(
        static_cast<uint32_t>(materialIndex), colours);
    if (weights.has_value()) {
        updated.weightTextureIndex = weights.value();
    } else {
        showStatusMessage(tr("Bound the spectrum, but the surface renders flat: %1")
                              .arg(QString::fromStdString(weights.error())));
    }

    // Through the ordinary material-edit path, which makes the assignment
    // undoable and marks the material as edited so it is written on save.
    onMaterialChanged(materialIndex, updated);
    refreshSpectralLibraryTarget();

    if (updated.weightTextureIndex >= 0) {
        showStatusMessage(bound.size() == 1
            ? tr("Assigned %1 (%2, %3 band)")
                  .arg(bound.first(), SpectralLibraryPanel::databaseDisplayName(databaseId), band)
            : tr("Mixed %n endmember(s) on '%1' (%2, %3 band)", "", static_cast<int>(bound.size()))
                  .arg(QString::fromStdString(updated.name),
                       SpectralLibraryPanel::databaseDisplayName(databaseId), band));
    }
}

void MainWindow::updateSpectralMenuState() {
    const bool haveMaterial = m_currentMaterialIndex >= 0;
    const bool haveRow = !m_spectralLibraryPanel->highlightedEntry().first.isEmpty();
    const int bound = m_spectralLibraryPanel->endmemberCount();

    m_assignSpectrumAction->setEnabled(haveMaterial && haveRow);
    // Same rule the panel's button follows: adding needs something to add to,
    // and stops at the mixture limit.
    m_addEndmemberAction->setEnabled(haveMaterial && haveRow && bound > 0 &&
                                     bound < quantiloom::Material::MAX_ENDMEMBERS);
    m_removeEndmemberAction->setEnabled(haveMaterial &&
                                        m_spectralLibraryPanel->canRemoveEndmember());
}

void MainWindow::refreshSpectralLibraryTarget() {
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene || m_currentMaterialIndex < 0 ||
        static_cast<size_t>(m_currentMaterialIndex) >= scene->materials.size()) {
        m_spectralLibraryPanel->setTargetMaterial(-1, QString());
        return;
    }
    const auto& material = scene->materials[static_cast<size_t>(m_currentMaterialIndex)];
    m_spectralLibraryPanel->setTargetMaterial(
        m_currentMaterialIndex, QString::fromStdString(material.name), currentSpectralRefs());
    updateSpectralMenuState();
}

void MainWindow::onCameraChanged() {
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    float fovY = 45.0f;
    m_viewport->getCameraState(position, target, up, fovY);
    m_cameraPanel->setCameraState(position, target, fovY);
}

// The panel-side entry points delegate to the same apply* functions the menu
// and the toolbar use, so all three routes are literally one code path.
void MainWindow::onSppChanged(uint32_t spp) {
    requestTargetSpp(spp);
}

void MainWindow::onSpectralModeChanged(quantiloom::SpectralMode mode) {
    requestSpectralMode(mode);
}

void MainWindow::onWavelengthChanged(float wavelength_nm) {
    requestWavelength(wavelength_nm);
}

void MainWindow::onDebugModeChanged(quantiloom::DebugVisualizationMode mode) {
    applyDebugMode(mode);
}

void MainWindow::onResetAccumulation() {
    m_viewport->resetAccumulation();
    // A fresh run: the target has to be reached again to be announced again,
    // and the ETA's measurement restarts from zero samples.
    beginRenderTiming();
    m_renderCompleteReported = false;
    setRenderActionsRunning(!m_viewport->isRenderPaused());
    updateRenderProgress();
    showStatusMessage(tr("Accumulation reset"));
}

void MainWindow::updatePanelsFromScene() {
    const quantiloom::Scene* scene = m_viewport->getScene();

    m_sceneTreePanel->setScene(scene);
    m_spectralMaterialGenPanel->setScene(scene);
    m_materialEditorPanel->clear();
    m_propertiesPanel->showEmptyState();
    // A new document: the fly speed and zoom range are read off its extent,
    // so an avocado and an aircraft carrier navigate the same way.
    updateSceneScale();
    // Whether this scene is a Minecraft export with COLOR_0 is the SDK's
    // finding, made on every apply; the panel and the menu follow it.
    refreshVertexColorAvailability();

    if (scene) {
        // Seed the panel from the struct the renderer is actually running on,
        // not from the defaults. This fires on sceneLoaded, i.e. *after*
        // applyConfig() has fed the config's lighting to both -- so seeding
        // defaults here left the panel disagreeing with the render, and the
        // first slider move published the panel's whole set of defaults over
        // the config's values through onLightingChanged().
        m_lightingPanel->setLightingParams(*m_lightingParams);
        // Not the cube range: scene->lambda_min is [spectral] range_nm, a
        // different grid. The panel's range comes from [hyperspectral], in
        // applyConfig().
    }

}

void MainWindow::seedPastedNodesFromDocument() {
    // Re-register the nodes the document's [[duplicates]] entries created, so
    // the next save writes them back out. ApplyConfig appended them to the
    // scene under their unique names, which is what resolves them here; a
    // name the scene lacks (a stale config, a bare model load) simply seeds
    // nothing.
    //
    // Only from the sceneLoaded path -- NOT from updatePanelsFromScene, which
    // the MCP undo/redo tools reuse as a panel refresh. Clearing here on
    // every undo silently dropped the session's pastes from the next save.
    const auto* scene = m_viewport->getScene();

    m_pastedNodes.clear();
    int activeCount = 0;
    if (scene) {
        if (m_lastConfig) {
            for (const auto& dup : m_lastConfig->duplicateConfigs) {
                const std::string wanted = dup.name.toStdString();
                for (size_t i = 0; i < scene->nodes.size(); ++i) {
                    if (scene->nodes[i].name == wanted) {
                        m_pastedNodes.insert(static_cast<int>(i), dup.sourceName);
                        break;
                    }
                }
            }
        }
        for (const auto& node : scene->nodes) {
            if (node.active) {
                ++activeCount;
            }
        }
    }
    m_lastTopology = {scene ? static_cast<int>(scene->nodes.size()) : 0, activeCount};
}

// ============================================================================
// Config round trip
// ============================================================================

void MainWindow::applyConfig(const SceneConfig& config) {
    // Seeding widgets is not an edit. Panel setters are careful, but not
    // uniformly so -- AtmosphericPanel::setPreset deliberately re-enters its
    // own change handler to recompute the nine weather features -- so the
    // guard sits here, where the intent is unambiguous, rather than being
    // chased through every panel.
    const HistorySuppressor noHistory(m_suppressHistory);

    // Panels only. The render context is configured by the SDK, from the raw
    // TOML, in openPath() -- this repo no longer decides what any key means.
    // What is left here is the document's presentation: showing the same values
    // in the widgets that the renderer was given.
    //
    // The two halves cannot swap: the SDK's reading is the one that renders, and
    // syncPanelsFromRenderer() reconciles these widgets with it once the scene
    // reports loaded. What this function seeds is the handful of fields the
    // context has no getter for, plus the initial state for panels the user may
    // touch before the load finishes.

    // Remember the whole config, not just the parts the panels can show. Export
    // starts from this so fields with no widget behind them survive a load/save
    // round trip instead of reverting to defaults.
    m_lastConfig = std::make_unique<SceneConfig>(config);
    m_loadedLighting.reset();

    // A new document, so nothing has been edited in it yet. What the file
    // already said is in m_lastConfig and is carried forward from there.
    m_editedNodes.clear();
    m_editedMaterials.clear();

    enterFixedResolution(QSize(static_cast<int>(config.width), static_cast<int>(config.height)));
    m_renderSettingsPanel->setTargetSPP(config.spp);

    m_spectralConfigPanel->setSpectralMode(config.spectralMode);
    m_spectralConfigPanel->setWavelength(config.wavelength_nm);
    {
        const HyperspectralConfig cube = config.hyperspectral.value_or(HyperspectralConfig{});
        m_spectralConfigPanel->setWavelengthRange(cube.wavelengthMin_nm, cube.wavelengthMax_nm,
                                                  cube.wavelengthStep_nm);
    }
    // The lighting panel needs it too -- every illuminant notice it shows is
    // about the mode. It had no way to know here before, so a configuration
    // opened into a quantitative mode with no spectrum said nothing about the
    // black frame it was about to render. No repickForSpectralMode() to go with
    // it: this is the document speaking, and it is not to be argued with.
    m_lightingPanel->setSpectralMode(config.spectralMode);

    // The shell holds the merged lighting struct; the panels each get the half
    // they own.
    *m_lightingParams = config.lighting;
    m_lightingPanel->setLightingParams(config.lighting);

    m_lightingPanel->setEnvironmentMap(config.environmentMap, config.environmentMapEnabled);


    // The illuminant the document names, mapped back onto the panel's choice.
    // Only the deployed ASTM table is the built-in illuminant: a document
    // naming its own copy of the same data is a custom illuminant, because
    // only the deployed file is known to be the ASTM one.
    {
        LightingPanel::IlluminantChoice choice;
        const QString bundled = resolveBundledIlluminant();
        const QString named = QFileInfo(
            QDir(config.baseDir).absoluteFilePath(config.solarLutPath))
                                  .canonicalFilePath();
        if (config.solarLutPath.isEmpty()) {
            choice.kind = QStringLiteral("none");
        } else if (config.solarLutPath == QLatin1String("equal_energy")) {
            choice.kind = QStringLiteral("equal_energy");
        } else if (!bundled.isEmpty() &&
                   named == QFileInfo(bundled).canonicalFilePath() &&
                   config.solarLutDiffuseIsGlobal &&
                   config.solarLutColumns.size() >= 2 &&
                   config.solarLutColumns[0] == 4 && config.solarLutColumns[1] == 3) {
            choice.kind = QStringLiteral("astm");
        } else {
            choice.kind = QStringLiteral("file");
            choice.path = config.solarLutPath;
        }
        choice.normaliseUnitLuminance =
            config.solarLutNormalise == QLatin1String("unit_luminance");
        m_illuminant = choice;
        m_loadedIlluminant = choice;
        m_lightingPanel->setIlluminant(choice);
    }

    m_atmosphericPanel->setPreset(config.atmosphericPreset);
    m_atmosphericPanel->setAtmosphericConfig(config.atmosphere);
    m_skyClearModel = config.clearSkyModel;
    m_skyRelativeHumidity = config.skyRelativeHumidity;
    m_atmosphericPanel->setAnalyticSky(config.clearSkyModel,
                                       config.lighting.atmosphereTemperature_K,
                                       config.skyRelativeHumidity);

    m_sensorPanel->setCameraConfig(config.cameraConfig);    // Params first,
    m_cameraPanel->setMotion(config.cameraConfig.motion);
    m_sensorPanel->setCameraEnabled(config.sensorEnabled);  // then enabled state
    m_modelNames.clear();
    for (const ModelConfig& model : config.models) {
        m_modelNames << model.name;
    }
    m_thermalProperties.clear();
    for (const MaterialConfig& material : config.materialConfigs) {
        if (material.hasThermal()) {
            m_thermalProperties[material.name] = material.thermal;
        }
    }
    m_emissiveScales.clear();
    for (const MaterialConfig& material : config.materialConfigs) {
        if (!material.emissiveScale.isEmpty()) {
            m_emissiveScales[material.name] = material.emissiveScale;
        }
    }
    m_thermalEnabled = config.thermalEnabled;
    m_thermalTimeH = config.thermalTimeH;
    m_thermalStartTimeH = config.thermalStartTimeH;
    m_thermalTimestepS = config.thermalTimestepS;
    m_thermalLayers = config.thermalLayers;
    m_thermalInitial = config.thermalInitial;
    m_thermalInitialTemperatureK = config.thermalInitialTemperatureK;
    m_thermalSunIrradiance = config.thermalSunIrradiance;
    m_thermalDiffuseIrradiance = config.thermalDiffuseIrradiance;
    m_thermalExchangeRays = config.thermalExchangeRays;
    m_thermalExchangeTopK = config.thermalExchangeTopK;
    m_thermalCheckpointStrideH = config.thermalCheckpointStrideH;
    m_thermalForcingFile = config.thermalForcingFile;
    m_thermalSunCorrection = config.thermalSunCorrection;
    m_thermalSunOcclusion = config.thermalSunOcclusion;
    m_thermalSkyOcclusion = config.thermalSkyOcclusion;
    m_thermalDumpElements = config.thermalDumpElements;
    m_thermalConvectionModel = thermalnames::convectionModelFromName(config.thermalConvectionModel);
    m_thermalConvectionWindA = config.thermalConvectionWindA;
    m_thermalConvectionWindB = config.thermalConvectionWindB;
    m_thermalConvectionFreeC = config.thermalConvectionFreeC;
    m_thermalConvectionReferenceHeightM = config.thermalConvectionReferenceHeightM;
    m_thermalConvectionStableDamping = config.thermalConvectionStableDamping;
    m_thermalLateralConduction = config.thermalLateralConduction;
    m_thermalSunMemoryLags = config.thermalSunMemoryLags;
    m_thermalSkyTemperatureK = config.thermalSkyTemperatureK;
    m_thermalParameterSensitivities =
        thermalnames::sensitivitiesFromNames(config.thermalParameterSensitivities);

    // Populate the thermal panel from the config. The members above are
    // already the config's, so the panel gets exactly what the dispatchers
    // would build -- plus the two atmosphere values it carries, seeded here
    // from the live [atmosphere] keys rather than left at their defaults.
    {
        quantiloom::ThermalSolveParams tp = currentThermalParams();
        // An air the document does not state is the one the SDK resolved:
        // ResolveRenderConfig takes the lighting's atmosphere temperature,
        // which an enabled NN atmosphere has already replaced with its
        // t_ground_K, and GetLightingParams hands back exactly that. Seeding
        // the raw lighting.atmosphere_temperature_k instead (260 K by default)
        // made the first thermal edit re-solve a scene some 30 K colder.
        m_thermalAirFollowsAtmosphere = !config.skyAirTemperatureStated;
        tp.airTemperature_K =
            config.skyAirTemperatureStated
                ? static_cast<double>(config.skyAirTemperatureK)
                : static_cast<double>(m_viewport->lightingParams().atmosphereTemperature_K);
        tp.relativeHumidity = static_cast<double>(config.skyRelativeHumidity);
        // currentThermalParams() derived the sky from the previous document's
        // air; a clear-sky model derives it from this one's.
        tp.skyTemperature_K = derivedSkyTemperatureK(tp.airTemperature_K);
        m_thermalPanel->setParams(tp);
        m_thermalPanel->setTime(config.thermalTimeH);
        m_thermalPanel->setSolveEnabled(config.thermalEnabled);
        m_thermalPanel->updateStatus(m_viewport->thermalSolveStatus());
    }

    m_thermographyEnabled = config.thermographyEnabled;
    m_thermographyParams = config.thermography;
    m_sensorPanel->setThermography(config.thermographyEnabled, config.thermography);
    m_viewport->setThermographyParams(config.thermography);

    // The scene is loaded by ApplyConfig, but the shell still needs to know
    // which file it was and to show the viewport instead of the guidance page.
    QString scenePath;
    if (!config.usdPath.isEmpty()) {
        scenePath = config.usdPath;
        if (!QFileInfo(scenePath).isAbsolute() && !config.baseDir.isEmpty()) {
            scenePath = config.baseDir + "/" + config.usdPath;
        }
    } else if (!config.gltfPath.isEmpty()) {
        scenePath = config.gltfPath;
        if (!QFileInfo(scenePath).isAbsolute() && !config.baseDir.isEmpty()) {
            scenePath = config.baseDir + "/" + config.gltfPath;
        }
    }
    if (!scenePath.isEmpty()) {
        m_currentSceneFile = scenePath;
        m_viewportFrame->setSceneLoaded(true);
    } else if (!config.models.isEmpty()) {
        // A document whose scene is [[models]] has no single file to name, and
        // m_currentSceneFile stays empty so that a save does not invent a
        // `scene.gltf` for it. The viewport still has something to show.
        m_currentSceneFile.clear();
        m_viewportFrame->setSceneLoaded(true);
    }
}

void MainWindow::syncPanelsFromRenderer() {
    // Reading the renderer back into the widgets is not an edit either.
    const HistorySuppressor noHistory(m_suppressHistory);

    // Read back what the SDK actually applied. Before ApplyConfig existed this
    // was unnecessary because the shell was the thing applying it; now the
    // config's reading happens in the core, and a panel showing this repo's
    // idea of a key rather than the renderer's is exactly the disagreement the
    // whole change is about.
    const quantiloom::LightingParams lighting = m_viewport->lightingParams();
    *m_lightingParams = lighting;
    m_lightingPanel->setLightingParams(lighting);
    m_atmosphericPanel->setAnalyticSky(m_skyClearModel,
                                       lighting.atmosphereTemperature_K,
                                       m_skyRelativeHumidity);

    m_lightingPanel->setEnvironmentMap(
        m_lastConfig ? m_lastConfig->environmentMap : QString(),
        lighting.enableEnvironmentMap != 0);
    m_lightingPanel->setGround(m_viewport->ground());
    m_lightingPanel->setSkyDistribution(m_viewport->skyDistribution(),
                                        m_viewport->skyTurbidity());
    m_lightingPanel->setPragueSky(m_viewport->pragueSky());

    const auto mode = m_viewport->spectralMode();
    syncSpectralModeUi(mode);
    // The vertex-colour mode as the SDK read it from the document -- for a
    // bare model, the default -- so the next save writes what was applied.
    if (const quantiloom::Scene* scene = m_viewport->getScene()) {
        syncVertexColorModeUi(catalog::vertexColorModeId(scene->vertexColors.mode));
    }
    { const QSignalBlocker blocker(m_orthographicAction);
      m_orthographicAction->setChecked(m_viewport->cameraIsOrthographic()); }
    m_renderSettingsPanel->setTargetSPP(m_viewport->targetSPP());
    // The SDK's resolved path controls are authoritative; the panel and the
    // menu (which reads the renderer when it opens) follow them, and the next
    // save writes them.
    m_renderSettingsPanel->setPathControls(m_viewport->pathControls());
    // The display mapping as the SDK read it from the document's preview_*
    // keys, for the same reason; the View menu reads the renderer when it opens.
    m_displayMappingPanel->setParams(m_viewport->displayMapping());
    updateDisplayMappingContext();
    for (auto* action : m_qualityGroup->actions())
        action->setChecked(action->data().toUInt() == m_viewport->targetSPP());
    m_spectralConfigPanel->setWavelength(m_viewport->wavelength());
    m_lightingPanel->setSpectralMode(m_viewport->spectralMode());
    m_atmosphericPanel->setAtmosphericConfig(m_viewport->atmosphericConfig());

    // The clock, read back rather than taken from the file, for the same
    // reason as everything above it: the SDK resolved what `end_s = "36h"` and
    // a fractional tick rate mean, and the panel shows what it decided.
    m_timelineTimeS = m_viewport->timelineInfo().current_s;
    m_lastCameraHistoryEpoch = m_viewport->cameraHistoryStatus().epoch;
    refreshTimelineInfo();
    m_cameraPanel->setMotion(m_viewport->cameraConfig().motion);
    if (!m_viewport->cameraConfig().motion.keys.empty()) {
        // sceneLoaded can fire while the SDK's ApplyConfig is still on its
        // stack. Seeking from here would re-enter that half-built context.
        const double initialTime = m_timelineTimeS;
        QTimer::singleShot(0, this, [this, initialTime] {
            if (m_viewport->getScene()) applyTimelineTime(initialTime);
        });
    }

    // The camera panel is not in this list: the renderer emits cameraChanged()
    // when it adopts one, which is the single dispatcher for camera state.
}

void MainWindow::collectCurrentConfig(SceneConfig& config) {
    // Load feeds five panels; export used to read back two, so "export
    // configuration" produced something that was not what the window showed.
    // Everything a panel owns is collected here, and everything that is
    // deliberately session-only -- debug mode, the
    // generator's working state -- is listed in src/config/AGENTS.md rather
    // than left ambiguous.
    // Start from the last config we were given rather than from a default
    // SceneConfig, then let the panels overwrite what they own. The panels do
    // not cover every field -- renderer.seed, the hyperspectral range, the USD
    // path, world scale, material overrides -- and starting empty quietly reset
    // each of those to its default on export, so a config that went through
    // this GUI came out meaning something different.
    if (m_lastConfig) {
        config = *m_lastConfig;
    }

    // Render
    // The fixed size, also while the viewport is following: that mode is a
    // way of looking and leaves the document's own resolution as it was.
    config.width = static_cast<uint32_t>(m_resolution.fixed.width());
    config.height = static_cast<uint32_t>(m_resolution.fixed.height());
    config.spp = m_renderSettingsPanel->spp();
    // From the renderer, not from m_lastConfig: no widget shows the seed, so
    // the carried-forward copy is the only other source and it goes stale the
    // moment anything sets a new one.
    config.samplingSeed = m_viewport->samplingSeed();

    // Where the transport stands. The rest of [timeline] is carried verbatim
    // in config.timeline.body, which nothing here edits.
    if (config.timeline.present) {
        config.timeline.timeS = m_timelineTimeS;
    }

    config.cameraOrthographic = m_viewport->cameraIsOrthographic();
    config.cameraOrthoHeight = m_viewport->cameraOrthoHeight();

    // The panel holds what the SDK last read from the document, whether or
    // not the scene lets it be changed, so a mode written into a scene that
    // is not a Minecraft export survives the save. With no scene loaded the
    // panel has nothing to say and the document's own value stands.
    if (m_viewport->getScene()) {
        config.vertexColors = m_renderSettingsPanel->vertexColorMode();
    }

    // The illuminant, as the core's own keys. The panel holds a choice; these
    // are what a scene file says, and what ResolveSolarLut reads back.
    const bool illuminantUnchanged = m_lastConfig &&
        m_illuminant.kind == m_loadedIlluminant.kind &&
        m_illuminant.path == m_loadedIlluminant.path &&
        m_illuminant.normaliseUnitLuminance == m_loadedIlluminant.normaliseUnitLuminance;
    // An unchanged illuminant preserves the document's path, columns and
    // normalization verbatim; anything else is rewritten from the choice.
    if (!illuminantUnchanged) {
        if (m_illuminant.kind == QLatin1String("none")) {
            config.solarLutPath.clear();
            config.solarLutColumns.clear();
            config.solarLutNormalise.clear();
            config.solarLutDiffuseIsGlobal = false;
        } else if (m_illuminant.kind == QLatin1String("equal_energy")) {
            config.solarLutPath = QStringLiteral("equal_energy");
            config.solarLutColumns.clear();
            config.solarLutDiffuseIsGlobal = false;
            config.solarLutNormalise = m_illuminant.normaliseUnitLuminance
                ? QStringLiteral("unit_luminance") : QString();
        } else if (m_illuminant.kind == QLatin1String("astm")) {
            config.solarLutPath = resolveBundledIlluminant();
            config.solarLutColumns = {4, 3};
            config.solarLutDiffuseIsGlobal = true;
            config.solarLutNormalise = m_illuminant.normaliseUnitLuminance
                ? QStringLiteral("unit_luminance") : QString();
        } else if (!m_illuminant.path.isEmpty()) {
            config.solarLutPath = m_illuminant.path;
            // The core's libRadtran defaults; a file chosen by hand is assumed
            // to be in that layout, which is the only thing this shell could
            // assume without reading the file itself.
            if (!m_lastConfig || m_illuminant.path != m_loadedIlluminant.path) {
                config.solarLutColumns.clear();
                config.solarLutDiffuseIsGlobal = false;
            }
            config.solarLutNormalise = m_illuminant.normaliseUnitLuminance
                ? QStringLiteral("unit_luminance") : QString();
        }
    }

    // Spectral. The panel used to be described as "tracking these internally",
    // which meant nothing read them back and a mode change never reached the
    // exported file.
    //
    // The panel can only speak for the modes it offers. Multispectral is not
    // one of them -- a cube cannot be rendered progressively, so the viewport
    // previews it as RGB (ModeCatalog::spectralModes leaves it out on
    // purpose). Taking the panel's answer in that case rewrote the document's
    // mode to "rgb" on the first save, which is the whole config quietly
    // ceasing to be the hyperspectral one it was written as. A mode the panel
    // cannot express is not a choice the user made in it, so the document
    // keeps its own.
    const bool panelOwnsMode =
        !m_lastConfig || catalog::spectralModes().contains(m_lastConfig->spectralMode);
    if (panelOwnsMode) {
        config.spectralMode = m_spectralConfigPanel->spectralMode();
    }
    config.wavelength_nm = m_spectralConfigPanel->wavelength();
    // The panel's range is the [hyperspectral] cube grid -- the only range a
    // render here reads. It used to be written to spectral.lambda_min/max,
    // which nothing in the core reads, so an edit was saved and ignored. A
    // document without a [hyperspectral] block gains one only once the range
    // has been moved off the defaults, so opening and saving changes nothing.
    {
        const HyperspectralConfig defaults;
        const auto range = m_spectralConfigPanel->wavelengthRange();
        const SpectralConfigPanel::WavelengthRange defaultRange{
            defaults.wavelengthMin_nm, defaults.wavelengthMax_nm,
            defaults.wavelengthStep_nm};
        if (config.hyperspectral || range != defaultRange) {
            HyperspectralConfig hs = config.hyperspectral.value_or(defaults);
            hs.wavelengthMin_nm = range[0];
            hs.wavelengthMax_nm = range[1];
            hs.wavelengthStep_nm = range[2];
            config.hyperspectral = hs;
        }
    }

    // Camera, read from the renderer so that orbiting with the mouse is
    // exported too -- previously the camera in the file was whatever the
    // config said at load time.
    {
        glm::vec3 position;
        glm::vec3 target;
        glm::vec3 up;
        float fovY = 45.0f;
        m_viewport->getCameraState(position, target, up, fovY);
        const bool motionEnabled = !m_viewport->cameraConfig().motion.keys.empty();
        // The up the view is shown with, as camera.view_up: `up` cannot say
        // which way a straight-down view faces, and without it the file
        // reopens facing the SDK's fallback axis. It belongs to the pose, so
        // under motion the static baseline's is kept along with the pose.
        const glm::vec3 viewUp = m_viewport->viewUp();
        for (int axis = 0; axis < 3; ++axis) {
            if (!motionEnabled || !m_lastConfig) {
                config.cameraPosition[axis] = position[axis];
                config.cameraLookAt[axis] = target[axis];
                config.cameraViewUp[axis] = viewUp[axis];
            }
            config.cameraUp[axis] = up[axis];
        }
        config.cameraFovY = fovY;
    }

    // Atmosphere: preset, the nine weather features, and the two analytic
    // terms that live in LightingParams.
    config.atmosphericPreset = m_atmosphericPanel->preset();
    config.atmosphere = m_atmosphericPanel->getAtmosphericConfig();
    config.atmosphericEnabled = config.atmosphericPreset != QLatin1String("disabled");

    // Record the loaded scene under the right key. Only one of the two is
    // written, or a USD scene would be exported as both `gltf` and `usd` now
    // that config.usdPath survives from the loaded config.
    if (!m_lastConfig && !m_currentSceneFile.isEmpty()) {
        if (m_currentSceneFile == config.usdPath ||
            m_currentSceneFile.endsWith(".usd", Qt::CaseInsensitive) ||
            m_currentSceneFile.endsWith(".usda", Qt::CaseInsensitive) ||
            m_currentSceneFile.endsWith(".usdc", Qt::CaseInsensitive) ||
            m_currentSceneFile.endsWith(".usdz", Qt::CaseInsensitive)) {
            config.usdPath = m_currentSceneFile;
            config.gltfPath.clear();
        } else {
            config.gltfPath = m_currentSceneFile;
            config.usdPath.clear();
        }
    }

    // Lighting: the merged struct the shell maintains, which is the same one
    // the renderer is running on.
    if (!m_lastConfig || !m_loadedLighting ||
        std::memcmp(m_loadedLighting.get(), m_lightingParams.get(),
                    sizeof(quantiloom::LightingParams)) != 0) {
        config.lighting = *m_lightingParams;
        // lighting.render_solar_scale: the struct the renderer runs on has the
        // RGB sun and sky already multiplied by it, and the document states
        // them before it. Writing them as they are would apply the scale a
        // second time on the next open. A scale of 0 leaves nothing to divide,
        // so the document's own values stand.
        if (config.renderSolarScale && *config.renderSolarScale != 1.0) {
            const double scale = *config.renderSolarScale;
            const bool divisible = scale > 0.0 && std::isfinite(scale);
            const float inverse = divisible ? static_cast<float>(1.0 / scale) : 0.0f;
            // Each radiance on its own, and only once it was edited: one that
            // was not would come back from the multiply and divide a rounding
            // away from what the document said.
            const auto unscale = [&](glm::vec3& rgb, float& spectral, const glm::vec3& loaded,
                                     const glm::vec3& documentRgb, float documentSpectral) {
                if (divisible && (!m_loadedLighting || loaded != rgb)) {
                    rgb *= inverse;
                    spectral *= inverse;
                } else if (m_lastConfig) {
                    rgb = documentRgb;
                    spectral = documentSpectral;
                }
            };
            const quantiloom::LightingParams loaded =
                m_loadedLighting ? *m_loadedLighting : quantiloom::LightingParams{};
            unscale(config.lighting.sunRadiance_rgb, config.lighting.sunRadiance_spectral,
                    loaded.sunRadiance_rgb,
                    m_lastConfig ? m_lastConfig->lighting.sunRadiance_rgb : glm::vec3(0.0f),
                    m_lastConfig ? m_lastConfig->lighting.sunRadiance_spectral : 0.0f);
            unscale(config.lighting.skyRadiance_rgb, config.lighting.skyRadiance_spectral,
                    loaded.skyRadiance_rgb,
                    m_lastConfig ? m_lastConfig->lighting.skyRadiance_rgb : glm::vec3(0.0f),
                    m_lastConfig ? m_lastConfig->lighting.skyRadiance_spectral : 0.0f);
        }
    }

    // The ground and the sky model as the renderer runs them. Whether they are
    // written is the exporter's call: a document that never named either does
    // not acquire it on save.
    config.ground = m_viewport->ground();
    config.pathControls = m_viewport->pathControls();
    config.displayMapping = m_viewport->displayMapping();
    config.skyDistribution = skynames::skyDistributionName(m_viewport->skyDistribution());
    config.skyTurbidity = m_viewport->skyTurbidity();
    config.pragueSky = m_viewport->pragueSky();

    // "None" in a spectral mode is the sun and sky switched off, and the
    // lighting panel shows both at 0. The file says the same, so it renders
    // in the CLI as it does here: a spectral scene with a non-zero sun or sky
    // and no solar_lut is one the core refuses. The shell keeps its RGB
    // values for RGB mode; only the written document says 0.
    if (config.spectralMode != quantiloom::SpectralMode::RGB &&
        m_illuminant.kind == QLatin1String("none")) {
        config.lighting.sunRadiance_rgb = glm::vec3(0.0f);
        config.lighting.skyRadiance_rgb = glm::vec3(0.0f);
        config.lighting.sunRadiance_spectral = 0.0f;
        config.lighting.skyRadiance_spectral = 0.0f;
    }

    // Collect camera settings. The panel keeps the enabled flag inside its
    // CameraConfig in sync with the switch, so the serialized tree carries it.
    config.clearSkyModel = m_atmosphericPanel->clearSkyEnabled();
    // The air the surfaces exchange with, as the solve carries it. With the
    // clear sky on it is also the air the panel derives the sky from; the two
    // only part when an atmosphere edit moved an unstated air.
    config.skyAirTemperatureK = static_cast<float>(m_thermalPanel->params().airTemperature_K);
    config.skyAirTemperatureStated = !m_thermalAirFollowsAtmosphere;
    config.skyRelativeHumidity = m_atmosphericPanel->relativeHumidity();

    config.sensorEnabled = m_sensorPanel->isCameraEnabled();
    config.cameraConfig = m_sensorPanel->getCameraConfig();
    config.cameraConfig.enabled = config.sensorEnabled;
    config.thermalEnabled = m_thermalEnabled;
    config.thermalTimeH = m_thermalTimeH;
    config.thermalStartTimeH = m_thermalStartTimeH;
    config.thermalTimestepS = m_thermalTimestepS;
    config.thermalLayers = m_thermalLayers;
    config.thermalInitial = m_thermalInitial;
    config.thermalInitialTemperatureK = m_thermalInitialTemperatureK;
    config.thermalSunIrradiance = m_thermalSunIrradiance;
    config.thermalDiffuseIrradiance = m_thermalDiffuseIrradiance;
    config.thermalExchangeRays = m_thermalExchangeRays;
    config.thermalExchangeTopK = m_thermalExchangeTopK;
    config.thermalCheckpointStrideH = m_thermalCheckpointStrideH;
    config.thermalForcingFile = m_thermalForcingFile;
    config.thermalSunCorrection = m_thermalSunCorrection;
    config.thermalSunOcclusion = m_thermalSunOcclusion;
    config.thermalSkyOcclusion = m_thermalSkyOcclusion;
    config.thermalDumpElements = m_thermalDumpElements;
    config.thermalConvectionModel = thermalnames::convectionModelName(m_thermalConvectionModel);
    config.thermalConvectionWindA = m_thermalConvectionWindA;
    config.thermalConvectionWindB = m_thermalConvectionWindB;
    config.thermalConvectionFreeC = m_thermalConvectionFreeC;
    config.thermalConvectionReferenceHeightM = m_thermalConvectionReferenceHeightM;
    config.thermalConvectionStableDamping = m_thermalConvectionStableDamping;
    config.thermalLateralConduction = m_thermalLateralConduction;
    config.thermalSunMemoryLags = m_thermalSunMemoryLags;
    config.thermalSkyTemperatureK = m_thermalSkyTemperatureK;
    config.thermalParameterSensitivities = thermalnames::sensitivityNames(m_thermalParameterSensitivities);

    config.thermographyEnabled = m_sensorPanel->isThermographyEnabled();
    config.thermography = m_sensorPanel->getThermographyParams();

    // Node transforms and material edits, read from the scene the renderer is
    // running on. Only what changed since the document was opened: the model
    // file already places everything else, and repeating it would bury the two
    // lines that matter in a thousand that do not.
    //
    // Nodes and materials are matched by name in the file, so anything unnamed
    // cannot be written down -- an honest limit of the schema rather than
    // something to paper over with an index that the next export of the model
    // would invalidate.
    const quantiloom::Scene* scene = m_viewport->getScene();
    if (!scene) {
        return;
    }

    // [[duplicates]] and scene.removed_nodes are regenerated from the live
    // scene rather than carried forward: the scene already reflects what the
    // file said (its duplicates were created and its removals tombstoned at
    // load, and m_pastedNodes was re-seeded then), so one pass over the
    // current state covers the file's entries and this session's edits alike.
    config.duplicateConfigs.clear();
    config.removedNodes.clear();

    QList<int> pastedIndices = m_pastedNodes.keys();
    // Creation order, so a copy of a copy always cites a source the core has
    // already resolved when it reads the file top to bottom
    std::sort(pastedIndices.begin(), pastedIndices.end());
    for (const int index : pastedIndices) {
        if (index < 0 || static_cast<size_t>(index) >= scene->nodes.size()) {
            continue;
        }
        const auto& node = scene->nodes[static_cast<size_t>(index)];
        if (!node.active) {
            continue;  // pasted then deleted: simply not written
        }
        DuplicateConfig dup;
        dup.sourceName = m_pastedNodes.value(index);
        dup.name = QString::fromStdString(node.name);
        dup.transform = node.transform;
        config.duplicateConfigs.append(dup);
    }

    for (size_t i = 0; i < scene->nodes.size(); ++i) {
        const auto& node = scene->nodes[i];
        if (node.active || m_pastedNodes.contains(static_cast<int>(i))) {
            continue;
        }
        if (node.name.empty()) {
            qWarning() << "Node" << i
                       << "was deleted but has no name; the deletion cannot be saved";
            continue;
        }
        config.removedNodes.append(QString::fromStdString(node.name));
    }

    for (const int nodeIndex : m_editedNodes) {
        if (nodeIndex < 0 || static_cast<size_t>(nodeIndex) >= scene->nodes.size()) {
            continue;
        }
        // A pasted node's transform lives in its [[duplicates]] entry; a
        // second [[nodes]] block would restate it
        if (m_pastedNodes.contains(nodeIndex)) {
            continue;
        }
        const auto& node = scene->nodes[static_cast<size_t>(nodeIndex)];
        if (node.name.empty()) {
            continue;
        }

        NodeConfig nodeConfig;
        nodeConfig.name = QString::fromStdString(node.name);
        // The REST pose, not the transform. For a node the clock moves, the
        // transform is where it is at this instant -- which is not a thing a
        // document can record, because it would be wrong at every other tick.
        // The SDK solves the composition for it; a node with no trajectory
        // gets the same matrix either way.
        nodeConfig.transform = m_viewport->nodeRestTransform(nodeIndex);

        // Replace an entry the file already carried for this node rather than
        // adding a second one the core would apply in file order.
        auto existing = std::find_if(
            config.nodeConfigs.begin(), config.nodeConfigs.end(),
            [&nodeConfig](const NodeConfig& n) { return n.name == nodeConfig.name; });
        if (existing != config.nodeConfigs.end()) {
            *existing = nodeConfig;
        } else {
            config.nodeConfigs.append(nodeConfig);
        }
    }

    for (const int materialIndex : m_editedMaterials) {
        if (materialIndex < 0 ||
            static_cast<size_t>(materialIndex) >= scene->materials.size()) {
            continue;
        }
        const auto& material = scene->materials[static_cast<size_t>(materialIndex)];
        if (material.name.empty()) {
            continue;
        }
        const QString name = QString::fromStdString(material.name);

        auto existing = std::find_if(
            config.materialConfigs.begin(), config.materialConfigs.end(),
            [&name](const MaterialConfig& m) { return m.name == name; });
        MaterialConfig& matConfig = (existing != config.materialConfigs.end())
            ? *existing
            : *config.materialConfigs.insert(config.materialConfigs.end(), MaterialConfig{});

        matConfig.name = name;
        // QString::number rather than std::to_string: 'g' keeps significant
        // digits where six fixed decimals would not (dispersion is an Abbe
        // reciprocal), and it never emits the locale's decimal separator,
        // which TOML would reject.
        const auto optical = quantiloom::Config::Parse(
            ("ior = " + QString::number(material.ior, 'g', 9) +
             "\ndispersion = " + QString::number(material.dispersion, 'g', 9) +
             "\n").toStdString());
        if (optical) {
            matConfig.preserved = matConfig.preserved.MergedWith(*optical);
        }
        matConfig.hasPbr = true;
        matConfig.baseColor = glm::vec3(material.baseColorFactor);
        matConfig.metallic = material.metallicFactor;
        matConfig.roughness = material.roughnessFactor;
        matConfig.emissive = material.emissiveFactor;
        matConfig.irEmissivity = material.irEmissivityCurve.empty()
            ? 0.0f : material.irEmissivityCurve[0].second;
        matConfig.irTransmittance = material.irTransmittanceCurve.empty()
            ? 0.0f : material.irTransmittanceCurve[0].second;
        matConfig.irTemperature_K = material.irTemperature_K;

        // The temperature map, from the material for the same reason the
        // spectral binding is: the editor writes it onto the Material, and
        // this is the only path by which it reaches the config.
        matConfig.temperatureTexture =
            QString::fromStdString(material.temperatureTexturePath);
        matConfig.temperatureScale = material.temperatureScale;
        matConfig.temperatureOffset = material.temperatureOffset;
        matConfig.thermal =
            m_thermalProperties.value(documentKey(m_thermalProperties, name, m_modelNames));

        // The spectral binding, from the material rather than from whatever
        // the file said: assigning one in the library panel writes it onto the
        // Material, and this is the only path by which it reaches the config.
        // Written for every edited material, including back to empty -- an
        // unbinding has to survive a save as much as a binding does.
        matConfig.spectralMaterialType =
            QString::fromStdString(material.quantiloomMaterialType);
        matConfig.spectralMaterialRefs.clear();
        if (material.HasQuantiloomRef()) {
            matConfig.spectralMaterialRefs
                << QString::fromStdString(material.quantiloomMaterialRef);
            for (const auto& extra : material.quantiloomExtraRefs) {
                matConfig.spectralMaterialRefs << QString::fromStdString(extra);
            }
        }

        // The emission binding, from the material for the same reason. Note
        // that the emissive triple written above is the one the CORE derived
        // from this curve, not the one the author typed -- binding a spectrum
        // replaces it so that the RGB preview and the spectral bands describe
        // one lamp. Saving therefore records the derived colour, which is
        // correct: it is what the scene now is.
        matConfig.emissiveCurve =
            QString::fromStdString(material.emissiveCurveSource);
        // The level the editor chose, or the file's own when it was not touched
        // (matConfig already holds that one).
        if (const auto level =
                m_emissiveScales.constFind(documentKey(m_emissiveScales, name, m_modelNames));
            level != m_emissiveScales.constEnd()) {
            matConfig.emissiveScale = level.value();
        }
    }
}

// ============================================================================
// Editing Slots
// ============================================================================

void MainWindow::onViewportClicked(const QPointF& screenPos, Qt::KeyboardModifiers modifiers) {
    // Click-to-select via the SDK's ray query: the pick ray is the raygen
    // shader's own primary ray for the pixel, so what gets selected is what
    // is visibly under the cursor. Ctrl/Shift extend the selection,
    // Blender-style; a click on empty space clears it. Selection is not a
    // scene edit, so nothing here resets accumulation.
    const bool additive = modifiers.testFlag(Qt::ControlModifier) ||
                          modifiers.testFlag(Qt::ShiftModifier);

    const auto hit = m_viewport->pickScene(screenPos);
    if (hit && hit->hit) {
        const int nodeIndex = static_cast<int>(hit->nodeIndex);
        if (additive) {
            m_selectionManager->toggleSelection(nodeIndex);
        } else {
            m_selectionManager->select(nodeIndex);
        }
    } else if (hit && !additive) {
        // A real miss (the ray reached the sky), not a failed pick
        m_selectionManager->clearSelection();
    }

    // The same click also aims the thermal probe. One gesture rather than a
    // mode to enter, because the question it answers -- why is that surface
    // that temperature -- is asked while looking at the surface, and a probe
    // costs a replay from checkpoints rather than a solve.
    updateThermalProbe(hit ? std::optional<quantiloom::PickResult>(*hit) : std::nullopt);
}

void MainWindow::updateThermalProbe(const std::optional<quantiloom::PickResult>& hit) {
    if (!m_thermalEnabled) {
        m_thermalPanel->clearProbe(tr("The thermal solve is off."));
        return;
    }
    if (!hit || !hit->hit) {
        m_thermalPanel->clearProbe();
        return;
    }

    const auto element = m_viewport->thermalElementAt(*hit);
    if (!element.has_value()) {
        m_thermalPanel->clearProbe(QString::fromStdString(element.error()));
        return;
    }

    // The whole day rather than the hour on screen: what a probe is for is the
    // shape of the curve, and one point of it is what the viewport already
    // shows. Sampled every quarter hour, which is finer than any forcing file
    // this reads and cheap enough to redo on every click.
    const auto trajectory = m_viewport->elementTrajectory(element.value(), 0.0, 24.0, 97);
    if (!trajectory.has_value()) {
        m_thermalPanel->clearProbe(QString::fromStdString(trajectory.error()));
        return;
    }
    m_thermalPanel->setProbe(element.value(), trajectory.value());
}

void MainWindow::onSelectionChanged(const QSet<int>& selectedNodes) {
    if (selectedNodes.isEmpty()) {
        m_transformStartStates.clear();
        m_propertiesPanel->showEmptyState();
        return;
    }

    const auto* scene = m_viewport->getScene();
    if (selectedNodes.size() == 1) {
        const int nodeIndex = *selectedNodes.constBegin();

        QString nodeName = tr("Node %1").arg(nodeIndex);
        if (scene && nodeIndex >= 0 && static_cast<size_t>(nodeIndex) < scene->nodes.size()) {
            const auto& node = scene->nodes[static_cast<size_t>(nodeIndex)];
            if (node.meshIndex < scene->meshes.size()) {
                const auto& mesh = scene->meshes[node.meshIndex];
                if (!mesh.name.empty()) {
                    nodeName = QString::fromStdString(mesh.name);
                }
            }
        }

        showStatusMessage(tr("'%1' selected").arg(nodeName));

        if (scene && nodeIndex >= 0 && static_cast<size_t>(nodeIndex) < scene->nodes.size()) {
            const auto& node = scene->nodes[static_cast<size_t>(nodeIndex)];
            m_transformStartStates.clear();
            m_transformStartStates.push_back({nodeIndex, node.transform});

            // Selecting a node now fills the properties dock instead of
            // leaving the user to find the material tab by hand.
            // A mesh may carry several primitives with different materials;
            // the first one is what "edit this node's material" opens.
            int materialIndex = -1;
            if (node.meshIndex < scene->meshes.size()) {
                const auto& mesh = scene->meshes[node.meshIndex];
                if (!mesh.primitives.empty() &&
                    mesh.primitives.front().materialId < scene->materials.size()) {
                    materialIndex = static_cast<int>(mesh.primitives.front().materialId);
                }
            }
            m_propertiesPanel->showNode(nodeIndex, nodeName, node.transform, materialIndex);
        }
        return;
    }

    showStatusMessage(tr("%n object(s) selected", "", static_cast<int>(selectedNodes.size())));
    m_propertiesPanel->showMultipleSelection(selectedNodes.size());

    if (scene) {
        m_transformStartStates.clear();
        for (int nodeIndex : selectedNodes) {
            if (nodeIndex >= 0 && static_cast<size_t>(nodeIndex) < scene->nodes.size()) {
                m_transformStartStates.push_back({
                    nodeIndex,
                    scene->nodes[static_cast<size_t>(nodeIndex)].transform
                });
            }
        }
    }
}

void MainWindow::refreshSelectionPanels() {
    const auto* scene = m_viewport->getScene();
    if (!scene) {
        return;
    }
    const QSet<int>& selected = m_selectionManager->selectedNodes();
    if (selected.size() != 1) {
        return;  // multi-selection shows a count, nothing transform-shaped
    }
    const int nodeIndex = *selected.constBegin();
    if (nodeIndex >= 0 && static_cast<size_t>(nodeIndex) < scene->nodes.size()) {
        m_propertiesPanel->updateNodeTransform(
            scene->nodes[static_cast<size_t>(nodeIndex)].transform);
    }
}

void MainWindow::onGizmoDragStarted() {
    // Snapshot at PRESS time, not selection time: a transform typed into the
    // properties panel between selecting and dragging would otherwise be
    // silently reverted by the first gizmo move.
    const auto* scene = m_viewport->getScene();
    if (!scene) {
        return;
    }
    ++m_transformGestureId;
    m_transformStartStates.clear();
    for (int nodeIndex : m_selectionManager->selectedNodes()) {
        if (nodeIndex >= 0 && static_cast<size_t>(nodeIndex) < scene->nodes.size()) {
            m_transformStartStates.push_back({
                nodeIndex,
                scene->nodes[static_cast<size_t>(nodeIndex)].transform
            });
        }
    }
}

void MainWindow::onGizmoDragCancelled() {
    // Escape: put every node back exactly where the drag found it, keep no
    // record -- no undo entry, no edited-nodes registration, no signal to the
    // document. One full rebuild restores full trace quality.
    for (const auto& state : m_transformStartStates) {
        m_viewport->setNodeTransformInteractive(state.nodeIndex,
                                                    state.originalTransform);
        if (m_transformStartStates.size() == 1) {
            m_propertiesPanel->updateNodeTransform(state.originalTransform);
        }
    }
    m_viewport->finalizeInteractiveEdit();
}

void MainWindow::onGizmoTransformChanged(const glm::vec3& translation,
                                          const glm::quat& rotation,
                                          const glm::vec3& scale) {
    Q_UNUSED(translation);
    Q_UNUSED(rotation);
    Q_UNUSED(scale);

    const auto* scene = m_viewport->getScene();
    if (!scene || m_transformStartStates.empty()) {
        return;
    }

    // Apply every node, then refit the TLAS once for the whole batch: the
    // in-place refit is what keeps a drag at interactive framerates (the old
    // path did a full teardown-and-rebuild per node per mouse move).
    for (const auto& state : m_transformStartStates) {
        glm::mat4 newTransform = m_transformGizmo->applyDelta(state.originalTransform);
        m_viewport->setNodeTransformInteractive(state.nodeIndex, newTransform);
        if (m_transformStartStates.size() == 1) {
            m_propertiesPanel->updateNodeTransform(newTransform);
        }
    }
    m_viewport->refitAfterInteractiveEdit();

    setSceneModified(true);
}

void MainWindow::onGizmoTransformFinished() {
    const auto* scene = m_viewport->getScene();
    if (!scene || m_transformStartStates.empty()) {
        return;
    }

    if (m_transformStartStates.size() == 1) {
        const auto& state = m_transformStartStates[0];
        if (state.nodeIndex >= 0 && static_cast<size_t>(state.nodeIndex) < scene->nodes.size()) {
            glm::mat4 newTransform = scene->nodes[static_cast<size_t>(state.nodeIndex)].transform;
            if (newTransform != state.originalTransform) {
                auto cmd = std::make_unique<TransformNodeCommand>(
                    m_viewport, state.nodeIndex, state.originalTransform, newTransform);
                cmd->setMergeGesture(m_transformGestureId);
                m_undoStack->push(std::move(cmd));
                // The gizmo bypasses applyNodeTransform -- it applied the
                // moves live during the drag -- so the record of what changed
                // is kept here, or a dragged node would vanish from the saved
                // document while an identically typed-in one would not.
                m_editedNodes.insert(state.nodeIndex);
            }
        }
    } else {
        std::vector<MultiTransformCommand::NodeTransform> transforms;
        for (const auto& state : m_transformStartStates) {
            if (state.nodeIndex >= 0 && static_cast<size_t>(state.nodeIndex) < scene->nodes.size()) {
                glm::mat4 newTransform = scene->nodes[static_cast<size_t>(state.nodeIndex)].transform;
                if (newTransform != state.originalTransform) {
                    transforms.push_back({state.nodeIndex, state.originalTransform, newTransform});
                }
            }
        }
        if (!transforms.empty()) {
            auto cmd = std::make_unique<MultiTransformCommand>(m_viewport, transforms);
            cmd->setMergeGesture(m_transformGestureId);
            m_undoStack->push(std::move(cmd));
            for (const auto& moved : transforms) {
                m_editedNodes.insert(moved.nodeIndex);
            }
        }
    }

    // Only nodes with a name survive a save -- collectCurrentConfig writes
    // [[nodes]] entries matched by name -- so say so when an edit will not
    for (const auto& state : m_transformStartStates) {
        if (static_cast<size_t>(state.nodeIndex) < scene->nodes.size() &&
            scene->nodes[static_cast<size_t>(state.nodeIndex)].name.empty()) {
            qWarning() << "Node" << state.nodeIndex
                       << "has no name; its transform edit will not persist in the saved config";
        }
    }

    onSelectionChanged(m_selectionManager->selectedNodes());
}

void MainWindow::onUndoRedoChanged() {
    m_undoAction->setEnabled(m_undoStack->canUndo());
    m_redoAction->setEnabled(m_undoStack->canRedo());

    // The action description goes *into* the label rather than replacing it.
    // Overwriting the text with the stack's own description dropped the
    // mnemonic and pulled the wording into a different translation context.
    const QString undoWhat = m_undoStack->canUndo() ? m_undoStack->undoText() : QString();
    const QString redoWhat = m_undoStack->canRedo() ? m_undoStack->redoText() : QString();
    m_undoAction->setText(undoWhat.isEmpty() ? tr("&Undo") : tr("&Undo %1").arg(undoWhat));
    m_redoAction->setText(redoWhat.isEmpty() ? tr("&Redo") : tr("&Redo %1").arg(redoWhat));
}

void MainWindow::onViewportHovered(int x, int y) {
    if (x < 0 || y < 0) {
        resetHoverReadback();
        return;
    }

    const quantiloom::u64 previous = m_hoverReadback.requestId();
    m_hoverReadback.moveTo(x, y);
    if (m_hoverReadback.requestId() != previous) {
        // The previous label names its own coordinates, but it is no longer
        // the pixel under the cursor. Clear it while the latest request is in
        // flight rather than letting an old value look current.
        m_debugValueLabel->setText(tr("Hover the viewport to inspect"));
        m_debugVisualizationPanel->clearPixelReading();
    }
    if (m_hoverReadback.active() && !m_hoverReadTimer->isActive()) {
        m_hoverReadTimer->start();
    }
}

void MainWindow::processHoverReadback() {
    if (!m_hoverReadback.valid()) {
        m_hoverReadTimer->stop();
        return;
    }
    // Kept pending: whatever the renderer is doing ends in a reset, and that
    // invalidates the read.
    if (m_viewport->isRendererBusy()) {
        return;
    }

    const int x = m_hoverReadback.x();
    const int y = m_hoverReadback.y();
    auto failCurrent = [this, x, y] {
        m_hoverReadback.markFailed();
        if (m_viewport->getDebugMode() == quantiloom::DebugVisualizationMode::None) {
            m_debugValueLabel->setText(tr("Select a debug mode to inspect pixels"));
        } else {
            m_debugValueLabel->setText(tr("(%1,%2) read failed").arg(x).arg(y));
            m_debugVisualizationPanel->setPixelReadFailed(x, y);
        }
    };

    auto polled = m_viewport->pollPixelValue();
    if (!polled.has_value()) {
        failCurrent();
    } else if (polled.value().has_value()) {
        const auto& reading = *polled.value();
        if (m_hoverReadback.accepts(reading)) {
            m_hoverReadback.markComplete();
            const auto debugMode = m_viewport->getDebugMode();
            if (debugMode == quantiloom::DebugVisualizationMode::None) {
                double kelvin = 0.0;
                if (m_viewport->apparentTemperatureFromPixel(reading.value, kelvin)) {
                    m_debugValueLabel->setText(
                        tr("(%1,%2) %3 K").arg(x).arg(y).arg(kelvin, 0, 'f', 1));
                } else {
                    m_debugValueLabel->setText(
                        tr("Select a debug mode to inspect pixels"));
                }
            } else {
                const QString formatted = tr("%1 %2")
                    .arg(catalog::debugModeName(debugMode),
                         m_viewport->formatDebugValue(reading.value));
                m_debugValueLabel->setText(
                    tr("(%1,%2) %3").arg(x).arg(y).arg(formatted));
                m_debugVisualizationPanel->setPixelReading(x, y, formatted);
            }
        }
    }

    if (m_hoverReadback.needsSubmit()) {
        auto requested = m_viewport->requestPixelValue(
            static_cast<quantiloom::u32>(x), static_cast<quantiloom::u32>(y),
            m_hoverReadback.requestId());
        if (!requested.has_value()) {
            failCurrent();
        } else if (requested.value()) {
            m_hoverReadback.markSubmitted();
        }
        // false means the three SDK slots are busy. Keep the latest request
        // pending; the next tick polls completed slots before retrying it.
    }

    if (!m_hoverReadback.active()) {
        m_hoverReadTimer->stop();
    }
}

void MainWindow::resetHoverReadback() {
    m_hoverReadback.reset();
    if (m_hoverReadTimer) m_hoverReadTimer->stop();
    if (m_debugValueLabel) {
        m_debugValueLabel->setText(tr("Hover the viewport to inspect"));
    }
    if (m_debugVisualizationPanel) {
        m_debugVisualizationPanel->clearPixelReading();
    }
}
