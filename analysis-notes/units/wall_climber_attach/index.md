---
unit: game/wall_climber_attach
symbol: 0x801E94B4-0x801E9718
status: matched (joined into wall_climber)
score: 3/3
updated: 2026-12-24
levers: []
---

# wall_climber_attach

## Attempts

- 2026-12-24: not promoted. The unit has a `double` (-0.01) at 0x802875A0 as third constant, so its section is aligned to 8 bytes, but its first constant is at
  0x80287594. The first 8-byte place of the original file is 0x80287528, the start of `wall_climber_move`. Tested: 0 and 1 as `extern const float` (own only
  0x802875A0-0x802875B0): the code of `fn_801E94B4` changes, so they must be literals.
- Way out: join `wall_climber_move`, `wall_climber_vectors` and `wall_climber_attach` in one file that owns 0x80287528-0x802875AC, with the string
  "Blocking on an async load" (0x80287564) between the first two. That needs `wall_climber_move` exact first (0 of 3: 6, 45 and 11 instructions differ).

**Closed on 2026-12-24:** exact, and joined into [`wall_climber`](../wall_climber/index.md). See there for the solution.
