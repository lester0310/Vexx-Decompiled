---
unit: game/fn_8015d888
symbol: fn_8015D888
status: matched
score: 294/294
updated: 2026-12-21
levers: [const array of constructed points, alpha-first colour constructor, inlined text helper, const float scale, -mps-float, own rodata]
---

# fn_8015D888

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: a `const vector2 places[8]` initialised from
  constructed points keeps the stack temporaries (without `const` they are elided); the colour
  constructor stores alpha first; choosing the text in an inlined helper that takes the five strings
  as arguments gives the shared pointer for the English default and the right frame size; a
  `const float scale = 1.3f` loads the constant's address before the width call.
  `verify_unit.py` → `294/294`.
- `lbl_802756F4` was declared 0x9C long; it is a 4-byte float followed by another unit's strings
  (now `lbl_802756F8`).

## Blockers

- None (resolved 2026-12-21).
