#!/usr/bin/env bash
# Standalone compilation script for SN Systems ProDG (GCC 2.95) under wibo
# Usage: ./compile.sh <input.c/.cpp> -o <output.o>
set -e

ROOT="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")/../.." && pwd)"
PRODG="$ROOT/build/compilers/ProDG/3.9.3"
WIBO="$ROOT/build/tools/wibo"

INPUT="$1"
OUTPUT="$3"

env SN_NGC_PATH="$PRODG" "$WIBO" "$PRODG/ngccc.exe" \
    -c -O2 -G0 -x c++ \
    -I "$ROOT/include" \
    -I "$ROOT/src" \
    -I "$ROOT/src/Speed/GameCube/bWare/GameCube/dolphinsdk/include" \
    -I "$ROOT/include/libc" \
    -I "$ROOT/build/GJXP51/include" \
    -I "$ROOT/tools/decomp-permuter" \
    -DTARGET_GC \
    -DBUILD_VERSION=0 \
    -DVERSION_GJXP51 \
    -DNDEBUG=1 \
    "$INPUT" \
    -o "$OUTPUT"
