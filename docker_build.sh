#!/bin/sh
set -eu

dw2_repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$dw2_repo_dir"
exec docker compose build "$@" builder
