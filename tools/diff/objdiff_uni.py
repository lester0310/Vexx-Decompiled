#!/usr/bin/env python3
"""
tools/diff/objdiff_uni.py — Fast unified diff of retail vs local build

Disassembles both build/GJXP51/obj/game/<unit>.o and build/GJXP51/src/game/<unit>.o
using powerpc-eabi-objdump -dr and generates a unified diff.
Relocations appear on separate lines, allowing control flow checks even when target
addresses differ.

Usage:
    python3 tools/diff/objdiff_uni.py <unit_name>
    python3 tools/diff/objdiff_uni.py fn_80194424
"""

import subprocess
import re
import sys
import difflib
import os

OBJDUMP = os.path.join(os.path.dirname(__file__), '..', '..', 'build', 'binutils', 'powerpc-eabi-objdump')
if not os.path.exists(OBJDUMP):
    OBJDUMP = 'build/binutils/powerpc-eabi-objdump'

def dis(path):
    if not os.path.exists(path):
        print(f"Error: file not found: {path}", file=sys.stderr)
        return []
    out = subprocess.run([OBJDUMP, '-dr', path], capture_output=True, text=True).stdout
    if '>:' not in out:
        return []
    body = out.split('>:', 1)[1].split('\n\n', 1)[0]
    res = []
    for l in body.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)', l)
        if m:
            res.append(m.group(2).strip())
        elif 'R_PPC' in l:
            res.append('    ' + (l.split('R_', 1)[1].strip() if 'R_' in l else l))
    return res

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 tools/diff/objdiff_uni.py <unit_name>")
        sys.exit(1)

    u = sys.argv[1].replace('.o', '').replace('game/', '')
    retail_p = f'build/GJXP51/obj/game/{u}.o'
    ours_p = f'build/GJXP51/src/game/{u}.o'

    a = dis(retail_p)
    b = dis(ours_p)

    if not a or not b:
        sys.exit(1)

    diff = list(difflib.unified_diff(a, b, f'retail ({u})', f'ours ({u})', lineterm='', n=3))
    if not diff:
        print(f"OK: {u} assembly matches cleanly!")
    else:
        print('\n'.join(diff))

if __name__ == '__main__':
    main()
