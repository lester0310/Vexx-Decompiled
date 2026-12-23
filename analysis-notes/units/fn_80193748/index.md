---
unit: game/fn_80193748
symbol: fn_80193748
status: matched
score: 36/36
updated: 2026-12-22
levers: []
---

# fn_80193748

## Summary

Matched (36/36) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins removed, 36/36.** `fn_800D5944` takes `(actor, animation)`; `lwz r4` loads the second argument. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
