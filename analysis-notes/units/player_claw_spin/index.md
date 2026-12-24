---
unit: player_claw_spin
status: matched
score: 1/1
updated: 2026-12-24
---

# player_claw_spin

`fn_8018173C`: chooses the pair of walk animations for the current speed. PS2 name suggestion (high): `UpdateWalkAnimPair`; the unit name is historical. Owns `.rodata` 0x8027BF90-0x8027BFB0.

## Attempts

- 2026-12-24: 1/1, promoted. First draft 408 instructions long, as retail. Then: the slot of the speed history in a local; both words of the sequence read into arguments of the request constructor; `Fraction(low, high, value)` with the value last.
