---
unit: game/sdk_card_block
symbol: fn_8001B5D4
status: matched
score: 6/6
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_card_block

## Summary

Dolphin memory card library, block allocation table: 0x8001B5D4 - 0x8001B9D8. One original file, split from the audio and graphics suites.

## Attempts

- 2026-12-22: `verify_unit.py` → 6/6, promoted. The getter `fn_8001B5D4` needs a named local: it is inlined and its local counts in the frame of `fn_8001B890`.
