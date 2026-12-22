---
unit: game/sdk_os_reset_switch
symbol: sdk_os_reset_switch
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# sdk_os_reset_switch

## Summary

Reset button (0x8003395C-0x80033D08). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. The bus clock is a fixed-address `extern` variable, not a cast; the times are 64-bit variables, so four 32-bit labels in symbols.txt became two. Result: matched, 3/3.
