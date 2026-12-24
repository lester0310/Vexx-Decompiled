---
unit: game/enemies_cgoobeast
symbol: enemies_cgoobeast
status: matched
score: 44/44
updated: 2026-12-24
levers: []
---

# enemies_cgoobeast

## Summary

Code of three enemies: the GooBeast (`enemies_goobeast_*`), the MiniGooBeast that comes out of it (`enemies_minigoobeast`), and one that clings to the player
(`enemies_clinger_*`). Split into nine units that own their constants. Shared classes: `src/game/enemies_goobeast.hpp`; the matrices and the head callback types are
in `src/game/enemies_head_turn.hpp`, shared with the stalkers. The name "clinger" is INFERRED; "AttachToPlayer" and "DetachFromPlayer" are texts of the game.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 17 to 44 of 44. What the hard functions needed:
  - `fn_801D35AC` (2.4 KB): the head callback of `fn_801DD6F4`, with a turn around X (`PreRotateX`) instead of Z.
  - `fn_801D4E28`: the step 0.2 is a `const float` declared before the two function statics. Declared after them, the constants are in the wrong order or the
    addresses load in another order (about 360 forms tested).
  - `CGooBeast::CopyStateFrom`: the first test goes through a `bool`; written as one condition the compiler joins -1 and -2 into a range test.
  - `fn_801D503C`: the push away from the player is written out; as an inline function it differs by 2 instructions.
- 2026-12-24: the constants at 0x80284CF0-0x80284D08 (a third copy of the look limits) and 0x80284E50 (-1.0) belong to no function of the retail game. They stay
  outside of the units.
