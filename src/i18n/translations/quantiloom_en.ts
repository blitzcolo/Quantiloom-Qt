<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en_US">
<context>
    <name>AtmosphericPanel</name>
    <message>
        <source>Preset:</source>
        <translation type="unfinished">Preset:</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clear</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turbulent Clear</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Urban Haze</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fog</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Light Rain</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Heavy Rain</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Snow</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Haze</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(auto-detect)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Analytic sky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The surface energy balance radiates against a clear sky colder than the air, derived from the air temperature and humidity -- what drives radiative cooling. The rendered sky does not change: it is the NN atmosphere&apos;s, or one blackbody at the air temperature. Off, the balance takes the sky the NN atmosphere&apos;s broadband network gives, clear or cloudy, or the air temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Air temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> %</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How much water vapour is in the way. It is the vapour that radiates: a humid sky reads warmer, and a dry one lets more of the cold background through.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Directory of &lt;band&gt;_&lt;geom&gt;_&lt;net&gt;.safetensors files.
Leave empty to auto-detect.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Weather Parameters</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mid-Latitude Summer (2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mid-Latitude Winter (3)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rural (1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Maritime (4)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Urban (5)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Advection Fog (9)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radiation Fog (10)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Aerosol (IHAZE):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Atmosphere</source>
        <translation type="unfinished">Atmosphere</translation>
    </message>
    <message>
        <source>Clear sky for the energy balance (Berdahl-Martin)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> K</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Temperature of the air itself. Without the NN atmosphere the rendered thermal sky is one blackbody at it; the energy balance convects with it, and with the clear sky on derives its sky from it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>These live in the lighting parameters. With the network model below on and its model pack found, transmittance and path radiance come from it instead, and these remain the thermal-sky fallback.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Neural network model (MODTRAN surrogate)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Use the network model</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transmittance and path radiance come from the baked network lookup tables. A model pack must be available; without one the renderer falls back to the analytic terms above.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Model pack:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose the model pack directory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A named weather. Choosing one sets every parameter below; editing a parameter afterwards keeps the preset as the starting point and marks it edited.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Atmosphere model:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None (0)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rain Cloud (6)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cirrus (18)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MODTRAN&apos;s standard atmosphere profile: the temperature, pressure and gas columns with height.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MODTRAN&apos;s boundary-layer aerosol model, which sets how particles scatter and absorb near the ground.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MODTRAN&apos;s cloud or rain model, if any.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Meteorological range: how far a dark object stays distinguishable against the horizon sky. Lower is hazier.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Multiplies the profile&apos;s water-vapour column. Above 1 is a wetter atmosphere than the standard profile, which mostly matters in the infrared.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Relative humidity at the ground, as the network was trained on it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> km</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rain rate:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> mm/h</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Relative humidity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> hPa</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>H₂O scale:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Isotropic: the sky is one blackbody at the air temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dew point %1 °C, zenith emissivity %2, effective sky %3 K (%4 K below the air).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (edited)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select the atmosphere model pack directory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cloud (ICLD):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Visibility:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pressure:</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>BusyOverlay</name>
    <message>
        <source>%1 s elapsed</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>CameraPanel</name>
    <message>
        <source>Camera</source>
        <translation type="unfinished">Camera</translation>
    </message>
    <message>
        <source>Pose</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Position:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Look at:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Distance:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lens</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vertical field of view:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>°</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Views</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera trajectory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Key time:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Key position:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Key look at:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Capture pose</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Key the viewport&apos;s current camera at the clock&apos;s time. With a key selected, that key is replaced -- and moved to the clock&apos;s time.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add a key at the clock&apos;s time from the fields below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Update key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Replace the selected key with the fields below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Delete key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No keys</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The camera trajectory drives the pose. A pose typed here lasts until the clock moves; capture it to keep it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Front</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Back</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Right</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Left</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Top</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bottom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Right-drag orbits, middle-drag pans, the wheel zooms. W/A/S/D fly the camera, Q/E move it down and up.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Commands</name>
    <message>
        <source>Transform Node</source>
        <translation>Transform Node</translation>
    </message>
    <message numerus="yes">
        <source>Transform %n Node(s)</source>
        <translation>
            <numerusform>Transform %n Node</numerusform>
            <numerusform>Transform %n Nodes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n Object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete %n Object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Modify Material</source>
        <translation>Modify Material</translation>
    </message>
    <message>
        <source>Change Selection</source>
        <translation>Change Selection</translation>
    </message>
</context>
<context>
    <name>ComparisonPanel</name>
    <message>
        <source>Comparison</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No reference loaded. An EXR of a measurement, or of another render.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%1: %2 × %3, %n channel(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Load Reference Image</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load a reference, then compare.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>OpenEXR (*.exr);;All files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not read %1.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load Reference...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>An EXR of a measurement, or of another render.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Compare with Current Frame</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read the frame on screen now. A path-traced frame is still converging, so compare once it has the samples you want.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Red: the render is brighter. Blue: it is darker. Black: they agree. Scaled to the 99th percentile of the difference.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reference mean:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bias:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>RMSE:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>95th percentile:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Worst pixel:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The render minus the reference, so positive means brighter.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The frame is %1 × %2 and the reference is %3 × %4. Match the render resolution to the reference rather than resampling either -- what a resampling does to a radiance belongs to whoever made the measurement.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>The frame has %n channel(s), so %1 has no counterpart in it.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Against %1, channel %2:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (%2%)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reference loaded. Compare to read the current frame.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>That channel is not in both images.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ConfigManager</name>
    <message>
        <source>Cannot open file for writing: %1</source>
        <translation>Cannot open file for writing: %1</translation>
    </message>
</context>
<context>
    <name>DebugVisualizationPanel</name>
    <message>
        <source>Debug</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug Mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pixel Inspection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Position:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Value:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hover or click the viewport with a debug mode active. Coordinates are device pixels, matching the render target.
Help ▸ Reading Debug Output explains the colour encodings.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun column: 0 is the whole day, higher numbers are the individual hours a solve with a shadow memory remembers.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Whole day</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hour </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1, %2 px</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>read failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Normal</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>DisplayEnhancementPanel</name>
    <message>
        <source>Display Enhancement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Enable display enhancement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The only tone mapping the viewport has. An infrared render sits far below the displayable range and is black without it. Affects the viewport and saved screenshots; exported images keep their raw values.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display Settings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Contrast:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Linear stretch (recommended)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Histogram equalization</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CLAHE (local)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How the render&apos;s range is mapped to the screen.
Linear and equalization map the whole image the same way, so equal temperatures stay equally bright — what a thermogram needs.
CLAHE maps each tile separately: more local detail, but brightness no longer tells you temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation type="unfinished">Palette:</translation>
    </message>
    <message>
        <source>Greyscale (white-hot)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Inverted (black-hot)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation type="unfinished">Ironbow</translation>
    </message>
    <message>
        <source>Rainbow (false colour)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Viridis (perceptually uniform)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Colouring only — it changes no contrast.
Anything but greyscale replaces the image&apos;s own colour, which is what false colour means.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Range window:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>to</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low percentile of the range to map from. Above zero, so a single cold pixel does not decide what the rest of the image looks like.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High percentile of the range to map to. Below 100 for the same reason.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clip limit:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How far equalization may push contrast.
1.0 = no clipping (full equalization)
2.0-4.0 = typical range for infrared</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tile grid:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>4 × 4 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>8 × 8 tiles (default)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>16 × 16 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>32 × 32 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How many tiles CLAHE divides the image into, per axis.
More tiles = more local contrast.
Fewer tiles = more global contrast.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Processing mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Luminance only (recommended)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map the luminance and scale the channels by the result,
preserving colour information.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map each RGB channel independently.
May cause colour shifts.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All channels</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>DisplayMappingPanel</name>
    <message>
        <source>Display Mapping</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The only tone mapping the viewport has. An infrared render sits far below the displayable range and is black without it. The mapping is saved in the scene file and the PNG beside every EXR uses it too; the EXR and the readouts keep their raw values.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto: the camera&apos;s own display</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto: Local (colour image)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto: Scale (band)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display Settings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tone operator:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How the render&apos;s range is mapped to the screen.
Auto: Local for a colour image, Scale for a band.
Scale, Fixed and Equalize map the whole image the same way, so equal values stay equally bright — what a thermogram needs.
Local and CLAHE are not monotone across the frame: read no radiance or temperature off them.
The EXR and the readouts are unaffected. The PNG beside every EXR uses the same mapping, except CLAHE, which the PNG writes as Equalize.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Colouring only — it changes no contrast.
Anything but greyscale replaces the image&apos;s own colour, which is what false colour means.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exposure:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fixed exposure: the multiplier on radiance. 1 shows the raw radiance, with 1.0 as white.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Contrast:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Local, colour image: the largest brightest-to-darkest ratio of the large-scale lighting that is kept on screen.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Range window:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>to</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low percentile of the range to map from. Above zero, so a single cold pixel does not decide what the rest of the image looks like.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High percentile of the range to map to. Below 100 for the same reason.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clip limit:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How far equalization may push contrast.
1.0 = no clipping (full equalization)
2.0-4.0 = typical range for infrared</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tile grid:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>4 × 4 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>8 × 8 tiles (default)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>16 × 16 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>32 × 32 tiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How many tiles CLAHE divides the image into, per axis.
More tiles = more local contrast.
Fewer tiles = more global contrast.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Processing mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Luminance only (recommended)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map the luminance and scale the channels by the result,
preserving colour information.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All channels</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map each RGB channel independently.
May cause colour shifts.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>FusionExportDialog</name>
    <message>
        <source>Default reference pairs</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Explicit pairs</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>source &gt; target; source &gt; target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>TOML (*.toml)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Use source &gt; target for each pair.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Removed camera and its pairs.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove Camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove camera &apos;%1&apos; and every pair that uses it?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Completing publication...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Capturing %1 (%2 of %3)...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Computing correspondences from %1...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ready to publish...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sample ID:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Output:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation type="unfinished">Browse...</translation>
    </message>
    <message>
        <source>Add camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reference camera:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pairs:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Which cameras get correspondences: each camera against the reference, or the pairs listed below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load rig...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save rig...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera ID:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>X (world units):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Y (world units):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Z (world units):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pitch (degrees):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Yaw (degrees):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Roll (degrees):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview selected camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rig</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write the rig.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stopping before publication...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fusion Dataset Export</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Also export undistorted images and coordinate maps</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Output directory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load rig</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save rig</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>HelpDialog</name>
    <message>
        <source>Quantiloom Help</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Keyboard Shortcuts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug Output</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Menu and toolbar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Viewport</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This page is generated from the shortcuts the application actually registers, so it cannot drift out of date.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>HyperspectralExportDialog</name>
    <message>
        <source>ENVI BSQ (band sequential)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ENVI BIL (band interleaved by line)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ENVI BIP (band interleaved by pixel)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>GeoTIFF</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>OpenEXR (spectral, one channel per band)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render Hyperspectral Cube</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Traces every band to completion and streams the result to disk. This is an offline render on a device of its own — the viewport keeps working, and the two share the GPU.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wavelength Range</source>
        <translation type="unfinished">Wavelength Range</translation>
    </message>
    <message>
        <source> nm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>From:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>To:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Step:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Output</source>
        <translation type="unfinished">Output</translation>
    </message>
    <message>
        <source>Samples per pixel, per band. Every band is traced to this count, so the total cost scales with the band count too.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples per band:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Format:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation type="unfinished">Browse...</translation>
    </message>
    <message>
        <source>Base name:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Also save each band as EXR</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Writes one image per band beside the cube, for inspecting a single wavelength. Multiplies the output size by the band count.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render</source>
        <translation type="unfinished">Render</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stopping after the current band...</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n band(s) — each traced to completion</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n band(s) — a cube needs at least two; widen the range or shorten the step.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Cube Output Base Name</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not serialise the current document.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preparing — compiling shaders and loading the scene...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The document is not valid TOML: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Band %1 of %2 — about %3 remaining</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The render failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cube written.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cube render stopped.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cube Render Failed</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>LightingPanel</name>
    <message>
        <source>Lighting</source>
        <translation type="unfinished">Lighting</translation>
    </message>
    <message>
        <source>No spectrum chosen</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ASTM G-173 spans %1–%2 nm but this mode renders %3–%4 nm. The spectrum is held flat at its last value across the gap rather than left dark, so the result will look reasonable and mean nothing.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Equal energy is defined at unit luminance, so normalising it divides by 1 and changes nothing.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ASTM G-173 is an absolute spectrum — 900 W/m² direct, 1000 W/m² global. Normalising divides both curves by the sun&apos;s luminance (%1) and discards the absolute scale this mode exists to report. The spectral path is already exposed for it; use display mapping if the viewport reads dark.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This mode multiplies the illuminant&apos;s colour in directly, and un-normalised ASTM G-173 is about %1× the display range — the frame will be white almost everywhere. Normalise it here; the absolute scale only means something in the quantitative spectral modes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None — sun and sky off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose an Illuminant Spectrum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectrum files (*.csv *.txt *.dat);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun Direction</source>
        <translation>Sun Direction</translation>
    </message>
    <message>
        <source>Azimuth:</source>
        <translation>Azimuth:</translation>
    </message>
    <message>
        <source>Elevation:</source>
        <translation>Elevation:</translation>
    </message>
    <message>
        <source>Compass bearing of the sun: 0° is north (+Z), 90° is east (+X), 180° south, 270° west.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height of the sun above the horizon: 0° on the horizon, 90° overhead.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Illuminant</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None — RGB radiance only</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ASTM G-173 (bundled)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>From file...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose Spectrum...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Normalise to unit luminance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Published reference spectra are relative, so their absolute level is arbitrary. Both curves scale by the sun&apos;s luminance, which keeps the sun-to-sky ratio the measurement actually recorded.

Whether it is right depends on the render mode. RGB and the preview bands multiply the illuminant&apos;s colour in directly and need an absolute spectrum normalised or the frame is white; the quantitative spectral modes integrate per wavelength, are already exposed for it, and are the reason to keep the absolute scale. It is picked for you when the mode or the illuminant changes, and you can still override it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun and Sky Strength</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radiance</source>
        <translation type="vanished">Radiance</translation>
    </message>
    <message>
        <source>Equal energy (CIE E, flat spectrum)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The sun&apos;s spectrum, as distinct from the RGB radiance above. The spectral modes light the scene only through one; there, None switches the sun and sky off, for a scene lit by its own emissive materials.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun:</source>
        <translation>Sun:</translation>
    </message>
    <message>
        <source>Sky:</source>
        <translation>Sky:</translation>
    </message>
    <message>
        <source> W/m²</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> W/m²/sr</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Irradiance on a surface facing the sun, per RGB channel. The sun is a point light, so this is not the radiance of its disc, which would be about 15,000 times larger.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radiance of the uniform sky, per RGB channel.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Environment Map (IBL)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Light the scene from the environment map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Off means the map contributes no light at all — not that it is replaced by another sky. What a ray sees when it misses the scene is the sky radiance above, either way.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clear</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague (2021)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The sky without the NN atmosphere. Isotropic spreads the sky&apos;s light evenly over the dome. Hosek-Wilkie gives the same horizontal irradiance the shape of a clear sky, in the visible bands. Prague (2021) is an atmosphere of its own, read from a dataset file: sky radiance, sun and view-path transmittance, in every band the dataset covers. With the NN atmosphere on, its own sky is used instead of any of them.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague Sky Model</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dataset:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto: search the default locations</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The Prague sky model&apos;s dataset file (.dat), downloaded from the model&apos;s GitHub page: PragueSkyModelGround.dat covers 320-760 nm, PragueSkyModelSWIR.dat 280-2480 nm. Empty searches QUANTILOOM_PRAGUE_DATASET, then the first PragueSkyModel*.dat under assets/sky_models.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Visibility:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground-level meteorological range, 20 (hazy) to 131.8 km (very clear).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Observer altitude from the camera height</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Observer altitude:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height of the observer above the ground, 0 to 15000 m. The model&apos;s sky and view-path attenuation are those seen from this altitude.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground albedo from the virtual ground</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The virtual ground&apos;s albedo when the ground is on, otherwise 0.15.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground albedo:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Albedo of the ground the model&apos;s multiple scattering sees, 0 to 1.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Needs a dataset from the Prague sky model&apos;s GitHub page; without one the sky stays isotropic. Applies to the visible bands with any dataset and to NIR and SWIR with the wide-range SWIR dataset; RGB, MWIR and LWIR keep the isotropic sky. With the NN atmosphere on, the NN sky is used instead.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose Prague Sky Dataset</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague Sky Model Datasets (*.dat);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No map — lighting from the built-in sky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview only — not quantitative: an environment map and an analytic sun or sky are both lighting the scene, so the same illumination is counted twice. An HDRI sky already contains its own sun, and nothing aligns the two directions — expect two specular highlights in different places. Set sun and sky to 0 to light from the map alone, or turn the map off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose Environment Map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Environment Maps (*.exr *.hdr *.png *.jpg *.jpeg);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Virtual Ground</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground plane below the horizon</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A grey Lambert plane for rays that would otherwise see nothing below the horizon. It is lit by the sun, with shadows, and by the sky, and it reflects that light back onto the scene. Off, those rays see the sky model alone.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height from the scene's lowest point</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height of the plane in world units, along the up axis.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Albedo:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lambert reflectance in the reflective bands (VIS, NIR, SWIR) and RGB.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissivity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissivity in the thermal bands (MWIR, LWIR).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scene default</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature of the plane in the thermal bands. 0 uses the scene's default temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky Distribution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Model:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Isotropic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hosek-Wilkie</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turbidity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Haze of the Hosek-Wilkie sky, 1 (clear) to 10 (hazy).</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>&amp;File</source>
        <translation>&amp;File</translation>
    </message>
    <message>
        <source>E&amp;xit</source>
        <translation>E&amp;xit</translation>
    </message>
    <message>
        <source>&amp;Edit</source>
        <translation>&amp;Edit</translation>
    </message>
    <message>
        <source>%1 is not a scene configuration: it names no scene.gltf, scene.usd or [[models]].</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing selected to copy</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Copied %n object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Nothing to paste</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clipboard objects no longer exist in this scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing selected to duplicate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing selected to delete</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cannot delete every object in the scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1 ×%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tracing at %1x%2 while the view is moving.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ETA %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render complete — %1 samples in %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material %1 does not exist in this scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select a material in the scene first</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Removed the measured spectrum from &apos;%1&apos;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Assign Failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The %1 spectral database was not found beside the application or in the working directory.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not reconstruct &apos;%1&apos; in the %2 band:
%3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not upload the spectrum for &apos;%1&apos;.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bound the spectrum, but the surface renders flat: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Assigned %1 (%2, %3 band)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Mixed %n endmember(s) on &apos;%1&apos; (%2, %3 band)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Node %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&apos;%1&apos; selected</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n object(s) selected</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>&amp;Undo</source>
        <translation>&amp;Undo</translation>
    </message>
    <message>
        <source>&amp;Undo %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Redo</source>
        <translation>&amp;Redo</translation>
    </message>
    <message>
        <source>&amp;View</source>
        <translation>&amp;View</translation>
    </message>
    <message>
        <source>&amp;Render</source>
        <translation>&amp;Render</translation>
    </message>
    <message>
        <source>&amp;Start Render</source>
        <translation>&amp;Start Render</translation>
    </message>
    <message>
        <source>S&amp;top Render</source>
        <translation type="vanished">S&amp;top Render</translation>
    </message>
    <message>
        <source>&amp;Tools</source>
        <translation>&amp;Tools</translation>
    </message>
    <message>
        <source>&amp;Help</source>
        <translation>&amp;Help</translation>
    </message>
    <message>
        <source>&amp;About</source>
        <translation>&amp;About</translation>
    </message>
    <message>
        <source>About &amp;Qt</source>
        <translation>About &amp;Qt</translation>
    </message>
    <message>
        <source>Lighting</source>
        <translation>Lighting</translation>
    </message>
    <message>
        <source>Atmosphere</source>
        <translation type="unfinished">Atmosphere</translation>
    </message>
    <message>
        <source>Atmospheric preset: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>Ready</translation>
    </message>
    <message>
        <source>Unsaved Changes</source>
        <translation>Unsaved Changes</translation>
    </message>
    <message>
        <source>Export failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug mode: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Export Failed</translation>
    </message>
    <message>
        <source>EXR Image (*.exr);;PNG Image (*.png);;All Files (*)</source>
        <translation>EXR Image (*.exr);;PNG Image (*.png);;All Files (*)</translation>
    </message>
    <message>
        <source>Camera reset</source>
        <translation>Camera reset</translation>
    </message>
    <message>
        <source>About Quantiloom</source>
        <translation>About Quantiloom</translation>
    </message>
    <message>
        <source>Samples: %1</source>
        <translation>Samples: %1</translation>
    </message>
    <message>
        <source>Material &apos;%1&apos; selected</source>
        <translation>Material &apos;%1&apos; selected</translation>
    </message>
    <message>
        <source>Material modified</source>
        <translation>Material modified</translation>
    </message>
    <message>
        <source>Lighting updated</source>
        <translation>Lighting updated</translation>
    </message>
    <message>
        <source>Spectral mode: %1</source>
        <translation>Spectral mode: %1</translation>
    </message>
    <message>
        <source>Target samples: infinite</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Target samples: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Illuminant: RGB radiance only</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Illuminant Not Found</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>assets/luts/astmg173.csv was not found beside the application or in the working directory.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Illuminant Failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not load the illuminant:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Illuminant loaded</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera configuration failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The thermal solve is off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera history will reset on the next frame</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Timeline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display enhancement off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>linear</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>equalized</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation type="unfinished">CLAHE</translation>
    </message>
    <message>
        <source>greyscale</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>inverted</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ironbow</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>rainbow</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>viridis</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display enhancement on (%1, %2, %3–%4%)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emission spectrum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not bind &apos;%1&apos;:

%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MCP server stopped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not start the MCP server.

%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MCP server on 127.0.0.1:%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MCP :%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera trajectory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera keyframe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wavelength</source>
        <translation type="unfinished">Wavelength</translation>
    </message>
    <message>
        <source>Camera simulation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not read the current frame.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thermal time</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Target samples</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vertex colours</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vertex colours: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky distribution: Prague (2021)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>default dataset</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague sky: %1, visibility %2 km</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague sky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Will export an EXR when the target is reached</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Automatic export off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The stored MCP port (%1) is not a port number from 1 to 65535. Start Studio with --mcp=PORT to set it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Field of view</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hyperspectral cube range</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thermal parameters</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Workspace: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The renderer failed to start</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Renderer Unavailable</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendering stopped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendering Stopped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Recording a frame failed, so the viewport has stopped rendering this scene. The log has the reason. Reopen the scene to render it again.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Building thermal epoch %1 of %2…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Local space</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>World space</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Open...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open &amp;Recent</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Save</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save &amp;As...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export &amp;Image (raw render)...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Fusion Dataset...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render Hyperspectral &amp;Cube...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trace every band to completion and stream the cube to disk</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render Se&amp;quence...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render this scene once per step of a temperature sweep</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Thermal &amp;Elements (CSV)...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write the solved temperature per triangle at the hour on screen, with the material properties the solve actually used.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write the accumulated render without display mapping.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save Screensho&amp;t (as displayed)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write what the viewport shows, display mapping included.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Transform</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Translate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Rotate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Scale</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Local Space</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transform along the object&apos;s own axes instead of the world&apos;s</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Invert Selection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Paste</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Paste as instances: geometry and materials stay shared with the source.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>D&amp;uplicate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>De&amp;lete</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Preferences...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Workspace</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Panels</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Reset Layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Theme</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Reset View</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Frame Selected</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orbit around the selection and pull back to fit it</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Frame &amp;All</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Orthographic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Parallel projection: edges stay parallel and two things the same size measure the same at any depth</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Front</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Back</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ri&amp;ght</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Left</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Top</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Botto&amp;m</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Debug Visualization</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Affects the viewport and screenshots only; exported images keep their raw values.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Show &amp;Grid</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ground grid overlay in the viewport; does not affect renders or accumulation.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Adaptive Resolution During Motion</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trace fewer pixels while the camera or a gizmo is being dragged, for a smoother viewport. The image sharpens again when the gesture ends; exported images are never affected.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Discard the accumulated samples and render from scratch</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Resume Render</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Carry on from the samples already accumulated</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reset &amp;Accumulation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Quality</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Spectral Mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Vertex Colours</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Create Default Timeline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Capture Camera Keyframe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add Camera Keyframe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Update Camera Keyframe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Delete Camera Keyframe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Play / Pause</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Run the clock. Which of the two playback modes it uses is the panel&apos;s Mode setting.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pre&amp;vious Tick</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Next Tick</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Go to &amp;Start</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Go to &amp;End</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Loop</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Main Toolbar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Assign Measured Spectrum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bind the material selected in the scene to the spectrum highlighted in the Spectral Library, replacing anything already bound</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add Spectral &amp;Endmember</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add the highlighted spectrum alongside the ones already bound, so the surface renders as a mixture of measured materials</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Prague (2021)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The Prague sky model: sky radiance and sun and view-path transmittance from a dataset file. With the NN atmosphere on, the NN sky is used instead</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prague Sky &amp;Dataset...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose the Prague sky model&apos;s dataset file (.dat), downloaded from the model&apos;s GitHub page</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral Material &amp;Generator</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;MCP Server</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Let an agent drive Studio over a local connection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Keyboard Shortcuts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reading &amp;Debug Output</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hover the viewport to inspect</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1[*] — Quantiloom Studio</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The scene configuration has been modified. Save your changes?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(none)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clear List</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Scene or Configuration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scenes and Configurations (*.toml *.gltf *.glb *.usd *.usda *.usdc *.usdz);;TOML Configuration (*.toml);;glTF Files (*.gltf *.glb);;OpenUSD Files (*.usd *.usda *.usdc *.usdz);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No such file: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to load configuration: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loading %1...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save Configuration As</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>TOML Configuration (*.toml)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to write configuration: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No Scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open a scene before rendering a cube.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open a scene before rendering a sequence.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No Thermal Solve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turn the thermal solve on before exporting its elements: this writes the field the solver produced, and without a solve there is none. A scene whose temperatures were typed rather than solved is already in the configuration.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Thermal Elements</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CSV files (*.csv);;All files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write the thermal elements:

%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wrote the thermal elements at %1 h to %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open a scene before exporting camera products.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>EXR Image (*.exr);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Image (raw render)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to capture the image. Make sure a scene is loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exported %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to save the image:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open a scene before exporting a fusion dataset.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display &amp;Enhancement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Pause Render</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stop tracing, keeping the samples so far</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ti&amp;meline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Key the viewport&apos;s camera at the clock&apos;s time; with a key selected, replace it</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Other mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Remove Spectral Endmember</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Drop the endmember selected in the Spectral Library&apos;s list</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Lighting</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose &amp;Environment Map...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Light from Environment Map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Clear Environment Map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Illuminant</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Camera Simulation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render through the physical camera on the Camera panel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Thermal Solve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solve surface temperatures over the simulated day</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>E&amp;xport EXR When Target Is Reached</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Writes beside the open configuration, named after it and the sample count. Has no effect in Infinite mode, which has no target to reach.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load Comparison &amp;Reference...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Compare with Current Frame</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bias, RMSE, 95th percentile and worst pixel of the frame on screen against the reference, in the Comparison panel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This file no longer exists:
%1

Remove it from the recent files?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render in Progress</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>An offline render is still running. Stop it, or wait for it to finish, before closing Quantiloom Studio.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Still opening %1 — try again when it has loaded</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fusion Export</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera</source>
        <translation type="unfinished">Camera</translation>
    </message>
    <message>
        <source>Could not restore the viewport camera: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not restore the camera product request: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Exported %n camera product(s) to %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Open a scene before exporting an image.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendering (infinite)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendering from scratch to %1 samples</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Resuming from %1 samples (infinite)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Resuming from %1 samples to %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendering stopped at %1 samples</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render complete, but the image could not be captured</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render complete, but %1 could not be created</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render complete — %1 samples, exported to %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render complete, but the export to %1 failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orthographic projection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Perspective projection</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Framed %n object(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Framed the scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Layout reset for %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to capture the screenshot. Make sure a scene is loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to create the screenshot directory:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to save the EXR file:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The EXR was saved but the PNG failed:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;h3&gt;Quantiloom&lt;/h3&gt;&lt;p&gt;Version %1&lt;/p&gt;&lt;p&gt;A spectral renderer with hardware ray tracing support.&lt;/p&gt;&lt;p&gt;Features:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;Hardware ray tracing&lt;/li&gt;&lt;li&gt;Spectral rendering&lt;/li&gt;&lt;li&gt;PBR materials with spectral extensions&lt;/li&gt;&lt;li&gt;Atmospheric scattering&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Copyright (c) 2025-2026 blitzcolo&lt;/p&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Right-drag</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orbit the camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Middle-drag</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pan the camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wheel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Zoom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>W / A / S / D</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fly the camera</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Q / E</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Move the camera down / up</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shift</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fine control while dragging</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>G</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Translate mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>R</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rotate mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>T</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scale mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Space</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Toggle world / local space</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Escape</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cancel the drag, then clear the selection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Left-drag</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transform the selection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hover</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read the pixel under the cursor in debug modes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preferences saved</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to load environment map: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Environment map cleared</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lighting from %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Environment map off — it contributes no light</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wavelength: %1 nm</source>
        <translation>Wavelength: %1 nm</translation>
    </message>
    <message>
        <source>Camera history reset</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>-- spp/s</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 spp/s</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples accumulated per second of wall clock</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples per second of wall clock. %1 frames/s, %2 ms per frame, %3 ms of it on the GPU</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples per second of wall clock. %1 frames/s, %2 ms per frame</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Accumulation reset</source>
        <translation>Accumulation reset</translation>
    </message>
    <message>
        <source>&amp;Redo %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(%1,%2) %3 K</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select a debug mode to inspect pixels</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2</source>
        <translation type="unfinished">%1 %2</translation>
    </message>
    <message>
        <source>(%1,%2) %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(%1,%2) read failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scene Load Failed</source>
        <translation>Scene Load Failed</translation>
    </message>
    <message>
        <source>Failed to load scene</source>
        <translation>Failed to load scene</translation>
    </message>
    <message>
        <source>%1 objects selected</source>
        <translation type="vanished">%1 objects selected</translation>
    </message>
    <message>
        <source>[G] Translate</source>
        <translation>[G] Translate</translation>
    </message>
    <message>
        <source>[R] Rotate</source>
        <translation>[R] Rotate</translation>
    </message>
    <message>
        <source>[T] Scale</source>
        <translation>[T] Scale</translation>
    </message>
    <message>
        <source>Screenshot Failed</source>
        <translation>Screenshot Failed</translation>
    </message>
    <message>
        <source>Screenshot failed</source>
        <translation>Screenshot failed</translation>
    </message>
    <message>
        <source>Screenshot failed (EXR)</source>
        <translation>Screenshot failed (EXR)</translation>
    </message>
    <message>
        <source>Screenshot Warning</source>
        <translation>Screenshot Warning</translation>
    </message>
    <message>
        <source>Screenshot saved (EXR only): %1</source>
        <translation>Screenshot saved (EXR only): %1</translation>
    </message>
    <message>
        <source>Screenshot saved: %1.{exr,png}</source>
        <translation>Screenshot saved: %1.{exr,png}</translation>
    </message>
    <message>
        <source>Thermal solve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Camera simulation enabled</source>
        <translation>Camera simulation enabled</translation>
    </message>
    <message>
        <source>Camera simulation disabled</source>
        <translation>Camera simulation disabled</translation>
    </message>
    <message>
        <source>Camera configuration updated</source>
        <translation>Camera configuration updated</translation>
    </message>
    <message>
        <source>Camera display reprocess failed: %1</source>
        <translation>Camera display reprocess failed: %1</translation>
    </message>
    <message>
        <source>Camera display updated</source>
        <translation>Camera display updated</translation>
    </message>
    <message>
        <source>Camera configuration</source>
        <translation>Camera configuration</translation>
    </message>
    <message>
        <source>Camera display</source>
        <translation>Camera display</translation>
    </message>
    <message>
        <source>Camera parameters</source>
        <translation>Camera parameters</translation>
    </message>
    <message>
        <source>Export Camera &amp;Products...</source>
        <translation>Export Camera &amp;Products...</translation>
    </message>
    <message>
        <source>Commit one device acquisition and write every enabled product (RAW DN, corrected signal, band measurement, apparent temperature, display) with its units and calibration status.</source>
        <translation>Commit one device acquisition and write every enabled product (RAW DN, corrected signal, band measurement, apparent temperature, display) with its units and calibration status.</translation>
    </message>
    <message>
        <source>Export Camera Products</source>
        <translation>Export Camera Products</translation>
    </message>
    <message>
        <source>Camera Disabled</source>
        <translation>Camera Disabled</translation>
    </message>
    <message>
        <source>Turn the camera simulation on before exporting its products: the products are what the device measured, and with the camera off there is no device.</source>
        <translation>Turn the camera simulation on before exporting its products: the products are what the device measured, and with the camera off there is no device.</translation>
    </message>
    <message>
        <source>Could not update the camera product request:
%1</source>
        <translation>Could not update the camera product request:
%1</translation>
    </message>
    <message>
        <source>Could not capture the camera products:
%1</source>
        <translation>Could not capture the camera products:
%1</translation>
    </message>
    <message>
        <source>The acquisition completed but no product was enabled in the camera&apos;s product request.</source>
        <translation>The acquisition completed but no product was enabled in the camera&apos;s product request.</translation>
    </message>
    <message>
        <source>Exported %1 camera product(s) to %2</source>
        <translation type="vanished">Exported %1 camera product(s) to %2</translation>
    </message>
    <message>
        <source>&amp;Resolution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render at a width and height of your choosing</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Follow Viewport</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render at the viewport's pixel size times the scale, instead of a fixed size</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fit to &amp;View</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>On: the render is scaled to fit the viewport, up or down. Off: one render pixel per screen pixel, with scrollbars when it is larger than the viewport.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom Resolution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Width:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Virtual &amp;Ground</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A grey ground plane below the horizon, lit by the sun and sky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky &amp;Distribution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Hosek-Wilkie</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Isotropic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Virtual ground on</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Virtual ground off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky distribution: Hosek-Wilkie</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky distribution: isotropic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Virtual ground</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky distribution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Show &amp;Sun Disk</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Draw the sun over the sky as a viewing aid. It is never part of the render: exports, pixel readings and the comparison never contain it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Path tracing</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>all</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Path tracing: max depth %1, %2 sky estimator, radiance terms: %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Path Tracing</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Max Path &amp;Depth</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The most scattering events one camera ray carries. 0 shades the primary hit with its local terms only.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky &amp;Estimator</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Traced (plain path tracer)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Residual (analytic sky + traced residual)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky &amp;Visibility</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scale the sky&apos;s control variate by each triangle&apos;s measured sky visibility: the same mean, less noise indoors</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky P&amp;ortals (Interiors)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Aim part of an indoor bounce through the scene&apos;s thin panes of glass: the same mean, less noise in a room lit through windows, about 10-15% slower</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radiance &amp;Terms</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;All Terms</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Emission</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Sun</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>S&amp;ky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Indirect</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Background</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;View Path</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;Other</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Which radiance terms the primary vertex keeps. Unticking some takes the render apart and changes the image on purpose; RGB mode has no term split</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display mapping: %1, %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display mapping</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display &amp;Mapping</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MaterialEditorPanel</name>
    <message>
        <source>Material</source>
        <translation type="unfinished">Material</translation>
    </message>
    <message>
        <source>No material selected</source>
        <translation>No material selected</translation>
    </message>
    <message>
        <source>Base Color</source>
        <translation type="vanished">Base Color</translation>
    </message>
    <message>
        <source>PBR Properties</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissive</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectrum:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Level:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None — expand the RGB through D65</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Match the RGB&apos;s luminance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Absolute (W·m⁻²·sr⁻¹·nm⁻¹)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>An RGB triple is not a lamp. Without a spectrum the renderer expands the colour above through D65 — a convention, defined only over 380–780 nm, that nothing measured. The infrared bands read no emissive RGB at all, so a light is invisible to them until a spectrum is bound here.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Every built-in but the blackbody family is a relative distribution with no absolute level, so by default the spectrum supplies the shape and the RGB above supplies the brightness — swapping lamps then recolours the scene without re-exposing it. Choose Absolute for a calibrated measurement, where the level is the datum. Absolute is required outside the visible: luminance is a property of the CIE observer, which sees nothing at 10 µm.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR Properties (Thermal)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fraction of blackbody radiation emitted (0 = reflective, 1 = perfect emitter)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fraction of radiation transmitted through the material (0 = opaque)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Object temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> K</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature of this material. 0 uses the scene ambient; roughly 293 K is room temperature and 310 K is human skin.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Temperature map:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Image whose red channel carries the temperature field, normalised to [0, 1] and mapped to kelvin by the scale and offset below. Leave empty to use the single object temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map range:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Kelvin spanned by the full [0, 1] of the map. The map is stored as 8 bits, so this divided by 255 is the smallest temperature difference it can hold.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map floor:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Temperature a map value of 0 stands for.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thermal Properties (Solver)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not solved</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> m</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Conductivity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How fast heat moves through the material. Zero leaves this surface out of the solve, keeping whatever temperature it was given.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Density:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>With the specific heat and the thickness, this is the thermal mass -- how much heat the surface has to gain to warm by a degree.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specific heat:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Heat one kilogram needs to warm by one kelvin.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thickness:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How deep the slab is. A thin sheet follows the air within minutes; a masonry wall takes hours, and is still warm after sunset.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convection:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exchange with the air. About 5 in still air, 25 in a brisk wind.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solar absorptivity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fraction of sunlight absorbed. Not the infrared emissivity: fresh snow absorbs almost no sunlight and radiates nearly as a blackbody.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wetness factor:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How much of the surface evaporates: 0 for dry, 1 for open water. Evaporation is why a lawn is ten degrees cooler than the pavement beside it under the same sun.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exposed on both sides</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A panel, a sign, a tent: one thin slab with sky on both faces, modelled as two sheets of triangles. Without this the two sheets are solved as separate slabs each insulated against a wall that is not there, so a panel in the sun comes out as hot as if it were bolted to masonry. The rows below then have no interior to describe.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Adiabatic (nothing behind)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Held at a temperature</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convects to what is behind</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Back face:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Derive from measured reflectance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>One minus the reflectance weighted by the scene&apos;s sun and sky, computed by the renderer from the material&apos;s bound spectra. Untick to write a value by hand.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transmission and Volume</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transmission:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How much light passes through rather than reflecting. 0 is opaque.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Index of refraction: 1.0 air, 1.33 water, 1.5 glass, 2.4 diamond.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dispersion:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reciprocal Abbe number — how much the index varies with wavelength. 0 is no dispersion; this is what splits white light in a prism, and it is only visible in the spectral modes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Attenuation distance:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Distance inside the medium at which light reaches the attenuation colour (Beer-Lambert). 0 means no absorption at all.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Attenuation colour:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sheen</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sheen colour:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Colour and strength of the microfibre lobe — velvet, felt, brushed cloth. Black is no sheen, which is the default. The lobe is brightest where the surface turns away from the camera, so it reads as a rim rather than a highlight.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sheen roughness:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How spread out the fibre scattering is. Low values give a tight bright rim, high values a broad sheen over the whole surface. Independent of the roughness above, which describes the surface under the fibres.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface extensions</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specular:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How much dielectric reflection this surface has, from none to the full amount its refractive index implies. The default is 1, not 0 — lowering it removes the highlight a plastic or a painted surface would otherwise have. Metals are unaffected.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specular colour:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tints the dielectric reflection. White leaves it alone. Black removes the highlight seen head-on while leaving the rim at grazing angles, which is how some fabrics are authored.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Anisotropy:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stretches the highlight along the surface&apos;s tangent — brushed metal, hair, vinyl. Zero is a round highlight. This only ever roughens the one direction; it never sharpens the other.

A mesh with no tangent data gets an arbitrary direction, and the log says so when it happens.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Anisotropy rotation:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turns the stretch direction, in radians, counter-clockwise from the tangent. Has no visible effect while the strength above is zero.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clearcoat:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A thin lacquer over everything else — car paint, varnished wood. It adds its own reflection and dims what is underneath, emission included, by exactly what it reflects away.

In the thermal bands this does nothing on its own: a lacquer&apos;s visible 4% reflectance is fiction at 10 microns, so those bands act on a measured curve or not at all.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clearcoat roughness:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How polished the coat is, independent of the surface beneath it. Zero is a mirror finish.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Diffuse transmission:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Light scattered through the surface and out the other side — leaves, paper, thin porcelain. It takes energy from the diffuse reflection rather than adding to it, so at 1 the surface reflects no diffuse at all and is only lit from behind.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transmission colour:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tints what passes through. White passes everything the factor allows.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Alpha mode:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Opaque</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mask (cut-out)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Blend</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How the base colour&apos;s alpha is read.

Opaque ignores it. Mask makes a hole wherever alpha falls below the cutoff — a crisp edge, which is what foliage and chain-link want. Blend treats alpha as partial coverage and resolves it across samples, so it looks grainy until the render settles.

A hole is a hole in every band: in the infrared you see whatever is behind it, at that thing&apos;s own temperature.

This has no effect on a material that also has transmission — refraction and coverage are different things, and applying both would remove the surface twice.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Alpha cutoff:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Where Mask puts the boundary. Alpha at or above this is surface, below it is hole. Ignored by the other two modes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Base Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scene ambient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose a temperature map image</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Temperature behind:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> W/(m·K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> kg/m³</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> J/(kg·K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> W/(m²·K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source> W/m²</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This material carries full spectral IR curves from the material generator. The three values below are a two-point summary of them; editing one replaces the curves.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Replace spectral curves?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This material&apos;s infrared response is stored as full spectral curves. Editing this value replaces them with two constant sample points.

Replace the curves?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select Base Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No spectrum: the RGB above is expanded as sigmoid(rgb) × D65, which is a convention rather than a measurement and is defined only over 380–780 nm. The SWIR, NIR, MWIR and LWIR bands read no emissive RGB, so this light does not exist for them.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Measured over %1–%2 nm. Emission is zero outside that span, never held flat, so a band beyond it renders this light dark rather than inventing output for it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This one stops at the visible: use blackbody_&lt;T&gt;k for an infrared band, which is a formula and spans every band.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bound to &apos;%1&apos;. Emission is zero outside the table&apos;s own span, never held flat.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Temperature Map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Images (*.png *.exr *.tif *.tiff *.hdr *.jpg);;All files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No map: this surface is one temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Map covers %1 K to %2 K in steps of %3 K. A changed path takes effect when the scene is reloaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not solved: this surface keeps the temperature it is given.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Time constant about %1 h: how long this surface takes to follow a change in the air around it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Warning: ε + τ &gt; 1 (violates energy conservation)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reflectance ρ = %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Attenuation Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specular Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Diffuse Transmission Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sheen Colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissivity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transmittance:</source>
        <translation type="unfinished">Transmittance:</translation>
    </message>
    <message>
        <source>Set IR properties for thermal rendering</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Metallic:</source>
        <translation>Metallic:</translation>
    </message>
    <message>
        <source>Roughness:</source>
        <translation>Roughness:</translation>
    </message>
    <message>
        <source>Temperature of whatever is behind the surface -- a room, usually. Read when the back face is held at it or convects to it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Back-face convection:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exchange between the back face and what is behind it. Lower than the front&apos;s: still air in a closed bay rather than wind. Read only when the back face convects.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Internal heat:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A flux entering from behind: an engine, a battery, a compartment. The only way a shaded surface can be the warmest thing in an infrared scene. Absorbed without trace by a back face that is held at a temperature.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IOR:</source>
        <translation>IOR:</translation>
    </message>
</context>
<context>
    <name>OfflineExport</name>
    <message>
        <source>could not write %1</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <source>Preferences</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Theme:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Language</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Interface language:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Screenshots and image export</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save location:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation type="unfinished">Browse...</translation>
    </message>
    <message>
        <source>Restore Defaults</source>
        <translation type="unfinished">Restore Defaults</translation>
    </message>
    <message>
        <source>Screenshots are written as a matching pair, named YYYY-MM-DD_HH-MM-SS-mmm:
• EXR — the displayed image at full precision, including display mapping
• PNG — an 8-bit sRGB preview
File → Export Image writes the unmapped render instead.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select screenshot save location</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PropertiesPanel</name>
    <message>
        <source>Properties</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing selected.
Pick a node or a material in the scene tree.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transform</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Position:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rotation (°):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edit Material</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n nodes selected. Drag in the viewport to transform them together.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <source>Quantiloom SDK mismatch</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is not a port number from 1 to 65535. The MCP server was not started.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No GPU on this machine has what the renderer needs:

%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The renderer could not start:

%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render context not initialized</source>
        <translation type="unfinished">Render context not initialized</translation>
    </message>
    <message>
        <source>Compiling shaders — first run may take a few minutes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scene loaded successfully</source>
        <translation type="unfinished">Scene loaded successfully</translation>
    </message>
    <message>
        <source>Failed to load scene: %1</source>
        <translation type="unfinished">Failed to load scene: %1</translation>
    </message>
    <message>
        <source>Failed to load configuration: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Scene loaded with %n warning(s): %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The renderer is not ready yet.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>RenderSettingsPanel</name>
    <message>
        <source>Status</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Quality</source>
        <translation>Quality</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render</source>
        <translation type="unfinished">Render</translation>
    </message>
    <message>
        <source>Accumulated samples:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Target samples:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom samples:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render resolution:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Follows the viewport size.</source>
        <translation type="vanished"></translation>
    </message>
    <message>
        <source>Scene</source>
        <translation type="unfinished">Scene</translation>
    </message>
    <message>
        <source>Vertex colours:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Whether the model&apos;s vertex colours (glTF COLOR_0) tint its surfaces. A Minecraft export keeps the biome tint of grass, leaves and water there. Changing it reloads the scene.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display Mapping</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Actions</source>
        <translation type="unfinished">Actions</translation>
    </message>
    <message>
        <source>Reset Accumulation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clear accumulated samples and restart rendering</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Image...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save the raw render, without display mapping</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export EXR when the target is reached</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Writes beside the open configuration, named after it and the sample count. Has no effect in Infinite mode, which has no target to reach.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No scene loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Only available for Minecraft scenes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This Minecraft scene carries no vertex colours (COLOR_0).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>In effect: on (biome tint from COLOR_0)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not in effect</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 / %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 / ∞</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 x %2</source>
        <translation type="vanished"></translation>
    </message>
    <message>
        <source>Resolution</source>
        <translation>Resolution</translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fixed resolution</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Follow viewport</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fixed renders at exactly the size below, however large the viewport is. Follow viewport renders at the viewport's pixel size times the scale.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preset:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Width:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Height:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Follow scale:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fit to view</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>On: the render is scaled to fit the viewport, up or down. Off: one render pixel per screen pixel, with scrollbars when it is larger than the viewport.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The size the renderer is tracing at now, and how much the viewport magnifies it (100% is one render pixel per screen pixel).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 x %2  -  zoom %3%</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Path tracing</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Max path depth:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The most scattering events one camera ray carries, 0 to 8. 0 shades the primary hit with its local terms only; what lies past the cut is the analytic sky, not black. Changes the image on purpose.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky estimator:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Residual (analytic sky + traced residual)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Traced (plain path tracer)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How a vertex owes the sky it reflects. Residual: an analytic sky term plus a traced occlusion residual. Traced: no analytic term, the bounce ray carries all of it, as in a plain path tracer. Changes the image on purpose. RGB mode has no traced estimator and keeps Residual.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky visibility</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scales the sky&apos;s control variate by each triangle&apos;s measured sky visibility. The same mean with less noise indoors; it moves noise, not the image.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky portals (interiors)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Aims part of an indoor diffuse bounce through the scene&apos;s thin panes of glass. Helps rooms lit through windows and costs about 10-15% in time; it moves noise, not the mean.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radiance terms:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Which radiance terms the primary vertex keeps. All checked is the normal image; unchecking some takes the render apart and changes the image on purpose. RGB mode has no term split and always renders all of them.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emission</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Indirect</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Background</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>View path</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Other</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SceneTreePanel</name>
    <message>
        <source>Meshes</source>
        <translation>Meshes</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Name</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Type</translation>
    </message>
    <message>
        <source>Scene</source>
        <translation>Scene</translation>
    </message>
    <message>
        <source>Group</source>
        <translation>Group</translation>
    </message>
    <message>
        <source>Nodes (%1)</source>
        <translation>Nodes (%1)</translation>
    </message>
    <message>
        <source>Materials (%1)</source>
        <translation>Materials (%1)</translation>
    </message>
    <message>
        <source>Textures (%1)</source>
        <translation>Textures (%1)</translation>
    </message>
    <message>
        <source>Node</source>
        <translation>Node</translation>
    </message>
    <message>
        <source>Filter by name...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open a scene to see its contents.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Node %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material</source>
        <translation>Material</translation>
    </message>
    <message>
        <source>Texture %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Statistics</source>
        <translation>Statistics</translation>
    </message>
    <message>
        <source>Info</source>
        <translation>Info</translation>
    </message>
    <message>
        <source>Triangles</source>
        <translation>Triangles</translation>
    </message>
    <message>
        <source>Vertices</source>
        <translation>Vertices</translation>
    </message>
</context>
<context>
    <name>SdkGuard</name>
    <message>
        <source>%1 next to the executable is not the library this build was linked against.

Loaded:       %2
Built against: %3

The SDK&apos;s public types are source-compatible but not binary-compatible across updates, so continuing would be undefined behaviour with no visible error. Rebuild:

    %4</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The Quantiloom SDK at %1 has been reinstalled since this executable was built. This run uses the older library and will not reflect the current core.

Rebuild with:
    %2</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SensorPanel</name>
    <message>
        <source>Camera</source>
        <translation>Camera</translation>
    </message>
    <message>
        <source>Generic CMOS (visible, Bayer, global)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generic InGaAs (SWIR, mono)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generic cooled photon IR (MWIR, mono)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generic uncooled thermal IR (LWIR, mono)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Allied Vision Alvium 1800 U-507 (mono)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Allied Vision Alvium 1800 U-507 (colour)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hamamatsu C12741-11 (−60 °C)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hamamatsu C12741-11 (−70 °C)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Detector</source>
        <translation>Detector</translation>
    </message>
    <message>
        <source>Optics</source>
        <translation>Optics</translation>
    </message>
    <message>
        <source>Readout</source>
        <translation>Readout</translation>
    </message>
    <message>
        <source>Photon Detector</source>
        <translation>Photon Detector</translation>
    </message>
    <message>
        <source>Thermal Detector</source>
        <translation>Thermal Detector</translation>
    </message>
    <message>
        <source>Image Signal Processor</source>
        <translation>Image Signal Processor</translation>
    </message>
    <message>
        <source>Infrared Display</source>
        <translation>Infrared Display</translation>
    </message>
    <message>
        <source>Coverage and Calibration</source>
        <translation>Coverage and Calibration</translation>
    </message>
    <message>
        <source>Thermography</source>
        <translation>Thermography</translation>
    </message>
    <message>
        <source>Display Grading</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Display Noise</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Enable Camera Simulation</source>
        <translation>Enable Camera Simulation</translation>
    </message>
    <message>
        <source>Auto (Airy)</source>
        <translation>Auto (Airy)</translation>
    </message>
    <message>
        <source>Photon Shot Noise (Poisson)</source>
        <translation>Photon Shot Noise (Poisson)</translation>
    </message>
    <message>
        <source>Enable Read Noise</source>
        <translation>Enable Read Noise</translation>
    </message>
    <message>
        <source>Enable Dark Current</source>
        <translation>Enable Dark Current</translation>
    </message>
    <message>
        <source>Fixed Pattern Noise (FPN)</source>
        <translation>Fixed Pattern Noise (FPN)</translation>
    </message>
    <message>
        <source>Enable NUC</source>
        <translation>Enable NUC</translation>
    </message>
    <message>
        <source>Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>From lens transmission</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto Exposure</source>
        <translation>Auto Exposure</translation>
    </message>
    <message>
        <source>Auto White Balance</source>
        <translation>Auto White Balance</translation>
    </message>
    <message>
        <source>Denoise</source>
        <translation>Denoise</translation>
    </message>
    <message>
        <source>Sharpen</source>
        <translation>Sharpen</translation>
    </message>
    <message>
        <source>Empirical Display Noise</source>
        <translation>Empirical Display Noise</translation>
    </message>
    <message>
        <source>Temporal Drift</source>
        <translation>Temporal Drift</translation>
    </message>
    <message>
        <source>Write a temperature map when rendering</source>
        <translation>Write a temperature map when rendering</translation>
    </message>
    <message>
        <source>Custom (current values)</source>
        <translation>Custom (current values)</translation>
    </message>
    <message>
        <source>Photon counting</source>
        <translation>Photon counting</translation>
    </message>
    <message>
        <source>Thermal (bolometer)</source>
        <translation>Thermal (bolometer)</translation>
    </message>
    <message>
        <source>Monochrome</source>
        <translation>Monochrome</translation>
    </message>
    <message>
        <source>Multi-channel</source>
        <translation>Multi-channel</translation>
    </message>
    <message>
        <source>Global</source>
        <translation>Global</translation>
    </message>
    <message>
        <source>Rolling</source>
        <translation>Rolling</translation>
    </message>
    <message>
        <source>Linear AGC</source>
        <translation>Linear AGC</translation>
    </message>
    <message>
        <source>Histogram Equalize</source>
        <translation>Histogram Equalize</translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation>CLAHE</translation>
    </message>
    <message>
        <source>White-hot</source>
        <translation>White-hot</translation>
    </message>
    <message>
        <source>Black-hot</source>
        <translation>Black-hot</translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation>Ironbow</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <translation>Rainbow</translation>
    </message>
    <message>
        <source>Viridis</source>
        <translation>Viridis</translation>
    </message>
    <message>
        <source>Preset:</source>
        <translation type="unfinished">Preset:</translation>
    </message>
    <message>
        <source>A device to start from. Editing any value afterwards makes the camera Custom.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Detector Type:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Photon detectors count electrons; thermal detectors (bolometers) respond to absorbed power with a time constant.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Colour Filter Array:</source>
        <translation>Colour Filter Array:</translation>
    </message>
    <message>
        <source>How one scalar per pixel maps to colour channels. Monochrome reads one channel; Bayer patterns alternate R/G/B filters; multi-channel reads up to three channels per pixel.</source>
        <translation>How one scalar per pixel maps to colour channels. Monochrome reads one channel; Bayer patterns alternate R/G/B filters; multi-channel reads up to three channels per pixel.</translation>
    </message>
    <message>
        <source>Focal Length:</source>
        <translation>Focal Length:</translation>
    </message>
    <message>
        <source>Lens focal length. With the pixel pitch it sets the angular size of a pixel, and so how much of the scene one pixel averages.</source>
        <translation>Lens focal length. With the pixel pitch it sets the angular size of a pixel, and so how much of the scene one pixel averages.</translation>
    </message>
    <message>
        <source>Aperture:</source>
        <translation>Aperture:</translation>
    </message>
    <message>
        <source>f-number, focal length divided by entrance pupil diameter. Lower collects more light: irradiance on the detector goes as 1/(1 + 4 f-number squared).</source>
        <translation>f-number, focal length divided by entrance pupil diameter. Lower collects more light: irradiance on the detector goes as 1/(1 + 4 f-number squared).</translation>
    </message>
    <message>
        <source>Pixel Pitch:</source>
        <translation>Pixel Pitch:</translation>
    </message>
    <message>
        <source>Centre-to-centre spacing of the detector elements. Sets how much area collects photons for one pixel.</source>
        <translation>Centre-to-centre spacing of the detector elements. Sets how much area collects photons for one pixel.</translation>
    </message>
    <message>
        <source>PSF Width:</source>
        <translation>PSF Width:</translation>
    </message>
    <message>
        <source>Gaussian blur width of the point spread function, in pixels. Auto derives it from the aperture and wavelength; setting it here holds the blur fixed while the aperture varies, and 0 disables it.</source>
        <translation>Gaussian blur width of the point spread function, in pixels. Auto derives it from the aperture and wavelength; setting it here holds the blur fixed while the aperture varies, and 0 disables it.</translation>
    </message>
    <message>
        <source>Focal length in pixels, as a calibration reports it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lens Temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lens Emissivity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How much the optics emit in the detector&apos;s band. At its minimum it is derived as one minus each channel&apos;s lens transmission, which the channels must then carry.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shutter:</source>
        <translation>Shutter:</translation>
    </message>
    <message>
        <source>Global exposes every pixel at once; rolling exposes row by row, which shears moving edges by the row delay.</source>
        <translation>Global exposes every pixel at once; rolling exposes row by row, which shears moving edges by the row delay.</translation>
    </message>
    <message>
        <source>Row Delay:</source>
        <translation>Row Delay:</translation>
    </message>
    <message>
        <source>Time between the starts of consecutive rows under a rolling shutter. The exposure of the last row starts this much later than the first.</source>
        <translation>Time between the starts of consecutive rows under a rolling shutter. The exposure of the last row starts this much later than the first.</translation>
    </message>
    <message>
        <source>Exposure Time:</source>
        <translation>Exposure Time:</translation>
    </message>
    <message>
        <source>How long the detector collects per frame. Longer gathers more signal and more dark current with it.</source>
        <translation>How long the detector collects per frame. Longer gathers more signal and more dark current with it.</translation>
    </message>
    <message>
        <source>Frame Period:</source>
        <translation>Frame Period:</translation>
    </message>
    <message>
        <source>Time from one frame&apos;s exposure midpoint to the next; the reciprocal is the frame rate.</source>
        <translation>Time from one frame&apos;s exposure midpoint to the next; the reciprocal is the frame rate.</translation>
    </message>
    <message>
        <source>Analog Gain:</source>
        <translation>Analog Gain:</translation>
    </message>
    <message>
        <source>Gain applied before the converter. Multiplies signal and read noise together, so it does not add information -- it trades well depth for brightness.</source>
        <translation>Gain applied before the converter. Multiplies signal and read noise together, so it does not add information -- it trades well depth for brightness.</translation>
    </message>
    <message>
        <source>Conversion Gain:</source>
        <translation>Conversion Gain:</translation>
    </message>
    <message>
        <source>Electrons per digital number. Lower means finer steps, at the cost of clipping sooner.</source>
        <translation>Electrons per digital number. Lower means finer steps, at the cost of clipping sooner.</translation>
    </message>
    <message>
        <source>Black Level:</source>
        <translation>Black Level:</translation>
    </message>
    <message>
        <source>Digital number the converter reports for a pixel that collected nothing. Everything below it clips to zero.</source>
        <translation>Digital number the converter reports for a pixel that collected nothing. Everything below it clips to zero.</translation>
    </message>
    <message>
        <source>ADC Bits:</source>
        <translation>ADC Bits:</translation>
    </message>
    <message>
        <source>Bits out of the analogue-to-digital converter. Sets how finely the electron count is quantised.</source>
        <translation>Bits out of the analogue-to-digital converter. Sets how finely the electron count is quantised.</translation>
    </message>
    <message>
        <source>Full Well:</source>
        <translation>Full Well:</translation>
    </message>
    <message>
        <source>Electrons a pixel can hold before it saturates. Anything brighter clips to white.</source>
        <translation>Electrons a pixel can hold before it saturates. Anything brighter clips to white.</translation>
    </message>
    <message>
        <source>Read Noise:</source>
        <translation>Read Noise:</translation>
    </message>
    <message>
        <source>Noise the readout electronics add per pixel, in electrons RMS. Independent of exposure -- it is what limits the darkest tones.</source>
        <translation>Noise the readout electronics add per pixel, in electrons RMS. Independent of exposure -- it is what limits the darkest tones.</translation>
    </message>
    <message>
        <source>Dark Current:</source>
        <translation>Dark Current:</translation>
    </message>
    <message>
        <source>Electrons generated thermally per second with no light at all. Multiplied by the exposure time, and roughly doubles every 7 K.</source>
        <translation>Electrons generated thermally per second with no light at all. Multiplied by the exposure time, and roughly doubles every 7 K.</translation>
    </message>
    <message>
        <source>PRNU Sigma:</source>
        <translation>PRNU Sigma:</translation>
    </message>
    <message>
        <source>Photo-Response Non-Uniformity: pixel-to-pixel spread in sensitivity, as a fraction. A fixed multiplicative pattern, visible in bright areas.</source>
        <translation>Photo-Response Non-Uniformity: pixel-to-pixel spread in sensitivity, as a fraction. A fixed multiplicative pattern, visible in bright areas.</translation>
    </message>
    <message>
        <source>DSNU Sigma:</source>
        <translation>DSNU Sigma:</translation>
    </message>
    <message>
        <source>Dark Signal Non-Uniformity: pixel-to-pixel spread in dark current, in electrons. A fixed additive pattern, visible in dark areas.</source>
        <translation type="vanished">Dark Signal Non-Uniformity: pixel-to-pixel spread in dark current, in electrons. A fixed additive pattern, visible in dark areas.</translation>
    </message>
    <message>
        <source>NUC Residual:</source>
        <translation>NUC Residual:</translation>
    </message>
    <message>
        <source>Fraction of the fixed pattern the Non-Uniformity Correction leaves behind. 0 removes all of it, which no real calibration does.</source>
        <translation type="vanished">Fraction of the fixed pattern the Non-Uniformity Correction leaves behind. 0 removes all of it, which no real calibration does.</translation>
    </message>
    <message>
        <source>Time Constant:</source>
        <translation>Time Constant:</translation>
    </message>
    <message>
        <source>First-order thermal response time of a pixel. How long a bolometer takes to settle after the scene in front of it changes.</source>
        <translation>First-order thermal response time of a pixel. How long a bolometer takes to settle after the scene in front of it changes.</translation>
    </message>
    <message>
        <source>Responsivity:</source>
        <translation>Responsivity:</translation>
    </message>
    <message>
        <source>Digital numbers out per watt of absorbed scene power. Sets the absolute scale of the thermal chain.</source>
        <translation>Digital numbers out per watt of absorbed scene power. Sets the absolute scale of the thermal chain.</translation>
    </message>
    <message>
        <source>Drift:</source>
        <translation>Drift:</translation>
    </message>
    <message>
        <source>Slow additive drift of the reported value, in DN per second. What makes a microbolometer wander between calibrations.</source>
        <translation>Slow additive drift of the reported value, in DN per second. What makes a microbolometer wander between calibrations.</translation>
    </message>
    <message>
        <source>NETD:</source>
        <translation>NETD:</translation>
    </message>
    <message>
        <source>Noise-equivalent temperature difference at the reference temperature, in millikelvin. Only meaningful with the reference temperature and optical condition the datasheet specifies.</source>
        <translation>Noise-equivalent temperature difference at the reference temperature, in millikelvin. Only meaningful with the reference temperature and optical condition the datasheet specifies.</translation>
    </message>
    <message>
        <source>NETD Reference Temperature:</source>
        <translation>NETD Reference Temperature:</translation>
    </message>
    <message>
        <source>Scene temperature the NETD was quoted at. A NETD without its reference temperature attached means nothing.</source>
        <translation>Scene temperature the NETD was quoted at. A NETD without its reference temperature attached means nothing.</translation>
    </message>
    <message>
        <source>Responsivity Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in responsivity of the uncorrected array, as a fraction (one sigma). A fixed multiplicative pattern.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Offset Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in offset of the uncorrected array, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). A fixed additive pattern.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>AE Target Luminance:</source>
        <translation>AE Target Luminance:</translation>
    </message>
    <message>
        <source>Mean display value the auto-exposure loop aims for, as a fraction of the well. The classic 18% grey-card value.</source>
        <translation>Mean display value the auto-exposure loop aims for, as a fraction of the well. The classic 18% grey-card value.</translation>
    </message>
    <message>
        <source>AE Smoothing:</source>
        <translation>AE Smoothing:</translation>
    </message>
    <message>
        <source>Fraction of the computed exposure correction applied per acquisition. Lower damps oscillation at the cost of slower convergence; 1 disables smoothing.</source>
        <translation>Fraction of the computed exposure correction applied per acquisition. Lower damps oscillation at the cost of slower convergence; 1 disables smoothing.</translation>
    </message>
    <message>
        <source>AE Min Exposure:</source>
        <translation>AE Min Exposure:</translation>
    </message>
    <message>
        <source>Shortest exposure the auto-exposure loop may request.</source>
        <translation>Shortest exposure the auto-exposure loop may request.</translation>
    </message>
    <message>
        <source>AE Max Exposure:</source>
        <translation>AE Max Exposure:</translation>
    </message>
    <message>
        <source>Longest exposure the auto-exposure loop may request.</source>
        <translation>Longest exposure the auto-exposure loop may request.</translation>
    </message>
    <message>
        <source>AE Max Gain:</source>
        <translation>AE Max Gain:</translation>
    </message>
    <message>
        <source>Highest analog gain the auto-exposure loop may request.</source>
        <translation>Highest analog gain the auto-exposure loop may request.</translation>
    </message>
    <message>
        <source>White Balance R:</source>
        <translation>White Balance R:</translation>
    </message>
    <message>
        <source>White Balance G:</source>
        <translation>White Balance G:</translation>
    </message>
    <message>
        <source>White Balance B:</source>
        <translation>White Balance B:</translation>
    </message>
    <message>
        <source>Per-channel gain applied before the colour transform. Auto white balance drives these when it is on.</source>
        <translation>Per-channel gain applied before the colour transform. Auto white balance drives these when it is on.</translation>
    </message>
    <message>
        <source>Temperature of the optics. A lens at room temperature emits in the infrared, and a cooled detector counts that emission as background photons -- signal it must subtract and shot noise it cannot. With cos^4 vignetting on, an off-axis pixel collects less of it, exactly as it collects less of the scene. Off leaves the lens out.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dark Signal Non-Uniformity: pixel-to-pixel spread in dark current, in electrons RMS at the reference exposure below. It grows with the exposure as the dark current does, and cannot sensibly exceed the mean dark charge. A pattern that does not grow with exposure is an offset: use Bias Sigma.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>DSNU Reference Exposure:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The exposure the DSNU above was measured at, as a datasheet quotes it. At any other exposure the DSNU is scaled by exposure / reference.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bias Sigma:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in the readout offset, in DN (one sigma). A fixed additive pattern that does not change with exposure -- where a short-exposure datasheet DSNU usually belongs.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column Gain Sigma:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column-to-column spread in gain, as a fraction (one sigma): one value per readout column, shared by every pixel in it -- the striping a column amplifier leaves. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column Offset Sigma:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column-to-column spread in offset, in electrons (one sigma), shared by every pixel in a column. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row Gain Sigma:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row-to-row spread in gain, as a fraction (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row Offset Sigma:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row-to-row spread in offset, in electrons (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fraction of the fixed pattern a two-point Non-Uniformity Correction leaves behind -- every gain and offset deviation, per pixel, per column and per row. 1 is the uncorrected frame, 0 removes all of it, which no real calibration does. Calibration maps, when the config names them, replace this: they are the correction.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column Responsivity Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column-to-column spread in responsivity, as a fraction (one sigma), shared by every pixel in a column -- the striping that dominates an uncooled bolometer&apos;s residual pattern. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column Offset Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Column-to-column spread in offset, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row Responsivity Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row-to-row spread in responsivity, as a fraction (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row Offset Nonuniformity:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Row-to-row spread in offset, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). 0 turns it off.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tone Gamma:</source>
        <translation>Tone Gamma:</translation>
    </message>
    <message>
        <source>Display transfer exponent applied in the ISP. 1 leaves the tone linear.</source>
        <translation>Display transfer exponent applied in the ISP. 1 leaves the tone linear.</translation>
    </message>
    <message>
        <source>Denoise Strength:</source>
        <translation>Denoise Strength:</translation>
    </message>
    <message>
        <source>How hard the ISP denoiser smooths. 0 leaves the image alone even with denoise on.</source>
        <translation>How hard the ISP denoiser smooths. 0 leaves the image alone even with denoise on.</translation>
    </message>
    <message>
        <source>Sharpen Strength:</source>
        <translation>Sharpen Strength:</translation>
    </message>
    <message>
        <source>How hard the ISP sharpening kernel works on edges. 0 leaves the image alone even with sharpen on.</source>
        <translation>How hard the ISP sharpening kernel works on edges. 0 leaves the image alone even with sharpen on.</translation>
    </message>
    <message>
        <source>Hue Offset:</source>
        <translation>Hue Offset:</translation>
    </message>
    <message>
        <source>Rotation applied to the hue of the displayed image, in degrees. 0 leaves hue alone.</source>
        <translation>Rotation applied to the hue of the displayed image, in degrees. 0 leaves hue alone.</translation>
    </message>
    <message>
        <source>Saturation Scale:</source>
        <translation>Saturation Scale:</translation>
    </message>
    <message>
        <source>Multiplier on colour saturation. 0 gives a monochrome display; 1 leaves it alone.</source>
        <translation>Multiplier on colour saturation. 0 gives a monochrome display; 1 leaves it alone.</translation>
    </message>
    <message>
        <source>Value Gamma:</source>
        <translation>Value Gamma:</translation>
    </message>
    <message>
        <source>Exponent applied to the display value after tone mapping. 1 leaves it alone.</source>
        <translation>Exponent applied to the display value after tone mapping. 1 leaves it alone.</translation>
    </message>
    <message>
        <source>Noise Sigma:</source>
        <translation>Noise Sigma:</translation>
    </message>
    <message>
        <source>Sigma of the empirical display noise stream, in display-value units. The pattern is keyed on the acquisition index, so the same acquisition always shows the same noise.</source>
        <translation>Sigma of the empirical display noise stream, in display-value units. The pattern is keyed on the acquisition index, so the same acquisition always shows the same noise.</translation>
    </message>
    <message>
        <source>Drift Sigma:</source>
        <translation>Drift Sigma:</translation>
    </message>
    <message>
        <source>Sigma of the empirical temporal drift stream, in display-value units. Slow frame-to-frame wander on top of the noise.</source>
        <translation>Sigma of the empirical temporal drift stream, in display-value units. Slow frame-to-frame wander on top of the noise.</translation>
    </message>
    <message>
        <source>Tone:</source>
        <translation>Tone:</translation>
    </message>
    <message>
        <source>Contrast operator for the infrared display. Linear AGC is globally monotone and safe to read values off; histogram equalize stretches the whole frame; CLAHE is tile-local and only for finding edges.</source>
        <translation>Contrast operator for the infrared display. Linear AGC is globally monotone and safe to read values off; histogram equalize stretches the whole frame; CLAHE is tile-local and only for finding edges.</translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation>Palette:</translation>
    </message>
    <message>
        <source>Colour map from display value to colour. Changes colour only, never contrast.</source>
        <translation>Colour map from display value to colour. Changes colour only, never contrast.</translation>
    </message>
    <message>
        <source>What the camera is told the surface&apos;s emissivity is. 1 gives apparent temperature, which is what a campaign records when it will not assume one -- and which reads cold for any real surface.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fraction of the surface&apos;s radiation that survives the air between it and the lens. 1 removes the atmosphere from the model, which is right for a short measurement distance.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview: camera simulation off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview: RGB input approximation; device spectrum unavailable</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview: GPU spectral sampling, effective PSF, up to %1 exposure positions</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effective band: %1–%2 nm</source>
        <translation>Effective band: %1–%2 nm</translation>
    </message>
    <message>
        <source>Effective band: not set by this device</source>
        <translation>Effective band: not set by this device</translation>
    </message>
    <message>
        <source>hardware reference</source>
        <translation>hardware reference</translation>
    </message>
    <message>
        <source>calibrated</source>
        <translation>calibrated</translation>
    </message>
    <message>
        <source>generic assumption</source>
        <translation>generic assumption</translation>
    </message>
    <message>
        <source>Calibration status: %1</source>
        <translation>Calibration status: %1</translation>
    </message>
    <message>
        <source>manufacturer</source>
        <translation>manufacturer</translation>
    </message>
    <message>
        <source>digitized</source>
        <translation>digitized</translation>
    </message>
    <message>
        <source>derived</source>
        <translation>derived</translation>
    </message>
    <message>
        <source>assumed</source>
        <translation>assumed</translation>
    </message>
    <message>
        <source>other grades</source>
        <translation>other grades</translation>
    </message>
    <message>
        <source>%1 parameters: %2</source>
        <translation>%1 parameters: %2</translation>
    </message>
    <message>
        <source>No provenance records — generic defaults.</source>
        <translation>No provenance records — generic defaults.</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <extracomment>%1 is a count, %2 the provenance grade it counts (&quot;3 manufacturer&quot;)</extracomment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Assumed Emissivity:</source>
        <translation>Assumed Emissivity:</translation>
    </message>
    <message>
        <source>What the camera is told the surface&amp;apos;s emissivity is. 1 gives apparent temperature, which is what a campaign records when it will not assume one -- and which reads cold for any real surface.</source>
        <translation type="vanished">What the camera is told the surface&amp;apos;s emissivity is. 1 gives apparent temperature, which is what a campaign records when it will not assume one -- and which reads cold for any real surface.</translation>
    </message>
    <message>
        <source>Reflected Temperature:</source>
        <translation>Reflected Temperature:</translation>
    </message>
    <message>
        <source>Temperature of whatever the surface reflects, usually the sky. Ignored at emissivity 1, since a blackbody reflects nothing.</source>
        <translation>Temperature of whatever the surface reflects, usually the sky. Ignored at emissivity 1, since a blackbody reflects nothing.</translation>
    </message>
    <message>
        <source>Path Transmittance:</source>
        <translation>Path Transmittance:</translation>
    </message>
    <message>
        <source>Fraction of the surface&amp;apos;s radiation that survives the air between it and the lens. 1 removes the atmosphere from the model, which is right for a short measurement distance.</source>
        <translation type="vanished">Fraction of the surface&amp;apos;s radiation that survives the air between it and the lens. 1 removes the atmosphere from the model, which is right for a short measurement distance.</translation>
    </message>
    <message>
        <source>Path Temperature:</source>
        <translation>Path Temperature:</translation>
    </message>
    <message>
        <source>Temperature of that air. Used only when the transmittance is below 1.</source>
        <translation>Temperature of that air. Used only when the transmittance is below 1.</translation>
    </message>
    <message>
        <source>Read Noise (DN):</source>
        <translation>Read Noise (DN):</translation>
    </message>
    <message>
        <source>Noise the readout adds per pixel, in digital numbers RMS. Independent of scene power.</source>
        <translation>Noise the readout adds per pixel, in digital numbers RMS. Independent of scene power.</translation>
    </message>
    <message>
        <source>Native Width:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Native Height:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lens Model:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Use calibrated intrinsics</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pinhole</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Radial / tangential</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fisheye</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>fx (pixels):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>fy (pixels):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Principal x:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Principal y:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>k1:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>k2:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>p1 / fisheye k3:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>p2 / fisheye k4:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>k3 (radial):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fisheye Half Angle:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Physical sensor columns; independent of viewport resolution.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Physical sensor rows; independent of viewport resolution.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Projection used to generate native sensor rays.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Top-left image coordinates; pixel centres use a half-pixel offset.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dimensionless coefficient in the selected lens model.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Maximum valid angle from the forward axis.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SequenceRenderDialog</name>
    <message>
        <source>Render Sequence</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>One scene, one frame per step. Each frame overrides a material&apos;s temperature and its own output file; everything else is the document as it stands.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material temperature sweep</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Timeline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This document declares no [timeline], so there are no ticks to render.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vary:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sweep</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>From:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>To:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Frames:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples per frame. Every frame is traced to completion, so this multiplies by the frame count.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Samples per frame:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>From tick:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>To tick:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render every Nth scene tick. Thermal motion follows scene time; camera acquisitions follow the device frame period independently.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Every:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Output</source>
        <translation type="unfinished">Output</translation>
    </message>
    <message>
        <source>Directory:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>{index} is the frame number, zero padded; {temperature} is its temperature in kelvin, rounded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Name:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Manifest...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Render</source>
        <translation type="unfinished">Render</translation>
    </message>
    <message>
        <source>Close</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the renderer returned an empty frame</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The renderer did not return export metadata.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>could not write %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>That tick range is empty.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The open scene has no materials to sweep.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sequence Output Directory</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Batch Manifest</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Manifest (*.txt);;All files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Which configuration should the manifest name?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scene configuration (*.toml)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation type="unfinished">Export Failed</translation>
    </message>
    <message>
        <source>Cannot write %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Manifest written to %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stopping after this frame...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sequence Failed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The open document could not be written as TOML.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stop</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation type="unfinished">Browse...</translation>
    </message>
    <message>
        <source>Write this sequence as a batch manifest the command line renders, for a run long enough to want a machine of its own. The manifest names a configuration file on disk, so edits not yet saved are not in it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>One scene, one frame per tick. The clock moves between frames; everything else is the document as it stands.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>{tick} is the scene tick, zero padded; {time_s} is its time in seconds; {index} is the frame number.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stopping after this frame, then closing...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 — tick %2, %3 s</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) at %1 samples each, on one device.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1 — %2 K</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) at %1 samples each.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Frame %1 of %2...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Frame %1 is not valid TOML: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Frame %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Frame %1 failed: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stopped after %1 of %2 frames.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) written.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The document is not valid TOML: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tick %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The sequence failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SpectralConfigPanel</name>
    <message>
        <source>Spectral Mode</source>
        <translation>Spectral Mode</translation>
    </message>
    <message>
        <source>Wavelength:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral</source>
        <translation type="unfinished">Spectral</translation>
    </message>
    <message>
        <source> nm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hyperspectral Cube Range</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The band grid File ▸ Render Hyperspectral Cube starts from, saved with the document. The viewport does not use it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Min λ:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Max λ:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Δλ:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bands:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview mode: rendering from RGB-averaged spectral albedo.
Not suitable for quantitative analysis. Load measured spectral materials for accurate infrared work.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n band(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SpectralLibraryPanel</name>
    <message>
        <source>%1
Database: %2
Coverage — %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material</source>
        <translation type="unfinished">Material</translation>
    </message>
    <message>
        <source>Database</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Category</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Coverage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The spectral databases are installed but contain no entries.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not read the spectral databases: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral Library</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Search %n material(s)...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>All databases</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reflectance preview</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Band:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reflectance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select a material to preview its measured spectrum.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Assign to Material</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Replaces the material&apos;s colour with this measured spectrum, and any endmembers already bound. Undoable, and written to the configuration on save.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Endmembers</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add Endmember</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Adds this spectrum alongside the ones already bound. The surface then renders as a mixture of them, in proportions read out of its base-colour texture -- which is how a measured material keeps its texture instead of rendering as one flat reflectance.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove Endmember</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1. %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None -- this material renders from its colour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select a material in the scene to assign to.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Assigning to: %1 (at the limit of %n endmember(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Assigning to: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n material(s) shown</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SpectralMaterialGenPanel</name>
    <message>
        <source>Material Type</source>
        <translation>Material Type</translation>
    </message>
    <message>
        <source>Type:</source>
        <translation>Type:</translation>
    </message>
    <message>
        <source>Conductor</source>
        <translation>Conductor</translation>
    </message>
    <message>
        <source>Spectral Material Generator</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto IR Generation (SpectraForge)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Current Material</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All Materials</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation type="unfinished">Mode:</translation>
    </message>
    <message>
        <source>K-means cluster count for texture color analysis</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clusters (K):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Overwrite existing IR data</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generate IR Materials</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Results will appear here...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dielectric</source>
        <translation>Dielectric</translation>
    </message>
    <message>
        <source>Semiconductor</source>
        <translation>Semiconductor</translation>
    </message>
    <message>
        <source>Roughness:</source>
        <translation>Roughness:</translation>
    </message>
    <message>
        <source>Wavelength Range</source>
        <translation>Wavelength Range</translation>
    </message>
    <message>
        <source>Output Steps:</source>
        <translation>Output Steps:</translation>
    </message>
    <message>
        <source> nm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Anchor Points</source>
        <translation>Anchor Points</translation>
    </message>
    <message>
        <source>Add Point</source>
        <translation>Add Point</translation>
    </message>
    <message>
        <source>Remove Point</source>
        <translation>Remove Point</translation>
    </message>
    <message>
        <source>Load CSV</source>
        <translation type="vanished">Load CSV</translation>
    </message>
    <message>
        <source>Load YAML</source>
        <translation type="vanished">Load YAML</translation>
    </message>
    <message>
        <source>Interpolation:</source>
        <translation>Interpolation:</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Apply</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Target material:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Give the target the curves above, with this roughness and metallic. Everything else about the material is kept.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>Preview</translation>
    </message>
    <message>
        <source>Spectral Curves</source>
        <translation>Spectral Curves</translation>
    </message>
    <message>
        <source>No scene loaded or no materials in scene.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No material selected. Select a material in the Scene Tree first.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material[%1] &apos;%2&apos; already has IR data, skipped.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material[%1] &apos;%2&apos; -&gt; IR generated (T=%3 K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Failed to process material[%1]</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Processed: %1/%2, Skipped: %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Replace Anchor Points?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choosing a material type replaces the anchor points with its preset. Replace the points in the table?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Wavelength (nm)</source>
        <translation>Wavelength (nm)</translation>
    </message>
    <message>
        <source>Actions</source>
        <translation type="vanished">Actions</translation>
    </message>
    <message>
        <source> K</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Start:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>End:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save CSV</source>
        <translation type="vanished">Save CSV</translation>
    </message>
    <message>
        <source>Target Material Index:</source>
        <translation type="vanished">Target Material Index:</translation>
    </message>
    <message>
        <source>Apply to Material</source>
        <translation>Apply to Material</translation>
    </message>
    <message>
        <source>Load Spectral CSV</source>
        <translation>Load Spectral CSV</translation>
    </message>
    <message>
        <source>CSV Files (*.csv);;All Files (*)</source>
        <translation>CSV Files (*.csv);;All Files (*)</translation>
    </message>
    <message>
        <source>Cannot open file: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save Spectral CSV</source>
        <translation>Save Spectral CSV</translation>
    </message>
    <message>
        <source>Cannot write file: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load RefractiveIndex.info YAML</source>
        <translation>Load RefractiveIndex.info YAML</translation>
    </message>
    <message>
        <source>YAML Files (*.yml *.yaml);;All Files (*)</source>
        <translation>YAML Files (*.yml *.yaml);;All Files (*)</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
    <message>
        <source>Surface temperature assigned to the materials generated from each cluster</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cluster temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Start must be below End for a curve to be generated.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load CSV...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Load YAML...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save CSV...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Info</source>
        <translation>Info</translation>
    </message>
    <message>
        <source>No data to save. Add anchor points first.</source>
        <translation>No data to save. Add anchor points first.</translation>
    </message>
    <message>
        <source>Failed to load YAML: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>YAML file contains no spectral data.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No interpolated data. Add anchor points first.</source>
        <translation>No interpolated data. Add anchor points first.</translation>
    </message>
</context>
<context>
    <name>ThemeManager</name>
    <message>
        <source>Blender Dark</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>macOS</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Classic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Windows 11</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Windows XP</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Windows 7</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Neutral Grey</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High Contrast</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solarized Light</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Green Phosphor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Print Friendly</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ThermalPanel</name>
    <message>
        <source>Thermal Solve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Enable thermal solve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Time of Day</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Time of Day — following the timeline (%1 h)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>With a [timeline], this is the hour the clock starts at. Which hour is being rendered comes from the transport.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solver Parameters</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sunlight arriving from the sky dome rather than from the disc. Under overcast it is the whole of it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Time-varying air temperature, irradiance, sun position and sky temperature, as CSV. Empty means the constant values above. Under the NN atmosphere the network replaces the file&apos;s sky column, unless a sky is stated, and -- with a solar LUT that has an extraterrestrial column -- its direct and diffuse columns too, evaluated at each row&apos;s air temperature and humidity.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shadow-edge correction</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Carry dT/dv through the trajectory, so a shading pass resolves a shadow edge inside a triangle rather than at its border. Off gives one temperature per triangle, which is what the correction has to be measured against.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Status</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>What if</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convection h</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissivity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solar absorptivity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Conductivity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Heat capacity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Probe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Click a surface in the viewport.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1% of the parameter, added as a first-order correction. Exact for a small step; a linearisation for a large one.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Click a surface to see its day and what heated it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Elements: %1 (%2 solved)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Start time:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The hour of the simulated day the run starts stepping from. Rendering a later hour costs the stepping in between.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Timestep:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Simulated seconds per solver step.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Layers:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nodes through the depth of each surface&apos;s column. More resolves a steeper gradient below the surface, at a proportional cost.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Initial condition:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steady</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Uniform</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steady starts from the temperature each surface would settle at under the starting forcing. Uniform starts every node at the initial temperature below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Initial object temperature:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Where every node starts when the initial condition is Uniform. Steady does not read it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solar irradiance:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Direct normal irradiance, used when no forcing file is given. A clear noon is around 900 W/m².</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Diffuse irradiance:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exchange rays:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rays per element for the view-factor precompute: how surfaces see and heat each other. More is less noise and a slower precompute.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exchange top-K:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How many of each element&apos;s strongest view-factor entries to keep. A row past the top few is mostly noise.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Checkpoint stride:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How often the trajectory stores a full state, in simulated hours. Shorter is more memory and a cheaper scrub.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Forcing file:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choose a forcing CSV</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hour at timeline start:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rendered hour:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The hour of the simulated day shown in the viewport. The solve steps to it from the start time under Solver Parameters.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not solved yet.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature: %1 – %2 K (mean %3 K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature: —</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steps: %1, checkpoints: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exchange: %1 entries (%2 runs), %3 sun samples</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stepper: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solver error: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Off. Move the slider to see what changing this parameter would do, before the solve is asked to do it.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Element %1: nothing to show.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Element %1, %2 to %3 K over the day.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select Forcing CSV</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CSV files (*.csv);;All files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun shadows from the scene</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>On: the scene&apos;s own geometry shades the sun, so a surface behind a wall stays cool. Off: every element&apos;s sun visibility is its facing alone, as in an open field, and the shadow-edge correction is unavailable because it would restore the shadows.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky and neighbour occlusion</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>On: each element&apos;s sky fraction and its radiative exchange with neighbouring surfaces are measured from the scene. Off: no exchange with neighbours, and every sky fraction is 1 -- an open facet under the whole sky.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Unavailable while sun shadows from the scene are off: the correction would restore them.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>TimelinePanel</name>
    <message>
        <source>Timeline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transport</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Create 0-10 s timeline (20 ticks/s)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Playback</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loop</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Go to start (Alt+Home)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Previous tick (Alt+Left)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tick:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Time:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation type="unfinished">Mode:</translation>
    </message>
    <message>
        <source>Speed:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Next tick (Alt+Right)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Go to end (Alt+End)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Real time</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Step when converged</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Real time advances on a timer. Step when converged waits for each frame to reach its sample target first, which is the only way to watch a path-traced sequence without watching the noise.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>×%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Multiplies the tick rate during playback. A timeline that spans a month is not watchable at one tick per twentieth of a second. Each tick still has to be rendered, so a high multiplier runs as fast as the frames allow, not faster.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This timeline has %1 ticks, more than the tick controls can represent. Seek with Time.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tick %1 / %2 · %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n animated node(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>, </source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n model(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Thermal hour %1 h · geometry epoch %2 / %3 · %4 simulated s per clock s</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Moving the clock is not an edit: it does not enter the undo stack and does not mark the document modified. Saving records where it stands.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This scene declares no [timeline]. Add one, with [[models]] carrying a motion, to give it a clock.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pause (Alt+P)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Play (Alt+P)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No timeline</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 s</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 d %2</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>TitleBar</name>
    <message>
        <source>Minimise</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Restore Down</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Maximise</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>UndoStack</name>
    <message>
        <source>Undo</source>
        <translation>Undo</translation>
    </message>
    <message>
        <source>Undo %1</source>
        <translation>Undo %1</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Redo</translation>
    </message>
    <message>
        <source>Redo %1</source>
        <translation>Redo %1</translation>
    </message>
</context>
<context>
    <name>ViewportFrame</name>
    <message>
        <source>Spectral: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview only — not quantitative</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This band renders from RGB-averaged spectral albedo. Load measured spectral materials for quantitative work.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No scene loaded</source>
        <translation type="unfinished">No scene loaded</translation>
    </message>
    <message>
        <source>Open a glTF, USD or TOML scene to start rendering.
Right-drag orbits the camera, middle-drag pans, the wheel zooms; G/R/T switch transform mode once a node is selected.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Scene...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Recent scenes</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ViewportRenderer</name>
    <message>
        <source>Loading scene…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Switching spectral mode…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Applying path controls…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Switching debug visualization…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>scale %1, bias %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>fractional part only — original value not recoverable</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>hashed — original value not recoverable</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>colour-mapped — read against the colour bar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no texture level here (miss, or no base-colour texture)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>level %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Solving the thermal field…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Replaying this surface&apos;s thermal day…</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>WorkspaceManager</name>
    <message>
        <source>Layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Environment &amp;&amp; Spectral</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material Prep</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debug</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>catalog</name>
    <message>
        <source>Geometry</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material</source>
        <translation type="unfinished">Material</translation>
    </message>
    <message>
        <source>Lighting</source>
        <translation type="unfinished">Lighting</translation>
    </message>
    <message>
        <source>BRDF</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IBL</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral</source>
        <translation type="unfinished">Spectral</translation>
    </message>
    <message>
        <source>Infrared</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Geometry Diagnostics</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None (Normal Rendering)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>World Position</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Geometric Normal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shaded Normal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tangent</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>UV Coordinates</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material ID</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Triangle ID</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Barycentric Coords</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Base Color (Albedo)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Metallic</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Roughness</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Normal Map Delta</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissive</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Alpha</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Texture LOD</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>N dot L</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>N dot V</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Direct Sun</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Diffuse</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Atmospheric Transmittance</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fresnel F0</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fresnel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Full BRDF</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specular D (GGX)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Specular G (Smith)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reflection Direction</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Prefiltered Environment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>BRDF LUT</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IBL Specular</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sky Ambient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>XYZ Tristimulus</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Before Chroma Correction</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Spectral Reflectance @550nm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface Temperature</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR Emissivity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR Emission</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR Reflection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Response to Shade</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Response to a Parameter</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vertex Positions (Hash)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Index Values</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Instance ID</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Primitive ID</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Index Buffer Position</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>V0 Position</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Raw idx0</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>V0 Raw (clamped)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Standard rendering output. No debug visualization.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>World-space hit position. RGB = fractional XYZ coordinates.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Raw geometric normal from triangle vertices (before normal mapping).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Final shading normal after interpolation and normal map application.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tangent vector for normal mapping. Used for TBN matrix construction.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Texture coordinates. RG = fractional UV, useful for texture mapping debug.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material index visualized as distinct colors. Each material gets unique color.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Primitive (triangle) index. Useful for mesh topology inspection.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Barycentric coordinates within triangle. RGB = weights at 3 vertices.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Albedo/base color from texture or material parameters.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Metallic parameter. 0 = dielectric, 1 = metal.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Roughness parameter. 0 = mirror smooth, 1 = fully rough.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Normal map perturbation from surface normal.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Emissive color/intensity. Self-illumination without external lighting.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Alpha/opacity value. 1 = opaque, 0 = transparent.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mip level the base-colour fetch reads: dark blue = level 0, then cyan, green, yellow, red = level 12 or coarser; a darker line marks each whole level, grey = no base-colour texture. Hover for the number.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dot product of normal and light direction. Basic diffuse term.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dot product of normal and view direction. Affects Fresnel and specular.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Direct sunlight contribution after shadowing and attenuation.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Diffuse lighting term: kD * albedo * NdotL.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Atmospheric transmittance factor from scattering/absorption LUT.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Base reflectivity at normal incidence. Depends on metallic and IOR.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fresnel reflectance at current viewing angle (Schlick approximation).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Complete Cook-Torrance BRDF evaluation: D * G * F / (4 * NdotL * NdotV).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>GGX/Trowbridge-Reitz normal distribution function.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Smith geometry/masking-shadowing function.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mirror reflection direction for environment map sampling.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pre-filtered environment map sample at current roughness level.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>BRDF integration LUT sample. RG = scale and bias for split-sum.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Final IBL specular contribution: prefiltered * (F * scale + bias).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ambient sky lighting contribution (diffuse IBL).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CIE XYZ tristimulus values from spectral integration. Before RGB conversion.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Linear RGB before chromaticity correction. May show color shifts.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Material spectral reflectance sampled at 550 nm (green reference).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature in Kelvin. Blue = cold, red = hot (colormap).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR emissivity factor. 1 = perfect blackbody, 0 = perfect reflector.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thermal emission contribution: emissivity * Planck(T, lambda).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>IR reflection of ambient thermal radiation.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How many kelvin a surface would move between full shade and full sun. Where it is high, a triangle straddling a shadow edge is averaging two temperatures that are far apart, and a finer mesh would have said something different.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>How the temperature answers to the material parameter being previewed: blue where raising it cools the surface, red where it warms it. Needs that parameter in the solve&apos;s sensitivity list.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hash of 3 vertex positions. The same face should show similar colors. Different colors on one face mean index corruption.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Triangle vertex indices as RGB (normalized by 32). For a cube: idx 0-23.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>TLAS instance index. Verifies instance-to-geometry mapping.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>PrimitiveIndex() value. R = id/12 (gradient), G = alternating, B = even/odd. For a cube: 12 distinct triangles with a smooth R gradient.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Index buffer read position. R = basePos/36, G = offset/36, B = primID/12. For a single BLAS, G should be 0.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>First vertex (v0) position mapped to 0-1 using frac(). For a ±1 cube: 0 for both +1 and -1, 0.5 for 0.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Raw idx0 value. R = idx0/32, G = readAddr/32, B = offset/32. For a cube: R should be 0-0.72 (idx 0-23). G = R when offset is 0.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>v0 position clamped (not frac). -1 maps to 0, 0 to 0.5, +1 to 1. For a cube: only 0 or 1, never 0.5.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Unknown debug mode.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;h3&gt;Reading a debug image&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Color encoding&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Vectors&lt;/b&gt; — (V+1)/2 maps the [-1,1] range onto [0,1] RGB.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Scalars&lt;/b&gt; — grayscale intensity.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Identifiers&lt;/b&gt; — hashed to distinct colors.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Temperature&lt;/b&gt; — blue (cold) through red (hot).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;&lt;b&gt;Where to start&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Shaded Normal&lt;/b&gt; — check that normal mapping is applied.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Material ID&lt;/b&gt; — verify which material each surface resolved to.&lt;/li&gt;&lt;li&gt;&lt;b&gt;XYZ Tristimulus&lt;/b&gt; — debug spectral integration before RGB conversion.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Geometry Diagnostics&lt;/b&gt; — only useful when a mesh renders as noise; they expose index and vertex buffer addressing directly.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Hover the viewport with a debug mode active to read the raw value under the cursor in the status bar.&lt;/p&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1-%2 μm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1-%2 nm</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Single Wavelength</source>
        <translation type="unfinished">Single Wavelength</translation>
    </message>
    <message>
        <source>RGB (Default)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>VIS (Sampled Wavelengths)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>VIS Fused (32-band Spectral)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fast RGB rendering, no spectral integration. Best for real-time preview.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Four sampled wavelengths a path, weighted into CIE XYZ. Follows refraction wavelength by wavelength; converges with samples rather than being exact at one.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>32-wavelength spectral integration with CIE XYZ color matching. No variance in wavelength, so it is the reference the sampled mode is measured against.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Monochromatic rendering at a single wavelength. Useful for spectral analysis and wavelength-specific effects.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Near-Infrared (%1). Reflected solar radiation, vegetation analysis, and night vision.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Short-Wave Infrared (%1). Moisture detection, material identification, and imaging through haze.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mid-Wave Infrared (%1). Thermal imaging for hot objects, engine exhaust, and fire detection.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Long-Wave Infrared (%1). Thermal imaging for room-temperature objects, people, and buildings.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Unknown spectral mode.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Preview</source>
        <translation type="unfinished">Preview</translation>
    </message>
    <message>
        <source>Draft</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Medium</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Very High</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Production</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Infinite (∞)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (%2 spp)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto (follow the scene)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>On</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto (by band)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Scale</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fixed exposure</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Local</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Greyscale (white-hot)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Inverted (black-hot)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rainbow (false colour)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Viridis (perceptually uniform)</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>uiplot::SpectrumPlotWidget</name>
    <message>
        <source>Wavelength (nm)</source>
        <translation type="unfinished">Wavelength (nm)</translation>
    </message>
</context>
<context>
    <name>uiplot::TrajectoryPlotWidget</name>
    <message>
        <source>Surface</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Back face</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sun</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Long wave</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Evaporation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Into the slab</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Across edges</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hour</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Surface temperature (K)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Flux into the surface (W/m²)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No flux breakdown: this solve ran on a stepper that does not decompose its own energy balance.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
</TS>
