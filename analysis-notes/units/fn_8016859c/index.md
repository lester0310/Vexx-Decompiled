---
unit: game/player_cliff_detection
symbol: fn_8016859C
status: matched
score: 290/290
updated: 2026-12-22
levers: [const float locals, tagged matrix constructor, -mps-float, scope guard]
---

# fn_8016859C

## Attempts

- 2026-12-21: the old source described another function and was replaced. By its callees this is the
  player's Render (machine hot point, invulnerability flash, `CActor::Render`). With `-mps-float` the
  instructions agree 290/290; only frame offsets differ (`verify_unit` scoring 252/290 in a scratch build).
  Levers that worked: `const float side/drop/angle` locals give the `.rodata` order and the `lis r29` held
  across the scale call; the Z rotation is a matrix constructor that stores zeros first.

- 2026-12-22: matched, 290/290. The unused 4-byte slot at 152(r1) belongs to an object with a destructor that lives
  in the outer scope. `CDrawScope` calls `DRAW_SetL2W(0, 0)` when it goes out of scope, so the last call of the
  function is its destructor. This class is inferred: an object around the second half of the function gives the same
  code, and the PS2 build has only the call. `-mps-float` was missing in `configure.py`. The unit owns .rodata
  0x80279ED8-0x80279EF4. The next float belongs to `player_region_exit`, which now has it as a literal: `dtk` drops a
  4-byte gap between two owned ranges, and the link then fails without a message.
