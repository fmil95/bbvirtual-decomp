#!/usr/bin/env bash
# One-time setup: submodules, Python venv, PsyQ gcc 2.7.2, library signatures.
set -euo pipefail
cd "$(dirname "$0")/.."

OLD_GCC=0.17   # https://github.com/decompals/old-gcc/releases

git submodule update --init --recursive
[ -d .venv ] || python3 -m venv .venv
.venv/bin/pip install -q -r requirements.txt

if [ ! -x tools/gcc-2.7.2/cc1 ]; then
    mkdir -p tools/gcc-2.7.2
    curl -sSfL "https://github.com/decompals/old-gcc/releases/download/$OLD_GCC/gcc-2.7.2-psx.tar.gz" \
        | tar xz -C tools/gcc-2.7.2
fi

# Only needed to rerun tools/psyq_split.py
if [ -z "${SKIP_SIGNATURES:-}" ] && [ ! -d tools/psyq_signatures ]; then
    mkdir -p tools/psyq_signatures
    curl -sSfL https://github.com/lab313ru/psx_psyq_signatures/archive/refs/heads/main.tar.gz \
        | tar xz -C tools/psyq_signatures --strip-components=1
fi

for tool in mipsel-linux-gnu-as mipsel-linux-gnu-ld mipsel-linux-gnu-objcopy mipsel-linux-gnu-cpp ninja; do
    command -v "$tool" >/dev/null || echo "missing: $tool (apt install binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu ninja-build)"
done
echo "setup done"
