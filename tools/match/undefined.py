#!/usr/bin/env python3
"""List the symbols that no object of the last link defines (ngcld only stops with code 99 and no message).

usage: undefined.py      run after a failed link; reads build/GJXP51/main.elf.inputs.ld
Some names are always listed (linker script symbols and unused symbol table entries). Look for new ones, often `lbl_...`.
"""
import collections
import re
import subprocess

files = sorted(set(re.findall(r"build/[\w/.-]+\.o", open("build/GJXP51/main.elf.inputs.ld").read())))
out = subprocess.run(["build/binutils/powerpc-eabi-nm", "-A"] + files, capture_output=True, text=True).stdout
defined, wanted = set(), collections.defaultdict(list)
for line in out.splitlines():
    path, rest = line.split(":", 1)
    kind, name = rest.split()[-2:]
    if kind == "U":
        wanted[name].append(path.rsplit("/", 1)[-1])
    else:
        defined.add(name)
for name in sorted(wanted):
    if name not in defined:
        print(name, " ".join(wanted[name][:4]))
