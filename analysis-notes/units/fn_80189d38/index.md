---
unit: game/fn_80189d38
symbol: fn_80189D38
status: matched
score: 340/340
updated: 2026-12-21
levers: [SetVelocity(const vector3&) helper, vector Set method, range limit in a variable, -mps-float, own rodata]
---

# fn_80189D38

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: `SetVelocity(const vector3&)` gives two equal
  tails that are merged and read the vector straight from the stack; it must be declared after
  `Physics()`, or that call is not inlined. `velocity.Set(x, y, z)` stores the fields without a
  temporary. The mode range keeps its lower limit in a variable, because two literal limits are folded
  into one compare. `verify_unit.py` → `340/340`.

## Blockers

- None (resolved 2026-12-21).
