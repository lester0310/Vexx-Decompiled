---
unit: game/link
symbol: link
status: exact
score: 13/13
updated: 2026-12-24
levers: []
---

# link

## Summary

The base class of the links between actors. Counts are functions that `check.py` calls exact.

## Attempts

- 2026-12-24: 5/13 to 13/13 with real classes (`link_types.hpp`). A temporary passed to `push_back(T(a, b))` with assignments in the constructor body gives the store order of `fn_80056EB0`.

## Blockers

- `verify_unit.py` reports FAIL with `reloc=None/None` for functions with float or string literals: the unit has no `.rodata` range in `splits.txt` yet. `check.py` counts them as exact and `constants.py` finds no wrong value.
