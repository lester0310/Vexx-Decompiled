---
unit: game/sdk_si
symbol: sdk_si
status: matched
score: 22/22
updated: 2026-12-22
levers: []
---

# sdk_si

## Summary

Serial interface (0x80037494-0x80038B74). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. One more statement in `fn_80038038` keeps it out of the second inline level. Result: matched, 22/22.
