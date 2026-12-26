---
unit: game/material
symbol: material
status: matched
score: 8/8
updated: 2026-12-24
levers: []
---

# material

## Summary

Game materials (CMaterial, CMaterials). 0x80070C98-0x800711DC, owns `.rodata` 0x8026094C-0x80260A90. Built with `-mps-float`.

## Attempts

- 2026-12-24: split out of `scene_materials_navigation_suite`, because each original file has its own run of constants. `verify_unit.py --all` 8/8, main.dol SHA-1 OK. It has the property table. An unused string and four unused constants (0x80260A4C-0x80260A84) are named constants.
- 2026-12-26: The compiler writes the method table of CMaterial (MaterialManager has the one of CBaseMaterial); the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 8 of 8 functions exact.

## Sources

- [History of the suite](../scene_materials_navigation_suite/index.md)
