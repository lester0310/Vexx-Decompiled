---
unit: game/fn_801b2708
symbol: fn_801B2708
status: matched
score: 351/351
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, real-virtuals, shared-actor-inlines]
---

# fn_801B2708

## Attempts

- 2026-12-21: matched 351/351.
  - Built from shared actor inlines: `Angles()` (marks dirty, converts from the
    quaternion), `Rotations()` by value, and const and non-const `Velocity()`.
  - The bounce speed goes through an inline `WithSign(speed, axis)`. A ternary written
    straight into the store splits it into two stores and saves one FPR less.
  - The vertical speed is a float copy (the old source stored the player pointer there).
  - `-mps-float`, own `.rodata` `0x80281CE4..0x80281CE8`.

## Blockers

- None (resolved 2026-12-21).
