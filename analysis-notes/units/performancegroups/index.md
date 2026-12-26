---
unit: game/performance_group
symbol: performance_group
status: matched
score: 12/12
updated: 2026-12-24
levers: []
---

# performance_group

## Summary

Groups of performances (CPerformanceGroup, CPerformanceGroups). 0x80079CE0-0x8007A734, owns `.rodata` 0x80261540-0x80261684. Built with `-mps-float`.

## Attempts

- 2026-12-24: split out of `scene_paths_physics_suite`, because each original file has its own run of constants. `verify_unit.py --all` 12/12, main.dol SHA-1 OK. Two unused strings of removed functions (0x802615CC, 0x802615F8) are named constants.

## Sources

- [History of the suite](../scene_paths_physics_suite/index.md)

The source file was `performance_group.cpp` until 2026-12-26; it is `PerformanceGroups.cpp` now.
