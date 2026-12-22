---
unit: game/sdk_si_sampling_rate
symbol: sdk_si_sampling_rate
status: matched
score: 2/2
updated: 2026-12-22
levers: []
---

# sdk_si_sampling_rate

## Summary

Polling rate of the serial interface (0x80038B74-0x80038C7C). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. Two rate tables and the warning text belong to the file. Result: matched, 2/2.
