#!/usr/bin/env python3
"""
tools/search/probe_shapes.py — Parallel Candidate Shape Prober

Compiles candidate source shapes in parallel without polluting the git working tree
(working files go to $TMPDIR/vexx-cands/), and scores each candidate
authoritatively using tools/verify_unit.py against the retail object slice.

Usage as module:
    from tools.probe_shapes import run

    candidates = [
        ("fn_80199df8", "return_self", src_code_1),
        ("fn_80199df8", "pad_volatile", src_code_2),
    ]
    results = run(candidates, workers=4)

Usage from CLI:
    python3 tools/search/probe_shapes.py <unit> <candidate_file.cpp>
"""

import sys
import subprocess
import os
import json
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DEFAULT_OUT_DIR = os.path.join(tempfile.gettempdir(), 'vexx-cands')

FLAGS = [
    '-O2',
    '-I', 'include',
    '-I', 'src',
    '-I', 'src/game',
    '-I', 'src/Speed/GameCube/bWare/GameCube/dolphinsdk/include',
    '-I', 'include/libc',
    '-DTARGET_GC',
    '-I', 'build/GJXP51/include',
    '-DBUILD_VERSION=0',
    '-DVERSION_GJXP51',
    '-DNDEBUG=1',
    '-O2',
    '-G0',
]

# Stock SN ProDG 3.9.3 (cc1plus "SN BUILD v1.76"), the compiler the game was
# built with. The native build in 3.9.3-v1.79-off is a newer front end and
# mis-scores some units (e.g. float-constant pools), so it is not used here.
PRODG_DIR = os.path.join(ROOT_DIR, 'build', 'compilers', 'ProDG', '3.9.3')

def test_candidate(item, out_dir=DEFAULT_OUT_DIR):
    """
    item: tuple of (unit_name, candidate_tag, source_string[, extra_cflags])
    """
    unit, name, source = item[:3]
    extra_cflags = list(item[3]) if len(item) > 3 else []
    os.makedirs(out_dir, exist_ok=True)
    # One directory per candidate; the object is named <unit>.o so that
    # tools/wibo applies the unit's tools/sym_fixups.json entry, as in ninja.
    cand_dir = os.path.join(out_dir, f"{unit}_{name}")
    os.makedirs(cand_dir, exist_ok=True)
    src_path = os.path.join(cand_dir, f"{unit}.cpp")
    with open(src_path, 'w') as f:
        f.write(source)

    obj_path = os.path.join(cand_dir, f"{unit}.o")
    if os.path.exists(obj_path):
        os.remove(obj_path)
    # Same invocation as the ninja ngccc rule in tools/project.py.
    cmd = [
        'tools/wibo', os.path.join(PRODG_DIR, 'ngccc.exe'),
        *FLAGS,
        *extra_cflags,
        '-c', '-o', obj_path, src_path,
    ]
    env = dict(os.environ, SN_NGC_PATH=PRODG_DIR)

    comp = subprocess.run(cmd, cwd=ROOT_DIR, env=env, capture_output=True, text=True, timeout=120)
    if comp.returncode != 0 or not os.path.exists(obj_path):
        err_msg = (comp.stdout + comp.stderr).strip()[-400:]
        return {
            'unit': unit,
            'candidate': name,
            'exit': comp.returncode,
            'result': err_msg,
            'status': 'COMPILE_ERROR'
        }

    retail_obj = os.path.join(ROOT_DIR, 'build', 'GJXP51', 'obj', 'game', f"{unit}.o")
    verify = subprocess.run(
        ['python3', 'tools/verify_unit.py', retail_obj, obj_path, '--all'],
        cwd=ROOT_DIR,
        capture_output=True,
        text=True
    )
    res_str = (verify.stdout + verify.stderr).strip()
    status = 'OK' if verify.returncode == 0 else 'FAIL'

    return {
        'unit': unit,
        'candidate': name,
        'exit': verify.returncode,
        'result': res_str,
        'status': status,
        'src': src_path,
        'obj': obj_path
    }

def run(items, workers=3, out_dir=DEFAULT_OUT_DIR):
    """
    Run candidate probes in parallel.
    items: list of (unit, candidate_name, source_code)
    """
    results = []
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for x in pool.map(lambda it: test_candidate(it, out_dir), items):
            results.append(x)
            preview = (x['result'] or '').replace('\n', ' | ')[:140]
            print(f"[{x['status']:<4}] {x['unit']} :: {x['candidate']} (exit {x['exit']}) -> {preview}", flush=True)
    return results

def main():
    if len(sys.argv) < 3:
        print("Usage: python3 tools/search/probe_shapes.py <unit> <candidate.cpp>")
        print("Or import 'run' in a custom batch script.")
        sys.exit(1)

    unit = sys.argv[1]
    cand_path = sys.argv[2]
    with open(cand_path, 'r') as f:
        source = f.read()

    name = os.path.splitext(os.path.basename(cand_path))[0]
    res = test_candidate((unit, name, source))
    print(f"Result for {unit} ({name}): exit {res['exit']}")
    print(res['result'])

if __name__ == '__main__':
    main()
