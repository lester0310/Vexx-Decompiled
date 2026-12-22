---
unit: game/sn_debugger_patches
symbol: thunk_FUN_80003558_800035AC
status: open
score: not measured
updated: 2026-12-22
levers: []
---

# sn_debugger_patches

## Summary

0x800035AC - 0x800035C0: the end of a table of `b fn_80003558` / `blr` pairs. `fn_800034E4` overwrites the branches with trap words at run time.

## Attempts

- 2026-12-22: Split from `platform_boot_hardware_init_suite`. It belongs to the debugger stub: 0x80003380 - 0x800035C0 is the same hand-written code (`fn_80003380` runs a second command loop on `r31`, `fn_800034E4` writes the traps). That range is outside the approval of 2026-12-22, so it is not written as assembly.
