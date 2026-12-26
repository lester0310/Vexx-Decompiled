---
unit: game/audio_item_object
symbol: LoadItemInfo__10ItemObjectFPvi
status: matched
score: 9/9 functions
updated: 2026-12-22
levers: []
---

# audio_item_object

## Summary

ItemObject. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 9/9, promoted. Real classes from the PS2 names are in `src/game/audio_driver.hpp`, shared by the six audio units. The parameter blocks are read word by word with inline constructors (`DigitalParms` and the classes derived from it).

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `audio_item_object.cpp` until 2026-12-26; it is `ItemObject.cpp` now.
