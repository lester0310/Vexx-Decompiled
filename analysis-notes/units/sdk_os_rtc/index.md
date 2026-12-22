---
unit: game/sdk_os_rtc
symbol: sdk_os_rtc
status: matched
score: 14/14
updated: 2026-12-22
levers: []
---

# sdk_os_rtc

## Summary

Clock chip and saved settings (0x80033D08-0x8003468C). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. The getters go through the public lock function: one inline level more explains 8 bytes of frame. Result: matched, 14/14.
