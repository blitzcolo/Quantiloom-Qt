#!/usr/bin/env python3
"""Diurnal forcing files for the real_* scenes whose temperatures are solved.

Only the container port solves its temperature field (the outpost and the
airliner state theirs). This reuses scripts/gen_env_forcing.py unchanged --
its sun-path solve, its clear-sky correlations and its file format -- and only
adds the port's own entry, so the file it writes reads exactly like the env_*
ones. Writes assets/forcing/real_container_port_day.csv.

    python3 scripts/gen_real_forcing.py [--check]

The climate below is an ASSUMED early-summer maritime day, not a measured
forcing. With the scene's NN atmosphere the solver replaces the file's sun
(dni, diffuse) and sky-temperature columns by the networks' own, evaluated at
each row's sun elevation, air temperature and humidity; the air temperature
and humidity columns, and the sun path, are what this file decides.
"""

import argparse
import importlib.util
import os

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location("gen_env_forcing", os.path.join(HERE, "gen_env_forcing.py"))
gen_env_forcing = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(gen_env_forcing)

SCENES = [
    dict(
        name="real_container_port", config="real_container_port_spectral.toml",
        # The day config's [lighting] sun_direction (27.2 deg up, west-south-
        # west) at 16.7 h in early summer: that is latitude 38.6 deg, a
        # temperate port. 16.5 h would put the same sun at 21 deg N -- too
        # far south for this climate -- because at 27 deg the late-afternoon
        # sun is near the highest it can be that far from noon.
        sun_direction=(-0.60, 0.42, 0.55),
        hour=16.7, declination_deg=20.0,
        # Air 290-298 K (17-25 C), lowest at 03 h, highest at 15 h; humid sea
        # air, rh 62-78 %. The same profile as env_seaside, two kelvin cooler.
        air_min=290.0, air_max=298.0,
        rh_mean=70.0, rh_swing=8.0,
        turbidity=0.20, diffuse_ratio=0.18,
        note="ASSUMED early-summer maritime day for the container quay (not a "
             "measured forcing); the solver's NN atmosphere supplies the sun and "
             "sky columns, this file the air, humidity and sun path.",
    ),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true",
                        help="verify the sun path and write nothing")
    args = parser.parse_args()
    out_dir = os.path.join(os.path.dirname(HERE), "assets", "forcing")
    print("Solving each scene's sun path from its own lighting:")
    for scene in SCENES:
        gen_env_forcing.generate(scene, out_dir, args.check)


if __name__ == "__main__":
    main()
