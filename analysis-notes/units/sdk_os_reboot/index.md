---
unit: game/sdk_os_reboot
symbol: sdk_os_reboot
status: open
score: 3/8
updated: 2026-12-22
levers: []
---

# sdk_os_reboot

## Summary

Program exit and reboot (0x80035590-0x800358A0). `fn_80035694` needs asm. The range probably holds more than one original file. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 3/8.
