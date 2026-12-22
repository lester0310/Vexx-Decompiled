---
unit: game/sdk_ar
symbol: fn_8014ED48
status: matched
score: 7/7
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ar

## Summary

Dolphin SDK, audio RAM, 0x8014ED48 - 0x8014F8D4. CodeWarrior GC/1.2.5n. Split from `audio_driver_spu_hal_suite`; the ProDG code after the SDK block is now `jinxed_game_level_suite`.

## Attempts

- 2026-12-22: 7/7. `fn_8014EFC0` needs the halves of the addresses cast to `u16` in the inline block transfers.
