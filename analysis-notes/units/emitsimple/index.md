---
unit: game/EmitSimple
symbol: EmitSimple
status: matched
score: 13/13
updated: 2026-12-26
levers: []
---

# EmitSimple

## Summary

See the first lines of `src/game/EmitSimple.cpp`.

## Attempts

- 2026-12-26: the file owns more of its data: .rodata 0x8026F8D0-0x8026FA78 (was 0x8026F8D0-0x8026F958). `verify_unit.py` -> 13/13 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method table of CEmitSimple; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 13 of 13 functions exact.
