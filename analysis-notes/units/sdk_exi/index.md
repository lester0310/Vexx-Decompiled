---
unit: game/sdk_exi
symbol: fn_80025550
status: matched
score: 23/23
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_exi

## Summary

Dolphin SDK, external interface (EXI): 0x80025550 - 0x80026E1C. One original file, split from the graphics suite.

## Attempts

- 2026-12-22: `verify_unit.py` → 23/23, promoted. `previous = status = REG` in that order, unsigned masks before the shifts. `lint_fakes.py` reports the struct member `volatile u32 state` (1 blocking): the rule is about locals, this is a field changed by interrupt handlers.
