---
unit: game/fn_8016527c
symbol: fn_8016527C
status: matched
score: 231/231
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, collision-constructor, inline-setter-order]
---

# fn_8016527C

## Attempts

- 2026-12-21: matched 231/231. PS2 name (high): `CPlayerAttack::ApplyPlayerAttack`.
  - `CCollision` has a constructor calling `fn_8011B008(this, 0, 0)` and an inline setter that stores actor, bone, then position.
  - The victim's health after the hit is a local read before `damaged = false`.
  - `isCreature` is computed after the level is loaded.
  - `-mps-float`, literal 0.0, own `.rodata` `0x80276F88..0x80276F8C`.

## Blockers

- None (resolved 2026-12-21).
