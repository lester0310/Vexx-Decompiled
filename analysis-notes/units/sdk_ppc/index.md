---
unit: game/sdk_ppc
symbol: fn_8001A260
status: matched
score: 16/16
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ppc

## Summary

Dolphin SDK, processor registers: 0x8001A260 - 0x8001A30C. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: 2/16 functions match (`fn_8001A2D8`, `fn_8001A308`). The others are single privileged instructions, assembly in retail, so they need the project owner's approval.
- 2026-12-22 (assembly exception): 16/16. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`. CodeWarrior needs `920` for HID2 and `29` for `cr7gt`.
