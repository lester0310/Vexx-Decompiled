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
