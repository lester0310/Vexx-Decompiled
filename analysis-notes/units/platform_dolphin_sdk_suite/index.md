---
unit: game/platform_dolphin_sdk_suite
symbol: fn_800317D0
status: split
score: 38/165
updated: 2026-12-22
levers: [fixed-address registers, bool off, peephole off]
---

# platform_dolphin_sdk_suite

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: split from `platform_game_main_loop_suite` and built with CodeWarrior, 38/165 against 4 with ProDG. `fn_80032254` was lost: it returns r1, which ProDG reached with `__builtin_frame_address` and CodeWarrior only with asm.
- 2026-12-22: replaced by one unit per original source file, because CodeWarrior inlines across a merged file and pools the variables of one file. Ten are matched (99 functions): `sdk_os_error`, `sdk_os_font`, `sdk_os_link`, `sdk_os_reset_switch`, `sdk_os_rtc`, `sdk_os_thread`, `sdk_pad`, `sdk_si`, `sdk_si_sampling_rate`, `sdk_vi`. Eight that hold assembly stay open: `sdk_os_cache`, `sdk_os_context`, `sdk_os_interrupt`, `sdk_os_memory`, `sdk_os_reset`, `sdk_os_sync`, `sdk_os_time`, `sdk_os_reboot`.
