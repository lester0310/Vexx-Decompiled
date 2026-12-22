---
unit: game/platform_dolphin_sdk_suite
symbol: fn_800317D0
status: open
score: 38/165
updated: 2026-12-21
levers: [fixed-address registers, bool off, peephole off]
---

# platform_dolphin_sdk_suite

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: split from `platform_game_main_loop_suite` and built with CodeWarrior, 38/165 against 4 with ProDG. `fn_80032254` was lost: it returns r1, which ProDG reached with `__builtin_frame_address` and CodeWarrior only with asm.
