---
unit: game/frame_store
symbol: frame_store
status: matched
score: 17/17
updated: 2026-12-26
levers: []
---

# frame_store

## Attempts

- 2026-12-26: The file owns its early variables (0x802A7E40). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 17 of 17 functions exact.
