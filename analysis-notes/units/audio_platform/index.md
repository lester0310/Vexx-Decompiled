---
unit: game/audio_platform
symbol: fn_80147D84
status: matched
score: 80/80
updated: 2026-12-22
levers: [mps-float, deferred-inline-pragmas, shared-loop-counter, early-return, copied-variable-address, dropped-function-constants]
---

# audio_platform

## Summary

audio platform layer. ProDG game code.

## Attempts

- 2026-12-22: Split from `audio_driver_spu_hal_suite` along the PS2 class names.
- 2026-12-22: All 80 functions are written as C++. `verify_unit` counts 42/80. By instructions alone 60/80 are equal: the other 18 differ only in the names of constants and one static, because the unit does not own its `.rodata` yet. Built with `-mps-float` (frames are 8 bytes larger per saved FPR). State of every open function, and what to try next: [handover](2026-12-22-handover.md).
- **matched, 80/80, and promoted** (DOL SHA-1 OK). The unit owns `.rodata` 0x802728A0-0x80272CE0 (from its `x_debug.hpp` strings to the next file's) and `.bss` 0x8030B400-0x8030B500 (`fName`).
  - Function order: retail emits the 45 functions from `fn_8014D284` on after all others, but their strings are in source order. They are `inline` after `#pragma implementation` / `#pragma interface`, no flag needed. `fn_8014CB94`-`fn_8014D05C` are the last normal functions. The order of the strings gives the place of each group in the source.
  - `BuildFileName` has its buffer as a file static: the compiler never defers an `inline` function that has its own static variable.
  - 32767.0 at 0x80272C88 and four floats at 0x80272CB8 are read by nothing: constants of functions that the original linker dropped.
  - Guesses: the `void*` parameter of `fn_801486CC`, and the names of the small inline helpers (`OSRoundUp32B`, `VoiceBytes`, `SelectCopy`, `SystemAllocate`, `OpenForReading`).
- 2026-12-26: owns `.data` up to 0x802A68D8. Nothing reads the ints 0x802A68CC and 0x802A68D0; their purpose is not known.

## Blockers

None.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
