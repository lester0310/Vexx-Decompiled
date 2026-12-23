---
unit: game/fn_8019b670
symbol: fn_8019B670
status: matched
score: 29/29
updated: 2026-12-22
levers: []
---

# fn_8019B670

## Summary

Matched (29/29) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins removed, 29/29.** A compiler-generated destructor. `~vector()` calls an inline `destroy(first, last, const Function&)`, which calls `for_each`. The function object is an empty class without a constructor, so `Destroyer<T>()` stores a zero byte. A constructor, or passing it by value, gives 3 to 7 differences. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
