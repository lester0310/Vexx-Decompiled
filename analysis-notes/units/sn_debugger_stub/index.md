---
unit: game/sn_debugger_stub
symbol: fn_80003380
status: matched
score: 47/47
updated: 2026-12-22
levers: []
---

# sn_debugger_stub

## Summary

SN Systems debugger stub, 0x80003380 - 0x80004830. Hand-written assembly, approved by the project owner. Split from `platform_boot_hardware_init_suite`.

## Attempts

- 2026-12-22: 28/28 (1,180 instructions). Written from the retail disassembly as file-scope `asm`. Notes:
  - The SN assembler knows registers only as numbers, so the file defines `r0`-`r31`, `f0`-`f31` and the special registers with `.set`. It has no `mfibatu`/`mfdbatu` forms.
  - When it rejects a line, `ngccc` prints nothing, returns 0 and writes no object. `ninja` then reports success. Check that the `.o` exists.
  - The command table (0x80003E4C) and three `lis`/`ori` pairs are plain numbers to dtk; `add_relocations` in `config/GJXP51/config.yml` names their targets.
- 2026-12-22: 47/47 (1,316 asm instructions). Extended to 0x80003380 after the project owner approved assembly where it is the only way. `fn_80003558`, a host-call branch, `fn_800034E4` and `fn_8000347C` were first written as C++ and compiled with ProDG 3.9.3 and CodeWarrior GC/1.2.5n: both use `@ha`/`addi` or `@ha`/`stw @l`, build a frame for each jump and load the state address, so none can match. The seven lone `blr` functions between the host calls are C++. `sn_debugger_patches` no longer exists.
- 2026-12-22: the report counted 46/47 because `lbl_80003E4C` had no symbol type in our object and is `OBJECT` in retail's; objdiff then gives it no score. A
  `.type`/`.size` label in the source fixes it (47/47, same code bytes, DOL SHA-1 OK). Use the same label for other data tables inside `.text`.
- 2026-12-26: the file owns more of its data: .data 0x8028B1E0-0x8028B3E0; .bss 0x802D34C0-0x802D5BB8. `verify_unit.py` -> 47/47 functions, `main.dol` identical.
- 2026-12-26: `.data` compares 512 of 512 bytes. Three operands of the assembly now name the start of a struct plus an offset (`lbl_8028B268+0x19`, `lbl_8028B378+0x19`, `+0x39`): the same addresses, no instruction more or less. The two inner labels do not exist in C++.
