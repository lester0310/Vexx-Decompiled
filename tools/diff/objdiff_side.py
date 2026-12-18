#!/usr/bin/env python3
"""
tools/diff/objdiff_side.py — Relocation-normalized side-by-side assembly diff

Compares retail object (.o) and candidate object (.o) side-by-side.
Normalizes relocations (R_PPC_REL*, R_PPC_ADDR16_*, R_PPC_SDA*) so branches
and symbol addresses don't cause false positives or alignment shifts.

Usage:
    python3 tools/diff/objdiff_side.py <retail.o> <candidate.o>
    python3 tools/diff/objdiff_side.py build/GJXP51/obj/game/fn_80194424.o $TMPDIR/cand_fn_80194424.o
"""

import subprocess
import re
import sys
import os

OBJDUMP = os.path.join(os.path.dirname(__file__), '..', '..', 'build', 'binutils', 'powerpc-eabi-objdump')
if not os.path.exists(OBJDUMP):
    OBJDUMP = 'build/binutils/powerpc-eabi-objdump'

def dis(path):
    cmd = [OBJDUMP, '-dr', path]
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    if '>:' not in out:
        return []
    body = out.split('>:', 1)[1].split('\n\n', 1)[0]
    res = []
    for line in body.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)', line)
        if m:
            res.append([m.group(2).strip(), None])
            continue
        r = re.search(r'R_PPC_(REL\d+|ADDR16_\w+|SDA\w+)\s+(\S+)', line)
        if r and res:
            res[-1][1] = (r.group(1), r.group(2))
    return res

def norm(ins, rel):
    s = ins
    if rel:
        # Normalize relative branches to symbol target name
        s = re.sub(r'(b\w*)\s+[0-9a-f]+ <[^>]*>', r'\1 <%s>' % rel[1], s)
        # Normalize address/SDA offsets referencing symbols
        s = re.sub(r'(lis|addi|lfs|stw|lwz|stfs|stb|lha|ori)\s+(r\d+),[^,]+,.*', r'\1 \2,<%s>' % rel[1], s)
        s = re.sub(r'\s+', ' ', s)
    else:
        # In retail binaries, local branches resolve to <func+0xNN>, normalize to <.text+0xNN>
        s = re.sub(r'(b\w*)\s+[0-9a-f]+ <[^+>]*\+(0x[0-9a-f]+)>', r'\1 <.text+\2>', s)
        s = re.sub(r'\s+', ' ', s)
    return s

def get(path):
    d = dis(path)
    out = []
    for ins, rel in d:
        out.append((ins, norm(ins, rel), rel))
    return out

def main():
    if len(sys.argv) < 3:
        print("Usage: python3 tools/diff/objdiff_side.py <retail.o> <candidate.o>")
        sys.exit(1)

    a = get(sys.argv[1])
    b = get(sys.argv[2])
    print(f"retail ({len(a)} insns) vs candidate ({len(b)} insns):")
    print(f"{'#':>3} {'RETAIL':<36} {'CANDIDATE':<36} {'STATUS'}")
    print("-" * 84)

    n = max(len(a), len(b))
    mismatches = 0
    for i in range(n):
        x = a[i] if i < len(a) else ('', '', '')
        y = b[i] if i < len(b) else ('', '', '')
        ok = (x[1] == y[1])
        if not ok:
            mismatches += 1
        status = '' if ok else '<<< MISMATCH'
        print(f"{i:3d} {x[1]:<36} {y[1] if not ok else '':<36} {status}")

    print("-" * 84)
    if mismatches == 0 and len(a) == len(b):
        print(f"ALL {n}/{n} INSTRUCTIONS MATCH (relocations normalized)")
    else:
        print(f"{mismatches} mismatch(es) found")

if __name__ == '__main__':
    main()
