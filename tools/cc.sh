#!/usr/bin/env bash
# PsyQ-style compile: cpp -> cc1 (PsyQ gcc 2.7.2) -> maspsx (ASPSX emulation) -> GNU as
# usage: cc.sh <in.c> <out.o> <G> [cc1 flags...]
set -euo pipefail
in=$1 out=$2 g=$3; shift 3
here=$(cd "$(dirname "$0")" && pwd)

mipsel-linux-gnu-cpp -Iinclude -undef -Wall -lang-c -fno-builtin \
    -D__GNUC__=2 -Dmips -D__mips__ -Dpsx -D__psx__ -D_LANGUAGE_C -DLANGUAGE_C \
    ${CPP_DEFS-} -MMD -MF "$out.d" -MT "$out" "$in" \
  | "$here/gcc-2.7.2/cc1" -quiet -mcpu=3000 -mgas -msoft-float -fgnu-linker -G"$g" "$@" \
  | "${PYTHON:-python3}" "$here/maspsx/maspsx.py" --aspsx-version=2.56 --expand-div --use-comm-section -G"$g" \
  | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out"
