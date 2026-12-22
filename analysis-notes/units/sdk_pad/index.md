---
unit: game/sdk_pad
symbol: sdk_pad
status: matched
score: 21/21
updated: 2026-12-22
levers: []
---

# sdk_pad

## Summary

Controllers (0x800358A0-0x80037494). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. `long` types instead of `int` fix the register order. `lbl_803205A8` must be defined after the function with the static `lbl_803205A4`. `lbl_8032059C` is never read in the executable; it fills a real 4-byte gap in .sbss. Result: matched, 21/21.
