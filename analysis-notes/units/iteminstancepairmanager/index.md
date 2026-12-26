---
unit: game/audio_item_instance_pairs
symbol: fn_80143C74
status: matched
score: 8/8 functions
updated: 2026-12-22
levers: []
---

# audio_item_instance_pairs

## Summary

ItemInstancePairManager. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 8/8, promoted. Real classes from the PS2 names are in `src/game/audio_driver.hpp`, shared by the six audio units.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `audio_item_instance_pairs.cpp` until 2026-12-26; it is `ItemInstancePairManager.cpp` now.
