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


# --- driver -----------------------------------------------------------------

TABLES = {
    "solar": (SOLAR_OUTPUT, solar_table),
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
