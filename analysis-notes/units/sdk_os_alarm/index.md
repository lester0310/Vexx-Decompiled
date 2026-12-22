---
unit: game/sdk_os_alarm
symbol: fn_80030B14
status: matched
score: 9/9
updated: 2026-12-22
levers: [early return]
---

# sdk_os_alarm

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: split out and built with CodeWarrior, 5/9. `fn_80030BB8` is 145/148 (the 64-bit value stays in r7/r8 in retail, plus the `__div2i` name). `fn_800311BC` is an asm function in the SDK.
- 2026-12-22 (assembly exception): 7/9. `fn_80030B14` and `fn_800311BC` match. Open: `fn_80030BB8` 145/148 and `fn_80030F8C` (one instruction too many).
- 2026-12-22 (assembly exception): 9/9. `fn_80030BB8`: compare and subtract `alarm->start`, not the copy in `fire`. `fn_80030F8C`: no `return` after `fn_8003217C`, which resumes the interrupted program, and `next` is a local. The 64-bit division is `thunk_FUN_8003e414` (`tools/sym_fixups.json`).
