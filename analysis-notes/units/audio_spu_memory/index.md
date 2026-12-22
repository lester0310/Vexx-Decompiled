---
unit: game/audio_spu_memory
symbol: fn_8014358C
status: matched
score: 9/9 functions
updated: 2026-12-22
levers: []
---

# audio_spu_memory

## Summary

SPU memory allocator. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 9/9, promoted. Real classes from the PS2 names are in `src/game/audio_driver.hpp`, shared by the six audio units. The two transfer counters are `volatile` because the transfer callbacks change them from an interrupt.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
