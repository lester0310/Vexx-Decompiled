---
unit: game/collision_octree_load_faces
symbol: fn_8011E4E4
status: matched
score: 125/125
updated: 2026-12-22
levers: []
---

# fn_8011E4E4

## Summary

Matched (125/125) with no asm pins.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: recheck: first forms with real classes, 49 of 125 instructions differ at best. Retail clears three words of a 32-byte local at the start and calls `fn_80247728` twice per face, on a second 16-byte local. The constraints stay.
- 2026-12-22: **all constraints removed, 125/125.** Steps: a `Timer` object with a 64-bit total explains the three zero stores; `int block = 0` after `fill()` gives the zero its own register; a packed face of 13 bytes and copies through its method `Set` keep `&packed` out of a register (49 to 6 differences); `++in` in the loop header orders the arguments (5); `faces[i]` instead of `faces++` lets the loop pass make the walking pointer after the guard, so `faces` keeps `r31` (0). `fn_80247728` is an empty function; that it is called by a constructor and a destructor, and that the first object is a timer, are guesses. All gates pass (DOL SHA-1 OK).

## Exception: removed (2026-12-22)

The unit had asm pins or constraints, kept by decision on 2026-12-18. They are gone, and the `LEGACY_PIN_EXCEPTIONS` list is empty.
