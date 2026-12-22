---
unit: game/audio_driver_spu_hal_suite
symbol: fn_8014358C
status: split
score: 8/156
updated: 2026-12-22
levers: []
---

# audio_driver_spu_hal_suite

## Summary

ProDG game code, 0x8014358C - 0x8014E46C.

## Attempts

- 2026-12-22: The Dolphin audio code (0x8014E46C - 0x80152B44) moved to `sdk_ai`, `sdk_ar`, `sdk_arq`, `sdk_axfx_reverb`, `sdk_axfx` and `sdk_mix`; the game code after it moved to `jinxed_game_level_suite`. 8/156 functions match.
- 2026-12-22: Unit retired. Split into `audio_spu_memory`, `audio_item_instance_pairs`, `audio_item_object`, `audio_driver`, `audio_platform`, `audio_sample_manager`.
