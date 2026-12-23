---
unit: game/x_string_reserve
symbol: reserve__Q25x_std6stringFUi
status: matched
score: 108/108
updated: 2026-12-22
levers: []
---

# reserve__Q25x_std6stringFUi

## Summary

Matched (108/108) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: **pins and constraints removed, 108/108.** Three points decide it: `New()` adds the room to its own parameter (`count += 10`), so cse does not fold it into the size; the empty text is read before the new buffer is stored; and `text` is updated to the new buffer. The order of the last lines came from a search, so it may not be the original wording. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins, kept by decision on 2026-12-18. They are gone, and it is off the `LEGACY_PIN_EXCEPTIONS` list.
