"""How much of the data inside main.dol the source defines (step 5b of the naming plan).

The figures come from build/GJXP51/report.json. The data of a unit counts when the unit is linked from our source
(metadata.complete). The build takes the rest from the owner's own main.dol. Files on the disc are not part of this.
"""

# (key, title, explanation, sections)
KINDS = [
    ("constants", "Fixed values", "text, numbers and lookup tables", (".rodata", ".sdata2")),
    ("tables", "Tables and starting values", "function lists of the classes, settings", (".data", ".sdata", ".ctorsdtors")),
    ("memory", "Memory that starts at zero", "only needs a size and a type", (".bss", ".sbss")),
]
# Large original content that stays in the player's own copy (rule of step 5b): (address, bytes, what it is)
KEPT_OUT = [
    (0x8028B4E0, 65536, "picture of the debug font"),
    (0x8029B500, 5408, "table of the letters in that font"),
    (0x8029E6A0, 7968, "sound program of Nintendo's AX library"),
]


def measure(report):
    by_section = {}
    for unit in report.get("units", []):
        done = bool(unit.get("metadata", {}).get("complete"))
        for section in unit.get("sections", []):
            size = int(section.get("size", 0))
            row = by_section.setdefault(section["name"], [0, 0])
            row[0] += size if done else 0
            row[1] += size
    kinds = [{"key": key, "title": title, "about": about,
              "done": sum(by_section.get(name, (0, 0))[0] for name in names),
              "total": sum(by_section.get(name, (0, 0))[1] for name in names)} for key, title, about, names in KINDS]
    return {"kinds": kinds, "done": sum(k["done"] for k in kinds), "total": sum(k["total"] for k in kinds),
            "kept_out": sum(size for _, size, _ in KEPT_OUT)}
