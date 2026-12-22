---
unit: game/sdk_os_reboot
symbol: sdk_os_reboot
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# sdk_os_reboot

## Summary

Program exit and reboot (0x80035590-0x800358A0). `fn_80035694` needs asm. The range probably holds more than one original file. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 3/8.
- 2026-12-22 (second pass): 2/4 after the split of `sdk_os_exit` and `sdk_os_mutex`. fn_800356E0 is exact with an owned header in `.bss`. fn_80035694 and fn_800356C0 are asm in retail.
- 2026-12-22 (assembly exception): 3/3. `fn_80035694` is C++ with an `asm` block that ends in its own `blr`, so the compiler's epilogue follows it. `fn_800356C0` was that epilogue and is no longer a symbol.
