---
unit: game/fn_8019e804
symbol: fn_8019E804
status: matched
score: 26/26
updated: 2026-12-22
levers: []
---

# fn_8019E804

## Summary

Matched (26/26) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins removed, 26/26** with the parse-wrapper lever of the playbook. `a || b` in any form gives 9 or more differences. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
