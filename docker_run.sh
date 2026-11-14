#!/bin/sh
set -eu

dw2_repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$dw2_repo_dir"
export DW2_UID="${DW2_UID:-$(id -u)}"
export DW2_GID="${DW2_GID:-$(id -g)}"

# Stay in the container by default; supplied arguments run a one-shot command.
if [ "$#" -eq 0 ]; then
    set -- bash
fi
exec docker compose run --rm builder "$@"
