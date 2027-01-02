#!/usr/bin/env bash
# Format the C code with .clang-format (Allman braces). Pass files to format only those, or --check to only check.
# The overlays are left out: tools/vnm.py writes them, and they hold no code. So is
# include_asm.h, which comes from maspsx.
set -euo pipefail
cd "$(dirname "$0")/.."

mode=(-i)
if [ "${1-}" = --check ]; then
    mode=(--dry-run -Werror)
    shift
fi
if [ $# -eq 0 ]; then
    set -- src/*.c $(ls include/*.h | grep -v include_asm.h)
fi
.venv/bin/clang-format "${mode[@]}" "$@"
