---
unit: game/DialogBackground
symbol: DialogBackground
status: matched
score: 11/11
updated: 2026-12-26
levers: []
---

# DialogBackground

## Summary

See the first lines of `src/game/DialogBackground.cpp`.

## Attempts

- 2026-12-26: the file owns more of its data: .rodata 0x80287194-0x80287298 (was 0x80287290-0x80287298). `verify_unit.py` -> 11/11 functions, `main.dol` identical.
- 2026-12-26: The file owns its early variables (0x802A7E20). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 11 of 11 functions exact.
