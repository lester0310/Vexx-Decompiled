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
