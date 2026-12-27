---
unit: game/audio_sample_manager
symbol: fn_8014E178
status: matched
score: 6/6 functions
updated: 2026-12-22
levers: []
---

# audio_sample_manager

## Summary

SampleManager. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 6/6, promoted. Real classes from the PS2 names are in `src/game/audio_driver.hpp`, shared by the six audio units.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `audio_sample_manager.cpp` until 2026-12-26; it is `SampleManager.cpp` now.
