---
unit: player_ground_pound
status: matched
score: 1/1
updated: 2026-12-24
---

# player_ground_pound

`fn_80180F88`: what the jump button does in each state. PS2 name suggestion (high): `AttemptToHandleJumpButtonPress`; the unit name is historical. Owns `.rodata` 0x8027BEF0-0x8027BF04.
The 16 bytes after it (1e-07, 1e+06, 0.0, 0.01745) are read by no code: constants of a function that the linker removed. They stay outside the unit.

## Attempts

- 2026-12-24: 1/1, promoted. 372/408 on the first draft. Then: `bool none` in the first animation read, and `Face(self, const vector3&)` for the turn in state 82.
