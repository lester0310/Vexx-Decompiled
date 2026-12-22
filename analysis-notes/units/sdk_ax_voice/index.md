---
unit: game/sdk_ax_voice
symbol: fn_800191A8
status: matched
score: 15/15
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax_voice

## Summary

Dolphin SDK, audio mixer voices: 0x800191A8 - 0x8001A218. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 15/15, promoted. Levers: the 52-word copy is written word by word by index (a loop is not unrolled completely); `if ((block = &blocks[i])->state == 1)` keeps the pointer in its own register; the mixer costs are added in one sum. `.data` ends at 0x8029CC50: the zeros after it are alignment.
