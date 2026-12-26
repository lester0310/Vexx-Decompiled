---
unit: game/particle_system_memory
symbol: particle_system_memory
status: matched
score: 18/18
updated: 2026-12-23
levers: []
---

# particle_system_memory

## Summary

`CParticleSystemMemory`: the shared buffer for particles and emitters. 0x800A35FC-0x800A49EC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `18/18` and all gates pass (DOL SHA-1 OK, 0 asm). `Object(Matching)`.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).

The source file was `particle_system_memory.cpp` until 2026-12-26; it is `ParticleSystemMemory.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x80265908-0x80265A28 (was 0x80265918-0x80265A28). `verify_unit.py` -> 18/18 functions, `main.dol` identical.
