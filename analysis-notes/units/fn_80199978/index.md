---
unit: game/fn_80199978
symbol: fn_80199978
status: matched
score: 204/204
updated: 2026-12-21
levers: [static initialiser, objects in address order, -mps-float, rodata split]
---

# fn_80199978

## Attempts

- 2026-12-21: 204/204. `-mps-float`, own `.rodata` 0x8027D17C-0x8027D1F0. This is the
  compiler-generated static initialiser: initialise every global in address order with an inline
  `Init(x, y, z)`.
- `lbl_8031E3F0` is `-lbl_8031E3A8.y + 0.3f` (keeps the `fneg`), the two sines are an inline
  `Cos(a) = x_sin(pi/2 - a)`, and 1.1/0.4 go through an inline `Square`.

## Blockers

- None (resolved 2026-12-21).
