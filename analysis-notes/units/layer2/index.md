---
unit: game/audio_driver
symbol: Initialize__11AudioDriverFPcifUiP14VECTORBehavior
status: matched
score: 44/44 functions
updated: 2026-12-22
levers: [mps-float]
---

# audio_driver

## Summary

AudioDriver. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 43/44. Open: the constructor `__ct__11AudioDriverFPCcifUiP14VECTORBehavior`, 264 of 272 instructions. Real classes from the PS2 names are in `src/game/audio_driver.hpp`, shared by the six audio units.
- 2026-12-22: **Matched, 44/44, promoted** with `-mps-float`. The constructor (264/272) was only 8 bytes of frame short, with one saved FPR: the flag. `Initialize` had matched without the flag only because its path buffer was 260 bytes; it is `char path[256]`. The unit still uses externs for data it should own: `_NewItem$946` with its guard `lbl_8030B3D8`, and `bBlockingRead$1123`.
- 2026-12-26: the file owns more of its data: .rodata 0x8027278C-0x802728A0 (was 0x802727D4-0x802728A0). `verify_unit.py` -> 44/44 functions, `main.dol` identical.
- 2026-12-26: owns `m_FrameTime` of `AudioDriver` at 0x8030B3DC. It is 8 bytes, not 36: the other 28 are alignment before `audio_platform`, which starts at a multiple of 32.

## Blockers

- None. All functions match.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `audio_driver.cpp` until 2026-12-26; it is `Layer2.cpp` now.
