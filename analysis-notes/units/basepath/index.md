---
unit: game/path
symbol: path
status: matched
score: 25/25
updated: 2026-12-24
levers: []
---

# path

## Summary

The paths of a level (CPath, CPaths). 0x8007709C-0x800796C4, owns `.rodata` 0x80260FF8-0x80261220. Built with `-mps-float`.

## Attempts

- 2026-12-24: split out of `scene_paths_physics_suite`, because each original file has its own run of constants. `verify_unit.py --all` 25/25, main.dol SHA-1 OK. The strings of `fn_80079484` stand before the constants of earlier functions: its body is an inline function above them. The empty string comes first: also an inline function. `UseScale` and the rest are the property table. Unused constants of removed functions are named constants (0x80261098, 0x802610B4, 0x802611EC, 0x80261214).
- 2026-12-26: The compiler writes the method table of CPath (retail has none of CBasePath); the table unit owns the bytes and symfix compares them with retail. CBasePath derives from CGameClassAllocator (GetType reads offset 4). Asm labels on methods that are defined in the file stop the assembler; pairs replace them. `verify_unit.py --all`: 25 of 25 functions exact.

## Sources

- [History of the suite](../scene_paths_physics_suite/index.md)

The source file was `path.cpp` until 2026-12-26; it is `BasePath.cpp` now.
