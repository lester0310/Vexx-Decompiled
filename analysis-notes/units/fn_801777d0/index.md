---
unit: game/fn_801777d0
symbol: fn_801777D0
status: matched
score: 332/332
updated: 2026-12-21
levers: [RotateX/RotateY as in-place vector methods, differences through locals before storing, flag accessor with a bool local, -mps-float, own rodata]
---

# fn_801777D0

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: `RotateX`/`RotateY` compute the first component
  into a local, store z, then store the local. The movement subtraction computes all three differences
  into locals before storing, through a reference to the old position. `HasFlag` with a `bool set = true`
  local keeps the materialised 0/1. `const float side = 0.75f` declared first puts that constant first in
  `.rodata`. `verify_unit.py` → `332/332`.

## Blockers

- None (resolved 2026-12-21).
