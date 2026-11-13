#!/usr/bin/env bash
set -euo pipefail
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
if (( $# == 0 )); then
    set -- "$HOME/Downloads/Digimon World 2 (USA).bin"
fi
"$repo/tools/build_modern_disc.sh" "$@"
exec "${DW2_DUCKSTATION:-duckstation-qt}" "$repo/build/modern-disc/DW2-modern.cue"
