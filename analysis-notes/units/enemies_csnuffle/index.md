---
unit: game/enemies_csnuffle
symbol: enemies_csnuffle
status: matched
score: 23/23
updated: 2026-12-24
levers: []
---

# enemies_csnuffle

## Summary

The base creature: construction, setup, update, and the choice of a mode. It has nothing to do with a "Snuffle"; the class is probably `CCreature`
(INFERRED; retail names `CCreature::SetMode` and `CCreature::HandleEntryIntoWater` are in this range).
Types: `src/game/enemies_snuffle.hpp`, on top of `enemies_tiktok.hpp`, with its own view of the virtual table (slots 1-210).
Must be built with `-mps-float`.

## Attempts

- 2026-12-23: `fn_801C356C` as unrolled assignments, 108/112. The missing `mr r11,r3` is the return of `this` (it is a constructor).
- 2026-12-24: rewritten on the creature types with `-mps-float`; 0 to 22 of 23. Measured with masked relocations; all called symbols, table
  addresses and constant values were compared separately and agree. The literals are byte-identical to the retail runs, in the same order.
  What the hard functions needed:
  - `fn_801C3410`, `fn_801C34C4`: one `return` for each `case`, and the values as `const float` locals before the `switch`. The address half of
    a value that is used more than once then stays at the top.
  - `HandleEntryIntoWater`: `const float slower = 0.3f` before the first call (same effect: `lis r30` before the call, `lfs` after it).
  - `SetMode`, `fn_801C6084`: the test of two modes is an inline function that returns `bool`. Written out, the compare is kept in `cr4`.
  - `fn_801C3A0C`: `Tracker::GetStep()` as a member function gives the `b; li r9,0` arm; the two offsets are named `Vec3`; the animation is
    read through an inline getter for one of two tests in a row, or the second null test is skipped.
  - `fn_801C35DC`: the order of the stores was found by a random search over the statement order; the flags at 945 and 946 are set
    through an inline function with an `int` parameter, so they share a register with the `int` at 1144.
  - `fn_801C4A18`: `Approach` takes the wanted value as `const float&`; the body scale is a named `const float`.
- 2026-12-24: `fn_801C4A18` (update, 667 instructions) is open. All instructions and registers agree; only the frame is 152 bytes instead of 248.
  Retail has 96 bytes without any access at 56(r1)-151(r1), after the temporaries of the overlay block and before the two arguments of `max`.
  So the original had locals there that left no instruction. As a test only (not kept), an unused `char[92]` or `char[96]`, eight unused
  `Vec3`, or `float[16]` with `float[8]`, declared after the overlay block, gives an exact match; 100 and 104 bytes do not. What they
  were is not known. Tried without effect on the size: reference parameters in every combination for `Approach`, a wrapper with a fixed
  wanted value, a named step. A function for a whole vector, by reference or by value, gives at most 16 bytes and changes the code.
- 2026-12-24 (integration): **23 of 23**, split by constant runs into `enemies_creature_attack_time`, `_mode_speeds`, `_mode_times` and `_update`; `main.dol` SHA-1 OK.
  `fn_801C4A18` keeps an unused `char unused[96]` by delegated decision (see AGENTS.md).

## Constants

Literal runs of this file: `0x802830FC-0x80283104` (`fn_801C3378`), `0x8028317C-0x802831A4` (`fn_801C3410`, `fn_801C34C4`),
`0x80283298-0x8028329C` (`fn_801C356C`), `0x80283804-0x8028393C` (`fn_801C35DC` to `fn_801C5EF8`). Between them are the property tables and their names.
