---
unit: game/blocking_collision_timer
symbol: fn_80218D2C
status: pending
score: 3/4
updated: 2026-12-22
levers: []
---

# blocking_collision_timer

## Summary

Timed test for a blocking collision between two points, each on an actor or fixed in the world (0x80218D2C-0x8021914C). Cut from post_processing_effects on 2026-12-22 along the source-file boundary shown by its own `.rodata` group (0x8028AF1C). Built with `-mps-float`.

## Attempts

- 2026-12-22: written from the disassembly. 3/4 match; `fn_80218DE8` is 150/155.

## Blockers

- `fn_80218DE8` (150/155): the table pointer of the closing virtual call is in `r11`; retail has it in `r9`. Everything else is equal.
  - Local register allocation does not reuse a register whose life ended just before (`r9` holds the address of the debug colour). Retail reuses it, so a basic-block boundary, or one more instruction that a later pass removes, stands between the colour stores and the call.
  - Saving the debug flag and testing it a second time around the colour gives `r9`, but leaves the second `cmpwi`/`beq` in the code.
  - Ruled out: every order of the four colour stores (also with one repeated store), five colour constructors, 16 forms of the call, inline debug-draw helpers, colour destructor, `do`/`for`/`switch` around the colour, and the draw repeated in both arms of `hit`.
