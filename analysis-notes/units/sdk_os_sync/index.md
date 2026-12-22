---
unit: game/sdk_os_sync
symbol: sdk_os_sync
status: matched
score: 3/3 symbols
updated: 2026-12-22
levers: []
---

# sdk_os_sync

## Summary

System call handler (0x8003468C-0x80034710). `fn_8003468C` needs asm. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 0/2.
- 2026-12-22 (assembly exception): 3/3 symbols. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`. The end of the vector is an `entry` label, `lbl_800346A8`. The installer is C++.
