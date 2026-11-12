#!/usr/bin/env python3
"""Translate a decomp-toolkit `ngccc.exe -c` invocation into tools/ngccc.py.

The project invokes the Windows driver as

    wibo <prodg>/ngccc.exe <flags> -MMD -c -o <obj> <src>

while tools/ngccc.py (ported from the RE4 decompilation) expects

    ngccc.py --prodg-dir .. --wrapper .. --native-dir .. <flags> -lang=c++ [-MMD]

This wrapper rewrites the flags accordingly:

  * `-x c++` / `-x c` becomes `-lang=c++` / `-lang=c`.
  * `-MMD` is dropped; `--depfile <obj>.d` is added so ninja still gets deps.

usage: tools/prodg_compile.py <prodg-dir> <native-dir> <flags...>
"""

import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main(argv) -> int:
    prodg = argv[0]
    native = argv[1]
    args = argv[2:]

    lang = "c++"
    out = None
    cflags = []
    i = 0
    while i < len(args):
        a = args[i]
        i += 1
        if a == "-x" and i < len(args):
            lang = args[i]
            i += 1
            continue
        if a == "-MMD" or a == "-MD":
            continue
        if a == "-o" and i < len(args):
            out = args[i]
            i += 1
            continue
        cflags.append(a)

    if out is None:
        sys.stderr.write("prodg_compile: no -o\n")
        return 2

    dep = os.path.splitext(out)[0] + ".d"
    cmd = [
        sys.executable,
        str(ROOT / "tools/ngccc.py"),
        "--prodg-dir", prodg,
        "--wrapper", str(ROOT / "build/tools/wibo.bin"),
        "--native-dir", native,
        "-lang=" + ("c++" if lang == "c++" else "c"),
        "--depfile", dep,
        "-o", out,
    ] + cflags
    return subprocess.run(cmd).returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
