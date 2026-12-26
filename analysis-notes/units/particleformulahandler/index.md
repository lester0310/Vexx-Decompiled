---
unit: game/particle_formula
symbol: particle_formula
status: matched
score: 5/5
updated: 2026-12-23
levers: []
---

# particle_formula

## Summary

`CParticleFormulaHandler`: evaluates the text formulas of particle definitions. 0x8009FFDC-0x800A12AC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `5/5` and all gates pass (DOL SHA-1 OK, 0 asm). `Object(Matching)`.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).

The source file was `particle_formula.cpp` until 2026-12-26; it is `ParticleFormulaHandler.cpp` now.
