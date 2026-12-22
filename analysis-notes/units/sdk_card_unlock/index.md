---
unit: game/sdk_card_unlock
symbol: fn_8001F44C
status: matched
score: 6/6
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_card_unlock

## Summary

Dolphin memory card library, unlocking with the DSP: 0x8001F44C - 0x800206AC. One original file, split from the audio and graphics suites.

## Attempts

- 2026-12-22: `verify_unit.py` → 6/6, promoted. The seed setter takes `unsigned int` while the seed is `unsigned long`, which stops store forwarding. `(data >> 29) & 3` instead of mask then shift. Declaration order sets the registers and buffer offset; two named values complete each frame.
