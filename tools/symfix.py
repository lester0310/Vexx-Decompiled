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
"dtor" does the same for a _GLOBAL_.D.* stub and the object's .dtors entry.

A pair ["_vt.6CActor", "__vt__6CActor", "vtable"] is for a method table that the compiler
makes from a class. It is compared with the retail table and then replaced by it. "own_vtable" instead: the table
is compared and stays, because the unit owns its bytes in splits.txt.

A pair ["_vt.7CTikTok", "__vt__7CTikTok", "unit_vtable", "TikTok_table.o"] is for a table that has a unit of its own in
splits.txt. The original linker put the tables behind all other data, so a file whose neighbours have early .data cannot
own its table. The table is compared with retail as above, written to the second object next to this one, and dropped here.
Several tables of a file may name the same unit when they follow each other in retail; they are joined in retail's order.

A pair [".rodata", "<retail address>", "rodata"] is for a shared inline copy whose
constants sit with an earlier file: its code and constants then need opposite link
orders, so the object cannot own the range. The object's .rodata is compared with the
retail image at that address (a difference stops the build), its relocations are
pointed at the symbols there, and the duplicate section is dropped.

An entry [".stripped", "", "stripped"] removes the section `.stripped` with its symbols.
It holds stand-ins for functions that the original linker removed as unused but whose
constants it kept. No other section name is accepted, and the build stops if the
section is missing or the rest of the object still uses something in it.

In every object of the table, a conditional branch with a prediction hint (the lowest bit of BO, as in an asm block's
`bc 17,0`) gets its real distance in the instruction. The SN assembler leaves it to the linker, but the hint reads as + or -
by the direction of the jump, so ObjDiff read it the wrong way round. The relocation stays and the linked game is the same.

usage: tools/symfix.py <object.o>
"""

import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build/binutils/powerpc-eabi-objcopy"
LD = ROOT / "build/binutils/powerpc-eabi-ld"
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
NM = ROOT / "build/binutils/powerpc-eabi-nm"
TABLE = ROOT / "tools/sym_fixups.json"
SYMBOLS = ROOT / "config/GJXP51/symbols.txt"
DOL = ROOT / "orig/GJXP51/sys/main.dol"
ATTEMPTS = 5
STRIPPED = ".stripped"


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


def dol_bytes(dol: bytes, address: int, size: int) -> bytes:
    """Return `size` bytes of the retail image at `address`."""
    offsets, addresses, sizes = (struct.unpack_from(">18I", dol, at) for at in (0, 0x48, 0x90))
    for offset, start, length in zip(offsets, addresses, sizes):
        if start <= address and address + size <= start + length:
            return dol[offset + address - start:offset + address - start + size]
    raise ValueError("0x%08X is not in the retail image" % address)


def rodata_symbols(text: str, address: int, size: int):
    """Map address -> (name, size) for the .rodata symbols in the range."""
    found = {}
    for m in re.finditer(r"^(\S+) = \.rodata:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", text, re.M):
        start = int(m[2], 16)
        if address <= start < address + size:
            found[start] = (m[1], int(m[3], 16))
    return found


def match_rodata(data: bytes, address: int, offsets, symbols, retail: bytes):
    """Check `data` against the retail bytes; return offset -> retail symbol name."""
    names = {}
    end = 0
    for offset in sorted(set(offsets)):
        if address + offset not in symbols:
            raise ValueError("no .rodata symbol at 0x%08X" % (address + offset))
        name, size = symbols[address + offset]
        names[offset] = name
        end = max(end, offset + size)
    if not names or end > len(data) or data[:end] != retail[:end]:
        raise ValueError("constants differ from the retail image at 0x%08X" % address)
    # Only the section's own alignment padding may follow the last constant.
    if len(data) - end >= 8 or any(data[end:]):
        raise ValueError("unreferenced constants after 0x%08X" % (address + end))
    return names


def redirect_rodata(obj: Path, address: int):
    """Point the object's .rodata relocations at the retail symbols and drop the section."""
    elf = bytearray(obj.read_bytes())
    shoff, = struct.unpack_from(">I", elf, 0x20)
    shnum, shstrndx = struct.unpack_from(">HH", elf, 0x30)
    headers = [list(struct.unpack_from(">10I", elf, shoff + 40 * i)) for i in range(shnum)]

    def body(h):
        return bytes(elf[h[4]:h[4] + h[5]])

    def cstr(table, at):
        return table[at:table.index(b"\0", at)].decode()

    names = [cstr(body(headers[shstrndx]), h[0]) for h in headers]
    if ".rodata" not in names:
        raise ValueError("the object has no .rodata")
    rodata = names.index(".rodata")
    symtab = next(h for h in headers if h[1] == 2)
    strtab = headers[symtab[6]]
    symbols, strings = bytearray(body(symtab)), bytearray(body(strtab))
    bases = {}
    for i in range(len(symbols) // 16):
        _, value, _, _, _, section = struct.unpack_from(">IIIBBH", symbols, 16 * i)
        if section == rodata:
            bases[i] = value

    uses = []
    for h in headers:
        if h[1] != 4:
            continue
        for at in range(h[4], h[4] + h[5], 12):
            _, info, addend = struct.unpack_from(">IIi", elf, at)
            if info >> 8 in bases:
                uses.append((at, info & 0xFF, bases[info >> 8] + addend))
    data = body(headers[rodata])
    targets = match_rodata(data, address, [use[2] for use in uses],
                           rodata_symbols(SYMBOLS.read_text(), address, len(data)),
                           dol_bytes(DOL.read_bytes(), address, len(data)))
    index = {}
    for offset, name in targets.items():
        index[offset] = len(symbols) // 16
        symbols += struct.pack(">IIIBBH", len(strings), 0, 0, 0x10, 0, 0)
        strings += name.encode() + b"\0"
    for at, kind, offset in uses:
        struct.pack_into(">Ii", elf, at + 4, index[offset] << 8 | kind, 0)
    for h, table in ((symtab, symbols), (strtab, strings)):
        elf += b"\0" * (-len(elf) % 4)
        h[4], h[5] = len(elf), len(table)
        elf += table
    for i, h in enumerate(headers):
        struct.pack_into(">10I", elf, shoff + 40 * i, *h)
    obj.write_bytes(elf)
    subprocess.run([str(OBJCOPY), "--remove-section", ".rodata", str(obj)], check=True)


def table_words(data: bytes, relocations, addresses):
    """The words of a method table. `relocations` are (offset, symbol, addend), `addresses` maps a symbol to its retail address."""
    words = list(struct.unpack(">%dI" % (len(data) // 4), data))
    for offset, name, addend in relocations:
        address = addresses.get(name)
        if address is None:
            raise ValueError("%s of the method table is no retail symbol" % name)
        words[offset // 4] = address + addend
    return words


def write_table_unit(obj: Path, output: Path, section: str, source: str, target: str):
    """Write the table `source` of the object, which has been compared with retail, to an object that holds nothing else.

    The bytes and relocations are the compiler's. The functions that the table names become references to other objects."""
    elf = bytearray(obj.read_bytes())
    shoff, = struct.unpack_from(">I", elf, 0x20)
    shnum, shstrndx = struct.unpack_from(">HH", elf, 0x30)
    headers = [struct.unpack_from(">10I", elf, shoff + 40 * i) for i in range(shnum)]

    def cstr(table, at):
        start = headers[table][4] + at
        return elf[start:elf.index(b"\0", start)].decode()

    index = [cstr(shstrndx, h[0]) for h in headers].index(section)
    symtab = next(h for h in headers if h[1] == 2)
    used = {struct.unpack_from(">I", elf, at + 4)[0] >> 8
            for h in headers if h[1] == 4 and h[7] == index for at in range(h[4], h[4] + h[5], 12)}
    for i in used:
        name, _, _, info, other, where = struct.unpack_from(">IIIBBH", elf, symtab[4] + 16 * i)
        if info >> 4 == 0:
            raise ValueError("the table %s names a function of this file only: %s" % (source, cstr(symtab[6], name) or "a section"))
        if where != index:
            struct.pack_into(">IIIBBH", elf, symtab[4] + 16 * i, name, 0, 0, 0x10, other, 0)
    output.write_bytes(elf)
    others = [name for name, h in ((cstr(shstrndx, h[0]), h) for h in headers) if h[1] in (1, 8) and name != section]
    drop = [option for name in others for option in ("--remove-section", name)]
    subprocess.run([str(OBJCOPY)] + drop + [str(output)], check=True)
    subprocess.run([str(OBJCOPY), "--strip-unneeded", "--keep-symbol", source, str(output)], check=True)
    subprocess.run([str(OBJCOPY), "--rename-section", section + "=.data", "--globalize-symbol", source,
                    "--redefine-sym", "%s=%s" % (source, target), str(output)], check=True)


def table_range(target: str):
    """Start and end address of a retail table, from symbols.txt."""
    m = re.search(r"^%s = \.\w+:0x([0-9A-Fa-f]{8});.*size:0x([0-9A-Fa-f]+)" % re.escape(target), SYMBOLS.read_text(), re.M)
    if not m:
        raise ValueError(target + " is not in symbols.txt")
    return int(m[1], 16), int(m[1], 16) + int(m[2], 16)


def join_tables(output: Path, parts):
    """Join the objects of several tables, (target, path) each, to one unit. The tables must follow each other in retail."""
    parts = sorted((table_range(target) + (target, path)) for target, path in parts)
    for (_, end, first, _), (start, _, second, _) in zip(parts, parts[1:]):
        if end != start:
            raise ValueError("%s does not follow %s, so they cannot share the unit %s" % (second, first, output.name))
    subprocess.run([str(LD), "-r", "-o", str(output)] + [str(path) for *_, path in parts], check=True)


def redirect_table(obj: Path, source: str, target: str, own: bool = False, owned_data: bool = False, unit: Path = None):
    """Compare the method table `source` that the compiler made with the retail one, drop it and use `target`.

    The compiler puts each table in a section of its own, and the linker places these after all other data. No unit owns
    a part of that block in splits.txt, so the retail bytes stay in use.

    With `own` the unit has the table in splits.txt: the table stays, and its section becomes .data. The linker places
    .gnu.linkonce.d after the .data of all objects, so without this the table would be at the end of the block.
    With `unit` the table is written to that object, which has the range in splits.txt.
    `owned_data`: the .data that the object has is a table that this function gave to it before."""
    section = ".gnu.linkonce.d." + source
    elf = bytearray(obj.read_bytes())
    shoff, = struct.unpack_from(">I", elf, 0x20)
    shnum, shstrndx = struct.unpack_from(">HH", elf, 0x30)
    headers = [struct.unpack_from(">10I", elf, shoff + 40 * i) for i in range(shnum)]

    def cstr(table, at):
        start = headers[table][4] + at
        return elf[start:elf.index(b"\0", start)].decode()

    names = [cstr(shstrndx, h[0]) for h in headers]
    if section not in names:
        raise ValueError("the object has no table " + source)
    index = names.index(section)
    symtab = next(h for h in headers if h[1] == 2)
    symbol = lambda i: struct.unpack_from(">IIIBBH", elf, symtab[4] + 16 * i)
    relocations = []
    for h in headers:
        if h[1] == 4 and h[7] == index:
            for at in range(h[4], h[4] + h[5], 12):
                offset, info, addend = struct.unpack_from(">IIi", elf, at)
                if info & 0xFF != 1:
                    raise ValueError("unexpected relocation in the table " + source)
                relocations.append((offset, cstr(symtab[6], symbol(info >> 8)[0]), addend))
    text = SYMBOLS.read_text()
    found = {m[1]: (int(m[2], 16), m[3]) for m in re.finditer(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]{8});(.*)$", text, re.M)}
    addresses = {name: address for name, (address, _) in found.items()}
    addresses.update({"%s_%08X" % (name, address): address for name, (address, _) in found.items()})  # local symbols
    if target not in found:
        raise ValueError(target + " is not in symbols.txt")
    address, rest = found[target]
    data = bytes(elf[headers[index][4]:headers[index][4] + headers[index][5]])
    if int(re.search(r"size:0x([0-9A-Fa-f]+)", rest)[1], 16) != len(data):
        raise ValueError("%s has another size than the retail table" % source)
    retail = struct.unpack(">%dI" % (len(data) // 4), dol_bytes(DOL.read_bytes(), address, len(data)))
    for i, (ours, theirs) in enumerate(zip(table_words(data, relocations, addresses), retail)):
        if ours != theirs:
            raise ValueError("%s differs from retail at word %d: 0x%08X, retail 0x%08X" % (source, i, ours, theirs))
    if own:
        if any(names[i] == ".data" and h[5] and not owned_data for i, h in enumerate(headers)):
            raise ValueError("a unit with other .data cannot own a method table yet")
        subprocess.run([str(OBJCOPY), "--rename-section", section + "=.data", "--globalize-symbol", source,
                        "--redefine-sym", "%s=%s" % (source, target), str(obj)], check=True)
        return
    if unit is not None:
        write_table_unit(obj, unit, section, source, target)
    for i in range(symtab[5] // 16):  # the symbol becomes a reference to another object
        name, _, _, _, other, where = symbol(i)
        if cstr(symtab[6], name) == source:
            struct.pack_into(">IIIBBH", elf, symtab[4] + 16 * i, name, 0, 0, 0x10, other, 0)
    obj.write_bytes(elf)
    subprocess.run([str(OBJCOPY), "--remove-section", section, "--remove-section", ".rela" + section,
                    "--redefine-sym", "%s=%s" % (source, target), str(obj)], check=True)


def section_symbols(listing: str, section: str):
    """Names of the symbols that an `objdump -t` listing defines in the section."""
    names = []
    for line in listing.splitlines():
        m = re.match(r"^[0-9a-fA-F]{8} .{7} (\S+)\t[0-9a-fA-F]{8} (?:0x\w+ )?(\S+)$", line)
        if m and m[1] == section and m[2] != section:
            names.append(m[2])
    return names


def outside_uses(listing: str, section: str, names):
    """Relocations of an `objdump -r` listing outside the section that point into it."""
    uses, current = [], None
    for line in listing.splitlines():
        m = re.match(r"^RELOCATION RECORDS FOR \[(.+)\]:", line)
        if m:
            current = m[1]
            continue
        m = re.match(r"^[0-9a-fA-F]{8}\s+R_PPC_\w+\s+(\S+)$", line)
        if m and current != section:
            base = re.sub(r"[+-]0x[0-9a-fA-F]+$", "", m[1])
            if base == section or base in names:
                uses.append("%s: %s" % (current, m[1]))
    return uses


def strip_section(obj: Path, section: str):
    """Remove the stand-ins for functions that the original linker stripped."""
    if section != STRIPPED:
        raise ValueError("only %s may be stripped, not %s" % (STRIPPED, section))
    listings = [subprocess.run([str(OBJDUMP), flag, str(obj)], capture_output=True, text=True, check=True).stdout
                for flag in ("-t", "-r")]
    names = section_symbols(listings[0], section)
    if not names:
        raise ValueError("the object has no functions in %s" % section)
    uses = outside_uses(listings[1], section, names)
    if uses:
        raise ValueError("stripped code is still used by " + uses[0])
    args = [str(OBJCOPY), "--remove-section", section, "--remove-section", ".rela" + section]
    for name in names:
        args += ["--strip-symbol", name]
    subprocess.run(args + [str(obj)], check=True)


def hinted_distance(word: int, place: int, target: int):
    """The branch with its distance filled in, or None when it is not a relative conditional branch with a hint."""
    if word >> 26 != 16 or word & 2 or not word >> 21 & 1:
        return None
    distance = target - place
    if distance & 3 or not -0x8000 <= distance < 0x8000:
        raise ValueError("a conditional branch at 0x%x cannot reach 0x%x" % (place, target))
    return word & 0xFFFF0003 | distance & 0xFFFC


def place_hinted_branches(obj: Path) -> int:
    """Fill in the distance of hinted branches inside a section. The relocations stay; returns how many changed."""
    elf = bytearray(obj.read_bytes())
    shoff, = struct.unpack_from(">I", elf, 0x20)
    shnum, = struct.unpack_from(">H", elf, 0x30)
    headers = [struct.unpack_from(">10I", elf, shoff + 40 * i) for i in range(shnum)]
    count = 0
    for h in (h for h in headers if h[1] == 4):  # SHT_RELA: the linker takes the target from the addend, not from the instruction
        code, symtab = headers[h[7]], headers[h[6]]
        for at in range(h[4], h[4] + h[5], 12):
            place, info, addend = struct.unpack_from(">IIi", elf, at)
            if info & 0xFF != 11:  # R_PPC_REL14
                continue
            _, value, _, _, _, section = struct.unpack_from(">IIIBBH", elf, symtab[4] + 16 * (info >> 8))
            if section != h[7]:
                continue
            word, = struct.unpack_from(">I", elf, code[4] + place)
            placed = hinted_distance(word, place, value + addend)
            if placed is not None and placed != word:
                struct.pack_into(">I", elf, code[4] + place, placed)
                count += 1
    if count:
        obj.write_bytes(elf)
    return count


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    obj = Path(sys.argv[1])
    entries = renames_for(obj)
    pairs = [e for e in entries if not {"rodata", "stripped", "vtable", "own_vtable", "unit_vtable"} & set(e[2:])]
    status = rename(obj, pairs) if pairs else 0
    for _, address, *_ in (e for e in entries if "rodata" in e[2:]):
        if status == 0:
            try:
                redirect_rodata(obj, int(address, 16))
            except ValueError as error:
                sys.stderr.write("symfix: %s: %s\n" % (obj, error))
                obj.unlink()  # ninja must not take the unchecked object as built
                status = 1
    owned = False
    units = [obj.with_name(e[3]) for e in entries if "unit_vtable" in e[2:]]
    parts = {unit: [] for unit in units if units.count(unit) > 1}  # units with several tables that follow each other
    for unit in units:  # an old one must not stay when something fails
        unit.unlink(missing_ok=True)
    for source, target, flag, *rest in (e for e in entries if {"vtable", "own_vtable", "unit_vtable"} & set(e[2:])):  # after the renames: the table names functions
        if status == 0:
            try:
                unit = obj.with_name(rest[0]) if flag == "unit_vtable" else None
                if unit in parts:
                    part = unit.with_suffix(".part%d" % len(parts[unit]))
                    parts[unit].append((target, part))
                    unit = part
                redirect_table(obj, source, target, own=flag == "own_vtable", owned_data=owned, unit=unit)
                owned = owned or flag == "own_vtable"
            except (ValueError, subprocess.CalledProcessError) as error:
                sys.stderr.write("symfix: %s: %s\n" % (obj, error))
                obj.unlink()  # ninja must not take the unchecked object as built
                status = 1
    for unit, tables in parts.items():
        if status == 0:
            try:
                join_tables(unit, tables)
            except (ValueError, subprocess.CalledProcessError) as error:
                sys.stderr.write("symfix: %s: %s\n" % (obj, error))
                obj.unlink()  # ninja must not take the unchecked object as built
                status = 1
        for _, part in tables:
            part.unlink(missing_ok=True)
    for section, *_ in (e for e in entries if "stripped" in e[2:]):
        if status == 0:
            try:
                strip_section(obj, section)
            except (ValueError, subprocess.CalledProcessError) as error:
                sys.stderr.write("symfix: %s: %s\n" % (obj, error))
                obj.unlink()  # ninja must not take the unchecked object as built
                status = 1
    if status == 0:
        try:
            place_hinted_branches(obj)
        except ValueError as error:
            sys.stderr.write("symfix: %s: %s\n" % (obj, error))
            obj.unlink()  # ninja must not take the unchecked object as built
            status = 1
    if status:
        for unit in units:
            unit.unlink(missing_ok=True)
    return status


def rounds(pairs):
    """Split the pairs so that no round has a target twice: objcopy refuses that in one call.

    Two spellings of one function in an object are normal: a method and an `extern "C"` name."""
    split = []
    for pair in pairs:
        for part in split:
            if all(pair[1] != other[1] for other in part):
                part.append(pair)
                break
        else:
            split.append([pair])
    return split


def rename(obj: Path, pairs) -> int:
    for part in rounds(pairs):
        status = rename_round(obj, part)
        if status:
            return status
    return 0


def rename_round(obj: Path, pairs) -> int:
    args = [str(OBJCOPY)]
    for old, new, *flags in pairs:
        args += ["--redefine-sym", "%s=%s" % (old, new)]
        if "ctor" in flags:
            # objcopy renames first, so the binding change matches the new name.
            args += ["--globalize-symbol", new, "--remove-section", ".ctors"]
        if "dtor" in flags:
            args += ["--globalize-symbol", new, "--remove-section", ".dtors"]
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
