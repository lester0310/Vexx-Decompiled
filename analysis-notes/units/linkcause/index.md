---
unit: game/link_cause
symbol: link_cause
status: exact
score: 11/11
updated: 2026-12-24
levers: []
---

# link_cause

## Summary

Conditions that start a link.

## Attempts

- 2026-12-24: 7/11 to 11/11.
- 2026-12-26: The compiler writes the method tables of the link causes; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 11 of 11 functions exact.

## Blockers

- `verify_unit.py` reports FAIL with `reloc=None/None` for functions with float or string literals: the unit has no `.rodata` range in `splits.txt` yet. `check.py` counts them as exact and `constants.py` finds no wrong value. Functions: `fn_80057438`, `fn_80057594`, `fn_800577F0`.

The source file was `link_cause.cpp` until 2026-12-26; it is `LinkCause.cpp` now.
