---
unit: game/sdk_card_bios
symbol: fn_8001A30C
status: matched
score: 23/23
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_card_bios

## Summary

Dolphin memory card library, shared state, status and erase commands, interrupts: 0x8001A30C - 0x8001B5D4. One original file, split from the audio and graphics suites.

## Attempts

- 2026-12-22: `verify_unit.py` → 23/23, promoted. Owns `lbl_80300F00` (two 272-byte card control blocks), the empty disc id `lbl_80301120` and the reset function. `fn_8001B39C` needs a named directory entry.
