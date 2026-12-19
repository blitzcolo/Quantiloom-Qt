/**
 * @file ViewportRenderer.hpp
 * @brief The viewport's device, QRhi presentation and SDK render context
 *
 * @author blitzcolo
 */

#pragma once

#include <QCoreApplication>
#include <QString>
#include <QPointF>
#include <QRect>
#include <QSize>
#include <QFuture>
#include <functional>
#include <memory>
#include <chrono>
#include <optional>
#include <thread>
#include <utility>
#include <vector>

#include <glm/glm.hpp>
#include <core/SpectralData.hpp>
#include <core/Types.hpp>
#include <renderer/LightingParams.hpp>
#include <renderer/GroundParams.hpp>
#include <atmos/AtmosphereNNConfig.hpp>
#include <postprocess/CameraPipeline.hpp>
#include <postprocess/Thermography.hpp>
#include <renderer/PathControls.hpp>
#include <renderer/ThermalControl.hpp>
#include <renderer/TimelineControl.hpp>
// For SolarLutSpec, held by value in an optional below (optional forbids an
// incomplete type, unlike the unique_ptr<ExternalRenderContext> beside it).
#include <renderer/ExternalRenderContext.hpp>

#include "GpuBackend.hpp"
#include "OverlayRenderer.hpp"
#include "ResolutionPolicy.hpp"
#include "SdkFrame.hpp"
#include "ViewportSampleBatchScheduler.hpp"

namespace quantiloom {
struct ComplexRefractiveIndex;
}

class ViewportWindow;
class QRhi;
class QRhiRenderBuffer;
class QRhiRenderPassDescriptor;
class QRhiSwapChain;
class QRhiTexture;
class QRhiTextureRenderTarget;

namespace quantiloom {
class Config;
class ExternalRenderContext;
class Scene;
struct Material;
struct Image;
struct ConfigApplyReport;
}

/**
 * @class ViewportRenderer
 * @brief The viewport's GPU side: device, QRhi, frame loop and render context
 *
 * Creates the Vulkan device the SDK needs (GpuDevice), imports it into an
 * application-owned QRhi that presents into the window through a
 * QRhiSwapChain, and drives libQuantiloom's ExternalRenderContext on it. Each
 * frame the SDK writes a frame texture (SdkFrameBridge), the overlay pass
 * draws the grid and the gizmo onto it, and the composite pass fits it into
 * the swapchain image (OverlayRenderer).
 */
class ViewportRenderer {
    // Not a QObject, but it still produces a few user-visible strings; this
    // gives them a translation context lupdate can see.
    Q_DECLARE_TR_FUNCTIONS(ViewportRenderer)

public:
    explicit ViewportRenderer(ViewportWindow* window);
    ~ViewportRenderer();

    ViewportRenderer(const ViewportRenderer&) = delete;
    ViewportRenderer& operator=(const ViewportRenderer&) = delete;

    /// First exposure: the device, the QRhi on it, the swapchain and the
    /// render context, then the replay of everything queued before them.
    /// Reports a failure through renderContextFailed().
    void initialize();

    /// One frame, from the window's UpdateRequest. Never called while a
    /// context job holds the queue (the window swallows the request).
    void renderFrame();

    /// The window was resized or exposed again. Only marks the swapchain:
    /// rebuilding it waits for the device to go idle, which must not happen
    /// while a context job is submitting, so renderFrame() does it.
    void surfaceChanged();

    /// The native surface is about to go. The swapchain goes with it; the
    /// device, the QRhi, the context and the accumulation stay, and the
    /// swapchain is rebuilt on the next expose.
    void releaseSwapchain();

    // Scene management
    /// @param adoptSceneCamera Take the camera the scene file carries. True for
    ///        a user-initiated open; false when replaying the path to rebuild a
    ///        destroyed context, where the camera the user has since flown to is
    ///        the one that should survive.
    void loadScene(const QString& filePath, bool adoptSceneCamera = true);

    /// Open a scene configuration: the SDK reads every key, the same reading the
    /// core CLI does. This repo interpreted them itself until the SDK exported
    /// ApplyConfig, and the two readings had drifted -- see
    /// render_path_divergence.md.
    ///
    /// The config is kept so a destroyed context can be rebuilt from it, which
    /// covers state no member of this class ever held: the solar LUT, the
    /// spectral curves, the refractive indices, the IR temperature backfill.
    ///
    /// @param config  Parsed config, shared because the replay outlives the call.
    /// @param baseDir Directory the config's relative paths resolve against.
    void applyConfig(std::shared_ptr<const quantiloom::Config> config,
                     const QString& baseDir);

    /// True while a scene configuration is the open document, as opposed to a
    /// bare model or nothing at all.
    [[nodiscard]] bool hasConfig() const { return m_currentConfig != nullptr; }

    /// True while runContextJob() has the context out on its worker thread.
    /// Nothing may reach the SDK meanwhile; see src/viewport/AGENTS.md.
    [[nodiscard]] bool contextBusy() const { return m_contextJobActive; }

    void resetCamera();

    // Render settings
    void setSPP(uint32_t spp);
    /// Path tracer sampling seed, same convention as the CLI's renderer.seed:
    /// nonzero reproduces a render, 0 draws a nondeterministic seed.
    void setSamplingSeed(uint32_t seed);
    void setWavelength(float wavelength_nm);
    void setSpectralMode(quantiloom::SpectralMode mode);
    void setDebugMode(quantiloom::DebugVisualizationMode mode);
    void setLightingParams(const quantiloom::LightingParams& params);
    /// The virtual ground below the horizon, and the sky's directional model.
    /// Both change what every pixel holds, so both reset the accumulation.
    void setGround(const quantiloom::GroundParams& ground);
    void setSkyDistribution(quantiloom::SkyDistribution distribution, float turbidity);
    /// The Prague sky model's dataset and inputs. Stored whatever the
    /// distribution, so choosing Prague later finds them; the accumulation
    /// restarts only while Prague is the sky, the one time the SDK reads them.
    void setPragueSky(const quantiloom::PragueSkyParams& params);
    /// The five [renderer] path-estimation keys (depth, radiance terms, sky
    /// estimator, sky visibility, sky portals). Stored as asked, so a switch to
    /// RGB, where the SDK forces some of them, does not forget the choice.
    /// Every one changes the accumulation, so the setter restarts it.
    void setPathControls(const quantiloom::PathControls& controls);
    void updateMaterial(int index, const quantiloom::Material& material);
    int addComplexRefractiveIndex(const quantiloom::ComplexRefractiveIndex& cri);

    // Quantitative spectral data. Without these the context binds zeroed buffers and
    // every material renders through the RGB-upsampled fallback.
    int addSpectralCurve(const quantiloom::SpectralCurve& curve);
    /// Unmix a material's base colour into endmember weights, upload it, and
    /// return the texture index; see
    /// ExternalRenderContext::BuildEndmemberWeightTexture.
    [[nodiscard]] quantiloom::Result<int, std::string> buildEndmemberWeightTexture(
        uint32_t materialIndex, const std::vector<glm::vec3>& endmemberColors);
    /// Set the illuminant the way a scene file would, through the core's own
    /// reading of solar_lut. Returns the core's error when it could not load.
    /// Kept for replay after a context rebuild, like the curves above.
    [[nodiscard]] std::optional<QString> setSolarLutFromSpec(
        const quantiloom::SolarLutSpec& spec, const QString& baseDir);
    /// Unbind the illuminant -- the "None" choice. Also replayed after a
    /// context rebuild, which would otherwise restore the document's own.
    void clearSolarLut();

    void setSolarSpectralLUT(const quantiloom::SpectralCurve& sun,
                             const quantiloom::SpectralCurve& sky);
    void resetAccumulation();
    uint32_t currentSampleCount() const { return m_sampleCount; }

    /// Orbit around a world-space box and pull back far enough to see all of
    /// it. Keeps the current viewing direction: framing changes what the
    /// camera looks at, not where it looks from.
    void frameBounds(const glm::vec3& min, const glm::vec3& max);

    /// The scene's size for the zoom clamps: @p contentRadius is what is looked
    /// at (the bounds without a ground plane or backdrop that dwarfs it), which
    /// sets the nearest approach; @p extentRadius is everything, which sets the
    /// farthest. Zero restores the fixed fallbacks. The fly speed follows the
    /// orbit distance instead (cameraBaseSpeed).
    void setSceneScale(float contentRadius, float extentRadius);

    /// Perspective or orthographic ray generation. Kept so it survives a
    /// context rebuild, like every other setter here.
    void setCameraProjection(bool orthographic, float orthoHeight);
    [[nodiscard]] bool cameraIsOrthographic() const { return m_orthographic; }
    [[nodiscard]] float cameraOrthoHeight() const { return m_orthoHeight; }

    /// The SDK's trace time for the last frame, as distinct from the wall
    /// clock the frameRendered signal carries.
    [[nodiscard]] float lastGpuFrameTimeMs() const { return m_lastGpuFrameTimeMs; }

    /// @name Motion-adaptive resolution
    /// A heavy scene traces at the target extent whatever the camera is doing,
    /// which is what makes a glass close-up drop below 20 samples/s -- and,
    /// since one trace is one present here, drags the grid and the gizmo down
    /// with it. While the user is actually moving something, the SDK traces at
    /// a fraction of the extent and the presenting blit magnifies: a quarter
    /// of the pixels is roughly four times the rate, and the softness lasts
    /// only as long as the gesture. Nothing about the estimator changes, and
    /// no exported image ever comes from a reduced-scale frame -- exports read
    /// the accumulation, which is full-scale again the moment the gesture ends
    /// and restarts from zero.
    /// @{

    /// The feature toggle (View menu, remembered in QSettings). Turning it off
    /// mid-gesture restores full scale immediately.
    void setMotionAdaptiveResolution(bool enabled);
    [[nodiscard]] bool motionAdaptiveResolution() const {
        return m_motionAdaptiveResolution;
    }

    /// Called by the window when a camera or gizmo gesture starts and again
    /// when it has been quiet for long enough to count as over. The scale is
    /// chosen once, on the rising edge, and held for the whole gesture:
    /// changing it costs a device wait and an accumulation reset.
    void setViewportMotionActive(bool active);
    [[nodiscard]] bool viewportMotionActive() const { return m_motionActive; }

    /// What the SDK is tracing at right now: 1.0 unless a gesture is in
    /// progress. For the status bar and the MCP status tool.
    [[nodiscard]] float currentRenderScale() const;
    /// The extent the SDK is tracing at, which is the target extent times the
    /// scale. Zero-sized before the first frame.
    [[nodiscard]] QSize currentRenderSize() const;

    /// Force a scale, ignoring the motion state. The MCP test hook: no gesture
    /// can be held open from a tool call, so this is how the decoupling is
    /// exercised. The next gesture overwrites it.
    void overrideRenderScale(float scale);
    /// @}
    uint32_t targetSPP() const { return m_targetSPP; }
    uint32_t samplingSeed() const { return m_samplingSeed; }

    /// @name What the renderer is actually running on
    /// These read the members this class keeps in step with the context, which
    /// after applyConfig() are what the SDK resolved from the file. The shell
    /// populates its panels from here rather than from its own reading of the
    /// config -- a widget disagreeing with the renderer is the bug class the
    /// shared config reading exists to remove.
    /// @{
    [[nodiscard]] const quantiloom::LightingParams& lightingParams() const {
        return m_lightingParams;
    }
    [[nodiscard]] const quantiloom::GroundParams& ground() const { return m_ground; }
    [[nodiscard]] quantiloom::SkyDistribution skyDistribution() const {
        return m_skyDistribution;
    }
    [[nodiscard]] float skyTurbidity() const { return m_skyTurbidity; }
    [[nodiscard]] const quantiloom::PragueSkyParams& pragueSky() const { return m_pragueSky; }
    [[nodiscard]] const quantiloom::PathControls& pathControls() const { return m_pathControls; }
    [[nodiscard]] quantiloom::SpectralMode spectralMode() const { return m_spectralMode; }
    [[nodiscard]] float wavelength() const { return m_wavelength; }
    [[nodiscard]] const quantiloom::AtmosphereNNConfig& atmosphericConfig() const {
        return m_atmosphericConfig;
    }
    /// The sky the energy balance radiates against under the atmosphere the
    /// context holds (the SDK's GetNNBalanceSkyTemperature), read after each
    /// ApplyConfig and SetAtmosphere. Empty when the context has no network:
    /// the atmosphere is off, or its pack could not answer.
    [[nodiscard]] std::optional<double> nnBalanceSkyTemperatureK() const {
        return m_nnBalanceSkyK;
    }
    /// @}

    /**
     * @brief Suspend or resume progressive accumulation
     *
     * Purely a GUI-side throttle: while paused the renderer finishes the
     * frame in flight and then stops asking for another, so the last image
     * stays on screen and the sample count stops climbing. Nothing about how
     * a frame is rendered changes -- that all still belongs to the SDK.
     */
    void setPaused(bool paused);
    bool isPaused() const { return m_paused; }

    // Camera setup from config. @p viewUpHint is the document's camera.view_up:
    // which way the picture faces when the view runs along @p up. Zero means
    // the document says nothing, and the SDK's fallback decides, as the CLI's.
    void setCamera(const glm::vec3& position, const glm::vec3& lookAt,
                   const glm::vec3& up, float fovY,
                   const glm::vec3& viewUpHint = glm::vec3(0.0f));

    /// The film's up as the frame on screen has it -- what a save writes as
    /// camera.view_up, so a straight-down view reopens facing the same way.
    [[nodiscard]] glm::vec3 viewUp() const;

    /// Current pose, for the camera panel and for config export.
    void getCameraState(glm::vec3& position, glm::vec3& target,
                        glm::vec3& up, float& fovY) const;

    void setCameraFovY(float fovY);

    /// Look at the current target from @p direction, keeping the orbit
    /// distance. Used by the standard view presets (front, top, ...).
    void setViewDirection(const glm::vec3& direction);

    // Scene access
    const quantiloom::Scene* getScene() const;

    // Camera info for gizmo
    void getCameraInfo(glm::vec3& position, glm::vec3& forward,
                       glm::vec3& right, glm::vec3& up) const;

    // Render context access (for transform operations)
    quantiloom::ExternalRenderContext* getRenderContext() { return m_renderContext.get(); }

    // ========================================================================
    // Viewport overlay (grid, gizmo)
    // ========================================================================

    /// Show or hide the ground grid. Display-only: deliberately does NOT
    /// resetAccumulation(), the exception to this file's every-setter rule --
    /// the scene is unchanged, only what is composited over the frame is.
    /// It still requests a frame, or a toggle after the render loop stops at
    /// its target would not show until the camera moved.
    void setGridVisible(bool visible);
    [[nodiscard]] bool isGridVisible() const { return m_overlay.gridVisible(); }

    /// Show or hide the sun disk, a viewer aid drawn over the frame like the
    /// grid and display-only in the same way: no accumulation reset, and it is
    /// never written into the SDK's frame.
    void setSunDiskVisible(bool visible);
    [[nodiscard]] bool isSunDiskVisible() const { return m_overlay.sunDiskVisible(); }

    /// The camera the frame on screen was rendered with, as matrices and
    /// pixel rays. Only valid while a scene is loaded.
    [[nodiscard]] viewport::CameraMatrices overlayCamera() const;

    /// The extent the SDK renders to, and the space every pixel coordinate it
    /// takes -- Pick, ReadPixelValue, overlayCamera() rays -- is in. What the
    /// resolution policy asks for: the fixed size, or the swapchain's times
    /// the follow scale once nothing is accumulated; see onSwapchainResized().
    [[nodiscard]] QSize targetExtent() const { return m_targetExtent; }

    /// A swapchain pixel position as a position in targetExtent(): the exact
    /// inverse of presentedRect(), so the identity only when the render fills
    /// the swapchain. Positions over the bars around it, or off the edge of a
    /// scrolled render, come out outside the extent.
    [[nodiscard]] QPointF swapchainToTarget(const QPointF& swapchainPixel) const;

    /// What the render extent follows. A change of extent restarts the
    /// accumulation (through resetAccumulation()); a change of mode or scale
    /// that lands on the same extent does not.
    void setResolutionPolicy(const viewport::ResolutionPolicy& policy);
    [[nodiscard]] const viewport::ResolutionPolicy& resolutionPolicy() const {
        return m_resolution;
    }

    /// How the render is shown: fitted whole (on) or one render pixel per
    /// device pixel (off). Presentation only -- the accumulation is untouched.
    void setFitToView(bool fit);
    [[nodiscard]] bool fitToView() const { return m_fitToView; }

    /// Where the view is scrolled over a 1:1 render larger than it, in device
    /// pixels from the render's top left. Clamped on use; presentation only.
    void setScrollOffset(const QPoint& offset);

    /// The shown size, the view size, the clamped scroll and the zoom now.
    [[nodiscard]] viewport::Presentation presentation() const;

    /// One-shot what-you-see PNG: the rendered frame, at targetExtent(), with
    /// grid and gizmo composited, saved a few frames from now. Poll the file.
    void requestCompositedCapture(const QString& path) {
        m_overlay.requestCompositedCapture(path);
    }

    // Camera control
    void updateCameraMovement(bool forward, bool backward, bool left, bool right,
                              bool up, bool down, bool fast);
    void orbitCamera(float deltaX, float deltaY);
    void panCamera(float deltaX, float deltaY);
    void zoomCamera(float delta);

    // Debug pixel reading
    /**
     * @brief Read raw pixel value from render output
     * @param x X coordinate (pixels)
     * @param y Y coordinate (pixels)
     * @param outValue Output float4 value
     * @return true if read succeeded
     */
    bool readDebugPixel(int x, int y, glm::vec4& outValue);

    /// Queue/poll the non-blocking hover path. The synchronous methods above
    /// remain for explicit reads whose caller needs completion before return.
    [[nodiscard]] quantiloom::Result<bool, quantiloom::String> requestPixelValue(
        quantiloom::u32 x, quantiloom::u32 y, quantiloom::u64 requestId);
    [[nodiscard]] quantiloom::Result<quantiloom::Optional<quantiloom::PixelReading>,
                                     quantiloom::String> pollPixelValue();

    /**
     * @brief The temperature a thermal camera would report for this pixel
     *
     * Inverts an already-read raw accumulation value against Planck through
     * the SDK -- the sensor chain and CLAHE write elsewhere, so this is the
     * scene rather than a detector's rendering of it -- using whatever the
     * thermography settings say the camera has been told. Same arithmetic the
     * CLI writes into _tapp.exr.
     *
     * @return false in a mode that carries no band radiance to invert, which
     *         is every mode but the fused thermal ones
     */
    bool apparentTemperatureFromPixel(const glm::vec4& pixel, double& outKelvin) const;

    /**
     * @brief What the virtual camera is told about the surface it looks at
     *
     * Display-side only: nothing about the render changes, so this does not
     * reset the accumulation.
     */
    void setThermographyParams(const quantiloom::ThermographyParams& params) {
        m_thermography = params;
    }

    /**
     * @brief Format debug pixel value based on current debug mode
     * @param pixel Raw pixel value from readDebugPixel
     * @return Formatted string for display
     */
    QString formatDebugValue(const glm::vec4& pixel) const;

    /**
     * @brief Get current debug visualization mode
     */
    quantiloom::DebugVisualizationMode getDebugMode() const { return m_debugMode; }

    /**
     * @brief Capture current frame as Image
     * @return Image or nullptr if failed
     */
    std::unique_ptr<quantiloom::Image> captureScreenshot();

    /**
     * @brief Capture display image (with CLAHE applied if enabled)
     * @return Image as shown on screen, or nullptr if failed
     */
    std::unique_ptr<quantiloom::Image> captureDisplayImage();

    // ========================================================================
    // Atmospheric Configuration
    // ========================================================================

    /**
     * @brief Set atmosphere configuration by preset name
     * @param preset Preset name: "clear", "turbulent_clear", "urban_haze",
     *               "fog", "light_rain", "heavy_rain", "snow", "haze",
     *               "disabled". Legacy analytic names (e.g. "clear_day")
     *               are mapped to their closest NN preset.
     */

    /**
     * @brief Set atmosphere configuration directly
     * @param config NN atmosphere configuration
     */
    void setAtmosphericConfig(const quantiloom::AtmosphereNNConfig& config);

    /**
     * @brief Get current atmosphere configuration
     */
    const quantiloom::AtmosphereNNConfig& getAtmosphericConfig() const { return m_atmosphericConfig; }

    // ========================================================================
    // Environment Map (IBL)
    // ========================================================================

    /**
     * @brief Load HDR environment map for IBL
     * @param hdrPath Path to equirectangular HDR image (.exr, .hdr)
     * @return true if loading succeeded
     */
    bool loadEnvironmentMap(const QString& hdrPath);

    /**
     * @brief Check if custom environment map is loaded
     */
    bool hasEnvironmentMap() const;

    // ========================================================================
    // Sensor Simulation
    // ========================================================================

    /**
     * @brief Enable or disable sensor simulation
     * @param enabled true to enable sensor post-processing
     */
    void setSensorEnabled(bool enabled);

    /**
     * @brief Check if sensor simulation is enabled
     */
    bool isSensorEnabled() const { return m_sensorEnabled; }

    // ========================================================================
    // Physical camera
    // ========================================================================

    /// Apply a versioned camera configuration. Readout-only edits re-record
    /// the current device tick without discarding history; optical and
    /// dynamic-exposure edits rebuild measurement resources. Display-only
    /// edits use reprocessCameraDisplay().
    quantiloom::Result<void, quantiloom::String> setCameraConfig(
        const quantiloom::camera::CameraConfig& config);

    /// The camera configuration this renderer last applied (or read back
    /// from the SDK after ApplyConfig).
    [[nodiscard]] const quantiloom::camera::CameraConfig& cameraConfig() const {
        return m_cameraConfig;
    }

    /// Tier-1 invalidation: re-run the display half of the ISP (demosaic ->
    /// colour -> display -> HSV) over the last completed acquisition. No ray
    /// is retraced and the acquisition state never advances. The config is
    /// stored first so a later full setCameraConfig carries the same values.
    quantiloom::Result<void, quantiloom::String> reprocessCameraDisplay(
        const quantiloom::camera::CameraConfig& config);
    [[nodiscard]] quantiloom::CameraHistoryStatus cameraHistoryStatus() const;

    /// Commit one explicit device acquisition at @p timeSeconds and read back
    /// every product the current product request enables. Used by the export
    /// menu; the running viewport scheduler is otherwise what advances the
    /// detector.
    quantiloom::Result<quantiloom::camera::CameraOutput, quantiloom::String>
    captureCameraProducts(double timeSeconds);

    // ========================================================================
    // Thermal Solve
    // ========================================================================

    void setThermalSolveParams(const quantiloom::ThermalSolveParams& params);
    void setThermalMaterial(const QString& name, const quantiloom::ThermalMaterialParams& params);
    void clearThermalMaterials();
    void setThermalSolveEnabled(bool enabled);
    void setThermalTime(double time_h);
    [[nodiscard]] quantiloom::ThermalSolveStatus thermalSolveStatus() const;
    [[nodiscard]] std::optional<float> derivedShortwaveAbsorptivity(const QString& material) const;

    // ========================================================================
    // Timeline
    // ========================================================================

    /// Move the clock. Puts the animated nodes where their trajectories say,
    /// refits the acceleration structure and -- when the two are mapped --
    /// re-solves the thermal field at the hour that second corresponds to.
    /// A scene with no clock accepts this and does nothing.
    void setTimelineTime(double time_s);

    /// What the SDK resolved: the span, the tick rate, where the transport
    /// stands, the mapped hour and the epoch count. `present` false means the
    /// document declared no clock and nothing in it moves.
    [[nodiscard]] quantiloom::TimelineInfo timelineInfo() const;

    /// Tie the thermal hour to the clock: the hour at the timeline's start,
    /// and how many simulated seconds one clock second is worth.
    void setTimelineThermalMapping(double hourAtStart_h, double scale);

    /// Where a node would stand with every trajectory at the identity -- what
    /// a saved `[[nodes]]` records for a node the clock moves. Its own
    /// transform is where it is right now, which is not a thing a document can
    /// record.
    [[nodiscard]] glm::mat4 nodeRestTransform(int nodeIndex) const;

    /// The thermal element under a pick, and one element's history. Both are
    /// read-only: the trajectory replays from checkpoints and puts the hour the
    /// viewport is showing back before it returns, so a probe cannot move the
    /// picture it is a probe of.
    [[nodiscard]] quantiloom::Result<quantiloom::u32, quantiloom::String> thermalElementAt(
        const quantiloom::PickResult& pick) const;
    [[nodiscard]] quantiloom::Result<quantiloom::ThermalElementTrajectory, quantiloom::String>
    elementTrajectory(quantiloom::u32 element, double fromHour, double toHour,
                      quantiloom::u32 samples);
    /// The what-if preview. No re-solve: it moves a scalar and re-renders,
    /// which is what lets it follow a slider.
    [[nodiscard]] quantiloom::Result<void, quantiloom::String> setThermalWhatIf(
        quantiloom::ThermalSensitivityParameter parameter, double step);

    /// The one number a debug view may need; SunSensitivity reads it as the
    /// sun column to draw. Ignored by every other view.
    void setDebugParameter(quantiloom::u32 value);

    // ========================================================================
    // Display Enhancement
    // ========================================================================

    /**
     * @brief Set the tone operator and palette the viewport is displayed with
     *
     * The only tone mapping there is: without it an infrared render, whose
     * radiance sits two orders of magnitude below the displayable range, is
     * black. See DisplayControl.hpp for what the modes mean.
     */
    void setDisplayEnhancement(const quantiloom::DisplayEnhancementParams& params);

    bool isDisplayEnhancementEnabled() const { return m_displayParams.enabled; }
    [[nodiscard]] const quantiloom::DisplayEnhancementParams& displayEnhancementParams() const {
        return m_displayParams;
    }

private:
    void updateCamera(float deltaTime);
    /// Any of the six movement keys held. The frame loop idles when there is
    /// no scene, so this is also what keeps it running for WASDQE.
    [[nodiscard]] bool isCameraMoving() const;

    // Navigation limits, derived from the radii setSceneScale gave and the
    // orbit distance.
    [[nodiscard]] float minOrbitDistance() const;
    [[nodiscard]] float maxOrbitDistance() const;
    [[nodiscard]] float cameraBaseSpeed() const;

    // Check if this is the first run (no pipeline cache)
    bool isFirstRun() const;

    /// The extent the resolution policy asks for now: the fixed size, or the
    /// swapchain's times the follow scale. The current extent while there is
    /// no swapchain to measure.
    [[nodiscard]] QSize desiredExtent() const;

    /// Make desiredExtent() the one the SDK renders at. Costs the
    /// accumulation when it changes anything, so it runs only where that is
    /// lost anyway: resetAccumulation(), or a rebuild with nothing accumulated.
    /// In Fixed mode a rebuilt swapchain asks for the extent already held, so
    /// this does nothing.
    void adoptRenderExtent();

    /// Tells the shell the extent or the presentation changed.
    void notifyPresentationChanged();

    /// Where the image at m_targetExtent is drawn in the swapchain image. Fit
    /// on: the whole image, aspect kept, scaled up or down. Fit off: one
    /// render pixel per device pixel, centred on an axis it fits and shifted
    /// by the scroll offset on one it overflows. May start before the
    /// swapchain or run past it; the composite scissors it.
    [[nodiscard]] QRect presentedRect() const;

    /// The device, the QRhi that imports it and the swapchain object; false
    /// (and renderContextFailed() emitted) when there is no usable GPU.
    bool createGpu();
    /// Everything createGpu() and createRenderContext() made, in the order
    /// their lifetimes require: job joined, queue drained, context, QRhi
    /// resources, swapchain, QRhi, device.
    void releaseGpu();
    /// The render context on the device, and the replay of the document.
    void createRenderContext();
    /// beginFrame() reported a lost device: rebuild everything and replay.
    void rebuildAfterDeviceLoss();
    /// createOrResize(), which waits for the device to go idle -- so only
    /// from renderFrame() or the first-time setup, never during a job.
    bool recreateSwapchain();
    /// A rebuilt swapchain is a new window onto the render, not a new render.
    void onSwapchainResized();
    /// The frame texture, the depth texture and the overlay's render target
    /// at @p extent. Resized in place; QRhi defers releasing the old images
    /// until no frame in flight uses them.
    bool ensureFrameTargets(QSize extent);
    void releaseFrameTargets();
    /// Wait for runContextJob()'s worker, if one is running.
    void joinContextJob();

    [[nodiscard]] QSize swapchainSize() const;
    [[nodiscard]] int framesInFlight() const;

    ViewportWindow* m_window;

    // The GPU side. Created on the first expose, rebuilt after a lost device.
    std::unique_ptr<viewport::GpuBackend> m_backend;
    std::unique_ptr<QRhi> m_rhi;
    std::unique_ptr<QRhiSwapChain> m_swapchain;
    std::unique_ptr<QRhiRenderPassDescriptor> m_swapchainPass;
    /// Set by a resize, an expose or a lost surface; renderFrame() rebuilds.
    bool m_swapchainDirty = true;
    /// The surface offers no sRGB format, so the composite pass encodes.
    bool m_encodeSrgb = false;
    bool m_swapchainFormatLogged = false;
    /// createRenderContext() ran on the current device.
    bool m_contextAttempted = false;

    // What the SDK writes and the overlay draws on, at m_targetExtent
    std::unique_ptr<QRhiTexture> m_frameTexture;   // RGBA8 sRGB
    std::unique_ptr<QRhiTexture> m_depthTexture;   // R32F, the depth AOV
    std::unique_ptr<QRhiRenderBuffer> m_overlayDepth;
    std::unique_ptr<QRhiTextureRenderTarget> m_frameTarget;
    std::unique_ptr<QRhiRenderPassDescriptor> m_framePass;
    QSize m_frameTargetSize;

    /// What every frame hands the SDK as the target extent. It follows the
    /// resolution policy only through adoptRenderExtent(), so a viewport
    /// resize alone leaves the accumulation as it is. Empty while there is no
    /// context.
    QSize m_targetExtent;

    viewport::ResolutionPolicy m_resolution;
    bool m_fitToView = true;
    /// Device pixels from the render's top left to the view's; unclamped, see
    /// presentedRect().
    QPoint m_scroll;
    /// A policy change arrived while the context was out with a worker; the
    /// job's end restarts the accumulation at the new extent.
    bool m_resolutionDeferred = false;

    // libQuantiloom render context
    std::unique_ptr<quantiloom::ExternalRenderContext> m_renderContext;

    // Editor overlay (grid, gizmo) and the composite into the swapchain
    viewport::OverlayRenderer m_overlay;
    std::vector<editing::GizmoVertex> m_gizmoVertices;  // rebuilt per frame

    // Frame timing. Two figures, deliberately: wall clock around the whole
    // callback, and the SDK's own trace timing.
    std::chrono::high_resolution_clock::time_point m_lastFrameTime;
    float m_lastFrameTimeMs = 0.0f;
    float m_lastGpuFrameTimeMs = 0.0f;

    // Accumulation state
    uint32_t m_sampleCount = 0;
    /// Frames started by this renderer; only paces the progress log line.
    uint64_t m_frameCounter = 0;
    uint32_t m_targetSPP = 4;  // Default SPP for preview
    bool m_paused = false;
    /// One-shot: the next non-accumulating frame goes through
    /// ReprocessAccumulated rather than PresentAccumulated, so a display-stage
    /// change (sensor, CLAHE) shows without costing a sample. Set by
    /// requestDisplayReprocess(), consumed by renderFrame().
    bool m_reprocessPending = false;
    viewport::ViewportSampleBatchScheduler m_viewportSampleBatch;

    // Motion-adaptive resolution. m_motionActive is the window's gesture
    // state; m_motionScale is what was chosen on its rising edge and holds for
    // the gesture. Both are meaningless while m_motionAdaptiveResolution is
    // off, which is the only state the scale is guaranteed to be 1.0 in.
    bool m_motionAdaptiveResolution = true;
    bool m_motionActive = false;
    float m_motionScale = 1.0f;

    /// Chooses the reduced scale for a gesture from the last trace time.
    [[nodiscard]] float chooseMotionScale() const;
    /// Push whatever the current state implies to the SDK, and ask for the
    /// frame that acts on it.
    void applyRenderScale(float scale);

    // Camera state
    glm::vec3 m_cameraPosition{0.0f, 1.0f, 5.0f};
    glm::vec3 m_cameraTarget{0.0f, 0.0f, 0.0f};
    glm::vec3 m_cameraUp{0.0f, 1.0f, 0.0f};
    float m_cameraFovY = 45.0f;

    // Orbit camera state
    float m_orbitDistance = 5.0f;
    /// Bounding-sphere radius of the open scene, 0 when unknown.
    float m_contentRadius = 0.0f;
    float m_extentRadius = 0.0f;
    bool m_orthographic = false;
    float m_orthoHeight = 2.0f;
    float m_orbitYaw = 0.0f;    // Horizontal angle
    float m_orbitPitch = 0.0f;  // Vertical angle

    /// The film's up the orbit angles imply: perpendicular to the view at
    /// every pitch, and at the poles horizontal, carrying the yaw.
    [[nodiscard]] glm::vec3 orbitViewUp() const;
    /// Recover the orbit angles for a view from @p dir (unit, target to
    /// camera). On the pole the yaw is read from @p shownUp, the up the view
    /// is shown with, since @p dir has no usable heading there.
    void setOrbitAnglesFromView(const glm::vec3& dir, const glm::vec3& shownUp);
    /// Right and up of the picture: the SDK's resolved basis when a context
    /// exists, the orbit's otherwise. Defined straight down.
    void viewBasis(glm::vec3& right, glm::vec3& up) const;
    /// Send the pose to the SDK: m_cameraUp as the reference, orbitViewUp()
    /// as the hint for views parallel to it. Requires m_renderContext.
    void pushCameraLookAt();

    // Movement state
    bool m_moveForward = false;
    bool m_moveBackward = false;
    bool m_moveLeft = false;
    bool m_moveRight = false;
    bool m_moveUp = false;
    bool m_moveDown = false;
    bool m_moveFast = false;

    // Spectral mode
    float m_wavelength = 550.0f;  // nm
    quantiloom::SpectralMode m_spectralMode = quantiloom::SpectralMode::RGB;
    quantiloom::DebugVisualizationMode m_debugMode = quantiloom::DebugVisualizationMode::None;

    // Lighting params (stored for a context rebuild)
    quantiloom::LightingParams m_lightingParams = quantiloom::CreateDefaultLightingParams();
    bool m_hasLightingParams = false;  // True if set from config

    // Virtual ground and sky distribution (stored for a context rebuild and a
    // bare-model load; a fresh config open takes both from the context)
    quantiloom::GroundParams m_ground;
    quantiloom::SkyDistribution m_skyDistribution = quantiloom::SkyDistribution::Isotropic;
    float m_skyTurbidity = 3.0f;
    quantiloom::PragueSkyParams m_pragueSky;

    // [renderer] path controls (stored for a context rebuild and a bare-model
    // load; a fresh config open takes them from the context)
    quantiloom::PathControls m_pathControls;

    // Atmosphere configuration (NN MODTRAN surrogate)
    quantiloom::AtmosphereNNConfig m_atmosphericConfig;  // Default: disabled
    /// The document's lighting.render_solar_scale. ApplyConfig scales the
    /// beam and the uploaded solar LUT by it and leaves the sky table's share
    /// to AtmosphereNNConfig::solarScatterScale, which the resolver sets only
    /// when the document has an [atmosphere]. Every atmosphere this class
    /// hands the context carries it, so a preset chosen in the panel -- a fresh
    /// config, scale 1 -- cannot light the sky at full sun under a dimmed beam.
    double m_renderSolarScale = 1.0;
    std::optional<double> m_nnBalanceSkyK;
    void refreshNNBalanceSky();

    /// A display-stage setting changed (sensor, CLAHE): arm m_reprocessPending
    /// and ask for a frame, so the change shows on the accumulation as it
    /// stands. The counterpart to resetAccumulation() for settings that do not
    /// invalidate the accumulation.
    void requestDisplayReprocess();

    // Push m_atmosphericConfig to the render context, resolving the model
    // pack directory and downgrading to disabled on failure
    void applyAtmosphereToContext();
    static std::string resolveDefaultModelPackDir();

    /// Hand m_currentConfig to the SDK and re-push this class's own state over
    /// it. Called on open, and again whenever a destroyed context is rebuilt.
    /// @param isFreshOpen True when the config is a newly opened document, so
    ///        the context's resolved values replace this class's members. False
    ///        on a rebuild of the same document, where those members are the
    ///        user's edits and are re-pushed over it.
    bool applyConfigToContext(bool isFreshOpen);

    // Sensor simulation
    bool m_sensorEnabled = false;
    uint32_t m_samplingSeed = quantiloom::constants::DEFAULT_SAMPLING_SEED;
    /// The versioned physical camera last applied to (or read back from) the
    /// SDK. The undo stack snapshots this value; keeping our own copy is what
    /// lets the shell restore a camera configuration without re-reading the
    /// renderer.
    quantiloom::camera::CameraConfig m_cameraConfig;
    /// What the camera is told, for the temperature readout. Display-side
    /// only: it changes what a measurement is reported as, never what is
    /// measured, so it never resets the accumulation.
    quantiloom::ThermographyParams m_thermography;
    // A CPU GenericSensor used to be instantiated alongside the GPU sensor as
    // a "fallback" and was never read by anything. Removed: sensor simulation
    // lives on the GPU side of ExternalRenderContext (sdk_export_audit D-3).

    // Spectral data pushed at runtime rather than named by the config, kept so
    // it survives a context rebuild (see the setters for why order matters).
    // Cleared when a different document is opened -- they belong to that one.
    std::vector<quantiloom::ComplexRefractiveIndex> m_runtimeRefractiveIndices;
    std::vector<quantiloom::SpectralCurve> m_runtimeSpectralCurves;
    std::optional<std::pair<quantiloom::SpectralCurve, quantiloom::SpectralCurve>> m_solarLut;
    /// The declaration behind m_solarLut when it came from a spec, so a
    /// rebuild replays the same reading rather than the resolved curves.
    std::optional<quantiloom::SolarLutSpec> m_solarLutSpec;
    QString m_solarLutBaseDir;
    /// The user chose no illuminant this session. A third state beside the two
    /// above: replaying nothing would leave the one the document names.
    bool m_solarLutCleared = false;

    // Display enhancement (CLAHE)
    quantiloom::DisplayEnhancementParams m_displayParams;

    /// Run @p work against the context on a worker thread while this thread
    /// keeps its event loop turning, and return when it is done. Past a short
    /// delay longOperationStarted(@p description) puts up the busy card, and
    /// longOperationFinished() takes it down. Called with the context present;
    /// runs @p work inline instead inside a frame or the first-time setup.
    ///
    /// An exception @p work throws does not leave this function -- it would
    /// unwind through whichever slot or event handler called, and a Qt event
    /// handler has none to catch it. It is reported through reportContextFault()
    /// and its message is returned; empty means the job ran to the end. A caller
    /// that reads what @p work was to fill in must check that before it does.
    QString runContextJob(const QString& description,
                          const std::function<void(quantiloom::ExternalRenderContext&)>& work);
    /// The SDK threw: log it, stop drawing this context (renderFrame() takes the
    /// path a failed recording takes, and says so once) and ask for that frame.
    /// Returns @p what as a QString.
    QString reportContextFault(const std::string& what);
    bool m_contextJobActive = false;
    /// The worker of the job in progress, so a surface about to be destroyed
    /// can wait for it. Null outside runContextJob().
    std::thread* m_jobThread = nullptr;
    /// Set for the duration of renderFrame() and of the first-time setup.
    bool m_inFrameCallback = false;

    // Initialization state
    bool m_initialized = false;
    QString m_pendingScenePath;
    QString m_currentScenePath;  // Track loaded scene for a context rebuild

    // The open document, when it is a config rather than a bare model. Kept for
    // the same reason as m_currentScenePath -- a lost device destroys the
    // render context -- but it restores far more: everything ApplyConfig sets that this
    // class holds no member for. A bare model load clears it, which is what
    // stops one document's illuminant reaching the next one's scene.
    std::shared_ptr<const quantiloom::Config> m_currentConfig;
    QString m_currentConfigBaseDir;
    /// Whether m_currentConfig has been applied to the *current* context.
    /// Cleared when the context is destroyed, which is what makes the rebuild
    /// replay fire exactly once -- a config opened before the context existed is
    /// applied by the deferred queue, and would otherwise be applied again
    /// immediately afterwards by that replay.
    bool m_configAppliedToContext = false;
    /// An SDK call threw, so the context is in an unknown state. Treated by
    /// renderFrame() like a context whose recording failed. Cleared by a new
    /// context and by a scene or config that then loads.
    bool m_contextFaulted = false;
    /// renderingStopped() has been emitted for the current failure.
    bool m_renderingStoppedReported = false;

    // First run shader compilation tracking
    bool m_isFirstRun = false;
    bool m_shaderCompilationChecked = false;
};
