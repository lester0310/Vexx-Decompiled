---
unit: game/level_fragments_suite
symbol: level_fragments_suite
status: matched
score: 32/32
updated: 2026-12-21
levers: []
---

# level_fragments_suite

## Summary

Level focus, level state flags, render list and level fragments.

## Attempts

- 2026-12-21: Rewrote on Actor, Level and Fragment structs. Levers: assignment operator returning a reference fixes argument order; loaded kept in an int gives the xori/subfic value reused in cr7; list with an operator[] gives stwx base, index order; do/while keeps the reload of last at the loop top. Result: matched, 32/32.
- 2026-12-26: the part from 0x80052670 on went to `LevelFragments`. What is left are the last functions of `Level.cpp`; they join `scene_level_management_suite` when its open function is done.
- 2026-12-26: The compiler writes the method table of CLevel; the table unit owns the bytes and symfix compares them with retail. (0x802A83C0, 14 of 14 slots.) `verify_unit.py --all`: 22 of 22 functions exact.
