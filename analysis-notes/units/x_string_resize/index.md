---
unit: game/x_string_resize
symbol: resize__Q25x_std6stringFUic
status: matched
score: 31/31
updated: 2026-12-22
levers: []
---

# resize__Q25x_std6stringFUic

## Summary

Matched (31/31) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: recheck: about 300 more forms with the real class, all 1 pair off at best (`subf r5` and `mr r4`, 31 instructions). Signedness and return type of `x_memset`, helpers, named and reassigned counts do not change it. The pin stays.
- 2026-12-22: **pin and constraint removed, 31/31.** `uint extra = count - length;` stands before `reserve(count)`. combine never moves an insn across a call, so the subtraction keeps its own register and its longer dependency chain puts it before `mr r4`. After the call, about 300 forms gave the swapped pair. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins or constraints, kept by decision on 2026-12-18. They are gone, and the `LEGACY_PIN_EXCEPTIONS` list is empty.
