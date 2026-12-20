#!/usr/bin/env python3
"""Derived spectral tables for the real_* scenes, written into assets/luts/.

Each table here is computed from published data that already ships in this
repository; nothing is typed in by hand. Run from anywhere (stdlib only):

    python3 scripts/gen_real_scene_luts.py            # write every table
    python3 scripts/gen_real_scene_luts.py solar      # one table
    python3 scripts/gen_real_scene_luts.py --check    # compare, write nothing

solar -- assets/luts/astmg173_planck15um.csv
    ASTM G-173 (assets/luts/astmg173.csv) stops at 4000 nm, so a camera
    channel in MWIR or LWIR has no sun to read and the renderer refuses the
    capture ("sun LUT does not cover device channel"). This table is G-173
    as published up to 4000 nm, then every irradiance column continued to
    15000 nm in 100 nm steps by a 5778 K Planck tail anchored on the 4000 nm
    row:  E(w) = E(4000) * (4000/w)^5 * expm1(c2/(4000 T)) / expm1(c2/(w T)),
    c2 = 1.438776877e7 nm K, T = 5778 K. It is the method of QuantiloomFusion's
    datagen (src/quantiloom_fusion/datagen/solar.py, solar_extension with
    scale 1), reproduced line for line: the two tables are identical but for
    the line endings (LF here, the repository's policy).
    The tail is a MODELLING ASSUMPTION, not measured infrared sunlight: it is
    the top-of-atmosphere shape scaled to G-173's ground-level 4000 nm value,
    with no gas absorption of its own. In the thermal bands the sun is a
    small term beside the scene's own emission; the tail exists so that the
    term is defined, not to make it accurate.

lamps -- assets/luts/real_scene_lamps_absolute_1nm.csv
    The scenes' night LED lamps (CIE LED-B2/B3/B4 shapes) as absolute spectral
    radiance, at the luminance their match_luminance bindings asked for, so
    the same binding is valid in every band. See lamps_table().

moon -- assets/luts/lunar_rolo_reflectance_factor.csv
    The colour of moonlight relative to sunlight (ROLO, Kieffer & Stone 2005),
    normalised to a photopic mean of 1, for full and quarter phase; --moon
    prints the Krisciunas & Schaefer (1991) lunar-to-solar ratios the
    low-light and night variants use as lighting.render_solar_scale.
"""

import argparse
import csv
import io
import math
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LUTS = os.path.join(ROOT, "assets", "luts")


def _path(*parts):
    return os.path.join(ROOT, *parts)


# --- solar: ASTM G-173 with a Planck tail to 15 um --------------------------

SOLAR_SOURCE = _path("assets", "luts", "astmg173.csv")
SOLAR_OUTPUT = "astmg173_planck15um.csv"
PLANCK_C2_NM_K = 1.438776877e7
SUN_TEMPERATURE_K = 5778.0
TAIL_END_NM = 15000


def solar_table():
    with open(SOLAR_SOURCE, encoding="utf-8-sig", newline="") as handle:
        rows = list(csv.reader(handle))
    header = rows[0]
    values = [[float(v) for v in row] for row in rows[1:] if row]
    last = values[-1]
    anchor = last[0]

    def ratio(w):
        return ((anchor / w) ** 5 * math.expm1(PLANCK_C2_NM_K / (anchor * SUN_TEMPERATURE_K))
                / math.expm1(PLANCK_C2_NM_K / (w * SUN_TEMPERATURE_K)))

    if anchor < TAIL_END_NM:
        for w in range(int(anchor) + 100, TAIL_END_NM + 1, 100):
            # Fixed formatting keeps the table byte-identical across libm builds.
            values.append([float(w), *["%.12e" % (v * ratio(w)) for v in last[1:]]])
    buffer = io.StringIO(newline="")
    # LF, this repository's policy (.gitattributes); QuantiloomFusion writes
    # csv's default CRLF, and the two tables differ in nothing else.
    writer = csv.writer(buffer, lineterminator="\n")
    writer.writerow(header)
    writer.writerows(values)
    return buffer.getvalue()


# --- lamps: the scenes' LED lamps as absolute spectral radiance -------------
#
# The night lamps were bound as emissive_curve = CIE LED-Bx with
# emissive_scale = "match_luminance", which takes the curve's shape and the
# material's emissive triple's luminance as its level. Outside the visible
# luminance is undefined and the renderer refuses that scale, so an MWIR or
# LWIR capture of a night scene failed. "absolute" works in every band, but
# reads the curve as W m^-2 sr^-1 nm^-1 -- so the curves here are the same CIE
# shapes scaled to the luminance the scenes already asked for:
#
#     L(w) = S(w) * Y * I_ybar / integral(S ybar dw)
#
# Y is the rendered luminance the old emissive triple gave (Y = 1 is
# 683 * I_ybar = 7.30e4 cd/m^2), I_ybar = integral(ybar dw) over the CIE 1931
# table (the renderer's CieLuminanceIntegral), S the CIE 015:2018 LED table
# (common/spectra/CIE_illum_LEDs_1nm.csv, 380-780 nm). Trapezoids on the 1 nm
# grid. The curves end at 780 nm, so in MWIR/LWIR they emit nothing, as the
# real LEDs do; the lamps' heat there is their ir_temperature_k.

LED_TABLE = _path("assets", "models", "realistic", "common", "spectra", "CIE_illum_LEDs_1nm.csv")
CIE_TABLE = _path("assets", "luts", "CIE_xyz_1931_2deg.csv")
LAMPS_OUTPUT = "real_scene_lamps_absolute_1nm.csv"
# (output column label, CIE LED table column (1-based, 1 = wavelength), Y, where)
LAMPS = [
    ("port_floodlight_LED-B4", 5, 0.97,
     "real_container_port_*: Floodlight_LED, ~60 000 lm head, L_v ~ 7.1e4 cd/m^2"),
    ("outpost_lamp_LED-B3", 4, 0.15,
     "real_desert_outpost_armor_*: Outpost_Lamp_Lens, ~3000 lm bulkhead, L_v ~ 1.1e4 cd/m^2"),
    ("outpost_window_LED-B2", 3, 4.0e-4,
     "real_desert_outpost_armor_*: Window_Interior_Light, lit window ~ 30 cd/m^2"),
    ("airliner_logo_LED-B2", 3, 1.2,
     "real_airliner_cruise_*: Logo_Light, fin floods, L_v ~ 8.8e4 cd/m^2"),
]


def _read_numeric_csv(path):
    rows = []
    with open(path, encoding="utf-8-sig", newline="") as handle:
        for row in csv.reader(handle):
            if not row or row[0].lstrip().startswith("#"):
                continue
            try:
                rows.append([float(v) for v in row])
            except ValueError:
                continue  # a header line
    return rows


def _trapezoid(xs, ys):
    return sum((x1 - x0) * (y0 + y1) / 2.0 for x0, x1, y0, y1 in zip(xs, xs[1:], ys, ys[1:]))


def cie_ybar():
    """{wavelength_nm: ybar} on the CIE 1931 2 deg table's 1 nm grid."""
    return {round(r[0]): r[2] for r in _read_numeric_csv(CIE_TABLE)}


def lamps_table():
    ybar = cie_ybar()
    lam_all = sorted(ybar)
    i_ybar = _trapezoid(lam_all, [ybar[w] for w in lam_all])
    led = _read_numeric_csv(LED_TABLE)
    wl = [r[0] for r in led]
    columns = []
    lines = [
        "# Quantiloom-Qt - the real_* scenes' LED lamps as absolute spectral radiance",
        "# Written by scripts/gen_real_scene_luts.py lamps -- edit that, not this.",
        "# Units: W m^-2 sr^-1 nm^-1 (use with emissive_scale = \"absolute\").",
        "# Shapes: CIE 015:2018 table 12.1 LED illuminants (CIE_illum_LEDs_1nm.csv),",
        "# scaled so integral(L ybar) = Y * %.4f (CIE 1931 2 deg); L_v = 683 * that." % i_ybar,
        "# Columns: wavelength_nm, then",
    ]
    for k, (label, col, y, where) in enumerate(LAMPS):
        s = [r[col - 1] for r in led]
        integral = _trapezoid(wl, [v * ybar[round(w)] for v, w in zip(s, wl)])
        scale = y * i_ybar / integral
        columns.append([v * scale for v in s])
        lines.append("#   col %d %s: Y = %g (L_v = %.4g cd/m^2), scale %.6g; %s"
                     % (k + 2, label, y, 683.0 * y * i_ybar, scale, where))
    for i, w in enumerate(wl):
        lines.append("%g," % w + ",".join("%.6e" % c[i] for c in columns))
    return "\n".join(lines) + "\n"


# --- moon: moonlight as the sun scaled, for the low-light and night variants --
#
# The renderer has no moon. The low-light and night variants put the "sun" at
# the moon's direction and scale the render's solar terms by the lunar-to-solar
# irradiance ratio (lighting.render_solar_scale; the thermal balance keeps the
# day's sun). That ratio has a level and a colour:
#
# Level -- Krisciunas & Schaefer (1991), "A model of the brightness of moonlight",
# PASP 103, 1033: the Moon's illuminance outside the atmosphere at mean distance,
#     I*(alpha) = 10^(-0.4 (3.84 + 0.026 |alpha| + 4e-9 alpha^4))   [foot-candles]
# i.e. V = -12.73 + 0.026|alpha| + 4e-9 alpha^4 (alpha = phase angle, deg) with
# 16.57 converting V magnitude to foot-candles. The Sun, V = -26.74 (Allen 1973,
# as KS91 use), is 10^(-0.4 (-26.74 + 16.57)) fc in the same units (1.26e5 lx),
# so the ratio is 10^(-0.4 (14.01 + 0.026 |alpha| + 4e-9 alpha^4)). The formula
# omits the opposition surge, which brightens the Moon within a few degrees of
# full; KS91 say so.
#
# Colour -- the ROLO lunar model, Kieffer & Stone (2005), "The spectral
# irradiance of the Moon", AJ 129, 2887, eq. (10)-(11) and Table 4 (version
# 311g, 32 bands 350-2384 nm): the disk-equivalent reflectance
#     ln A_k = sum_i a_ik g^i + sum_j b_jk Phi^(2j-1) + c1 theta + c2 phi
#              + c3 Phi theta + c4 Phi phi + d1k exp(-g/p1) + d2k exp(-g/p2)
#              + d3k cos((g - p3)/p4)
# with g the phase angle (radians in the polynomial, degrees in the three
# opposition/cosine terms, whose p1..p4 are in degrees), Phi the selenographic
# longitude of the Sun (taken = +g, a waxing Moon), and the observer's libration
# theta = phi = 0, so the c terms vanish. Lunar irradiance is
# I_k = A_k Omega_M E_k / pi (Omega_M = 6.4177e-5 sr), so A_k is exactly the
# spectral shape of the lunar-to-solar ratio. The table written here is A_k
# divided by its photopic mean under the extraterrestrial sun,
#     sum(A E_etr ybar) / sum(E_etr ybar)     (G-173 Etr, CIE 1931 ybar)
# so that render_solar_scale (KS91, a V-band ratio) times this factor is the
# spectral ratio with KS91's visible level. The factor is held flat below
# 350 nm and above 2384 nm (to 15 um): past ~3 um the Moon's own thermal
# emission exceeds the reflected sunlight, and neither is a visible term beside
# a 290 K scene, so the flat tail only keeps the factor defined.
# Coefficients transcribed from the paper's Table 4; the first 25 bands agree
# exactly with the independent transcription in the nyx package (Jones et al.
# 2013, A&A 560, A91, who use the same model).

MOON_OUTPUT = "lunar_rolo_reflectance_factor.csv"
ROLO_P = (4.06054, 12.8802, -30.5858, 16.7498)  # p1..p4, degrees (K&S 2005 eq. 11)
OMEGA_MOON_SR = 6.4177e-5
# (wavelength_nm, a0, a1, a2, a3, b1, b2, b3, d1, d2, d3), K&S 2005 Table 4
ROLO_311G = [
    (350.0, -2.67511, -1.78539,  0.50612, -0.25578,  0.03744,  0.00981, -0.00322,  0.34185,  0.01441, -0.01602),
    (355.1, -2.71924, -1.74298,  0.44523, -0.23315,  0.03492,  0.01142, -0.00383,  0.33875,  0.01612, -0.00996),
    (405.0, -2.35754, -1.72134,  0.40337, -0.21105,  0.03505,  0.01043, -0.00341,  0.35235, -0.03818, -0.00006),
    (412.3, -2.34185, -1.74337,  0.42156, -0.21512,  0.03141,  0.01364, -0.00472,  0.36591, -0.05902,  0.00080),
    (414.4, -2.43367, -1.72184,  0.43600, -0.22675,  0.03474,  0.01188, -0.00422,  0.35558, -0.03247, -0.00503),
    (441.6, -2.31964, -1.72114,  0.37286, -0.19304,  0.03736,  0.01545, -0.00559,  0.37935, -0.09562,  0.00970),
    (465.8, -2.35085, -1.66538,  0.41802, -0.22541,  0.04274,  0.01127, -0.00439,  0.33450, -0.02546, -0.00484),
    (475.0, -2.28999, -1.63180,  0.36193, -0.20381,  0.04007,  0.01216, -0.00437,  0.33024, -0.03131,  0.00222),
    (486.9, -2.23351, -1.68573,  0.37632, -0.19877,  0.03881,  0.01566, -0.00555,  0.36590, -0.08945,  0.00678),
    (544.0, -2.13864, -1.60613,  0.27886, -0.16426,  0.03833,  0.01189, -0.00390,  0.37190, -0.10629,  0.01428),
    (549.1, -2.10782, -1.66736,  0.41697, -0.22026,  0.03451,  0.01452, -0.00517,  0.36814, -0.09815,  0.00000),
    (553.8, -2.12504, -1.65970,  0.38409, -0.20655,  0.04052,  0.01009, -0.00388,  0.37206, -0.10745,  0.00347),
    (665.1, -1.88914, -1.58096,  0.30477, -0.17908,  0.04415,  0.00983, -0.00389,  0.37141, -0.13514,  0.01248),
    (693.1, -1.89410, -1.58509,  0.28080, -0.16427,  0.04429,  0.00914, -0.00351,  0.39109, -0.17048,  0.01754),
    (703.6, -1.92103, -1.60151,  0.36924, -0.20567,  0.04494,  0.00987, -0.00386,  0.37155, -0.13989,  0.00412),
    (745.3, -1.86896, -1.57522,  0.33712, -0.19415,  0.03967,  0.01318, -0.00464,  0.36888, -0.14828,  0.00958),
    (763.7, -1.85258, -1.47181,  0.14377, -0.11589,  0.04435,  0.02000, -0.00738,  0.39126, -0.16957,  0.03053),
    (774.8, -1.80271, -1.59357,  0.36351, -0.20326,  0.04710,  0.01196, -0.00476,  0.36908, -0.16182,  0.00830),
    (865.3, -1.74561, -1.58482,  0.35009, -0.19569,  0.04142,  0.01612, -0.00550,  0.39200, -0.18837,  0.00978),
    (872.6, -1.76779, -1.60345,  0.37974, -0.20625,  0.04645,  0.01170, -0.00424,  0.39354, -0.19360,  0.00568),
    (882.0, -1.73011, -1.61156,  0.36115, -0.19576,  0.04847,  0.01065, -0.00404,  0.40714, -0.21499,  0.01146),
    (928.4, -1.75981, -1.45395,  0.13780, -0.11254,  0.05000,  0.01476, -0.00513,  0.41900, -0.19963,  0.02940),
    (939.3, -1.76245, -1.49892,  0.07956, -0.07546,  0.05461,  0.01355, -0.00464,  0.47936, -0.29463,  0.04706),
    (942.1, -1.66473, -1.61875,  0.14630, -0.09216,  0.04533,  0.03010, -0.01166,  0.57275, -0.38204,  0.04902),
    (1059.5, -1.59323, -1.71358,  0.50599, -0.25178,  0.04906,  0.03178, -0.01138,  0.48160, -0.29486,  0.00116),
    (1243.2, -1.53594, -1.55214,  0.31479, -0.18178,  0.03965,  0.03009, -0.01123,  0.49040, -0.30970,  0.01237),
    (1538.7, -1.33802, -1.46208,  0.15784, -0.11712,  0.04674,  0.01471, -0.00656,  0.53831, -0.38432,  0.03473),
    (1633.6, -1.34567, -1.46057,  0.23813, -0.15494,  0.03883,  0.02280, -0.00877,  0.54393, -0.37182,  0.01845),
    (1981.5, -1.26203, -1.25138, -0.06569, -0.04005,  0.04157,  0.02036, -0.00772,  0.49099, -0.36092,  0.04707),
    (2126.3, -1.18946, -2.55069,  2.10026, -0.87285,  0.03819, -0.00685, -0.00200,  0.29239, -0.34784, -0.13444),
    (2250.9, -1.04232, -1.46809,  0.43817, -0.24632,  0.04893,  0.00617, -0.00259,  0.38154, -0.28937, -0.01110),
    (2383.6, -1.08403, -1.31032,  0.20323, -0.15863,  0.05955, -0.00940,  0.00083,  0.36134, -0.28408,  0.01010),
]
# The two phases the variants use: (label, phase angle g in degrees).
# "Full" is 3 deg rather than 0 -- a full Moon at exactly 0 deg is an eclipse,
# and ROLO is fitted for 1.55-97 deg. "Quarter" is 90 deg.
MOON_PHASES = [("full_g3", 3.0), ("quarter_g90", 90.0)]
SUN_V_MAG = -26.74
KS91_FC_OFFSET = 16.57
LUX_PER_FOOTCANDLE = 10.7639


def ks91_ratio(alpha_deg):
    """Lunar-to-solar illuminance ratio outside the atmosphere (KS91)."""
    a = abs(alpha_deg)
    moon_v = -12.73 + 0.026 * a + 4e-9 * a ** 4
    return 10.0 ** (-0.4 * (moon_v - SUN_V_MAG))


def rolo_albedo(row, g_deg, phi_deg):
    _, a0, a1, a2, a3, b1, b2, b3, d1, d2, d3 = row
    g = math.radians(g_deg)
    phi = math.radians(phi_deg)
    p1, p2, p3, p4 = ROLO_P
    ln_a = (a0 + a1 * g + a2 * g ** 2 + a3 * g ** 3
            + b1 * phi + b2 * phi ** 3 + b3 * phi ** 5
            + d1 * math.exp(-g_deg / p1) + d2 * math.exp(-g_deg / p2)
            + d3 * math.cos((g_deg - p3) / p4))
    return math.exp(ln_a)


def _interp(xs, ys, x):
    if x <= xs[0]:
        return ys[0]
    if x >= xs[-1]:
        return ys[-1]
    for x0, x1, y0, y1 in zip(xs, xs[1:], ys, ys[1:]):
        if x0 <= x <= x1:
            return y0 + (y1 - y0) * (x - x0) / (x1 - x0)
    raise ValueError(x)


def moon_summary():
    """(label, g, KS91 ratio, ROLO photopic ratio, band wavelengths, normalised factor)."""
    ybar = cie_ybar()
    etr = {}
    for r in _read_numeric_csv(SOLAR_SOURCE):
        etr[r[0]] = r[1]
    etr_w = sorted(etr)
    lam = sorted(ybar)
    sun_y = [_interp(etr_w, [etr[w] for w in etr_w], w) * ybar[w] for w in lam]
    den = _trapezoid(lam, sun_y)
    band_w = [row[0] for row in ROLO_311G]
    out = []
    for label, g in MOON_PHASES:
        albedo = [rolo_albedo(row, g, g) for row in ROLO_311G]
        num = _trapezoid(lam, [_interp(band_w, albedo, w) * sy for w, sy in zip(lam, sun_y)])
        mean = num / den
        out.append((label, g, ks91_ratio(g), mean * OMEGA_MOON_SR / math.pi, band_w,
                    [a / mean for a in albedo]))
    return out


def moon_table():
    summary = moon_summary()
    lines = [
        "# Quantiloom-Qt - spectral shape of the lunar-to-solar irradiance ratio",
        "# Written by scripts/gen_real_scene_luts.py moon -- edit that, not this.",
        "# ROLO model 311g (Kieffer & Stone 2005, AJ 129, 2887), disk-equivalent",
        "# reflectance at the 32 ROLO band centres, observer libration 0, Phi = +g,",
        "# divided by its photopic mean under the G-173 extraterrestrial sun, so",
        "# lighting.render_solar_scale (Krisciunas & Schaefer 1991) x this factor",
        "# is the spectral ratio. Flat below 350 nm and above 2383.6 nm.",
        "# Columns: wavelength_nm, " + ", ".join(
            "%s (KS91 ratio %.4e, ROLO photopic ratio %.4e)" % (label, ks, ro)
            for label, _, ks, ro, _, _ in summary),
    ]
    band_w = summary[0][4]
    factors = [s[5] for s in summary]
    rows = [(300.0, [f[0] for f in factors])]
    rows += [(w, [f[i] for f in factors]) for i, w in enumerate(band_w)]
    rows.append((15000.0, [f[-1] for f in factors]))
    for w, vals in rows:
        lines.append("%.1f," % w + ",".join("%.6f" % v for v in vals))
    return "\n".join(lines) + "\n"


def moon_report(elevations_deg=(55.0, 30.0), extinction_mag_per_airmass=0.2):
    """Print the scalars the configs use, and the illuminance they imply."""
    sun_fc = 10.0 ** (-0.4 * (SUN_V_MAG + KS91_FC_OFFSET))
    sun_lux = sun_fc * LUX_PER_FOOTCANDLE
    print("  Sun outside the atmosphere (V = %.2f): %.4g lx" % (SUN_V_MAG, sun_lux))
    for label, g, ks, ro, _, _ in moon_summary():
        print("  %-12s g = %4.1f deg: KS91 ratio %.4e (%.4f lx normal, outside the"
              " atmosphere); ROLO photopic ratio %.4e (ROLO/KS91 = %.3f)"
              % (label, g, ks, ks * sun_lux, ro, ro / ks))
        for el in elevations_deg:
            airmass = 1.0 / math.sin(math.radians(el))
            t = 10.0 ** (-0.4 * extinction_mag_per_airmass * airmass)
            print("      moon at %4.1f deg: horizontal ~ %.4f lx (k_V = %.2f mag/airmass assumed)"
                  % (el, ks * sun_lux * math.sin(math.radians(el)) * t, extinction_mag_per_airmass))


# --- driver -----------------------------------------------------------------

TABLES = {
    "solar": (SOLAR_OUTPUT, solar_table),
    "lamps": (LAMPS_OUTPUT, lamps_table),
    "moon": (MOON_OUTPUT, moon_table),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("tables", nargs="*", metavar="table",
                        help="tables to build: %s (default: all)" % ", ".join(sorted(TABLES)))
    parser.add_argument("--moon", action="store_true",
                        help="print the lunar scalars and implied illuminance, write nothing")
    parser.add_argument("--check", action="store_true",
                        help="compare against the files on disk and write nothing")
    args = parser.parse_args()
    if args.moon:
        moon_report()
        return
    names = args.tables or sorted(TABLES)
    unknown = [n for n in names if n not in TABLES]
    if unknown:
        parser.error("unknown table(s): %s" % ", ".join(unknown))
    stale = []
    for name in names:
        filename, build = TABLES[name]
        text = build()
        path = os.path.join(LUTS, filename)
        if args.check:
            try:
                with open(path, encoding="utf-8", newline="") as handle:
                    same = handle.read() == text
            except FileNotFoundError:
                same = False
            print("  %-6s %s  %s" % (name, "ok   " if same else "STALE", filename))
            if not same:
                stale.append(filename)
        else:
            with open(path, "w", encoding="utf-8", newline="") as handle:
                handle.write(text)
            print("  %-6s wrote %s (%d lines)" % (name, filename, text.count("\n")))
    if stale:
        sys.exit(1)


if __name__ == "__main__":
    main()
