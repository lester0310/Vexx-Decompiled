---
unit: game/audio_platform
symbol: fn_80147D84
status: open
score: 42/80 functions (verify_unit), 60/80 by instructions
updated: 2026-12-22
levers: []
---

# audio_platform

## Summary

audio platform layer. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 2026-12-22: All 80 functions are written as C++. `verify_unit` counts 42/80. By instructions alone 60/80 are equal: the other 18 differ only in the names of constants and one static, because the unit does not own its `.rodata` yet. Built with `-mps-float` (frames are 8 bytes larger per saved FPR). State of every open function, and what to try next: [handover](2026-12-22-handover.md).

## Blockers

- 20 open functions, see the [handover](2026-12-22-handover.md).
- The unit must own `.rodata` 0x802728E8-0x80272CE0 before it can be promoted.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
