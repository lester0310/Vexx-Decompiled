---
unit: game/sdk_os_link
symbol: sdk_os_link
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# sdk_os_link

## Summary

Module list setup (0x80033280-0x80033298). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. Separated from its neighbours, which are assembly. Result: matched, 1/1.
