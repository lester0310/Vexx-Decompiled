---
unit: game/post_processing_effects
symbol: post_processing_effects
status: matched
score: 26/26
updated: 2026-12-22
levers: []
---

# post_processing_effects

## Summary

Shadow manager, shimmer effect and snapshot effect (0x80218608-0x80218D2C).

## Attempts

- 2026-12-22: written from the disassembly and cut along source-file boundaries. Result: matched, 26/26.
- 2026-12-26: `post_processing_effects` was split into its original files: `ShadowManager`, `ShimmerEffect` and `SnapshotEffect`. Each function's constants lie behind the string block of its own file, which gives the borders. All functions stay exact.
- 2026-12-26: The file owns its early variables (0x802A8108). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. The 128 bytes after it (lbl_802A8110) have no known owner. `verify_unit.py --all`: 12 of 12 functions exact.
