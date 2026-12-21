---
unit: game/player_carry_throw
symbol: fn_80183DDC
status: matched
score: 176/176
updated: 2026-12-21
levers: [enum switch, by-value accessor, own rodata]
---

# fn_80183DDC

## Attempts

- 2026-12-21: rewritten as a switch on the action type. The type must be an `enum`: with an `int`,
  GCC balances the case tree with its character cost table and picks another root. The grab record is
  returned by value and bound to a `const&`, and its position is read through an accessor.
  `verify_unit.py` → `176/176`.

## Blockers

- None (resolved 2026-12-21).
