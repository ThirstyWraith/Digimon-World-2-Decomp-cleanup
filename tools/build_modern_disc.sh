#!/usr/bin/env bash
set -euo pipefail
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
python=${DW2_PYTHON:-"$repo/.venv/bin/python"}
if [[ ! -x "$python" ]]; then python=python3; fi
exec "$python" "$repo/tools/build_disc.py" \
    --gcc "${DW2_GCC:-$HOME/.local/opt/ps1-gcc-16.2/bin/mipsel-none-elf-gcc}" "$@"
