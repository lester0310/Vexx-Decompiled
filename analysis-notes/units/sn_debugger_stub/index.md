---
unit: game/sn_debugger_stub
symbol: fn_800035C0
status: matched
score: 28/28
updated: 2026-12-22
levers: []
---

# sn_debugger_stub

## Summary

SN Systems debugger stub, 0x800035C0 - 0x80004830. Hand-written assembly, approved by the project owner. Split from `platform_boot_hardware_init_suite`.

## Attempts

- 2026-12-22: 28/28 (1,180 instructions). Written from the retail disassembly as file-scope `asm`. Notes:
  - The SN assembler knows registers only as numbers, so the file defines `r0`-`r31`, `f0`-`f31` and the special registers with `.set`. It has no `mfibatu`/`mfdbatu` forms.
  - When it rejects a line, `ngccc` prints nothing, returns 0 and writes no object. `ninja` then reports success. Check that the `.o` exists.
  - The command table (0x80003E4C) and three `lis`/`ori` pairs are plain numbers to dtk; `add_relocations` in `config/GJXP51/config.yml` names their targets.
