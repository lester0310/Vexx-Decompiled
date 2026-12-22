---
unit: game/sdk_card_net
symbol: fn_8001F388
status: matched
score: 1/1
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_card_net

## Summary

Dolphin memory card library, serial number: 0x8001F388 - 0x8001F44C. One original file, split from the audio and graphics suites.

## Attempts

- 2026-12-22: `verify_unit.py` → 1/1, promoted. The loop counts bytes (`i += 8`), not 64-bit parts.
