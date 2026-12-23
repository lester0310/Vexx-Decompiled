---
unit: game/render_particle_table
symbol: render_particle_table
status: pending
score: 14/16
updated: 2026-12-23
levers: []
---

# render_particle_table

## Summary

`CRenderParticleTable`: sorts particles by depth, texture and blend mode. 0x800A49EC-0x800A57D0, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `14/16`. The project report counts 15/16, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).

## Blockers

- `fn_800A5220` 25/60 (54 of 60 instructions in common): our compiler moves the arguments of a call above the branch before it. More than 30 forms tried.
