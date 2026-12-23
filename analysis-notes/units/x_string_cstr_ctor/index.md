---
unit: game/x_string_cstr_ctor
symbol: __ct__Q25x_std6stringFPCc
status: matched
score: 45/45
updated: 2026-12-22
levers: []
---

# __ct__Q25x_std6stringFPCc

## Summary

Matched (45/45) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pin removed, 45/45.** `New()` returns the text of a new header. The test must be `if (!allocator)`, and capacity, length and first character are set in that order. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
