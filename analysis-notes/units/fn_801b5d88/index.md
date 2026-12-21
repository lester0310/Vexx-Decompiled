---
unit: game/fn_801b5d88
symbol: fn_801B5D88
status: matched
score: 150/150
updated: 2026-12-21
levers: [iterator struct, implicit struct copy]
---

# fn_801B5D88

## Attempts

- 2026-12-21: rewritten as a loop over the level's actors with a chain of name tests. An iterator
  struct whose address is passed to `fn_802256C0` gives the reloads of `24(r1)`, and implicit
  `vector3` copies give the word moves and the shared tail. `m_pointCount` is set before the copy.
  `verify_unit.py` → `150/150`.

## Blockers

- None (resolved 2026-12-21).
