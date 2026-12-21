---
unit: game/fn_8016fcc4
symbol: fn_8016FCC4
status: matched
score: 310/310
updated: 2026-12-21
levers: [HasNoX accessor, compound assignment keeps one register, one-expression stick mapping, -mps-float, own rodata]
---

# fn_8016FCC4

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: the `HasNoAnimation()` accessor for the
  booleanized null test; the blend rate as one variable that is reassigned (`range = low + range * s`)
  so it stays in `f31`; the stick value passed raw into an inline that does `(v + 1) * 0.5` itself,
  which decides the constant load order; the physics pointer read before `ForwardInWorld`; and both
  `m_turn` stores written in an if/else. `verify_unit.py` → `310/310`.

## Blockers

- None (resolved 2026-12-21).
