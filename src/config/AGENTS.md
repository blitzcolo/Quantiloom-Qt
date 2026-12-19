# src/config/

## What renders is not read here

Opening a `.toml` hands it to `ExternalRenderContext::ApplyConfig`, and **that** is
what configures the renderer — the same reading the core CLI does, in
`rendercore::ResolveRenderConfig`. Nothing in this directory decides what a key means
any more.

It used to. This repo interpreted the same ~50 keys itself, and the two readings had
drifted into a dozen ways the same file rendered differently depending on which program
opened it: shadow rays defaulted off here and on there, an absent
`spectral.wavelength_nm` meant 550 nm here and the band centre there,
`lighting.solar_lut_normalise` was read there and ignored here (a factor of ten thousand
on a D65 scene), and the NMF basis, `[refractive_index]` and
`scene.default_temperature_k` were read there and not at all here. The audit that
enumerated them was a one-off review and is not checked in.

**So a new key is added in Quantiloom-dev**, in `ConfigResolve.cpp`, where both hosts
get it. Adding one here would recreate exactly the divergence that was just removed.

## What this directory still does

`ConfigManager` moves scene state between TOML on disk and the `SceneConfig` struct the
panels read. Load and save share no code:

- **Load** delegates to the SDK's `quantiloom::Config::Load`, then
  `extractSceneConfig()` copies out the fields the GUI needs **to show and to save**.
  Those values populate widgets; `MainWindow::syncPanelsFromRenderer()` then reconciles
  them with what the renderer actually resolved, so a panel cannot end up disagreeing
  with the render.
- **Save** is a hand-written serializer — `exportConfig()` streams TOML text with
  `out << ...`.

So adding a key means editing two unrelated code paths, and forgetting the writer loses
the value silently on the next round trip. That has already happened to `noise_seed`,
`scene.usd`, the hyperspectral range, `[atmosphere] preset`, `lighting.transmittance`
and the nine `[atmosphere]` weather features.

## What round-trips, and what does not

Everything a panel owns is written back, and `MainWindow::collectCurrentConfig()` reads
it from the panel rather than from the config that was loaded. That includes the
spectral mode and wavelength range, the camera (read from the renderer, so orbiting with
the mouse is exported too — `view_up` included, the up the view is shown with, without
which a straight-down view reopens facing the SDK's fallback axis), the merged lighting parameters, the atmosphere preset and
its nine weather features, and the whole sensor block — whose `[sensor]` tree is now
the SDK's serialization in both directions: `ParseCameraConfig` on load, which
migrates a legacy unversioned `[sensor]` block, and `CameraConfigToToml` on save, so
Studio writes exactly what the CLI writes.

`[ground]` and `lighting.sky_distribution` / `lighting.sky_turbidity` are in this group too,
owned by the Lighting panel. The SDK reads them on load; `collectCurrentConfig()` takes what the
renderer runs on, and the writer emits each only when it differs from the SDK's default or the
document spelled it out (`groundPresent`, `skyDistributionPresent`, `skyTurbidityPresent`), so a
file that never named them does not acquire them on save. The Prague sky's four keys —
`prague_dataset`, `prague_visibility_km`, `prague_altitude_m`, `prague_albedo` — ride along as
one `PragueSkyParams`, whatever the distribution: the dataset only when it names a file (empty is
the SDK's own search), the visibility when spelled out or not 59.4 (`pragueVisibilityPresent`), and
the altitude and albedo only when not "auto", which the SDK spells as a negative value and the file
as the key's absence.

The five path-estimation keys of `[renderer]` -- `max_path_depth`, `radiance_terms`,
`sky_estimator`, `sky_visibility`, `sky_portals` -- are in this group as one
`quantiloom::PathControls` (`SceneConfig::pathControls`), owned by the Render panel's Path
tracing group and the Render ▸ Path Tracing menu, through `MainWindow::applyPathControls`.
After `ApplyConfig` the window seeds from the renderer's `GetPathControls()`, so what the SDK
resolved wins over `extractSceneConfig()`'s own reading. The writer emits each only when it
differs from the SDK's default (`max_path_depth` when not 8; `radiance_terms` as an array of
names in bit order when not 0, which is every term; `sky_estimator = "traced"`;
`sky_visibility = false`; `sky_portals = true`), so a file that never named one does not
acquire it. The names are the SDK's (`RadianceTermFromName` / `RadianceTermNames`) and
`src/PathControlNames.hpp`'s; a mask with every bit set is spelled 0, never written out.

The eight display-mapping keys of `[renderer]` -- `preview_tonemap`, `preview_palette`,
`preview_exposure`, `preview_contrast`, `preview_clip_limit`, `preview_tiles`,
`preview_percentiles = [low, high]`, `preview_luminance_only` -- are in this group as one
`quantiloom::DisplayMappingParams` (`SceneConfig::displayMapping`), owned by the Display Mapping
panel and the View ▸ Display Mapping menu, through `MainWindow::applyDisplayMapping`.
`extractSceneConfig()` reads them with the SDK's `ReadDisplayMapping` (an invalid value is
logged and the defaults kept, so the document still opens); after `ApplyConfig` the window seeds
from the renderer's `GetDisplayMapping()`. The writer emits each only when it differs from the
default `DisplayMappingParams`, with the names `DisplayMapToneName` / `DisplayPaletteName` give,
so a file that never named one does not acquire it. The same keys drive the PNG beside every
EXR, which is why the mapping is part of the document rather than a viewing aid.

`thermal.sun_occlusion` and `thermal.sky_occlusion` are in this group too, owned by two
checkboxes on the Thermal panel (`m_thermalSunOcclusion` / `m_thermalSkyOcclusion` carry them
between a load and the panel, as `m_thermalSunCorrection` does). Each is written only when
false. While sun occlusion is off the SDK ignores `sun_correction`, and the panel disables that
box (the value is kept).

`scene.vertex_colors` is in this group too, owned by the Render panel's Scene combo.
The panel is seeded from what the SDK read (`Scene::vertexColors.mode`), so a value
written into a scene the combo will not edit (anything but a Minecraft export with
`COLOR_0`) still survives a save. It is written only when it is not `"auto"`, and
changing it re-applies the document, because the SDK reads it at scene load.

Node transforms and material edits round-trip too, and did not used to. Both are
written only for what changed since the document was opened — `MainWindow` keeps
`m_editedNodes` and `m_editedMaterials`, the `apply*` dispatchers add to them, and
`applyConfig()` clears them. A scene with a thousand nodes does not want a thousand
`[[nodes]]` blocks restating where the model file already put them. Both are matched by
name in the file, so a node or material the scene left unnamed cannot be written down —
a limit of the schema, not something to paper over with an index that the next export of
the model would invalidate.

`[material] albedo` is written because the core requires it. It never was, so every
configuration this exporter produced rendered here under `WarnAndDefault` and was
refused by the CLI, which reads the same file under `Error`.

**Materials carry their untouched keys.** Each `MaterialConfig` holds `preserved`, the
material's merged `[[materials]]`/`[material_overrides."name"]` table as the document
had it, so keys no widget owns (`fusion_transport`, `ior`, `dispersion`, ...) are
written back. `writeConfig()` replaces the widget-owned keys as a group, so a cleared
binding stays cleared and the singular/plural `spectral_material_ref(s)` aliases never
both appear. On load, `[material_overrides]` entries are folded into `[[materials]]`,
a named override winning over the material it names.

**`[renderer]` carries its untouched keys the same way.** `SceneConfig::rendererCarried`
is the document's `[renderer]` table without the seven keys the writer emits from
fields (`resolution`, `spp`, `seed`, `output`, `environment_map`,
`environment_map_enabled`, `enable_shadow_rays`), without the five path controls
(`max_path_depth`, `radiance_terms`, `sky_estimator`, `sky_visibility`, `sky_portals`),
which `SceneConfig::pathControls` owns and the writer emits from the struct -- carrying them
too would write each twice -- without the eight `preview_*` display-mapping keys, which
`SceneConfig::displayMapping` owns the same way, and without `debug_mode`, which is session
state. Everything else -- `enable_light_sampling`, `texture_lod` -- is written back as the document had it, and so is any key the SDK starts reading there later: the
whole table is carried, not a list of names, so a new key in `ConfigResolve.cpp`
needs nothing here. Before this, `[renderer]` was regenerated from the struct alone
and every one of those keys was dropped by a save.

**Save As rebases every relative path.** `exportConfig()` rewrites the scene, the
solar LUT, the environment map, the basis and materials JSON, the thermal forcing
file, the Prague sky dataset, the spectral curves and the refractive-index files from the document's base
directory onto the destination's, so a Save As into another directory still resolves.
Writes go through `QSaveFile`, so a failed save does not leave a truncated document
behind.

The carried `[[models]]` and `[[volumes]]` text is rebased too, key-aware: `file` of each
model and `keys_file` of its motion table; `file` and `water_refractive_index` of each
volume and `refractive_index` of its `[[volumes.components]]` -- edited in place so the rest
of the block stays as the SDK wrote it. A save into the document's own directory leaves the block byte-identical.
`[dataset]` has no path-valued keys, so it needs nothing.

### The clock and the models are carried, not read

`[timeline]` and `[[models]]` round-trip as **text**. `Config::ToToml("<key>")` gives
the block back the way the core serialised it, and `writeConfig()` prints it unchanged.

That is not laziness. `end_s = "36h"` and `end_s = 129600` are the same timeline, and a
motion is written in one of three grammars — keyframes, piecewise expressions over `t`
and `s`, or a parametric engine — one of which has an expression parser behind it.
Reading any of that here would be a second implementation of the thing this file exists
to have exactly one of. What the panels show comes from `TimelineInfo`, which the SDK
already resolved.

One key inside `[timeline]` is Studio's: `time_s`, where the transport stands. It is
stripped out of the carried body on the way in and written back from
`m_timelineTimeS` on the way out. It is also the reason moving the transport does not
mark the document modified — where you are looking is not an edit, and playback would
otherwise mark a document dirty twenty times a second. A save records it either way.

`[[nodes]]` gained a meaning it did not have: for a node the clock moves, it records the
**rest pose** — where the node would stand with every trajectory at the identity — read
from `nodeRestTransform()` rather than from the node's own transform. The transform is
where the node is at the current tick, which is not a thing a document can record,
because it would be wrong at every other tick. For a node with no trajectory the two are
the same matrix.

`[dataset]` is carried as text the same way `[timeline]` is, because the SDK owns its
meaning too. So is `[[volumes]]`: a medium's optics are Mie sums over its particles, which
the SDK computes, and nothing here edits them.

### The quantitative spectral sections

`[spectral_curves]`, `[refractive_index]`, `lighting.solar_lut*`, `lighting.render_solar_scale`,
`spectral.basis_file` / `materials_json` / `band`, `scene.default_temperature_k`,
`quality.fail_on_srgb_upsample` / `log_material_sources` and the whole
`[hyperspectral]` block round-trip **without any widget behind them**. No panel edits
them yet; they are read in `extractQuantitativeSpectral()` purely so `writeConfig()`
can put them back. Until this was added, opening a hand-authored quantitative config
and saving it stripped every one of them — the illuminant included, which turns the
spectral modes black, and the NMF database reference, which is the core's flagship
measured-material path. A file lost its meaning by being looked at.

`lighting.render_solar_scale` has a wrinkle the others do not. The SDK multiplies the
RGB sun and sky by it when it resolves the document, so `GetLightingParams()` hands back
scaled values, and the lighting panel shows what renders. `collectCurrentConfig()`
divides them by the scale again before they are written, or each open-and-save would
apply it once more; at a scale of 0 there is nothing to divide and the document's own
values stand. The viewport also stamps the scale onto every `AtmosphereNNConfig` it
hands the context (`solarScatterScale`), because a preset chosen in the panel starts
from a fresh config at 1, which would light the sky table at full sun under a dimmed beam.

The three USD load options — `scene.usd_time_code`, `scene.usd_payloads` and
`scene.usd_stage_metrics` — are in the same group and there for the same reason.
Studio has no widget for any of them and no reading of what they mean: which
sample an animated stage is read at, whether its payloads are opened, and whether
its `upAxis` and `metersPerUnit` are folded into the node transforms are all
decided in the core, in `ConfigResolve.cpp` and `RenderCore.cpp`. `scene.variant`
sits beside them and is shared by both formats — a glTF variant name or a USD
`/Root/Car{color=red}` spec, and which syntax it is in follows from which loader
reads it. Studio carries all four so that saving does not lose them.

The optional ones (`default_temperature_k`, the two `quality` gates, `[hyperspectral]`,
`usd_time_code`, `usd_stage_metrics`) are `std::optional` so that a file which never
spelled them out does not acquire them on save. When a panel eventually owns one of these, it moves into the ordinary
"panel owns it, `collectCurrentConfig()` reads it back" group; the round trip is
already in place.

**A mode the panel cannot express stays the document's.** `collectCurrentConfig()`
takes the spectral mode from the panel only when the loaded mode is one
`ModeCatalog::spectralModes()` offers. `Multispectral` is deliberately not offered —
a cube cannot render progressively, so the viewport previews it as RGB — and taking
the panel's answer rewrote `mode = "multispectral"` to `"rgb"` on the first save.

Two things are deliberately **session state** and are not in the file:

- the debug visualization mode — a way of looking at the scene, not part of it;
- the spectral generator's working set — anchor points are saved through its own CSV.

If you add a panel value, decide which of the two lists it belongs in and say so here.

## One guard, deliberate

- The `[sensor]` writer is the SDK's now, so there is nothing left to guard — the
  `static_assert(sizeof(quantiloom::SensorParams) == 88)` that policed it went with
  the hand-written serializer it protected.
- `MainWindow::collectCurrentConfig()` starts from the last loaded `SceneConfig` rather
  than a default-constructed one, so fields with no widget behind them survive an export.
  Keep it that way — starting empty is exactly what made export lossy before.

## Deprecations the core has already made

`src/app/main.cpp` in Quantiloom-dev warns that `lighting.transmittance` is no longer
used (view-path transmittance comes from the NN atmosphere) and that
`lighting.atmosphere_temperature_k` survives only as the thermal-sky fallback when that
atmosphere is disabled. Both are still written, because a config this GUI produced
should describe what the GUI was holding; the atmosphere panel says which is which.

## Commits

**No Codex session link in a commit message.** No `Codex-Session:` trailer,
no `https://Codex.ai/code/...` URL, in the subject, the body or a trailer. Same for
PR descriptions.
