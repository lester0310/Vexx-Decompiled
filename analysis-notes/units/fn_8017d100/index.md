---
unit: game/fn_8017d100
symbol: fn_8017D100
status: matched
score: 274/274
updated: 2026-12-21
levers: [SetLength returns length > 0, by-value inline parameter, -mps-float, own rodata]
---

# fn_8017D100

## Attempts

- 2026-12-21: rewritten with a real class layout. The last difference was one load: retail has
  `lfs f31,0.0f` before the copy of the start position. It went away when `vector3::SetLength` returned
  `length > 0.0f`: nobody uses the result, but its zero stays in a register for the probe radius and
  the `Abs` test. The start position is a by-value inline parameter, the radius an inline parameter,
  and the steepness test an inline with two returns. `verify_unit.py` → `274/274`.

## Blockers

- None (resolved 2026-12-21).
