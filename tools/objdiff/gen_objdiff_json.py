#!/usr/bin/env python3
"""Pair current objects with a frozen, retail-verified reference for objdiff."""
import argparse
import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXPECTED = os.path.join(ROOT, "expected", "USA", "src")
BUILD = os.path.join(ROOT, "build", "USA", "src")

CATEGORY = {"id": "main", "name": "Main Executable (SLUS_011.93)"}
OVERLAYS = {"id": "overlays", "name": "Stage Overlays (AAA/3.PRO/STAG*.PRO)"}
# PsyQ library units (split asm, not game code): left out of the report (issue #5).
PSYQ_UNITS = {"main/psyq", "stag1000/stag1000_libpress"}


def categories_for(unit_name):
    """main/156C -> [main]; stag1000/stag1000 -> [overlays, stag1000]."""
    top = unit_name.split("/")[0]
    if top.startswith("stag"):
        return [OVERLAYS["id"], top]
    return [CATEGORY["id"]]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--snapshot", action="store_true",
                        help="build and verify retail, then save the initial reference objects")
    parser.add_argument("--docker", action="store_true", default=os.path.exists('/.dockerenv'),
                        help="run objdiff rebuilds through Docker (automatic inside the container)")
    args = parser.parse_args()
    if args.snapshot:
        if os.path.exists(EXPECTED):
            parser.error("expected/USA/src already exists; move it aside before replacing the reference")
        subprocess.run([os.environ.get('MAKE', 'make'), 'compare', 'PYTHON=' + sys.executable],
                       cwd=ROOT, check=True)
        for dirpath, _dirs, files in os.walk(BUILD):
            for name in files:
                if name.endswith(".c.o"):
                    source = os.path.join(dirpath, name)
                    rel = os.path.relpath(source, BUILD)
                    # Renamed/deleted sources can leave old objects in build/.
                    if not os.path.isfile(os.path.join(ROOT, "src", rel[:-2])):
                        continue
                    target = os.path.join(EXPECTED, rel)
                    os.makedirs(os.path.dirname(target), exist_ok=True)
                    shutil.copyfile(source, target)

    units = []
    for dirpath, _dirs, files in os.walk(EXPECTED):
        for name in sorted(files):
            if not name.endswith(".c.o"):
                continue
            target = os.path.join(dirpath, name)
            rel = os.path.relpath(target, EXPECTED).replace("\\", "/")  # main/156C.c.o
            base = os.path.join(BUILD, rel)
            unit_name = rel[:-4]          # main/156C
            if unit_name in PSYQ_UNITS:
                continue
            source_path = "src/" + rel[:-2]  # src/main/156C.c
            units.append({
                "name": unit_name,
                "target_path": os.path.relpath(target, ROOT).replace("\\", "/"),
                "base_path": os.path.relpath(base, ROOT).replace("\\", "/"),
                "metadata": {
                    "progress_categories": categories_for(unit_name),
                    "source_path": source_path,
                },
            })
    if not units:
        raise SystemExit("no reference objects; run this script with --snapshot from a matching checkout")
    cats = [CATEGORY]
    stags = sorted({u["name"].split("/")[0] for u in units if u["name"].startswith("stag")})
    if stags:
        cats.append(OVERLAYS)
        cats += [{"id": s, "name": s.upper() + ".PRO"} for s in stags]
    config = {
        "build_target": False,
        "build_base": True,
        "custom_make": os.environ.get('MAKE', 'make'),
        "units": units,
        "progress_categories": cats,
    }
    if args.docker:
        config["custom_make"] = "docker"
        config["custom_args"] = ["compose", "run", "--rm", "-T", "builder", "make"]
    out = os.path.join(ROOT, "objdiff.json")
    with open(out, "w") as f:
        json.dump(config, f, indent=2)
    print("wrote %s (%d unit(s))" % (out, len(units)))


if __name__ == "__main__":
    main()
