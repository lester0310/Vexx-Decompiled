---
unit: game/sdk_os_font
symbol: sdk_os_font
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# sdk_os_font

## Summary

Font encoding query (0x800329BC-0x80032A14). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. `switch` with the extra empty cases `case 1: case 2: default:` gives the retail range test. Result: matched, 1/1.
