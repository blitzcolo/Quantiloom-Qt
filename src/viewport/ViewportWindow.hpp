/**
 * @file ViewportWindow.hpp
 * @brief The native window the viewport renders into
 *
 * @author blitzcolo
 */

#pragma once

#include <QWindow>
#include <QString>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

#include <glm/glm.hpp>
#include <core/SpectralData.hpp>
#include <core/Types.hpp>
#include <postprocess/CameraPipeline.hpp>
#include <renderer/ExternalRenderContext.hpp>
#include <renderer/GroundParams.hpp>
#include <renderer/Pick.hpp>
#include <renderer/PixelReading.hpp>
#include <renderer/DisplayControl.hpp>
#include <renderer/PathControls.hpp>
#include <renderer/ThermalControl.hpp>
#include <renderer/TimelineControl.hpp>

#include "../editing/GizmoModel.hpp"
#include "ResolutionPolicy.hpp"

namespace quantiloom {
class Config;
class Scene;
struct Material;
struct LightingParams;
struct Image;
struct CameraHistoryStatus;
struct ThermographyParams;
struct ComplexRefractiveIndex;
struct AtmosphereNNConfig;
struct SolarLutSpec;
}

class QTimer;

class ViewportRenderer;
class SelectionManager;
class TransformGizmo;
class UndoStack;

/**
 * @class ViewportWindow
 * @brief The window that hosts Quantiloom rendering
 *
 * A plain QWindow with a Vulkan surface, embedded in the shell through
 * QWidget::createWindowContainer. It owns the input handling and the setters;
 * ViewportRenderer owns the device, the QRhi that presents and the SDK's
 * render context, all created on the first expose.
 */
class ViewportWindow : public QWindow {
    Q_OBJECT

public:
    explicit ViewportWindow(QWindow* parent = nullptr);
    ~ViewportWindow() override;

    /**
     * @brief Load a scene from file
     * @param filePath Path to glTF or TOML scene file
     */
    void loadScene(const QString& filePath);

    /**
     * @brief Open a scene configuration, applied by the SDK
     *
     * Queued like any other setting when there is no render context yet.
     *
     * @param config  Parsed configuration
     * @param baseDir Directory its relative paths resolve against
     */
    void applyConfig(std::shared_ptr<const quantiloom::Config> config,
                     const QString& baseDir);

    /**
     * @brief Replay the settings queued before the render context existed
     *
     * Called by the renderer once its ExternalRenderContext is up. It cannot
     * be done when the renderer object is constructed: the renderer is created
     * before its device and context, so at that point anything needing one --
     * the environment map above all -- would fail all over again.
     */
    void applyDeferredSettings();

    /**
     * @brief Whether the renderer exists yet
     *
     * It is built on first exposure, so there is a window in which this class
     * exists and the renderer does not. Settings applied during it
     * are queued, not lost -- see withRenderer().
     */
    [[nodiscard]] bool hasRenderer() const { return m_renderer != nullptr; }

    /**
     * @brief Whether the SDK is busy on a worker thread right now
     *
     * A scene opening, a mode switch building its pipeline, a thermal solve:
     * the shell keeps its event loop turning through them, and anything it
     * would have the renderer do from a timer or a tool call waits until this
     * is false again.
     */
    [[nodiscard]] bool isRendererBusy() const;

    /**
     * @brief Reset camera to default position
     */
    void resetCamera();

    /**
     * @brief Set camera from config parameters
     *
     * @p viewUpHint is camera.view_up, the up to show when the view runs along
     * @p up; zero leaves it to the SDK's fallback.
     */
    void setCamera(const glm::vec3& position, const glm::vec3& lookAt,
                   const glm::vec3& up, float fovY,
                   const glm::vec3& viewUpHint = glm::vec3(0.0f));

    /**
     * @brief The film's up as the frame on screen has it (camera.view_up)
     */
    [[nodiscard]] glm::vec3 viewUp() const;

    /**
     * @brief Read the current camera pose
     */
    void getCameraState(glm::vec3& position, glm::vec3& target,
                        glm::vec3& up, float& fovY) const;

    /**
     * @brief Set the vertical field of view in degrees
     */
    void setCameraFovY(float fovY);

    /**
     * @brief Look at the current target from a given direction (view presets)
     */
    void setViewDirection(const glm::vec3& direction);

    /**
     * @brief Set render samples per pixel
     */
    void setSPP(uint32_t spp);

    /**
     * @brief Set the path tracer sampling seed (0 = nondeterministic)
     */
    void setSamplingSeed(uint32_t seed);

    /**
     * @brief Set spectral wavelength for mono-band mode
     */
    void setWavelength(float wavelength_nm);

    /**
     * @brief Set spectral rendering mode
     */
    void setSpectralMode(quantiloom::SpectralMode mode);

    /**
     * @brief Set debug visualization mode
     */
    void setDebugMode(quantiloom::DebugVisualizationMode mode);
    void setDebugParameter(quantiloom::u32 value);

    /**
     * @brief Update lighting parameters
     */
    void setLightingParams(const quantiloom::LightingParams& params);

    /**
     * @brief The virtual ground below the horizon, and the sky's directional model
     */
    void setGround(const quantiloom::GroundParams& ground);
    void setSkyDistribution(quantiloom::SkyDistribution distribution, float turbidity);
    /// The Prague sky model's dataset and inputs, read while the distribution
    /// is SkyDistribution::Prague (see the SDK's renderer/SkyDistribution.hpp).
    void setPragueSky(const quantiloom::PragueSkyParams& params);
    /// The five [renderer] path-estimation keys; restarts the accumulation.
    void setPathControls(const quantiloom::PathControls& controls);

    /**
     * @brief Update material at specified index
     */
    void updateMaterial(int index, const quantiloom::Material& material);

    /**
     * @brief Add complex refractive index data for physical Fresnel
     * @param cri CPU-side complex refractive index (n,k curves)
     * @return Index into CRI buffer, or -1 on failure
     */
    int addComplexRefractiveIndex(const quantiloom::ComplexRefractiveIndex& cri);
    int addSpectralCurve(const quantiloom::SpectralCurve& curve);
    /// Unmix a material's base colour into endmember weights and upload the
    /// result; see ExternalRenderContext::BuildEndmemberWeightTexture. Returns
    /// the texture index, or a message explaining what the material was
    /// missing -- most often base-colour pixels that were released on upload.
    [[nodiscard]] quantiloom::Result<int, std::string> buildEndmemberWeightTexture(
        uint32_t materialIndex, const std::vector<glm::vec3>& endmemberColors);
    /// Bind (or, with an empty source, clear) the spectrum a material emits;
    /// see ExternalRenderContext::SetMaterialEmissionSpectrum. Returns warnings
    /// worth showing -- most often that the lamp does not cover the band on
    /// screen and will therefore be dark -- or an error if nothing was bound.
    /// @p scale is the SDK's token, "match_luminance" or "absolute".
    /// Write the thermal solve at the hour on screen, one row per element; see
    /// ExternalRenderContext::DumpThermalElements. An empty path takes the one
    /// the document's `[thermal] dump_elements` set. Returns the file written.
    [[nodiscard]] quantiloom::Result<std::string, std::string> dumpThermalElements(
        const QString& pathOrEmpty);
    [[nodiscard]] quantiloom::Result<std::vector<std::string>, std::string>
    setMaterialEmissionSpectrum(uint32_t materialIndex, const std::string& sourceOrEmpty,
                                const std::string& scale, const QString& baseDir);
    /// See ViewportRenderer::setSolarLutFromSpec.
    [[nodiscard]] std::optional<QString> setSolarLutFromSpec(
        const quantiloom::SolarLutSpec& spec, const QString& baseDir);
    /// See ViewportRenderer::clearSolarLut.
    void clearSolarLut();

    void setSolarSpectralLUT(const quantiloom::SpectralCurve& sun,
                             const quantiloom::SpectralCurve& sky);

    /**
     * @brief Reset render accumulation
     */
    void resetAccumulation();

    /// See ViewportRenderer::frameBounds.
    void frameBounds(const glm::vec3& min, const glm::vec3& max);

    /// See ViewportRenderer::setSceneScale.
    void setSceneScale(float contentRadius, float extentRadius);

    /// See ViewportRenderer::setCameraProjection.
    void setCameraProjection(bool orthographic, float orthoHeight);
    [[nodiscard]] bool cameraIsOrthographic() const;
    [[nodiscard]] float cameraOrthoHeight() const;

    /**
     * @brief Draw one more frame because the overlay changed
     *
     * The grid, the gizmo and the selection box are rebuilt inside
     * renderFrame(), so they only appear when a frame is drawn. Everything
     * that changes the *scene* resets accumulation, which asks for one; the
     * things that change only what is composited on top -- selecting an
     * object, hovering a handle, switching gizmo mode, toggling the grid --
     * do not, and used to rely on the render loop running continuously.
     *
     * It stopped running continuously when auto-stop at the target sample
     * count arrived: past the target the loop idles, so a selection made after
     * a render finished stayed invisible until the camera moved. Anything that
     * mutates overlay-only state calls this.
     */
    void requestOverlayRedraw();

    /// Colour of the wireframe box drawn around the selection. Linear RGBA --
    /// the overlay writes into an sRGB target that encodes on write. Driven
    /// from the theme's accent, so it changes with the theme like everything
    /// else the shell draws.
    void setSelectionBoxColor(const glm::vec4& color);

    uint32_t currentSampleCount() const;

    /// The SDK's own frame timing, which measures the trace rather than this
    /// thread's command recording.
    [[nodiscard]] float lastGpuFrameTimeMs() const;

    /**
     * @brief Target sample count the accumulation is working towards
     */
    uint32_t targetSPP() const;

    /**
     * @brief The sampling seed the renderer is running on
     */
    uint32_t samplingSeed() const;

    /**
     * @brief What the renderer is running on, for populating the panels
     *
     * After a config is opened these are what the SDK resolved from the file,
     * not what this repo read from it. Default-constructed values when there is
     * no renderer yet.
     */
    quantiloom::LightingParams lightingParams() const;
    quantiloom::GroundParams ground() const;
    quantiloom::SkyDistribution skyDistribution() const;
    float skyTurbidity() const;
    quantiloom::PragueSkyParams pragueSky() const;
    quantiloom::PathControls pathControls() const;
    [[nodiscard]] quantiloom::DisplayMappingParams displayMapping() const;
    quantiloom::SpectralMode spectralMode() const;
    float wavelength() const;
    quantiloom::AtmosphereNNConfig atmosphericConfig() const;
    /// The energy balance's sky under the context's NN atmosphere, from the
    /// SDK; empty when there is no network (ViewportRenderer).
    [[nodiscard]] std::optional<double> nnBalanceSkyTemperatureK() const;
    /// The sensor state currently in effect, for callers that need the value
    /// a change is replacing (the undo history does).
    [[nodiscard]] bool sensorEnabled() const;
    /// The versioned physical camera currently in effect.
    [[nodiscard]] const quantiloom::camera::CameraConfig& cameraConfig() const;
    quantiloom::DebugVisualizationMode debugMode() const;

    /**
     * @brief Suspend or resume progressive accumulation (Render ▸ Stop/Start)
     */
    void setRenderPaused(bool paused);
    [[nodiscard]] bool isRenderPaused() const;

    /**
     * @brief Get current scene (may be null)
     */
    const quantiloom::Scene* getScene() const;

    /**
     * @brief Read debug pixel value at position
     * @param x X coordinate
     * @param y Y coordinate
     * @param outValue Output pixel value
     * @return true if read succeeded
     */
    bool readDebugPixel(int x, int y, glm::vec4& outValue);
    [[nodiscard]] quantiloom::Result<bool, quantiloom::String> requestPixelValue(
        quantiloom::u32 x, quantiloom::u32 y, quantiloom::u64 requestId);
    [[nodiscard]] quantiloom::Result<quantiloom::Optional<quantiloom::PixelReading>,
                                     quantiloom::String> pollPixelValue();

    /// The temperature a thermal camera would report for this pixel, from the
    /// accumulated radiance. False in any mode with no band to invert.
    bool apparentTemperatureFromPixel(const glm::vec4& pixel, double& outKelvin) const;

    /**
     * @brief Format debug value based on current debug mode
     * @param pixel Raw pixel value
     * @return Formatted string
     */
    QString formatDebugValue(const glm::vec4& pixel) const;

    /**
     * @brief Get current debug visualization mode
     */
    quantiloom::DebugVisualizationMode getDebugMode() const;

    /**
     * @brief Capture current frame as Image
     */
    std::unique_ptr<quantiloom::Image> captureScreenshot();

    /**
     * @brief Capture display image (with CLAHE applied if enabled)
     *
     * Returns the image as shown on screen. If CLAHE is enabled,
     * the returned image has CLAHE processing applied.
     */
    std::unique_ptr<quantiloom::Image> captureDisplayImage();

    // ========================================================================
    // Atmospheric Configuration
    // ========================================================================

    /**
     * @brief Set atmosphere configuration by preset name
     * @param preset NN preset name: "clear", "turbulent_clear", "urban_haze",
     *               "fog", "light_rain", "heavy_rain", "snow", "haze",
     *               "disabled" (legacy analytic names are mapped)
     */

    /**
     * @brief Set full NN atmosphere configuration
     * @param config Weather / geometry configuration
     */
    void setAtmosphericConfig(const quantiloom::AtmosphereNNConfig& config);

    // ========================================================================
    // Environment Map (IBL)
    // ========================================================================

    /**
     * @brief Load HDR environment map for IBL
     * @param hdrPath Path to equirectangular HDR image (.exr, .hdr)
     * @return true if loading succeeded
     */
    bool loadEnvironmentMap(const QString& hdrPath);

    // ========================================================================
    // Sensor Simulation
    // ========================================================================

    /**
     * @brief Enable or disable sensor simulation
     * @param enabled true to enable sensor post-processing
     */
    void setSensorEnabled(bool enabled);

    // ========================================================================
    // Physical camera
    // ========================================================================

    /// Apply a whole versioned camera configuration (re-measurement tier).
    quantiloom::Result<void, quantiloom::String> setCameraConfig(
        const quantiloom::camera::CameraConfig& config);
    /// Display-only camera changes: reprocess the display over the last
    /// acquisition without advancing its history.
    quantiloom::Result<void, quantiloom::String> reprocessCameraDisplay(
        const quantiloom::camera::CameraConfig& config);
    [[nodiscard]] quantiloom::CameraHistoryStatus cameraHistoryStatus() const;
    /// Commit one explicit acquisition at @p timeSeconds and read back the
    /// enabled device products. Used by the export menu.
    quantiloom::Result<quantiloom::camera::CameraOutput, quantiloom::String>
    captureCameraProducts(double timeSeconds);

    /// What the camera is told about the surface, for the readout above.
    /// Display-side: no accumulation reset.
    void setThermographyParams(const quantiloom::ThermographyParams& params);

    // ========================================================================
    // Thermal Solve
    // ========================================================================

    void setThermalSolveParams(const quantiloom::ThermalSolveParams& params);
    void setThermalMaterial(const QString& name, const quantiloom::ThermalMaterialParams& params);
    void clearThermalMaterials();
    void setThermalSolveEnabled(bool enabled);
    void setThermalTime(double time_h);
    [[nodiscard]] quantiloom::ThermalSolveStatus thermalSolveStatus() const;
    /// What the SDK derived for a material's short-wave absorptivity from its
    /// measured reflectance, or nothing when there was nothing to derive from.
    [[nodiscard]] std::optional<float> derivedShortwaveAbsorptivity(const QString& material) const;

    // ========================================================================
    // Timeline
    // ========================================================================

    void setTimelineTime(double time_s);
    [[nodiscard]] quantiloom::TimelineInfo timelineInfo() const;
    void setTimelineThermalMapping(double hourAtStart_h, double scale);
    [[nodiscard]] glm::mat4 nodeRestTransform(int nodeIndex) const;
    [[nodiscard]] quantiloom::Result<quantiloom::u32, quantiloom::String> thermalElementAt(
        const quantiloom::PickResult& pick) const;
    [[nodiscard]] quantiloom::Result<quantiloom::ThermalElementTrajectory, quantiloom::String>
    elementTrajectory(quantiloom::u32 element, double fromHour, double toHour,
                      quantiloom::u32 samples);
    [[nodiscard]] quantiloom::Result<void, quantiloom::String> setThermalWhatIf(
        quantiloom::ThermalSensitivityParameter parameter, double step);

    // ========================================================================
    // Display Mapping
    // ========================================================================

    /**
     * @brief Set the tone operator and palette the viewport is displayed with
     * @param params see DisplayControl.hpp -- a contrast stage and a colour
     *               stage, which compose independently
     */
    void setDisplayMapping(const quantiloom::DisplayMappingParams& params);

    // ========================================================================
    // Viewport Overlay
    // ========================================================================

    /**
     * @brief Show or hide the ground grid overlay
     *
     * Display-only: does not touch accumulation (see the renderer's setter).
     * Queued through withRenderer() like every setter, so a toggle restored
     * from settings before the renderer exists is not lost.
     */
    void setGridVisible(bool visible);

    /**
     * @brief Show or hide the sun disk overlay
     *
     * Display-only and queued like setGridVisible().
     */
    void setSunDiskVisible(bool visible);

    [[nodiscard]] bool isGridVisible() const;

    /**
     * @brief Trace at a reduced extent while the user is moving the view
     *
     * Queued through withRenderer() like every setter here, so a value
     * restored from settings before the renderer exists is not lost.
     */
    void setMotionAdaptiveResolution(bool enabled);
    [[nodiscard]] bool motionAdaptiveResolution() const;

    /// What the SDK is tracing at right now, and at what extent. 1.0 and the
    /// swapchain extent unless a gesture is in progress.
    [[nodiscard]] float currentRenderScale() const;
    [[nodiscard]] QSize currentRenderSize() const;

    /// Force a render scale, ignoring the motion state. The MCP test hook --
    /// no tool call can hold a drag open. The next gesture overwrites it.
    void overrideRenderScale(float scale);

    /**
     * @brief What the render extent follows: a fixed size or the viewport's
     *
     * Queued through withRenderer() like every setter here. A change of
     * extent restarts the accumulation; a view resize in Fixed mode never
     * does. The getter returns what was last set, renderer or not.
     */
    void setResolutionPolicy(const viewport::ResolutionPolicy& policy);
    [[nodiscard]] const viewport::ResolutionPolicy& resolutionPolicy() const {
        return m_resolutionPolicy;
    }

    /// Fitted whole to the view (on) or one render pixel per device pixel,
    /// scrolled when larger than the view (off). Presentation only: never
    /// restarts the accumulation.
    void setFitToView(bool fit);
    [[nodiscard]] bool fitToView() const { return m_fitToView; }

    /// Where a 1:1 render larger than the view is scrolled to, in device
    /// pixels from its top left. Presentation only.
    void setScrollOffset(const QPoint& offset);

    /// The shown size, view size, scroll and zoom, in device pixels; empty
    /// before the first frame.
    [[nodiscard]] viewport::Presentation presentation() const;

    // ========================================================================
    // Scene Editing
    // ========================================================================

    /**
     * @brief Set editing components (owned by MainWindow)
     */
    void setEditingComponents(SelectionManager* selection,
                               TransformGizmo* gizmo,
                               UndoStack* undoStack);

    /**
     * @brief Set node transform (full-quality: rebuild + reset accumulation)
     */
    void setNodeTransform(int nodeIndex, const glm::mat4& transform);

    /**
     * @brief Interactive-drag variants of setNodeTransform
     *
     * During a drag: setNodeTransformInteractive() per moved node (transform
     * only), then one refitAfterInteractiveEdit() per mouse move (in-place
     * TLAS refit + accumulation reset). On release or cancel:
     * finalizeInteractiveEdit() for one full-quality rebuild.
     */
    void setNodeTransformInteractive(int nodeIndex, const glm::mat4& transform);
    void refitAfterInteractiveEdit();
    void finalizeInteractiveEdit();

    /**
     * @brief Topology edits: paste, delete, and their undo
     *
     * duplicateNode() is the shallow copy behind copy-paste (shared mesh and
     * materials, own transform); removeNode() tombstones so indices held by
     * the selection and the undo stack never shift; restoreNode() is remove's
     * exact undo. None of the three rebuilds by itself -- batch the edits,
     * then call rebuildSceneTopology() once (full rebuild + accumulation
     * reset; a refit cannot represent an instance-count change).
     *
     * @return duplicateNode: the new node's index, or -1 on failure
     */
    int duplicateNode(int sourceIndex, const QString& newName);
    bool removeNode(int nodeIndex);
    bool restoreNode(int nodeIndex);
    void rebuildSceneTopology();

    /**
     * @brief What is under this device-pixel position, via the SDK's ray query
     *
     * The pick ray is the raygen shader's own primary ray for the pixel, so
     * the answer agrees with the frame on screen. Returns std::nullopt when
     * no scene is loaded or the pick could not run (the error is logged).
     *
     * Synchronous: the SDK submits the ray query and waits for the result on
     * the calling (UI) thread. That is affordable because the only caller is a
     * viewport click -- one per user gesture -- and no MCP tool picks (ql_select
     * takes a node index). A new caller that can fire repeatedly has to
     * rate-limit itself.
     */
    [[nodiscard]] std::optional<quantiloom::PickResult> pickScene(const QPointF& devicePos);

    /**
     * @brief This frame's gizmo triangles, or false when no gizmo is shown
     *
     * Called by the renderer every frame. The frame (origin, axes, screen-
     * constant scale) is the same one the hover and grab hit-tests use, so
     * what is drawn is exactly what is grabbable.
     */
    bool buildGizmoDrawList(const viewport::CameraMatrices& camera,
                            std::vector<editing::GizmoVertex>& out);

    /**
     * @brief One-shot what-you-see PNG of the composited viewport
     *
     * The rendered frame with grid and gizmo overlays -- the SDK-side
     * captures cannot show those -- at the extent it is rendered at, which
     * while a resize is held is not the viewport's. Saved asynchronously a
     * few frames later.
     */
    void requestCompositedCapture(const QString& path);

    /**
     * @brief Get camera info for gizmo
     */
    void getCameraInfo(glm::vec3& position, glm::vec3& forward,
                       glm::vec3& right, glm::vec3& up) const;

    /**
     * @brief Check if in edit mode (vs camera mode)
     */
    [[nodiscard]] bool isEditMode() const { return m_editMode; }

    /**
     * @brief Set edit mode
     */
    void setEditMode(bool edit);

    /**
     * @brief Enable or disable the scene-editing tools (gizmo, transforms)
     *
     * Off outside the Layout workspace: the gizmo neither draws nor grabs,
     * hover does nothing, and a drag in flight is aborted like Escape.
     * Viewport click-to-select stays active -- picking an object to inspect
     * it is not a scene edit.
     */
    void setEditingToolsEnabled(bool enabled);
    [[nodiscard]] bool editingToolsEnabled() const { return m_editingToolsEnabled; }

signals:
    /**
     * @brief Emitted after each frame is rendered
     * @param frameTimeMs Frame render time in milliseconds
     * @param sampleCount Current accumulated sample count
     */
    void frameRendered(float frameTimeMs, uint32_t sampleCount);

    /**
     * @brief Emitted when scene loading completes or fails
     * @param success True if loading succeeded
     * @param message Status message or error description
     */
    void sceneLoaded(bool success, const QString& message);

    /// The render context could not be created, so nothing will ever draw.
    /// Distinct from sceneLoaded(false, ...): that one means this file did not
    /// open, this one means the renderer never started. Without it the failure
    /// was a qCritical line and a black viewport.
    void renderContextFailed(const QString& message);

    /// Recording a frame failed and the SDK stopped rendering the scene; the
    /// reason is in the log. It renders again once a scene is loaded.
    void renderingStopped();

    /**
     * @brief Emitted when user clicks in viewport (for selection picking)
     * @param screenPos Screen position of click
     */
    void viewportClicked(const QPointF& screenPos, Qt::KeyboardModifiers modifiers);

    /**
     * @brief Emitted when edit mode changes
     */
    void editModeChanged(bool editMode);

    /**
     * @brief Emitted whenever the camera pose changes, from any source
     */
    void cameraChanged();

    /**
     * @brief The render extent, the view size or how the render is shown changed
     *
     * Emitted from inside the frame loop and the swapchain rebuild, so
     * connect it queued; the shell reads presentation() and the true extent
     * and updates its scrollbars and readout.
     */
    void presentationChanged();

    /**
     * @brief A renderer operation on its worker thread has outlasted a moment
     *
     * A scene opening, first-run shader compilation, a pipeline variant, a
     * thermal solve. The event loop keeps turning meanwhile, and the shell
     * shows the busy card until longOperationFinished(). Operations that end
     * sooner emit neither. Reported rather than handled here: the renderer
     * has no business owning a window.
     */
    void longOperationStarted(const QString& description);
    void longOperationFinished();

    /// A thermal solve over a moving scene is measuring geometry epoch
    /// @p epoch of @p count. Emitted synchronously from inside the SDK call
    /// that triggered the build (a config applied, a gizmo drag finished, the
    /// first hour asked for after either), on the GUI thread, once per epoch.
    /// Nothing else on screen changes while it runs, so a listener that wants
    /// to be seen has to repaint rather than wait for the event loop.
    void thermalEpochBuilding(int epoch, int count);

    /**
     * @brief Emitted when the mouse moves over the viewport
     * @param x X coordinate in **device** pixels
     * @param y Y coordinate in **device** pixels
     *
     * Device, not logical, pixels: the framebuffer these index into is
     * allocated at the swapchain's physical size. The two agree only at 100%
     * scaling, and the reading used to drift further off the cursor the
     * further right and down it went on any scaled display.
     */
    void mouseHovered(int x, int y);
    void mouseHoverLeft();
    /// Every accumulation generation change invalidates pending and displayed
    /// async pixel readings, whichever setting caused it.
    void pixelReadbackInvalidated();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    /// Hover, and the frame gate: see the definition.
    bool event(QEvent* event) override;
    void exposeEvent(QExposeEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    friend class ViewportRenderer;

    /**
     * @brief Convert a Qt pointer position to a pixel of the rendered image
     *
     * The single crossing point between interface coordinates and renderer
     * coordinates. Everything that hands a pointer position to the render
     * side -- debug pixel readout, picking, gizmo dragging -- goes through
     * here, so a fractional scale factor cannot desynchronise one of them
     * while the others stay correct. Device pixels, then the renderer's
     * targetExtent(): the same pixels unless a resize is being held and the
     * render is shown fitted into a viewport of another size.
     */
    [[nodiscard]] QPointF toTargetPixels(const QPointF& logical) const;

    /// mouseHovered() for a toTargetPixels() position on the image, and
    /// mouseHoverLeft() for one off it.
    void reportHover(const QPointF& pixel);

    /**
     * @brief Try to grab a gizmo handle at a device-pixel position
     *
     * Returns true and sets up the drag when a handle is under the cursor;
     * false lets the click fall through to selection. The handle set arrives
     * with the drawn gizmo -- until then this is always false.
     */
    bool beginGizmoDragAt(const QPointF& devicePos);

    /// Whether a gizmo is currently on screen (edit mode, selection, scene)
    [[nodiscard]] bool gizmoOnScreen() const;

    /// The gizmo's placement for the current camera: selection center,
    /// world/local axes, screen-constant scale
    [[nodiscard]] editing::GizmoFrame currentGizmoFrame(
        const viewport::CameraMatrices& camera) const;

    /**
     * @brief Apply a setting now, or record it until the renderer exists
     *
     * The renderer is created on first exposure. Every setter here
     * used to be `if (m_renderer) ...`, which meant that a configuration
     * applied before that moment was silently discarded -- the first scene
     * opened after launch rendered with default lighting, no sensor model and
     * no environment map, and only the second one looked right. The same hole
     * swallowed settings across a minimize, which the pending scene path was
     * already working around on its own.
     *
     * Recorded calls are replayed in order, from the event loop, once the
     * render context exists (applyDeferredSettings()). Every setter
     * is idempotent, so replaying a value that was later overwritten is
     * harmless.
     */
    void withRenderer(std::function<void(ViewportRenderer&)> call);

    /**
     * @brief Report that the user is moving the view or an object right now
     *
     * Called on every event that starts, continues or ends a camera or gizmo
     * gesture. It puts the renderer into its motion state -- where it traces
     * at a reduced extent -- and restarts a 250 ms decay timer.
     *
     * The decay is not a nicety. The wheel has no release event, so a zoom is
     * a burst of presses with no end, and the only way to know a burst is over
     * is that no further one arrived. Every other gesture goes through the
     * timer too, so that a click-drag-click sequence does not flap the render
     * extent -- and each flap costs a device wait and the accumulation.
     *
     * Deliberately not driven from renderFrame(): the render loop stops
     * when the accumulation reaches its target, which is often the moment the
     * user stopped moving, so a check there would never run.
     */
    void noteViewportMotion();

    /// Whether a button or a fly key is still down, in which case the gesture
    /// is not over however quiet it has been.
    [[nodiscard]] bool viewportMotionHeld() const;

    std::unique_ptr<ViewportRenderer> m_renderer;
    viewport::ResolutionPolicy m_resolutionPolicy;
    bool m_fitToView = true;
    std::vector<std::function<void(ViewportRenderer&)>> m_deferredCalls;
    /// applyDeferredSettings() has posted the replay and it has not run yet.
    /// Calls made meanwhile join the queue, so they keep their order.
    bool m_deferredReplayQueued = false;
    /// Set by the renderer while its context is out on a worker thread: no
    /// frame may be started and the swapchain may not be rebuilt, because
    /// either would use the queue the worker is submitting to.
    bool m_framesHeld = false;

    // Camera control state
    bool m_mousePressed = false;

    /**
     * @brief Previous pointer position of a camera drag, in *logical* pixels
     *
     * Deliberately not `toTargetPixels()`d, unlike every other position that
     * crosses into the render side. Those are positions -- a debug readout or a
     * gizmo pick has to name one framebuffer pixel, so it must carry the scale
     * factor. A camera drag consumes only the *difference* between two
     * positions, which names no pixel; scaling it just makes the same hand
     * movement orbit further on a higher-DPI display. At the 175% this was
     * found on, orbit ran at 0.5 deg per pixel of real mouse travel.
     */
    QPointF m_lastMousePos;
    bool m_keyW = false;
    bool m_keyA = false;
    bool m_keyS = false;
    bool m_keyD = false;
    bool m_keyQ = false;
    bool m_keyE = false;
    bool m_shiftHeld = false;

    /// Single-shot, restarted by every motion event; see noteViewportMotion().
    /// Created lazily because this window outlives no event loop of its own.
    QTimer* m_motionDecayTimer = nullptr;
    bool m_motionActive = false;

    // Editing components (owned by MainWindow)
    SelectionManager* m_selection = nullptr;
    TransformGizmo* m_gizmo = nullptr;
    UndoStack* m_undoStack = nullptr;

    // Edit mode state
    bool m_editMode = true;  // Default to edit mode
    bool m_editingToolsEnabled = true;  // false outside the Layout workspace
    bool m_transformDragging = false;
    QPointF m_transformDragStart;

    // Gizmo interaction state, fed to the overlay for highlight colors
    editing::GizmoHandle m_hoveredHandle = editing::GizmoHandle::None;
    /// Linear RGBA; the shell overwrites it from the theme accent.
    glm::vec4 m_selectionBoxColor{0.29f, 0.56f, 0.85f, 0.85f};
    editing::GizmoHandle m_activeHandle = editing::GizmoHandle::None;
};
