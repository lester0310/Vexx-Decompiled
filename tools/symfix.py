#!/usr/bin/env python3
"""Rename symbols inside a compiled object to their exact retail spellings.

The SN assembler (`ngcas`) cannot parse symbol names containing commas (template
argument lists) nor definition labels containing `::` or `<`. Source files
therefore reference a safe C identifier; this script rewrites the ELF symbol
table and relocations to the retail name after assembly, before linking.

Table: tools/sym_fixups.json
    { "<object basename>": [ ["<safe name>", "<retail name>"], ... ] }

usage: tools/symfix.py <object.o>
"""

import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build/binutils/powerpc-eabi-objcopy"
TABLE = ROOT / "tools/sym_fixups.json"


def renames_for(obj: Path):
    if not TABLE.exists():
        return []
    table = json.loads(TABLE.read_text())
    return table.get(obj.name, [])


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    obj = Path(sys.argv[1])
    pairs = renames_for(obj)
    if not pairs:
        return 0
    args = [str(OBJCOPY)]
    for old, new in pairs:
        args += ["--redefine-sym", "%s=%s" % (old, new)]
    args.append(str(obj))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode != 0:
        sys.stderr.write(proc.stderr)
        return proc.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main())
