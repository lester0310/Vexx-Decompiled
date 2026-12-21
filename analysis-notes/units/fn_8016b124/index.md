---
unit: game/fn_8016b124
symbol: fn_8016B124
status: matched
score: 312/312
updated: 2026-12-21
levers: [SetLength returns length > 0, compound assignment keeps one register, -mps-float, own rodata]
---

# fn_8016B124

## Attempts

- 2026-12-21: rewritten with a real class layout. The vector class of `fn_8017d100` (`SetLength`
  returning `length > 0.0f`) gave every instruction on the first draft. The acceleration had to be
  `topSpeed / time` followed by `*= dt`, so that one variable holds both steps and takes `f30`.
  `verify_unit.py` → `312/312`.

## Blockers

- None (resolved 2026-12-21).
