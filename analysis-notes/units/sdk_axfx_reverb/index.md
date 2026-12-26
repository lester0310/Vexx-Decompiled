---
unit: game/sdk_axfx_reverb
symbol: fn_8014FC68
status: matched
score: 8/8
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_axfx_reverb

## Summary

Dolphin SDK, standard reverb effect, 0x8014FC68 - 0x80150864. CodeWarrior GC/1.2.5n. Split from `audio_driver_spu_hal_suite`; the ProDG code after the SDK block is now `jinxed_game_level_suite`.

## Attempts

- 2026-12-22: 8/8. The unit owns its `.sdata2` (0x80321458 - 0x80321498). The callback `fn_8015025C` is assembly.
- 2026-12-26: `.sdata2` 0x80321438-0x80321458: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK.
