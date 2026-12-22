---
unit: game/fn_80174ca4
symbol: fn_80174CA4
status: matched
score: 404/404
updated: 2026-12-21
levers: [alpha-to-red colour constructor, colour passed through two by-value inlines, named raw edge, const float radius, -mps-float, own rodata]
---

# fn_80174CA4

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: the debug colour goes through two by-value
  inlines, which gives the copy into a second slot; its constructor stores a, b, g, r; the edge
  direction is read into a named vector and then copied, which fixes the slot order; the quarter turn
  swaps only x and z; `const float radius = 0.1f` before the down vector gives the constant-pool order.
  `verify_unit.py` → `404/404`.
- `lbl_8027A478` was declared 0x14 long; it is one float, and the rest is now `lbl_8027A47C`.

## Blockers

- None (resolved 2026-12-21).
