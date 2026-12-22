---
unit: game/calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf
symbol: CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf
status: matched
score: 293/293
updated: 2026-12-21
levers: [one variable for squared length and its inverse root, SetLength returning bool, dot product in its own statement, -mps-float, own rodata]
---

# CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf

## Attempts

- 2026-12-21: rewritten with a real vector class. Levers: `Normalize` keeps the squared length and its
  inverse square root in one variable in both branches, which fixes the FPR choice; `SetLength` returns
  `length > 0.0f` with the result unused, which explains the second load of 0.0f; the dot product is a
  separate statement before the speed. `verify_unit.py` → `293/293`.

## Blockers

- None (resolved 2026-12-21).
