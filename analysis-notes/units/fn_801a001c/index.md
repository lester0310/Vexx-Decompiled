---
unit: game/fn_801a001c
symbol: fn_801A001C
status: matched
score: 36/36
updated: 2026-12-22
levers: []
---

# fn_801A001C

## Summary

Matched (36/36) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins removed, 36/36.** A compiler-generated destructor: `safe_ptr<CActor>[4]` at 984, `x_std::string` at 912, base class. Exact at the first try. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
