---
unit: game/player_carry_hold
symbol: fn_80183BD8
status: matched
score: 129/129
updated: 2026-12-21
levers: [category mask inlines, BottomOffset inline]
---

# fn_80183BD8

## Attempts

- 2026-12-21: 129/129. Own `.rodata` 0x8027C1A4-0x8027C1AC.
- `HasCategory(mask)` is one inline used with the other actor's mask, which fixes the operand order
  of the four `and.` tests.
- `lbl_8031E3AC` and `lbl_802A7A20` are declared `const`, and the drop is an inline (`BottomOffset()`).
  Written in place, or with non-const externs, the load of `position.y` is scheduled too early.

## Blockers

- None (resolved 2026-12-21).
