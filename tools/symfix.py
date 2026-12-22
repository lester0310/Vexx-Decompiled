#!/usr/bin/env python3
"""Rename symbols inside a compiled object to their exact retail spellings.

The SN assembler (`ngcas`) cannot parse symbol names containing commas (template
argument lists) nor definition labels containing `::` or `<`. Source files
therefore reference a safe C identifier; this script rewrites the ELF symbol
table and relocations to the retail name after assembly, before linking.

Table: tools/sym_fixups.json
    { "<object basename>": [ ["<safe name>", "<retail name>"], ... ] }

An optional third element, "ctor", marks a file-local _GLOBAL_.I.* stub. The
retail constructor table is linked from .ctorsdtors and names the stub from
another object, so the stub is made global and the object's own .ctors entry is
dropped (it would add a section to the DOL, and this ngcld crashes on /DISCARD/).

usage: tools/symfix.py <object.o>
"""

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build/binutils/powerpc-eabi-objcopy"
NM = ROOT / "build/binutils/powerpc-eabi-nm"
TABLE = ROOT / "tools/sym_fixups.json"
ATTEMPTS = 5


def renames_for(obj: Path):
    if not TABLE.exists():
        return []
    table = json.loads(TABLE.read_text())
    return table.get(obj.name, [])


def stale_symbols(obj: Path, olds):
    """Return the subset of `olds` still present in the object's symbol table."""
    proc = subprocess.run([str(NM), str(obj)], capture_output=True, text=True)
    if proc.returncode != 0:
        return list(olds)
    present = set()
    for line in proc.stdout.splitlines():
        parts = line.split()
        if parts:
            present.add(parts[-1])
    return [o for o in olds if o in present]


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    obj = Path(sys.argv[1])
    pairs = renames_for(obj)
    if not pairs:
        return 0

    args = [str(OBJCOPY)]
    for old, new, *flags in pairs:
        args += ["--redefine-sym", "%s=%s" % (old, new)]
        if "ctor" in flags:
            # objcopy renames first, so the binding change matches the new name.
            args += ["--globalize-symbol", new, "--remove-section", ".ctors"]
    args.append(str(obj))

    # The emulated compiler can still be flushing the object when the wrapper
    # regains control; objcopy may then race with it.  Re-apply until the
    # rename is observable in the symbol table.
    olds = [pair[0] for pair in pairs]
    for _ in range(ATTEMPTS):
        proc = subprocess.run(args, capture_output=True, text=True)
        if proc.returncode != 0:
            sys.stderr.write(proc.stderr)
            return proc.returncode
        if not stale_symbols(obj, olds):
            return 0
    remaining = stale_symbols(obj, olds)
    sys.stderr.write(
        "symfix: %s still has %d unrenamed symbol(s) after %d attempts\n"
        % (obj, len(remaining), ATTEMPTS))
    for name in remaining[:3]:
        sys.stderr.write("  %s\n" % name)
    return 1


if __name__ == "__main__":
    sys.exit(main())
