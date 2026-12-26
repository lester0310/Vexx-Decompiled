---
unit: game/quad_renderer
symbol: quad_renderer
status: matched
score: 6/6
updated: 2026-12-26
levers: []
---

# quad_renderer

## Attempts

- 2026-12-26: The file owns its early variables (0x802A7E50-0x802A7E60). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. No code of the game reads the 1.3f at 0x802A7E58. `verify_unit.py --all`: 6 of 6 functions exact.
