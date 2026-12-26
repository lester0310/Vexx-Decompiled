---
unit: game/actor_specialties_part
symbol: fn_800FECCC
status: matched
score: 10/10
updated: 2026-12-22
---

# actor_specialties_part

## Summary

CActorSpecialties (0x800FECCC-0x800FF850): owns the optional parts of an actor and removes the ones that do nothing. Split from
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-22: matched, 10/10 (DOL SHA-1 OK). The parts in reserve must be used by name: through a reference, the compiler reads
  the member again after it writes the reserve. The unit owns .bss 0x8030A0B8 and its static initializer.

The source file was `actor_specialties_part.cpp` until 2026-12-26; it is `ActorSpecialties.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x8026B720-0x8026B774. `verify_unit.py` -> 10/10 functions, `main.dol` identical.
