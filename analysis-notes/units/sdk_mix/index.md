---
unit: game/sdk_mix
symbol: fn_801508C0
status: matched
score: 15/15
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_mix

## Summary

Dolphin SDK, voice mixer, 0x801508C0 - 0x80152B44. CodeWarrior GC/1.2.5n. Split from `audio_driver_spu_hal_suite`; the ProDG code after the SDK block is now `jinxed_game_level_suite`.

## Attempts

- 2026-12-22: 15/15. The unit owns its tables (`.data` 0x802A68E8 - 0x802A74A8): only then is their base loaded once per function. The volume lookup needs a local copy of its argument (one stack word per use, 43 uses), and the sums are plain left-to-right additions.
