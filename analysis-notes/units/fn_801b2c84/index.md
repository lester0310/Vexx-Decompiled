---
unit: game/fn_801b2c84
symbol: fn_801B2C84
status: matched
score: 28/28
updated: 2026-12-22
levers: []
---

# fn_801B2C84

## Summary

Matched (28/28) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins and statement expressions removed, 28/28.** `Kind()` returns 0 for a null pointer; four comparisons with `||`. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
