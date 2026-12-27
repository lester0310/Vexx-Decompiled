#!/usr/bin/env python3
"""Relocation-aware comparison of a retail slice and a compiled unit.

Usage:
  python3 tools/verify_unit.py game/<unit> [--all] [--symbol NAME]
  python3 tools/verify_unit.py <target.o> <compiled.o> [--all]

Compares every function's instruction words, resolving local branch
relocations and masking fields covered by external relocations.  External
relocation symbols are compared by name, with the project's audited linker
aliases normalized.  This is the authoritative unit check; raw fdiff
under-reports branches that carry R_PPC_REL14/REL24 in the source object.
"""
import argparse
import functools
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build/binutils/powerpc-eabi-objcopy"
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
NM = ROOT / "build/binutils/powerpc-eabi-nm"

# Audited linker aliases; the addresses are checked in Wave 1 evidence.
ALIASES = {
    'SetAnimationMultiplier__6CActorfi': 'SetAnimationMultiplier__6CActorFfi',
    'SetShadowType__5CMeshi': 'CMesh::SetShadowType',

    "_._t8safe_ptr1Z6CActor": "__dt_t8safe_ptr1Z6CActor",
    # AudioInstance: x_std::list<AudioInstance*> member instantiations live at
    # fn_8024Cxxx in symbols.txt; the retail objects keep the mangled names.
    "__ct__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FRCQ25x_std27allocator<P13AudioInstance>": "__ct__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCQ25x_std27allocator_P13AudioInstance_",
    "__dt__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv": "__dt__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv",
    "begin__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv": "begin__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv",
    "clear__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv": "clear__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv",
    "empty__Q25x_std60list<P13AudioInstance,Q25x_std27allocator>CFv": "empty__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv",
    "end__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv": "end__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv",
    "erase__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FQ35x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>8iterator": "erase__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FQ35x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__8iterator",
    "push_back__Q25x_std56vector<11DiskRequest,Q25x_std24allocator<11DiskRequest>>FRC11DiskRequest": "push_back__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FRC11DiskRequest",
    "push_back__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FRCP13AudioInstance": "push_back__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCP13AudioInstance",
    "size__Q25x_std60list<P13AudioInstance,Q25x_std27allocator>CFv": "size__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv",
    "__ct__Q25x_std34vector<Ui,Q25x_std13allocator<Ui>>FRCQ25x_std13allocator<Ui>":
        "__ct__vector_uint_ui",
    # fn_801ad038 list / camera / info external symbol aliases
    "size__Q25x_std192list<Q25x_std72pair<17safe_ptr,Q223CMiniGameCameraBehavior17ActorToFollowInfo>,Q25x_std93allocator<Q25x_std72pair<17safe_ptr,Q223CMiniGameCameraBehavior17ActorToFollowInfo>>>CFv":
        "list_size_safe",
    "CBlendedCamera::NormalizedScreenCoordinates": "NSC_safe",
    "empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator":
        "empty__Q25x_std60list<P13CScreenSprite,Q25x_std27allocator>CFv",
    "Parse__10CSoundInfoPv": "CSoundInfo::Parse",
    "EndAttack__13CPlayerObject": "CPlayerObject::EndAttack",
    "CalculateGlidingVelocity__13CPlayerObjectf": "CPlayerObject::CalculateGlidingVelocity",
}
SECTION_SYMBOLS = {".rodata", ".sdata2", ".sdata", ".data", ".bss", ".sbss"}
ALLOW_SECTION_SYMBOLS = False
GLOBAL_SYMBOLS = None


def get_global_symbols():
    global GLOBAL_SYMBOLS
    if GLOBAL_SYMBOLS is None:
        GLOBAL_SYMBOLS = {}
        sym_file = ROOT / "config/GJXP51/symbols.txt"
        if sym_file.exists():
            with open(sym_file) as f:
                for line in f:
                    m = re.match(r"^(\S+)\s*=\s*[^:]+:0x([0-9a-fA-F]+);", line)
                    if m:
                        GLOBAL_SYMBOLS[m.group(1)] = int(m.group(2), 16)
        ld_file = ROOT / "config/GJXP51/ldscript.ld"
        if ld_file.exists():
            with open(ld_file) as f:
                for line in f:
                    m = re.match(r"^PROVIDE\s*\(\s*(\S+)\s*=\s*0x([0-9a-fA-F]+)\s*\)\s*;", line.strip())
                    if m and m.group(1) not in GLOBAL_SYMBOLS:
                        GLOBAL_SYMBOLS[m.group(1)] = int(m.group(2), 16)
    return GLOBAL_SYMBOLS


def canonical(name):
    name = name.split("+0x")[0]
    return ALIASES.get(name, name)


def symbol_matches(a, b):
    if canonical(a) == canonical(b):
        return True
    if ALLOW_SECTION_SYMBOLS and (a in SECTION_SYMBOLS or b in SECTION_SYMBOLS):
        return True
    return False


def read_section(obj, section):
    with tempfile.TemporaryDirectory() as td:
        out = Path(td) / "section.bin"
        subprocess.run(
            [str(OBJCOPY), "-O", "binary", "--only-section=" + section,
             str(obj), str(out)],
            check=True, capture_output=True)
        return out.read_bytes()


CODE = ".text"  # the section with the code; the start-up unit has its code in .init


def code_section(obj):
    r = subprocess.run([str(OBJDUMP), "-h", str(obj)], capture_output=True, text=True)
    names = {line.split()[1] for line in r.stdout.splitlines() if re.match(r"\s*\d+\s+\.", line)}
    return ".init" if ".init" in names and ".text" not in names else ".text"


def read_relocs(obj):
    # Only the code: offsets in other sections (.ctors, .data) would be mistaken
    # for relocations on the instruction at the same offset.
    r = subprocess.run([str(OBJDUMP), "-r", "-j", CODE, str(obj)],
                       capture_output=True, text=True)
    relocs = {}
    for line in r.stdout.splitlines():
        m = re.match(r"^([0-9a-fA-F]{8})\s+(R_PPC_\w+)\s+(\S+)$", line.strip())
        if m:
            offset = int(m.group(1), 16)
            # CodeWarrior puts EMB_SDA21 on the low half of the instruction,
            # ProDG and the split objects on the instruction itself.
            if m.group(2) == "R_PPC_EMB_SDA21":
                offset &= ~3
            relocs[offset] = (m.group(2), m.group(3))
    return relocs


def symbols(obj):
    r = subprocess.run([str(NM), "-n", str(obj)],
                       capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            out.append((int(parts[0], 16), parts[1], parts[2]))
    return out


@functools.lru_cache(maxsize=None)
def text_symbols(obj):
    return [(v, n) for v, t, n in symbols(obj)
            if t in ("T", "t") and not n.startswith("gcc2_compiled")]


def branch_target(word, off):
    op = word >> 26
    if op == 18:
        li = word & 0x03FFFFFC
        if li & 0x02000000:
            li -= 0x04000000
        return off + li
    if op == 16:
        bd = word & 0xFFFC
        if bd & 0x8000:
            bd -= 0x10000
        return off + bd
    return None


def local_target(name):
    m = re.match(r"^\.(?:text|init)(?:\+0x([0-9a-fA-F]+))?$", name)
    return int(m.group(1), 16) if (m and m.group(1)) else (0 if m else None)


def section_pointers(path, section):
    """Map the offset of each ADDR32 word in a section to where it points.

    A target inside the section is ("", offset), so a local label and a section-relative
    reference to the same place compare equal. Any other target is (symbol, addend).
    """
    relocs = subprocess.run([str(OBJDUMP), '-r', '-j', section, str(path)], capture_output=True, text=True, check=True).stdout
    symbols = subprocess.run([str(OBJDUMP), '-t', str(path)], capture_output=True, text=True, check=True).stdout
    return parse_section_pointers(relocs, symbols, section)


def parse_section_pointers(relocs, symbols, section):
    local = {section: 0}
    for line in symbols.splitlines():
        fields = line.split()
        if len(fields) >= 4 and section in fields[1:-1] and re.fullmatch(r'[0-9a-fA-F]{8}', fields[0]):
            local[fields[-1]] = int(fields[0], 16)
    pointers = {}
    for line in relocs.splitlines():
        match = re.match(r'^([0-9a-fA-F]{8})\s+(\S+)\s+([^\s+]+)(?:\+0x([0-9a-fA-F]+))?$', line.strip())
        if not match:
            continue
        name, addend = match.group(3), int(match.group(4) or '0', 16)
        target = ('', local[name] + addend) if name in local else (name, addend)
        pointers[int(match.group(1), 16)] = (match.group(2),) + target
    return pointers


def same_data(target_data, candidate_data, target_pointers, candidate_pointers):
    """Equal bytes outside pointer words, and pointer words that lead to the same place."""
    if len(target_data) != len(candidate_data) or target_pointers != candidate_pointers:
        return False
    if any(kind != 'R_PPC_ADDR32' for kind, _, _ in target_pointers.values()):
        return target_data == candidate_data
    a, b = bytearray(target_data), bytearray(candidate_data)
    for offset in target_pointers:
        a[offset:offset + 4] = b[offset:offset + 4] = bytes(4)
    return a == b


def resolve_pointers(pointers, places, good):
    """Name a pointer by its place when it leads into a section already proven equal.

    Retail's `lbl_80257160` and our `.rodata+8` are then the same target. A pointer into
    any other section keeps its symbol name, so it must still match by name.
    """
    resolved = {}
    for offset, (kind, name, addend) in pointers.items():
        if name in places and places[name][0] in good:
            section, start = places[name]
            name, addend = section, start + addend
        resolved[offset] = (kind, name, addend)
    return resolved


def matching_owned_rodata(target, compiled):
    """Map defined retail rodata symbols to offsets only if both full sections match."""
    try:
        target_data = read_section(target, '.rodata')
        candidate_data = read_section(compiled, '.rodata')
        if not target_data:
            return {}
        # Pointer words hold unresolved addends, so compare where they lead instead.
        if target_data != candidate_data and not same_data(
                target_data, candidate_data,
                section_pointers(target, '.rodata'), section_pointers(compiled, '.rodata')):
            return {}
    except (subprocess.CalledProcessError, OSError):
        return {}
    output = subprocess.run([str(OBJDUMP), '-t', str(target)], capture_output=True, text=True, check=True).stdout
    owned = {}
    for line in output.splitlines():
        match = re.match(r'^([0-9a-fA-F]{8})\s+\S+\s+O\s+\.rodata\s+([0-9a-fA-F]{8})\s+(\S+)$', line.strip())
        if match:
            offset, size = int(match.group(1), 16), int(match.group(2), 16)
            if size > 0 and offset + size <= len(target_data):
                owned[match.group(3)] = offset
    return owned


def owned_rodata_matches(target_name, candidate_name, owned):
    match = re.fullmatch(r'\.rodata(?:\+0x([0-9a-fA-F]+))?', candidate_name)
    return bool(match and target_name in owned and owned[target_name] == int(match.group(1) or '0', 16))


DATA_SECTIONS = ('.rodata', '.sdata2', '.data', '.sdata', '.bss', '.sbss', '.sbss2')


def parse_data_symbols(listing):
    """Map every symbol defined in a data section to (section, offset).

    A name defined at two places (CodeWarrior numbers its locals, so this is
    not expected) is dropped rather than guessed.
    """
    found, repeated = {}, set()
    for line in listing.splitlines():
        match = re.match(r'^([0-9a-fA-F]{8}) .{7} (\.\w+)\t[0-9a-fA-F]{8} (?:0x\w+ )?(\S+)$', line)
        if not match or match.group(2) not in DATA_SECTIONS:
            continue
        place = (match.group(2), int(match.group(1), 16))
        if found.setdefault(match.group(3), place) != place:
            repeated.add(match.group(3))
    return {name: place for name, place in found.items() if name not in repeated}


def padded_data(target_size, target_data, candidate_size, candidate_data):
    """Pad the candidate to the split size, or None if more than zeros up to the next alignment (at most 32) is missing."""
    missing = target_size - candidate_size
    if not 0 <= missing < 32 or any(target_data[len(candidate_data):]):
        return None
    return candidate_data + bytes(len(target_data) - len(candidate_data))


def matching_data_places(target, compiled):
    """Symbol places in the data sections both objects define completely and equally.

    CodeWarrior addresses pooled variables through `...bss.0`, strings through
    `@12` and function statics through `name$34`. The names cannot equal the
    retail labels, but in a section that matches as a whole the offsets can.
    """
    places = []
    sizes = []
    try:
        for path in (target, compiled):
            listing = subprocess.run([str(OBJDUMP), '-t', str(path)], capture_output=True, text=True, check=True).stdout
            places.append(parse_data_symbols(listing))
            headers = subprocess.run([str(OBJDUMP), '-h', str(path)], capture_output=True, text=True, check=True).stdout
            sizes.append({name: int(size, 16) for name, size in
                          re.findall(r'^\s*\d+ (\.\w+)\s+([0-9a-fA-F]{8})', headers, re.M)})
        good = set()
        # .rodata comes first, so a pointer from .data into it can be resolved.
        for section in DATA_SECTIONS:
            if not sizes[0].get(section) or not sizes[1].get(section):
                continue
            pointers = [resolve_pointers(section_pointers(path, section), found, good)
                        for path, found in zip((target, compiled), places)]
            target_data = read_section(target, section)
            data = padded_data(sizes[0][section], target_data, sizes[1][section], read_section(compiled, section))
            if data is not None and same_data(target_data, data, *pointers):
                good.add(section)
    except (subprocess.CalledProcessError, OSError):
        return {}, {}
    return tuple({name: place for name, place in found.items() if place[0] in good} for found in places)


def split_addend(name):
    m = re.match(r"^(.*?)([+-])0x([0-9a-fA-F]+)$", name)
    if not m:
        return name, 0
    return m.group(1), int(m.group(2) + m.group(3), 16)


def branch_destination(name, sym_off):
    """The section offset a branch relocation names, as .text+0x... or as a function in the object."""
    offset = local_target(name)
    if offset is None and sym_off:
        base, addend = split_addend(name)
        if base in sym_off:
            offset = sym_off[base] + addend
    return offset


def same_place(target_name, candidate_name, places):
    """The same offset of the same matching data section, or the same retail address."""
    (tname, tadd), (cname, cadd) = split_addend(target_name), split_addend(candidate_name)
    if tname in places[0] and cname in places[1]:
        (tsec, toff), (csec, coff) = places[0][tname], places[1][cname]
        return tsec == csec and toff + tadd == coff + cadd
    addresses = get_global_symbols()
    return (tname != cname and tname in addresses and cname in addresses
            and addresses[tname] + tadd == addresses[cname] + cadd)


def same_instruction(target_name, candidate_name, tsym_off, toff, coff, size):
    """An address inside this function: retail names it from the function, our object from the section."""
    there, here = branch_destination(target_name, tsym_off), local_target(candidate_name)
    return there is not None and here is not None and toff <= there < toff + size and there - toff == here - coff


def compare_function(tb, cb, trel, crel, toff, coff, size, csym_off=None,
                     tsym_off=None, owned_rodata=None, data_places=({}, {})):
    matched = 0
    diffs = []
    for i in range(size // 4):
        to = toff + i * 4
        co = coff + i * 4
        tw = int.from_bytes(tb[to:to + 4], "big")
        cw = int.from_bytes(cb[co:co + 4], "big")
        # Relocations can sit inside the word (ADDR16_HA/LO at +2).
        tinside = [(o, r) for o, r in trel.items() if to <= o < to + 4]
        cinside = [(o, r) for o, r in crel.items() if co <= o < co + 4]
        tre = trel.get(to)
        cre = crel.get(co)
        ok = False
        if cre and cre[0] in ("R_PPC_REL14", "R_PPC_REL24"):
            lt = local_target(cre[1])
            if lt is not None:
                # Relocated target words are addends, not resolved addresses.
                # Named relocations are checked by function identity below.
                tt = branch_destination(tre[1], tsym_off) if tre else branch_target(tw, to)
                same_op = (tw >> 26) == (cw >> 26)
                # A preceding nonmatching function can move this function in
                # the candidate section. Internal branches must still land at
                # the same instruction relative to their own function entry.
                same_relative_target = (tt is not None
                    and toff <= tt < toff + size
                    and coff <= lt < coff + size
                    and tt - toff == lt - coff)
                same_absolute_target = tt == lt
                if (tt is not None and
                        (toff <= tt < toff + size or coff <= lt < coff + size)):
                    same_absolute_target = same_relative_target
                if ((same_absolute_target or same_relative_target) and same_op) or (
                        tre is not None and csym_off
                        and tre[1] in csym_off and csym_off[tre[1]] == lt
                        and same_op):
                    if (tw >> 26) == 16:
                        ok = (tw & 0x03FF0000) == (cw & 0x03FF0000)
                    else:
                        ok = True
            else:
                # Retail split objects keep intra-unit branch targets
                # section-relative (".text+0x..."), while asm units name the
                # same local function.  If our relocation names a symbol
                # defined in this object, compare its offset to the retail
                # target.
                rt = local_target(tre[1]) if tre else None
                if (rt is not None and csym_off and tsym_off
                        and cre[1] in csym_off and cre[1] in tsym_off
                        and rt == tsym_off[cre[1]]):
                    if (tw >> 26) == 16:
                        ok = (tw & 0x03FF0000) == (cw & 0x03FF0000)
                    else:
                        ok = True
                else:
                    ok = ((tw >> 26) == (cw >> 26) and tre is not None
                          and symbol_matches(tre[1], cre[1]))
        elif cinside:
            ok = len(tinside) == len(cinside)
            if ok:
                for (to2, tr), (co2, cr) in zip(tinside, cinside):
                    same_ref = symbol_matches(tr[1], cr[1]) or (
                        tr[0] in ('R_PPC_ADDR16_HA', 'R_PPC_ADDR16_LO')
                        and owned_rodata_matches(tr[1], cr[1], owned_rodata or {})) or (
                        same_place(tr[1], cr[1], data_places)) or (
                        same_instruction(tr[1], cr[1], tsym_off, toff, coff, size))
                    if tr[0] != cr[0] or (to2 - to) != (co2 - co) or not same_ref:
                        ok = False
                        break
                ok = ok and ((tw & 0xFFFF0000) == (cw & 0xFFFF0000))
            elif len(tinside) == 0 and len(cinside) == 1:
                gs = get_global_symbols()
                co2, cr = cinside[0]
                if cr[0] == "R_PPC_ADDR16_HA" and cr[1] in gs:
                    expected_ha = (gs[cr[1]] + 0x8000) >> 16
                    ok = (tw & 0xFFFF) == expected_ha and ((tw & 0xFFFF0000) == (cw & 0xFFFF0000))
                elif cr[0] == "R_PPC_ADDR16_LO" and cr[1] in gs:
                    expected_lo = gs[cr[1]] & 0xFFFF
                    ok = (tw & 0xFFFF) == expected_lo and ((tw & 0xFFFF0000) == (cw & 0xFFFF0000))
        elif tinside:
            ok = False
        elif not cinside:
            ok = tw == cw
        else:
            ok = False
        if ok:
            matched += 1
        else:
            diffs.append((to, tw, cw, tre, cre))
    return matched, diffs


def verify(target, compiled, all_symbols=False, symbol=None):
    global ALLOW_SECTION_SYMBOLS, CODE
    CODE = code_section(target)
    tb = read_section(target, CODE)
    cb = read_section(compiled, CODE)
    if ALLOW_SECTION_SYMBOLS:
        for sec in (".rodata", ".sdata2", ".data", ".sdata"):
            try:
                if read_section(target, sec) != read_section(compiled, sec):
                    ALLOW_SECTION_SYMBOLS = False
                    break
            except subprocess.CalledProcessError:
                pass
    trel = read_relocs(target)
    crel = read_relocs(compiled)
    owned_rodata = matching_owned_rodata(target, compiled)
    data_places = matching_data_places(target, compiled)
    csym_off = {n: v for v, n in text_symbols(compiled)}
    tsym_off = {n: v for v, n in text_symbols(target)}
    tsyms = text_symbols(target)
    csyms = text_symbols(compiled)
    gaps = {v for v, n in tsyms if n.startswith("gap_")}  # padding that dtk names; not a function
    tsyms = [(v, n) for v, n in tsyms if v not in gaps]
    if symbol:
        tsyms = [(v, n) for v, n in tsyms if n == symbol]
        csyms = [(v, n) for v, n in csyms if n == symbol]
    if not tsyms:
        return [("ERROR", "no target text symbols")]
    if not all_symbols:
        tsyms = tsyms[:1]
        csyms = csyms[:1]
    if len(tsyms) != len(csyms):
        return [("ERROR", "symbol count target=%d compiled=%d" % (len(tsyms), len(csyms)))]
    results = []
    all_ok = True
    for (tv, tn), (cv, cn) in zip(tsyms, csyms):
        tnext = min([v for v, n in text_symbols(target) if v > tv] or [len(tb)])
        cnext = min([v for v, n in text_symbols(compiled) if v > cv] or [len(cb)])
        tsize = tnext - tv
        csize = cnext - cv
        if tnext in gaps and cnext == len(cb) and csize > tsize and not any(cb[cv + tsize:]) and not any(tb[tnext:]):
            csize = tsize  # both sides end in zeros up to the next section
        if tsize != csize:
            results.append(("FAIL", "%s size %d/%d" % (tn, csize, tsize)))
            all_ok = False
            continue
        matched, diffs = compare_function(tb, cb, trel, crel, tv, cv, tsize,
                                          csym_off, tsym_off, owned_rodata, data_places)
        if matched == tsize // 4:
            results.append(("OK", "%s %d/%d" % (tn, matched, tsize // 4)))
        else:
            all_ok = False
            first = diffs[0] if diffs else None
            detail = ""
            if first:
                detail = " first@%04x reloc=%s/%s" % (
                    first[0], first[3], first[4])
            results.append(("FAIL", "%s %d/%d%s" % (
                tn, matched, tsize // 4, detail)))
    return results, all_ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("target")
    ap.add_argument("compiled", nargs="?")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--symbol")
    ap.add_argument("--allow-section-symbols", action="store_true",
                    help="treat a section symbol as equal to a named symbol in the same split data")
    args = ap.parse_args()
    global ALLOW_SECTION_SYMBOLS
    ALLOW_SECTION_SYMBOLS = args.allow_section_symbols
    if args.compiled is None:
        unit = args.target
        if unit.startswith("main/"):
            unit = unit[5:]
        target = ROOT / "build/GJXP51/obj" / (unit + ".o")
        compiled = ROOT / "build/GJXP51/src" / (unit + ".o")
    else:
        target = Path(args.target)
        compiled = Path(args.compiled)
    out = verify(target, compiled, args.all, args.symbol)
    if isinstance(out, list):
        print(out[0][1])
        return 1
    results, ok = out
    for status, text in results:
        print(status, text)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
