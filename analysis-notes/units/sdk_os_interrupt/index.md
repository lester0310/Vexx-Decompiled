---
unit: game/sdk_os_interrupt
symbol: sdk_os_interrupt
status: matched
score: 11/11
updated: 2026-12-22
levers: []
---

# sdk_os_interrupt

## Summary

Interrupts (0x80032A14-0x80033280). The three interrupt switches and `fn_80033230` need asm; `fn_80032B04`, `fn_80032DDC`, `fn_80032E64` and `fn_80032EEC` look like plain C. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 3/11.
- 2026-12-22 (second pass): 7/11. fn_80032B04, fn_80032DDC, fn_80032E64 and fn_80032EEC are exact. The other four are asm in retail.
- 2026-12-22 (assembly exception): 11/11. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`.
