---
unit: game/sdk_dsp
symbol: fn_80020A18
status: matched
score: 11/11
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dsp

## Summary

Dolphin SDK, DSP control and mail registers: 0x80020A18 - 0x80020CF4. One original file, split from the graphics suite.

## Attempts

- 2026-12-22: `verify_unit.py` → 11/11, promoted. Exact on the first compile. The flags in `.sbss` stay `extern`: three unreferenced words share their block.
