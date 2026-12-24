---
unit: game/enemies_mascot_player_climb
symbol: enemies_mascot_player_climb
status: open
score: 48/50
updated: 2026-12-24
levers: []
---

# enemies_mascot_player_climb

## Summary

The climbing part of the player (`CPlayerClimb`, 0x801EB9D8 - 0x801EF80C) between the end of `CMascotInventory` and an opponent in the mini game
with pads (0x801EF838 - 0x801F06C4). Types: `src/game/enemies_mascot.hpp` (actors, matrix, pad game) and `src/game/player_climb.hpp`.
All names except the ones in the symbol table are INFERRED. Must be built with `-mps-float`; no function speaks against it.

## Attempts

- 2026-12-24: rewritten; 23 to 48 of 50. Measured with masked relocations. Called symbols, constant values and the order of the constants were
  compared separately and agree. Not yet linked: `verify_unit.py`, `main.dol` and `asmcheck.py` were not run. What the hard functions needed:
  - `fn_801EC214` (bones of an arm, 1499 instructions): the fractions of the animation are named `const float` before the first statement; the
    weight is computed in steps in one variable (`weight = time - start; weight -= half;`); `Magnitude` is a conditional expression; two separate
    `Vec3 reach` in separate blocks (they share a stack slot); the offset of the hand is computed before the call, as bytes. A wrong constant
    (0.5 for 0.2) also moved code: PRE shared it with another 0.5. So compare values before searching for a shape.
  - `fn_801EE2D0`: `Joystick` is copied to a local and read through a member function; `direction` is computed before the vector is cleared, and
    stored after it; the jump speeds are read through getters.
  - `fn_801EEE18`: `HeldPoints::Place(hand)` as a member function, and the negated velocity from a function that takes the vector by reference.
  - `fn_801EFB08`: the search for the nearest pad is written out and writes into `pad`; `NormalizeOrGrow` returns early instead of using `else`;
    `return 0` is inside the `if` and after it; `IsLow(y, limit)` for the first of two tests only, with a named `const float`.
  - `fn_801EBC9C`, `fn_801EBF80`: named `const float` limits after `place` is computed.
  - Tests of the mode: `PlayerMode` is an enum. `ModeId()` (`HasNoMode() ? kModeNone : id`) gives the `subfic`/`adde` form, and the
    conditional getter `CurrentMode()` gives the form for a single use.
- 2026-12-24: `fn_801EE1A0` is open, 75 of 76 instructions, 22 differ. Retail copies the player (`mr r10,r11`) in both arms after the read of
  `stickY`, and loads it again only in the arm that stores `barHand`; we load it again after the join. Tried without effect: forms of the
  absolute value, both getters, a local for the player in each place, getters or an inline test for the two sticks, `ChangeMode` in each arm with
  and without `return`, a separate variable for the idle mode.
- 2026-12-24: `fn_801EF838` is open, 180 of 180 instructions, 8 differ (registers only, and one copy). Retail copies the end of the list to `r4`
  before the first compare; we copy it to `r12` after the branch. Needed so far: `near` is shared by both loops, `*near` is read again for each
  use, and the end is an iterator structure. Tried without effect: about 100 forms of the loop (plain pointer, iterators for one or both ends,
  compare through inline functions, integer and `const` types, order of the declarations).
- 2026-12-24 (integration): split by constant runs into eleven units, `main.dol` SHA-1 OK. Matched: `mascot_inventory`, `player_climb_drift`, `player_climb_hands`,
  `player_climb_update`, `player_climb`, `pad_opponent_wait`, `pad_opponent_init`, `pad_opponent_modes`, `pad_opponent`. Open: `player_climb_bar_input`
  (`fn_801EE1A0`) and `pad_opponent_choice` (`fn_801EF838`). The constants at 0x802877C8 (-0.05, 0.05) and 0x802879F4 (0, -1) that no function reads stay in
  the gaps between units; nothing was invented for them.
- 2026-12-24: `fn_801EE1A0` matches (76/76): `barHand` is stored in an `if`/`else`, not with `? :`. Then the block that follows the store is free of memory
  writes, and the compiler puts the reload of the player there. `fn_801EF838`: 120 more forms (iterator classes, functions for begin and end): best stays 8.

## Constants

Runs of literals (.rodata), with strings of other headers between them:

- 0x8028776C - 0x802877C8: `fn_801EBC9C`, `fn_801EBF80`. 0x802877C8 (-0.05) and 0x802877CC (0.05) are read by no function, and we do not make them.
- 0x802877D0 - 0x802878E4: `fn_801EC214` to `fn_801EEE18`, with the strings "LH Move X= %f", "RH Move X= %f", "L Dist = %f", "R Dist = %f".
- 0x8028790C - 0x80287928: `CPlayerClimb::Setup` to `fn_801EF740`.
- 0x80287998 - 0x802879C8: `fn_801EF838`, `fn_801EFB08`, `fn_801F00BC`.
- 0x802879F0 - 0x802879F4: `fn_801F01FC`. 0x802879F4 (0) and 0x802879F8 (-1) are read by no function, and we do not make them.
- 0x802879FC - 0x80287A04: `fn_801F033C`, `fn_801F04F8`.
- 0x80287A74 - 0x80287A7C: `fn_801F0538`.
