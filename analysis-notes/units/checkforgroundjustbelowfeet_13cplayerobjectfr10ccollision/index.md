---
unit: game/checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision
symbol: CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision
status: matched
score: 355/355
updated: 2026-12-21
levers: [const float gap, reference to the foot position before adding, steepness as its own statement, -mps-float, own rodata]
---

# CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision

## Attempts

- 2026-12-21: rewritten with a real class layout. The lift in the second branch is 0.03, not the 0.02 the
  old source had. Levers: `const float gap = 0.03f` shared by the distance and that lift stays in a saved
  FPR; binding the foot position to a `const vector3&` before `+=` loads it before the first store; the
  steepness test takes the absolute value first and then sets a flag, and its result is stored in a local
  so the temporary's slot is free for the next vector. `verify_unit.py` → `355/355`.

## Blockers

- None (resolved 2026-12-21).
