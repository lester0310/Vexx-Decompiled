---
unit: game/fn_8019fbc0
symbol: fn_8019FBC0
status: open
score: 114/144
updated: 2026-12-21
levers: []
---

# fn_8019fbc0

## Summary

PS2 name `MiniGame::CRingsGameReferee::CalculateRingsClosestToPlayers`. Finds the closest free ring
for each player. The draft has the exact size. `m_goldRing` at 1032 is a guessed name.

## Attempts

- 2026-12-21: 114/144 in a scratch build (`-mps-float`), saved in
  [`2026-12-21-draft.md`](2026-12-21-draft.md). About 4,000 shapes tried. What helped:
  - The inner loop asks for `Player(i)`, not `Player(j)`. Retail really does this.
  - The inner test is an inline that sets `free = false` and breaks.
  - The distance is an inline with a named `vector3 delta`.

## Blockers

- `closest`, the iterator address and the next index use `r22/r24/r23`; retail uses `r24/r23/r22`.
- Reading the height through `Position()` shares its address as retail does, but then the ring and
  that address swap `r30` and `r31`. The draft reads `m_position.y` directly.
