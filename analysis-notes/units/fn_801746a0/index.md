---
unit: game/fn_801746a0
symbol: fn_801746A0
status: open
score: 112/160
updated: 2026-12-21
levers: [matrix-schedule]
---

# fn_801746a0 (`CPlayerObject::MovePlayerWhileShimmyingOrClimbing`, PS2 name, medium)

## Attempts

- 2026-12-21: no source change. Size is already exact (640 B). What is left is the
  instruction order in the matrix x vector multiply. About 2000 variants (term and row
  order, constructor or temporaries, by-value and by-reference matrix) did not improve
  on the plain `fmadds` chain. Grouping as `(a+b)+(c+d)` scores better but is the wrong
  arithmetic, so it was rejected.
  Untested: moving the multiply into an inline method on the matrix (that lever fixed
  the schedule in `fn_801a18cc`).
- 2026-12-21: no source change. Tried the inline matrix method above and about 3,000 more
  shapes in scratch builds. With a real class, `World()`, and
  `LocalToWorld(vector3& out, const vector3& in)` copying `in` to a local, everything
  matches except the instruction order inside the matrix multiply. `fn_80174920` stops
  at a similar point, and its `index.md` traces it to a register allocation tie.
  Whether the same tie applies here has not been checked in the dumps.
- 2026-12-21: scratch draft at the exact size, saved in [`2026-12-21-draft.md`](2026-12-21-draft.md)
  (109/160 by position; most of the rest is the same instructions in another order).
  `LocalToWorld(out, in)` copies `in`, then assigns `WorldMatrix().Transform(point)`. Only the
  schedule of the matrix multiply differs. The accessor lever from `fn_8016e2c8` has no direct
  counterpart here, since the matrix belongs to `self`.
