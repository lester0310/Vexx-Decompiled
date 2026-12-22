---
unit: game/platform_boot_hardware_init_suite
symbol: fn_80004830
status: open
score: not measured
updated: 2026-12-22
levers: []
---

# platform_boot_hardware_init_suite

## Summary

ProDG code, 0x80004830 - 0x80009F5C. The SN Systems debugger stub before it is now `sn_debugger_stub` and `sn_debugger_patches`.

## Attempts

- 2026-12-22: 0x800035C0 - 0x80004830 (28 symbols, including `fn_8000369C`, `fn_800036EC` and `fn_800046AC`) is hand-written assembly, but not Dolphin SDK, so the group approval of 2026-12-22 does not cover it. Nothing is written yet: it needs the project owner's approval and its own unit. Evidence:
  - `r31` holds the stub's state and is read without being set (`fn_80003914`, `fn_80003D7C`); `fn_80003914` returns through `mflr r30` / `mtlr r30` without saving `r30`.
  - Addresses are built with `lis @h` / `ori @l`; compiled code uses `@ha` / `addi`.
  - `fn_80003D7C` restores all registers from a saved context and ends in `rfi`; `fn_8000424C` and `gap_01_80004460_text` save the exception state (`mfsrr0`, `mfsrr1`, `mfdar`, `mfdsisr`).
  - The strings are the debugger's: "snPause() : Stopped.", "Unable to put snPause in PPCHalt", "Int mode enabled".
- 2026-12-22: The project owner approved the assembly; the stub moved to `sn_debugger_stub` (28/28).
