"""Airliner cloud field: nested multi-resolution OpenVDB cloud levels (realistic scene f).

Replaces the single 40 x 40 km cloud_deck.vdb (straight truncation edges in the
20/35 deg views, no large clear areas) with a field that reaches the horizon as
five nested levels, finest at the aircraft:

  level  voxel (h x v)   half-width   reaches (VIS px at the inner edge)
  L0     20 m x 20 m       20 km      the old deck's resolution
  L1     40 m x 20 m       40 km      40 m  = 0.92 VIS px at 20 km
  L2     80 m x 40 m       80 km      80 m  = 0.92 px at 40 km
  L3    160 m x 40 m      160 km      ...
  L4    320 m x 60 m      175.3 km    the horizon of the cloud tops

Every level is cut to the disc of that last radius under the aircraft (L3's
corners reach past it).

Where the scene ends. The scene is flat and the earth is not: past the horizon a
flat sea is still in view, where a real camera sees the limb of the atmosphere.
MODTRAN's lines of sight from 10.668 km (refraction included, the ones the
renderer's atmosphere table is made of) reach the ground down to 3.122 deg below
the horizontal, which the flat sea passes at 195.6 km: the sea is a disc of that
radius (stage "sea"). A cloud top at height y is in view down to the depression
whose line touches y, 2.834 deg for the layer's 1990 m top: 175.3 km. Beyond them
the renderer shows its table's limb sky. (The geometric dip is 3.31 deg.)

Vertical voxels stay at or below 60 m (14 layers in the 840 m layer): with 120 m
the thinnest clouds fall between layers and the interior cloudy fraction drops
from 0.78 to 0.73 (mean optical depth is kept either way).
A level's voxel is at most one VIS pixel across (IFOV 45 deg / 360 px = 2.18
mrad) at the nearest point it covers (W_l = 1000 voxels, and the next level's
voxel at W_l is 2 / 1000 rad < 2.18 mrad). Adjacent levels overlap in a band of
0.1 W_l whose centre line is jittered (no straight join): there the finer
level's liquid water fades out as the coarser one's fades in (extinction adds
in the renderer, so the density is continuous across the join). Every level
evaluates the SAME continuous field at its own voxel centres, so the mask, the
cells and the column statistics are the same at every resolution (a coarse
level point-samples the small-scale structure: cover fraction and mean optical
depth are preserved, its spatial detail below a voxel is not, which is below a
pixel where that level is seen).

Large scale -- where clouds may be: the excursion set {S > theta} of a
band-limited fractional Brownian field S (gradient-noise octaves 512 km ... 2
km, Hurst H = 0.5). Below the percolation fraction (0.5) the set is a family
of mutually disjoint, irregular regions (each a connected component, sizes
power-law distributed up to ~1000 km) inside one connected clear area. H and
the outer scale were chosen against observed scale statistics: cloudy and clear
chord lengths follow n(l) ~ l^-5/3 up to ~1000 km (CALIPSO, tau > 1, Kiemle et
al. 2015, JQSRT 153:95) and cloud sizes n(L) ~ L^-1.66 from 0.1 to >= 1500 km
(MODIS, Wood & Field 2011, J. Climate 24:4800); on the 1 km mask raster H = 0.5
gives region / clear chord exponents of about -1.8 / -1.5 (H = 0.65, the
iso-line dimension 1.35 of Lovejoy 1982, Science 216:185, gives -1.5 / -1.2),
and a 512 km outer scale keeps the largest region near 1000 km with no region
spanning the 4000 km square (a 2048 km outer scale put 80% of the mask in one).
Near the boundary the cloud thins: the column's top height is scaled by taper
= smoothstep((S - theta) / delta), delta giving a median taper width of ~3 km
(about two Sc cells).

Small scale -- inside a region, unchanged from build.py's build_clouds (the
old deck): Worley closed cells ~1.4 km apart with open lanes, a slow cover
field, two 3D fBm billow tiles that displace the top and the ragged base,
adiabatic liquid water (0.6 g/m^3 per km above the 1150 m base, capped at 0.45)
and r_eff = 4 + 7 (h/700 m)^(1/3) um, soft 60 m / 40 m edges, the layer from
1150 to 1990 m. The noise tiles are now looked up by world position (prime tile
periods, so no coarse level samples them on a repeating sub-lattice) and the
Worley seeds are hashed per cell, so any level can evaluate any place.

Coverage: a column is cloudy when its 550 nm optical depth tau = sum 3 LWC dz /
(2 rho_w r_eff) exceeds 1 (the CALIPSO cloudy/clear cut of Kiemle et al. 2015,
JQSRT 153:95; the old deck's cover_fraction used the same). theta is solved so
that the cloudy fraction over a 4000 km square is 0.30, from the region-
interior statistic F(taper) measured on random columns.

Frame: scene world before the [[volumes]] translation (glTF Y up, metres, the
sea at y = 0, the cloud base at y = 1150 m; the configs move every level by
[0, -10668, 0] with temperature_reference_height = -10668, as the old deck).
Voxel centres: index (i, j, k) is at (x0 + i vh, 1150 + (j + 0.5) vv, z0 + k vh).

Run with Blender's bundled Python (numpy + openvdb; Blender itself not needed):
  PY="C:/Program Files/Blender Foundation/Blender 5.2/5.2/python/bin/python.exe"
  $PY scripts/gen_airliner_clouds.py fill  --work W        # F(taper) on random columns
  $PY scripts/gen_airliner_clouds.py mask  --work W        # theta, delta, offset -> W/mask.json
  $PY scripts/gen_airliner_clouds.py level N --work W --out assets/models/realistic/airliner_cruise
  $PY scripts/gen_airliner_clouds.py cover --work W       # projected cloud fraction within the cloud disc
  $PY scripts/gen_airliner_clouds.py sea --out assets/models/realistic/airliner_cruise     # open_ocean.gltf
All randomness comes from SEEDS below (recorded in every output JSON). Output
is ASCII only.
"""
import argparse
import hashlib
import json
import math
import os
import sys
import time

import numpy as np

SEEDS = {
    "master": 20261221,
    "mask_fbm": 20261222,     # large-scale field S
    "worley": 20261223,       # Sc cell seeds (hashed per cell)
    "tiles": 20261224,        # cover / texture / billow noise tiles (numpy default_rng)
    "offset": 20261225,       # candidate positions of the aircraft over S
    "blend": 20261226,        # jitter of the level joins
}
BASE_M = 1150.0               # cloud base above the sea (m), as the old deck
LAYER_M = 840.0               # layer depth of the grid (1150 .. 1990 m), as the old deck (42 x 20 m)
COVER_TARGET = 0.30           # cloudy-column fraction over the FIELD_HALF_M square
TAU_CLOUDY = 1.0              # 550 nm column optical depth threshold of a cloudy column
FIELD_HALF_M = 2.0e6          # the square the field's threshold is solved over (cover 0.30): 4000 km, several outer scales
ZENITH_GROUND_DEG = 93.1219   # MODTRAN's line of sight from 10.668 km that touches the ground (refraction included)
SEA_R_M = 195.6e3             # 10 668 m / tan(3.1219 deg): where the flat sea passes that line
CLOUD_R_M = 175.3e3           # the same for the layer's top, 1990 m (2.834 deg)
HURST = 0.5                   # chord-length exponents of the mask bracket the observed -5/3 (see the docstring)
OCT_MAX_M = 512e3             # largest octave wavelength of S (outer scale)
OCT_MIN_M = 2e3               # smallest octave wavelength of S
TAPER_WIDTH_M = 3000.0        # median width of the boundary taper
NEAR_R_M = 45e3               # near field seen below the horizon by the 20/35 deg views
VIS_IFOV = math.radians(45.0) / 360.0

# (horizontal voxel, vertical voxel, half-width) per level, metres
LEVELS = [
    (20.0, 20.0, 20e3),
    (40.0, 20.0, 40e3),
    (80.0, 40.0, 80e3),
    (160.0, 40.0, 160e3),
    (320.0, 60.0, 176e3),     # clouds within CLOUD_R_M only
]
BLEND_FRAC = 0.10             # join band width / W_l

# small-scale generator constants (build.py build_clouds, unchanged)
CELL_M = 1400.0
TILE_COVER_N, TILE_COVER_S = 2039, 60.0   # old fbm2(60) on the 20 m deck grid (2000 -> prime 2039)
TILE_TEX_N, TILE_TEX_S = 509, 8.0         # old fbm2(8)
TILE_BIG = (31, 8, 31, 2.2, 80.0, 80.0)   # old tile3(32, 8, 2.2): 80 m lattice (h and v)
TILE_SMALL = (61, 16, 61, 2.0, 20.0, 20.0)  # old tile3(64, 16, 2.0): 20 m lattice


# ---------------------------------------------------------------------------
# Deterministic noise
# ---------------------------------------------------------------------------
_M1 = np.uint64(0x9E3779B97F4A7C15)
_M2 = np.uint64(0xBF58476D1CE4E5B9)
_M3 = np.uint64(0x94D049BB133111EB)


def _mix(z):
    z = z + _M1
    z = (z ^ (z >> np.uint64(30))) * _M2
    z = (z ^ (z >> np.uint64(27))) * _M3
    return z ^ (z >> np.uint64(31))


def hash01(seed, *ints):
    """Uniform [0, 1) per element from integer arrays (splitmix64 chain)."""
    with np.errstate(over="ignore"):
        h = _mix(np.full(np.shape(ints[0]), np.uint64(seed & 0xFFFFFFFFFFFFFFFF), dtype=np.uint64))
        for a in ints:
            h = _mix(h ^ np.asarray(a, dtype=np.int64).astype(np.uint64))
    return (h >> np.uint64(11)).astype(np.float64) * (1.0 / 9007199254740992.0)


def perlin2(x, z, seed):
    """2D gradient noise on the unit lattice (zero at lattice points, |n| <~ 1)."""
    ix = np.floor(x)
    iz = np.floor(z)
    fx = x - ix
    fz = z - iz
    ix = ix.astype(np.int64)
    iz = iz.astype(np.int64)

    def g(di, dj):
        a = 2.0 * math.pi * hash01(seed, ix + di, iz + dj)
        return (np.cos(a) * (fx - di) + np.sin(a) * (fz - dj))

    u = fx * fx * fx * (fx * (fx * 6.0 - 15.0) + 10.0)
    w = fz * fz * fz * (fz * (fz * 6.0 - 15.0) + 10.0)
    n0 = g(0, 0) + u * (g(1, 0) - g(0, 0))
    n1 = g(0, 1) + u * (g(1, 1) - g(0, 1))
    return math.sqrt(2.0) * (n0 + w * (n1 - n0))


def mask_octaves():
    lam = []
    l = OCT_MAX_M
    while l >= OCT_MIN_M * 0.999:
        lam.append(l)
        l /= 2.0
    amp = [(l / OCT_MAX_M) ** HURST for l in lam]
    return lam, amp


def field_S(x, z, norm=1.0):
    """The large-scale field S at world (x, z) metres, aircraft frame (offset applied by caller)."""
    lam, amp = mask_octaves()
    s = np.zeros(np.shape(x), np.float64)
    for o, (l, a) in enumerate(zip(lam, amp)):
        s += a * perlin2(x / l, z / l, SEEDS["mask_fbm"] + 101 * o)
    return s / norm


def smoothstep01(t):
    t = np.clip(t, 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


# ---------------------------------------------------------------------------
# Small-scale structure (build.py build_clouds, world-anchored)
# ---------------------------------------------------------------------------
def make_tiles():
    rng = np.random.default_rng(SEEDS["tiles"])

    def tile2(n, scale):
        w = rng.normal(size=(n, n))
        f = np.fft.fftfreq(n)
        fx, fz = np.meshgrid(f, f, indexing="ij")
        o = np.real(np.fft.ifft2(np.fft.fft2(w) * np.exp(-(fx ** 2 + fz ** 2) * scale ** 2)))
        return ((o - o.mean()) / o.std()).astype(np.float32)

    def tile3(n, ny, scale):
        w = rng.normal(size=(n, ny, n))
        fx = np.fft.fftfreq(n)
        fy = np.fft.fftfreq(ny)
        FX, FY, FZ = np.meshgrid(fx, fy, fx, indexing="ij")
        o = np.real(np.fft.ifftn(np.fft.fftn(w) * np.exp(-(FX ** 2 + FY ** 2 + FZ ** 2) * scale ** 2)))
        return ((o - o.mean()) / o.std()).astype(np.float32)

    return {
        "cover": tile2(TILE_COVER_N, TILE_COVER_S),
        "tex": tile2(TILE_TEX_N, TILE_TEX_S),
        "big": tile3(TILE_BIG[0], TILE_BIG[1], TILE_BIG[3]),
        "small": tile3(TILE_SMALL[0], TILE_SMALL[1], TILE_SMALL[3]),
    }


def lookup2(tile, u, w):
    """Nearest-lattice periodic lookup (the old generator indexed its tiles by voxel, i.e. nearest).

    Point-sampling a piecewise-constant tile keeps its one-point statistics at any sampling, so a
    coarse level sees the same value distribution as the 20 m level (bilinear lookups would average
    the nearly white small tiles at off-lattice points and thin the coarse levels' clouds).
    """
    n0, n1 = tile.shape
    return tile[np.floor(u).astype(np.int64) % n0, np.floor(w).astype(np.int64) % n1]


def lookup3(tile, u, y, w):
    """Nearest-lattice periodic lookup; u, w per column (1D), y scalar."""
    n0, ny, n2 = tile.shape
    return lookup2(tile[:, int(math.floor(y)) % ny, :], u, w)


def worley(x, z):
    cs = CELL_M
    gi = np.floor(x / cs).astype(np.int64)
    gj = np.floor(z / cs).astype(np.int64)
    d1 = np.full(np.shape(x), 1e18)
    d2 = np.full(np.shape(x), 1e18)
    for di in (-1, 0, 1):
        for dj in (-1, 0, 1):
            ci = gi + di
            cj = gj + dj
            sx = (ci + 0.1 + 0.8 * hash01(SEEDS["worley"], ci, cj, 0)) * cs
            sz = (cj + 0.1 + 0.8 * hash01(SEEDS["worley"], ci, cj, 1)) * cs
            d = np.hypot(x - sx, z - sz)
            d2 = np.where(d < d1, d1, np.minimum(d2, d))
            d1 = np.minimum(d1, d)
    return d1, d2


def column_fields(tiles, x, z, taper):
    """Per-column quantities of the old generator; thick before the taper."""
    d1, d2 = worley(x, z)
    edge = (d2 - d1) / CELL_M
    dome = np.clip(1.0 - (d1 / (0.75 * CELL_M)) ** 2, 0.0, 1.0)
    u20 = (x - 10.0) / 20.0
    w20 = (z - 10.0) / 20.0
    cover = lookup2(tiles["cover"], u20, w20)
    tex = lookup2(tiles["tex"], u20, w20)
    strength = np.clip(0.75 + 0.35 * cover, 0.0, 1.2)
    lane = np.clip((edge - 0.02) / 0.10, 0.0, 1.0)
    thick = 700.0 * strength * (0.35 + 0.65 * dome) * lane ** 0.6
    thick = thick * (1.0 + 0.12 * tex)
    return {"thick": thick.astype(np.float32), "taper": np.asarray(taper, np.float32),
            "u20": u20, "w20": w20, "u80": (x - 10.0) / 80.0, "w80": (z - 10.0) / 80.0}


def layer_values(tiles, cf, h):
    """LWC (g/m^3) and r_eff (um) at height h above the base for every column of cf.

    The old generator with the boundary taper on the billowed top:
    top = taper * (thick + 90 nb + 35 ns); outside the regions (taper 0) nothing.
    """
    nb = lookup3(tiles["big"], cf["u80"], (h - 10.0) / 80.0, cf["w80"])
    ns = lookup3(tiles["small"], cf["u20"], (h - 10.0) / 20.0, cf["w20"])
    top = cf["taper"] * (cf["thick"] + 90.0 * nb + 35.0 * ns)
    bot = 25.0 * ns + 15.0 * nb
    inside = np.clip((top - h) / 60.0, 0.0, 1.0) * np.clip((h - bot) / 40.0, 0.0, 1.0)
    q = min(0.6e-3 * max(h, 0.0), 0.45)
    q = q * np.clip(0.85 + 0.15 * ns, 0.6, 1.1)
    lwc = (inside * q).astype(np.float32)
    lwc[lwc < 1e-4] = 0.0
    frac = min(max(h / 700.0, 0.02), 1.0)
    reff = np.where(lwc > 0.0, np.float32(4.0 + 7.0 * frac ** (1.0 / 3.0)), np.float32(0.0)).astype(np.float32)
    return lwc, reff


def column_tau(tiles, cf, vv):
    """550 nm column optical depth tau = sum 1.5 LWC dz / r_eff (g/m^2 over um), as the old deck's json."""
    tau = np.zeros(cf["thick"].shape, np.float64)
    n = int(round(LAYER_M / vv))
    for k in range(n):
        h = (k + 0.5) * vv
        lwc, reff = layer_values(tiles, cf, h)
        tau += np.where(lwc > 0, 1.5 * lwc / np.maximum(reff, 1.0), 0.0) * vv
    return tau


# ---------------------------------------------------------------------------
# Stages
# ---------------------------------------------------------------------------
def stage_fill(work):
    """F(t): cloudy fraction and mean tau of region-interior columns as a function of the taper t."""
    tiles = make_tiles()
    rng = np.random.default_rng(SEEDS["master"])
    m = 200000
    x = rng.uniform(-100e3, 100e3, m)
    z = rng.uniform(-100e3, 100e3, m)
    ts = np.round(np.linspace(0.0, 1.0, 21), 4)
    out = {"t": ts.tolist(), "cloudy": [], "tau_mean": [], "tau_p50_cloudy": [], "columns": m}
    for t in ts:
        cf = column_fields(tiles, x, z, np.full(m, t))
        tau = column_tau(tiles, cf, 20.0)
        c = tau > TAU_CLOUDY
        out["cloudy"].append(float(c.mean()))
        out["tau_mean"].append(float(tau.mean()))
        out["tau_p50_cloudy"].append(float(np.median(tau[c])) if c.any() else 0.0)
        print("fill t=%.2f cloudy=%.4f tau_mean=%.3f" % (t, out["cloudy"][-1], out["tau_mean"][-1]), flush=True)
    json.dump(out, open(os.path.join(work, "fill.json"), "w"), indent=1)


def _components_small(mask):
    """4-connected component labels of a small boolean raster (pure Python union-find)."""
    h, w = mask.shape
    parent = {}

    def find(a):
        while parent[a] != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    for i in range(h):
        for j in range(w):
            if not mask[i, j]:
                continue
            parent[(i, j)] = (i, j)
            for (a, b) in ((i - 1, j), (i, j - 1)):
                if a >= 0 and b >= 0 and mask[a, b]:
                    ra, rb = find((i, j)), find((a, b))
                    if ra != rb:
                        parent[ra] = rb
    return len({find(p) for p in parent})


def stage_mask(work):
    fill = json.load(open(os.path.join(work, "fill.json")))
    ft, fc = np.array(fill["t"]), np.array(fill["cloudy"])
    rng = np.random.default_rng(SEEDS["offset"])
    # normalisation and value distribution of S on a coarse raster wider than the domain
    g = np.arange(-4000e3, 4000e3 + 1, 8e3)
    X, Z = np.meshgrid(g, g, indexing="ij")
    s = field_S(X, Z)
    norm = float(s.std())
    # taper scale: |grad S| (normalised) at the iso-line, from 100 m differences at random points
    px = rng.uniform(-3000e3, 3000e3, 400000)
    pz = rng.uniform(-3000e3, 3000e3, 400000)
    sp = field_S(px, pz, norm)
    gx = (field_S(px + 50.0, pz, norm) - field_S(px - 50.0, pz, norm)) / 100.0
    gz = (field_S(px, pz + 50.0, norm) - field_S(px, pz - 50.0, norm)) / 100.0
    gmag = np.hypot(gx, gz)

    def cover_of(theta, delta, sv):
        return float(np.interp(smoothstep01((sv - theta) / delta), ft, fc).mean())

    def solve_theta(sv, theta):
        """theta (and delta) giving COVER_TARGET over the values sv; delta from |grad S| at the iso-line."""
        delta = 0.0
        for _ in range(4):
            near = np.abs(sp - theta) < 0.05
            delta = float(np.median(gmag[near])) * TAPER_WIDTH_M
            lo, hi = -3.0, 3.0
            for _ in range(60):
                mid = 0.5 * (lo + hi)
                if cover_of(mid, delta, sv) > COVER_TARGET:
                    lo = mid
                else:
                    hi = mid
            theta = 0.5 * (lo + hi)
        return theta, delta

    # a first theta from the stationary sample, then per candidate position over the square itself
    theta0, delta0 = solve_theta(sp, float(np.quantile(sp, 1.0 - COVER_TARGET / fc[-1])))
    r = np.arange(-NEAR_R_M, NEAR_R_M + 1, 500.0)
    RX, RZ = np.meshgrid(r, r, indexing="ij")
    disc = np.hypot(RX, RZ) <= NEAR_R_M
    gd4 = np.arange(-FIELD_HALF_M + 2e3, FIELD_HALF_M, 4e3)
    D4X, D4Z = np.meshgrid(gd4, gd4, indexing="ij")

    def near_field(ox, oz, theta, delta):
        sv = field_S(RX + ox, RZ + oz, norm)
        cov = float(np.interp(smoothstep01((sv[disc] - theta) / delta), ft, fc).mean())
        return cov, _components_small((sv > theta) & disc)

    # candidates: near field with theta0 in a plausible range and at least two regions in the disc
    cands = []
    for c in range(400):
        ox, oz = rng.uniform(-1500e3, 1500e3, 2)
        sv = field_S(RX + ox, RZ + oz, norm)
        cov = float(np.interp(smoothstep01((sv[disc] - theta0) / delta0), ft, fc).mean())
        if 0.15 <= cov <= 0.45:
            cands.append((c, float(ox), float(oz), cov))
    cands.sort(key=lambda q: abs(q[3] - COVER_TARGET))
    # the aircraft's position: the first of the ranked candidates whose square, with its own theta
    # (cover 0.30 over the square), keeps 0.2 <= near-field cover <= 0.4 and >= 2 regions in the disc
    tried = []
    best = None
    for (c, ox, oz, cov0) in cands[:12]:
        th, de = solve_theta(field_S(D4X + ox, D4Z + oz, norm).ravel(), theta0)
        cov, ncomp = near_field(ox, oz, th, de)
        tried.append([c, ox, oz, cov0, th, de, cov, ncomp])
        if 0.2 <= cov <= 0.4 and ncomp >= 2:
            best = (c, ox, oz, cov, ncomp, th, de)
            break
    if best is None:
        raise SystemExit("no candidate position met the near-field criterion: %r" % tried)
    c, ox, oz, cov, ncomp, theta, delta = best
    # domain cover with the chosen offset, on a 2 km raster of the square
    gd = np.arange(-FIELD_HALF_M + 1e3, FIELD_HALF_M, 2e3)
    DX, DZ = np.meshgrid(gd, gd, indexing="ij")
    sd = field_S(DX + ox, DZ + oz, norm)
    dom_cover = cover_of(theta, delta, sd.ravel())
    dom_mask = float((sd > theta).mean())
    cands = tried
    out = {"seeds": SEEDS, "hurst": HURST, "octaves_m": mask_octaves()[0], "norm": norm, "theta": theta,
           "delta": delta, "taper_width_m": TAPER_WIDTH_M, "grad_median_per_m": delta / TAPER_WIDTH_M,
           "offset_m": [ox, oz], "offset_candidate": c, "near_field_expected_cover": cov,
           "near_field_regions": ncomp, "domain_expected_cover": dom_cover, "domain_mask_fraction": dom_mask,
           "cover_target": COVER_TARGET, "tau_cloudy": TAU_CLOUDY,
           "theta_stationary": theta0,
           "candidates_tried": [[float(v) for v in q] for q in cands]}
    json.dump(out, open(os.path.join(work, "mask.json"), "w"), indent=1)
    print(json.dumps({k: out[k] for k in ("theta", "delta", "offset_m", "near_field_expected_cover",
                                          "near_field_regions", "domain_expected_cover", "domain_mask_fraction")}))


def level_geometry(lv):
    vh, vv, W = LEVELS[lv]
    n = int(round(2 * W / vh))
    ny = int(round(LAYER_M / vv))
    x0 = -W + vh / 2.0
    return vh, vv, W, n, ny, x0


def own_weight(lv, x, z):
    """1 inside level lv, 0 at and past its edge; the jittered join band is [W - b, W]."""
    vh, vv, W = LEVELS[lv]
    if lv == len(LEVELS) - 1:
        return np.ones(np.shape(x))
    b = BLEND_FRAC * W
    cheb = np.maximum(np.abs(x), np.abs(z))
    jit = 0.25 * b * np.clip(0.7 * (perlin2(x / (2 * b), z / (2 * b), SEEDS["blend"] + lv)
                                    + 0.5 * perlin2(x / b, z / b, SEEDS["blend"] + 50 + lv)), -1.0, 1.0)
    return 1.0 - smoothstep01((cheb + jit - (W - 0.75 * b)) / (0.5 * b))


def level_weight(lv, x, z):
    w = own_weight(lv, x, z)
    if lv > 0:
        w = w * (1.0 - own_weight(lv - 1, x, z))
    # The field ends in a circle under the aircraft: a square level's corners (226 km for L3) would put cloud past the
    # tops' horizon at the diagonal azimuths, up to 0.45 deg above it.
    return w * (np.hypot(x, z) <= CLOUD_R_M)


def stage_level(work, out_dir, lv, tile_cols=250):
    import openvdb as vdb
    m = json.load(open(os.path.join(work, "mask.json")))
    tiles = make_tiles()
    vh, vv, W, n, ny, x0 = level_geometry(lv)
    ox, oz = m["offset_m"]
    lwc_grid = vdb.FloatGrid()
    reff_grid = vdb.FloatGrid()
    tau_unw = np.zeros((n, n), np.float32)     # column tau of this level before its join weight
    wmap = np.zeros((n, n), np.float32)
    t0 = time.time()
    for i0 in range(0, n, tile_cols):
        for k0 in range(0, n, tile_cols):
            ni = min(tile_cols, n - i0)
            nk = min(tile_cols, n - k0)
            xs = x0 + (i0 + np.arange(ni)) * vh
            zs = x0 + (k0 + np.arange(nk)) * vh
            X, Z = np.meshgrid(xs, zs, indexing="ij")
            w = level_weight(lv, X, Z)
            wmap[i0:i0 + ni, k0:k0 + nk] = w
            if not (w > 0).any():
                continue
            S = field_S(X + ox, Z + oz, m["norm"])
            taper = smoothstep01((S - m["theta"]) / m["delta"])
            sel = (w > 0) & (taper > 0)
            if not sel.any():
                continue
            cf = column_fields(tiles, X[sel], Z[sel], taper[sel])
            lwc_t = np.zeros((ni, ny, nk), np.float32)
            reff_t = np.zeros((ni, ny, nk), np.float32)
            tau = np.zeros(int(sel.sum()), np.float64)
            wsel = w[sel].astype(np.float32)
            for j in range(ny):
                h = (j + 0.5) * vv
                lwc, reff = layer_values(tiles, cf, h)
                tau += np.where(lwc > 0, 1.5 * lwc / np.maximum(reff, 1.0), 0.0) * vv
                lw = lwc * wsel
                lw[lw < 1e-6] = 0.0
                lwc_t[:, j, :][sel] = lw
                reff_t[:, j, :][sel] = np.where(lw > 0, reff, 0.0)
            tu = np.zeros((ni, nk), np.float32)
            tu[sel] = tau
            tau_unw[i0:i0 + ni, k0:k0 + nk] = tu
            if lwc_t.any():
                lwc_grid.copyFromArray(lwc_t, ijk=(i0, 0, k0), tolerance=0.0)
                reff_grid.copyFromArray(reff_t, ijk=(i0, 0, k0), tolerance=0.0)
        print("level %d: %d/%d rows of tiles, %.0f s" % (lv, i0 // tile_cols + 1, (n + tile_cols - 1) // tile_cols,
                                                         time.time() - t0), flush=True)
    xf = [[vh, 0, 0, 0], [0, vv, 0, 0], [0, 0, vh, 0], [x0, BASE_M + vv / 2.0, x0, 1]]
    for g, name in ((lwc_grid, "lwc"), (reff_grid, "reff")):
        g.name = name
        g.gridClass = vdb.GridClass.FOG_VOLUME
        g.transform = vdb.createLinearTransform(xf)
    path = os.path.join(out_dir, "cloud_field_L%d.vdb" % lv)
    vdb.write(path, grids=[lwc_grid, reff_grid])
    np.save(os.path.join(work, "tau_L%d.npy" % lv), tau_unw)
    np.save(os.path.join(work, "weight_L%d.npy" % lv), wmap)
    sha = hashlib.sha256(open(path, "rb").read()).hexdigest()
    own = wmap >= 0.5
    if lv > 0:
        pass
    meta = {
        "file": os.path.basename(path), "level": lv, "generator": "scripts/gen_airliner_clouds.py",
        "frame": "scene world before the [[volumes]] translation (glTF Y up, metres, sea at y = 0); voxel centres",
        "grids": {"lwc": "liquid water content, g/m^3 (times the join weight)", "reff": "droplet effective radius, um"},
        "voxel_m": [vh, vv, vh], "dims_ijk": [n, ny, n], "first_voxel_centre_world": [x0, BASE_M + vv / 2.0, x0],
        "half_width_m": W, "blend_band_m": BLEND_FRAC * W if lv < len(LEVELS) - 1 else 0.0,
        "active_voxels_lwc": int(lwc_grid.activeVoxelCount()), "mem_bytes_lwc": int(lwc_grid.memUsage()),
        "mem_bytes_reff": int(reff_grid.memUsage()), "file_bytes": os.path.getsize(path), "sha256": sha,
        "cloudy_fraction_where_weight_ge_0.5": float((tau_unw[own] > TAU_CLOUDY).mean()) if own.any() else None,
        "tau_mean_where_weight_ge_0.5": float(tau_unw[own].mean()) if own.any() else None,
        "seeds": SEEDS, "mask": {k: m[k] for k in ("theta", "delta", "norm", "offset_m")},
        "seconds": round(time.time() - t0, 1),
    }
    json.dump(meta, open(os.path.join(out_dir, "cloud_field_L%d.json" % lv), "w"), indent=1)
    print(json.dumps({k: meta[k] for k in ("file", "active_voxels_lwc", "mem_bytes_lwc", "file_bytes",
                                           "cloudy_fraction_where_weight_ge_0.5", "seconds")}))


def stage_cover(work):
    """Projected cloudy fraction (tau550 > TAU_CLOUDY) of the disc CLOUD_R_M, from the levels' column-tau maps:
    each place counted once, on the level that owns it (join weight >= 0.5)."""
    disc = cloudy = 0.0
    thr = {0.3: 0.0, 3.0: 0.0}
    per = []
    for lv in range(len(LEVELS)):
        vh, vv, W, n, ny, x0 = level_geometry(lv)
        c = x0 + np.arange(n) * vh
        own = (np.load(os.path.join(work, "weight_L%d.npy" % lv)) >= 0.5) & (np.hypot(*np.meshgrid(c, c, indexing="ij")) <= CLOUD_R_M)
        tau = np.load(os.path.join(work, "tau_L%d.npy" % lv))[own]
        a = vh * vh / 1e6
        disc += tau.size * a
        cloudy += (tau > TAU_CLOUDY).sum() * a
        for t in thr:
            thr[t] += (tau > t).sum() * a
        per.append({"level": lv, "owned_km2": tau.size * a, "cloudy_fraction_owned": float((tau > TAU_CLOUDY).mean())})
    out = {"radius_m": CLOUD_R_M, "disc_km2": math.pi * (CLOUD_R_M / 1e3) ** 2, "owned_km2": disc,
           "projected_cloud_fraction_tau_gt_1": cloudy / disc, "projected_cloud_fraction_tau_gt_0.3": thr[0.3] / disc,
           "projected_cloud_fraction_tau_gt_3": thr[3.0] / disc,
           "over_the_sea_disc_tau_gt_1": cloudy / (math.pi * (SEA_R_M / 1e3) ** 2), "per_level": per}
    json.dump(out, open(os.path.join(work, "cover.json"), "w"), indent=1)
    print(json.dumps(out, indent=1))


def stage_sea(out_dir):
    """open_ocean.gltf: the sea, a disc of radius SEA_R_M at y = 0, over a dark bed of the same radius 300 m down.

    Materials as airliner_cruise/build.py's build_ocean made them. Flat, because from cruise the waves are far below a
    pixel; their slopes are the roughness (Cox & Munk 1954: mss 0.003 + 5.12e-3 U, 7 m/s -> GGX alpha 0.20, perceptual
    0.44). Rings that widen outwards, not one polygon: a triangle hundreds of kilometres long bands at grazing angles.
    360 sides stay within 7.5 m of the circle, 0.0001 deg seen from the aircraft.
    """
    import struct
    sides = 360
    rings = [r for r in (100.0 * 1.6 ** k for k in range(40)) if r < 0.8 * SEA_R_M] + [SEA_R_M]
    ang = 2.0 * math.pi * np.arange(sides) / sides

    def disc(radii, y):
        pos = [np.array([[0.0, y, 0.0]])]
        pos += [np.stack([r * np.cos(ang), np.full(sides, y), r * np.sin(ang)], -1) for r in radii]
        j = np.arange(sides)
        k = (j + 1) % sides
        tri = [np.stack([np.zeros(sides, int), 1 + k, 1 + j], -1)]     # counter-clockwise from above
        for i in range(len(radii) - 1):
            a, b = 1 + i * sides, 1 + (i + 1) * sides
            tri += [np.stack([a + j, a + k, b + j], -1), np.stack([a + k, b + k, b + j], -1)]
        return np.concatenate(pos).astype("<f4"), np.concatenate(tri).astype("<u2")

    meshes = [("Ocean_Bed", *disc([SEA_R_M], -300.0), 0), ("Ocean_Surface", *disc(rings, 0.0), 1)]
    blob, views, acc, gmesh = b"", [], [], []
    for name, pos, tri, mat in meshes:
        nrm = np.tile(np.array([0.0, 1.0, 0.0], "<f4"), (len(pos), 1))
        first = len(acc)
        for arr, target, ctype, kind in ((pos, 34962, 5126, "VEC3"), (nrm, 34962, 5126, "VEC3"), (tri.ravel(), 34963, 5123, "SCALAR")):
            data = arr.tobytes()
            views.append({"buffer": 0, "byteOffset": len(blob), "byteLength": len(data), "target": target})
            acc.append({"bufferView": len(views) - 1, "componentType": ctype, "count": len(arr), "type": kind})
            blob += data + b"\0" * (-len(data) % 4)
        acc[first]["min"], acc[first]["max"] = [pos.min(0).tolist(), pos.max(0).tolist()]
        gmesh.append({"name": name, "primitives": [{"attributes": {"POSITION": first, "NORMAL": first + 1}, "indices": first + 2, "material": mat}]})
    doc = {
        "asset": {"generator": "scripts/gen_airliner_clouds.py sea", "version": "2.0"},
        "extensionsUsed": ["KHR_materials_ior", "KHR_materials_transmission", "KHR_materials_volume"],
        "scene": 0, "scenes": [{"name": "Scene", "nodes": [0, 1]}],
        "nodes": [{"mesh": i, "name": m[0]} for i, m in enumerate(meshes)],
        "materials": [
            {"doubleSided": True, "name": "Ocean_Deep_Bed",
             "pbrMetallicRoughness": {"baseColorFactor": [0.01, 0.01, 0.012, 1], "metallicFactor": 0, "roughnessFactor": 0.9}},
            {"doubleSided": True, "name": "OpenOcean",
             "extensions": {"KHR_materials_transmission": {"transmissionFactor": 1.0}, "KHR_materials_ior": {"ior": 1.338},
                            "KHR_materials_volume": {"thicknessFactor": 10.0, "attenuationColor": [0.03, 0.42, 0.62], "attenuationDistance": 10.0}},
             "pbrMetallicRoughness": {"metallicFactor": 0, "roughnessFactor": 0.44}}],
        "meshes": gmesh, "accessors": acc, "bufferViews": views,
        "buffers": [{"byteLength": len(blob), "uri": "open_ocean.bin"}]}
    open(os.path.join(out_dir, "open_ocean.bin"), "wb").write(blob)
    json.dump(doc, open(os.path.join(out_dir, "open_ocean.gltf"), "w", newline="\n"), indent=1)
    print("open_ocean.gltf: radius %.1f km, %d + %d triangles" % (SEA_R_M / 1e3, len(meshes[0][2]), len(meshes[1][2])))


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("stage", choices=["fill", "mask", "level", "cover", "sea"])
    ap.add_argument("n", nargs="?", type=int)
    ap.add_argument("--work", default=".", help="not used by the sea stage")
    ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets",
                                                  "models", "realistic", "airliner_cruise"))
    a = ap.parse_args()
    os.makedirs(a.work, exist_ok=True)
    if a.stage == "fill":
        stage_fill(a.work)
    elif a.stage == "mask":
        stage_mask(a.work)
    elif a.stage == "cover":
        stage_cover(a.work)
    elif a.stage == "sea":
        stage_sea(a.out)
    else:
        stage_level(a.work, a.out, a.n)


if __name__ == "__main__":
    main()
