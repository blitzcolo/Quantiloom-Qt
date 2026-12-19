# real_* scenes bound to measured spectra (300 nm - 14 um)

File names say which is which, side by side in `Quantiloom-Qt/assets/configs/`:

| file | what |
|---|---|
| `real_<scene>.toml`, `real_<scene>_night.toml` | the originals: RGB preview, no spectral binding |
| `real_<scene>_spectral.toml`, `real_<scene>_night_spectral.toml` | the same scene bound to measured spectra: render the paper's figures from these |
| `real_desert_outpost_armor_spectral.toml`, `..._armor_night_spectral.toml` | the outpost plus the netted tank, the helicopter and the vehicle park |

The spectral copies are generated (`Quantiloom-dev/scripts/real-spectra/make_configs.py`,
`.../armor/make_armor_configs.py`; night lamp temperatures from `night_lamps.py`) and
read the library and the n,k data from the sibling checkout
`../../../Quantiloom-dev/assets/`, so `Quantiloom-dev` and `Quantiloom-Qt` must sit in
one parent folder. Each copy adds to its original, and changes nothing else:

* `[spectral] band / basis_file / materials_json` -> the realscenes library
  (`assets/spectral/quantiloom_*_realscenes.*`). **Set `band` to match `mode`**
  when rendering NIR/SWIR/MWIR/LWIR: the library reconstructs the band named.
* one `[[materials]]` entry per material of the scene (`spectral_material_ref`,
  or `spectral_material_refs` for a texture unmixed onto 2-3 spectra);
* n,k for polished aluminium, transmissive glass and puddles (`[refractive_index]`),
  plus a measured 8-14 um emissivity scalar for the glass the n,k does not reach;
* its own output name (`*_spectral.exr`).

`real_spectral_BINDINGS.md` lists every material, what it is bound to and why; per-segment
provenance (measured / measured proxy / synthesized) is in
`Quantiloom-dev/assets/spectral/real_scenes/provenance.json`, per point in `.../csv/*.csv`, and
drawn in `.../spectra_sheet.png`. `real_spectral_compare_vis_*.png`: 480x270 32 spp, original
left, bound right, same exposure.

Rebuild everything (from Quantiloom-dev):

```bash
python3 scripts/real-spectra/build.py                                     # composites
python3 scripts/spectral-baker/bake_spectral.py --config scripts/spectral-baker/config_realscenes.toml
python3 scripts/real-spectra/make_configs.py                              # configs + vertex-tint aliases
python3 scripts/real-spectra/plot_sheet.py
```

`make_configs.py` must run after every bake: it adds the vertex-tint aliases
(`"<entry> ~ tint of <material>"`) to the materials JSON. Those exist because a
curve-bound reflectance is multiplied by the vertex colour's spectrum in the
visible; for materials whose COLOR_0 carries their hue (containers, render
walls, painted steel) the alias's `vertex_tint_reference` is the material's own
mean vertex colour, so the measured level and hue stay and the vertex colour
only varies about it.
