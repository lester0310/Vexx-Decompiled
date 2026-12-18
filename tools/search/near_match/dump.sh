#!/bin/bash
# usage: dump.sh cand.cpp outdir -dl -dS -dg ...   -> RTL dumps (x.i.lreg, .greg, .sched, .flow ...) in outdir
ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
src=$(realpath "$1"); out=$2; shift 2; mkdir -p "$out"; cp "$src" "$out/x.cpp"; cd "$out"
FLAGS=$(python3 -c "import sys;sys.path.insert(0,'$ROOT/tools/search');import probe_shapes as P;print(' '.join(a if a not in('include','src') else '$ROOT/'+a for a in P.FLAGS))")
PD=$(python3 -c "import sys;sys.path.insert(0,'$ROOT/tools/search');import probe_shapes as P;print(P.PRODG_DIR)")
SN_NGC_PATH=$PD "$ROOT/tools/wibo" "$PD/ngccc.exe" $FLAGS "$@" -c -o x.o x.cpp 2>&1 | tail -3
ls
