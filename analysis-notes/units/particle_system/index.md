---
unit: game/particle_system
symbol: particle_system
status: pending
score: 15/26
updated: 2026-12-23
levers: []
---

# particle_system

## Summary

`CParticleSystem`: spawns, sorts, culls and draws the particles of a level. 0x800A12AC-0x800A35FC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `15/26`. The project report counts 26/26, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).

## Blockers

- All functions are EXACT or CONST. Its `.rodata` 0x80265680-0x80265918 is equal except the double at 0x80265908, probably from an inline member that the linker removed. A stand-in needs the owner's approval.
