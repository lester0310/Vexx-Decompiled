---
unit: game/actor_spatial_grid_morph_suite
symbol: fn_800D914C
status: pending
score: 38/255
updated: 2026-12-22
levers: []
---

# actor_spatial_grid_morph_suite

## Summary

Recovered the paired byte flags, actor type counters, lightning ranges, global counter and other leaf routines. Unnamed signatures and field types are provisional.

## Attempts

- 2026-12-22: Stock ProDG verify_unit.py --all 38/286 exact.
- 2026-12-22: Extracted the six matched actor_creation_lookup functions. The remaining range starts at 0x800D7084 and reports 38/280.
- 2026-12-22: Split off 15 grid setup functions and 10 matched traversal functions. The remaining suite begins at 0x800D90D4.
