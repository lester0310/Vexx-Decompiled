---
unit: game/fn_8015e43c
symbol: fn_8015E43C
status: matched
score: 340/340
updated: 2026-12-21
levers: [Ease(from, to, t) by value, chained-ternary Clamp, declaration order, -mps-float, own rodata]
---

# fn_8015E43C

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: an `Ease(from, to, t)` helper that takes the end
  points by value loads them before the cosine call; `Smooth(t) * (to - from) + from` gives the operand
  order; the clamp of the total is computed before the text is formatted; the gains loop needs the
  declaration order scale x, scale y, x, y, alpha. `verify_unit.py` → `340/340`.

## Blockers

- None (resolved 2026-12-21).
