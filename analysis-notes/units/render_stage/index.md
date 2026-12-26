---
unit: game/render_stage
symbol: render_stage
status: matched
score: 3/3
updated: 2026-12-26
levers: []
---

# render_stage

## Attempts

- 2026-12-26: The file owns its early variables (0x802A7E60-0x802A7F88). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. lbl_802A7F34 and lbl_802A7F5C have ten elements each: the texture matrix numbers of GX. `verify_unit.py --all`: 3 of 3 functions exact.
