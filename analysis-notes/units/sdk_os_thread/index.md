---
unit: game/sdk_os_thread
symbol: sdk_os_thread
status: matched
score: 15/15
updated: 2026-12-22
levers: []
---

# sdk_os_thread

## Summary

Threads (0x80034710-0x8003550C). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. Threads, queues and idle context are variables of the file, addressed through one pooled base. `fn_800348D4` is kept out of line with `#pragma dont_inline`: retail always calls it and no natural form did so. Result: matched, 15/15.
