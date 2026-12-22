---
unit: game/sdk_os_error
symbol: sdk_os_error
status: matched
score: 4/4
updated: 2026-12-22
levers: []
---

# sdk_os_error

## Summary

Panic, error handler table and unhandled exception report (0x800325F4-0x800329BC). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. Error variables written by the interrupt dispatcher are `volatile`, which fixes their load order. The strings and the jump table are owned by the file. Result: matched, 4/4.
