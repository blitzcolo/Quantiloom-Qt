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


# --- driver -----------------------------------------------------------------

TABLES = {
    "solar": (SOLAR_OUTPUT, solar_table),
    "lamps": (LAMPS_OUTPUT, lamps_table),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("tables", nargs="*", metavar="table",
                        help="tables to build: %s (default: all)" % ", ".join(sorted(TABLES)))
    parser.add_argument("--check", action="store_true",
                        help="compare against the files on disk and write nothing")
    args = parser.parse_args()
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
