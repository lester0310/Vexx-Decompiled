---
unit: game/link_conditional
symbol: link_conditional
status: exact
score: 13/13
updated: 2026-12-24
levers: []
---

# link_conditional

## Summary

Links with a list of conditions.

## Attempts

- 2026-12-24: 7/13 to 13/13. `verify_unit.py --all`: all OK. Local containers get `first/last/limit` in the function body, not from a constructor (`fn_80056184`).
- 2026-12-26: the file owns more of its data: .rodata 0x8025B728-0x8025B964 (was 0x8025B79C-0x8025B964). `verify_unit.py` -> 13/13 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method tables of the link conditionals; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 13 of 13 functions exact.

## Blockers

- None in the code.

The source file was `link_conditional.cpp` until 2026-12-26; it is `LinkConditional.cpp` now.
