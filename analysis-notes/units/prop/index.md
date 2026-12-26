---
unit: game/Prop
symbol: Prop
status: matched
score: 13/13
updated: 2026-12-26
levers: []
---

# Prop

## Attempts
- 2026-12-26: CProp is a real class (prop.hpp) that uses the shared CActorTypeInfo and CMesh; the compiler writes its method table (0x802AC9F0, 56 bytes, unit Prop_table). All functions stay exact.
- 2026-12-26: the file owns more of its data: .bss 0x8030A098-0x8030A0A0. `verify_unit.py` -> 13/13 functions, `main.dol` identical.
