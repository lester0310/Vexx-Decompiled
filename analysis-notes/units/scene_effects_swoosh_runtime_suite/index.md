---
unit: game/scene_effects_swoosh_runtime_suite
symbol: scene_effects_swoosh_runtime_suite
status: split
score: 254/267
updated: 2026-12-23
levers: []
---

# scene_effects_swoosh_runtime_suite

## Summary

Particles, swooshes and resource managers (0x8008CBE8-0x800AADB0). On 2026-12-23 the suite was split into its 12 original files and its placeholder source was removed. Work on a file goes in that file's own folder.
Function counts come from the project report, which ignores constants that a unit does not own yet; the strict score is in each unit's index.

| Unit | Range | Functions | State |
|---|---|---|---|
| [`emit_shape_tri`](../emit_shape_tri/index.md) | 0x8008CBE8-0x8008E0C0 | 25/27 | NonMatching |
| [`load_particle`](../loadparticle/index.md) | 0x8008E0C0-0x800946F4 | 18/19 | NonMatching |
| [`part_def`](../partdef/index.md) | 0x800946F4-0x800955A4 | 16/17 | NonMatching |
| [`particle`](../particle/index.md) | 0x800955A4-0x8009FFDC | 66/72 | NonMatching |
| [`particle_formula`](../particleformulahandler/index.md) | 0x8009FFDC-0x800A12AC | 5/5 | Matching |
| [`particle_system`](../particlesystem/index.md) | 0x800A12AC-0x800A35FC | 26/26 | NonMatching |
| [`particle_system_memory`](../particlesystemmemory/index.md) | 0x800A35FC-0x800A49EC | 18/18 | Matching |
| [`render_particle_table`](../renderparticletable/index.md) | 0x800A49EC-0x800A57D0 | 15/16 | NonMatching |
| [`swoosh_definition`](../swoosh_definition/index.md) | 0x800A57D0-0x800A6174 | 15/15 | Matching |
| [`swoosh`](../swooshsystem/index.md) | 0x800A6174-0x800A9EDC | 27/29 | NonMatching |
| [`animation_resource_manager`](../animationresourcemanager/index.md) | 0x800A9EDC-0x800AA664 | 11/11 | Matching |
| [`geometry_resource_manager`](../geometryresourcemanager/index.md) | 0x800AA664-0x800AADB0 | 12/12 | Matching |

Notes: [load_particle](2026-12-23-load_particle.md), [particle](2026-12-23-particle.md), [particle_system](2026-12-23-particle_system.md), [swoosh](2026-12-23-swoosh.md), and the earlier
[swoosh_particles](2026-12-23-swoosh_particles.md) and [swoosh_tail](2026-12-23-swoosh_tail.md). `range_check.py` commands in them need the old suite object; use `verify_unit.py game/<unit> --all` now.

## Attempts

- 2026-12-23: ten agents wrote the first sources, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 97/267.
- 2026-12-23: four agents wrote the rest, one original class each. Split into 12 units, 5 of them Matching (61 functions). DOL SHA-1 OK.
