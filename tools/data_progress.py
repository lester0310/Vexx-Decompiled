"""How much of the data inside main.dol the source defines (step 5b of the naming plan).

The figures come from build/GJXP51/report.json. The data of a unit counts when the unit is linked from our source
(metadata.complete). The build takes the rest from the owner's own main.dol. Files on the disc are not part of this.

The content in KEPT_OUT is not planned, so it is not part of the total (decision of the project owner, 2026-12-26).
"""
import re

# (key, title, explanation, sections)
KINDS = [
    ("constants", "Fixed values", "text, numbers and lookup tables", (".rodata", ".sdata2")),
    ("tables", "Tables and starting values", "function lists of the classes, settings", (".data", ".sdata", ".ctorsdtors")),
    ("memory", "Memory that starts at zero", "only needs a size and a type", (".bss", ".sbss")),
]
# Finished original content that stays in the player's own copy (rule of step 5b): (address, bytes, what it is). All of it is in .data
KEPT_OUT = [
    (0x8028B4E0, 65536, "picture of the debug font"),
    (0x8029B500, 5408, "table of the letters in that font"),
    (0x8029CC60, 6720, "volume table of Nintendo's AX library"),
    (0x8029E6A0, 7968, "sound program of Nintendo's AX library"),
    (0x802A2E94, 2836, "tables of Nintendo's font library"),
]
KEPT_OUT_KIND = "tables"
AUTO_UNIT = re.compile(r"auto_\d+_([0-9A-Fa-f]{8})_data$")


def kept_out_bytes(report):
    """Bytes of KEPT_OUT that really are in unlinked data without a source file. Anything that is linked one day counts as usual."""
    ranges = []
    for unit in report.get("units", []):
        found = AUTO_UNIT.search(unit.get("name", ""))
        if found and not unit.get("metadata", {}).get("complete"):
            size = sum(int(s.get("size", 0)) for s in unit.get("sections", []) if s["name"] == ".data")
            ranges.append((int(found[1], 16), int(found[1], 16) + size))
    return sum(size for address, size, _ in KEPT_OUT if any(start <= address and address + size <= end for start, end in ranges))


def measure(report):
    by_section = {}
    for unit in report.get("units", []):
        done = bool(unit.get("metadata", {}).get("complete"))
        for section in unit.get("sections", []):
            size = int(section.get("size", 0))
            row = by_section.setdefault(section["name"], [0, 0])
            row[0] += size if done else 0
            row[1] += size
    kept_out = kept_out_bytes(report)
    kinds = [{"key": key, "title": title, "about": about,
              "done": sum(by_section.get(name, (0, 0))[0] for name in names),
              "total": sum(by_section.get(name, (0, 0))[1] for name in names) - (kept_out if key == KEPT_OUT_KIND else 0)} for key, title, about, names in KINDS]
    return {"kinds": kinds, "done": sum(k["done"] for k in kinds), "total": sum(k["total"] for k in kinds),
            "kept_out": kept_out}
