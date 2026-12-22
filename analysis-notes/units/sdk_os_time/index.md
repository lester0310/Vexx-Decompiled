---
unit: game/sdk_os_time
symbol: sdk_os_time
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# sdk_os_time

## Summary

Time (0x8003550C-0x80035590). The time-base reads need asm. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 0/3.
- 2026-12-22 (second pass): 1/3. fn_8003552C is exact when it reads the offset through a named pointer. The two time base reads are asm in retail.
- 2026-12-22 (assembly exception): 3/3. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`.
