---
unit: game/fn_8016e2c8
symbol: fn_8016E2C8
status: matched
score: 149/149
updated: 2026-12-21
levers: [inline accessor for the grip member]
---

# fn_8016E2C8

## Attempts

- 2026-12-21: 149/149. Own `.rodata` 0x8027A18C-0x8027A194.
- **Lever:** the grip is read through an inline accessor, `const CTwoActorGrip& Grip() const`. Written
  as `self->m_grip.Left()`, GCC orders the load of `m_right` after the stores of the first result,
  which changes the schedule of the whole matrix multiply. `fn_8017416c` needs the direct form.

## Blockers

- None (resolved 2026-12-21).
