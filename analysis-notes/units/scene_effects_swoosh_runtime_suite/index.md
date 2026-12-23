---
unit: game/scene_effects_swoosh_runtime_suite
symbol: scene_effects_swoosh_runtime_suite
status: pending
score: 97/267
updated: 2026-12-23
levers: []
---

# scene_effects_swoosh_runtime_suite

## Summary

Particles, swooshes and resource managers (0x8008CBE8-0x800AADB0). Built with `-mps-float`. The suite holds many original files, so splitting by file is the route to promotion. The score above is the suite
source in the build. The sources below are written but not split and not in `configure.py`, so they do not count yet.

## New sources, compared with the retail suite object (2026-12-23)

CONST means equal except that constants are addressed through the new file's own `.rodata`, which a split should fix.
Measure again with `python3 tools/diff/range_check.py <suite> src/game/<source>.cpp -mps-float`. It also compares the constants' values. The notes call an earlier copy of it `rangecheck.py`.

| Source in `src/game/` | Exact | CONST | Not exact | Details |
|---|---|---|---|---|
| particle_system_memory, render_particle_table | 24 | 2 | 8 | [note](2026-12-23-swoosh_particles.md) |
| animation_resource_manager | 10 | 0 | 1 | [note](2026-12-23-swoosh_tail.md) |

`memory_hierarchy` (0x800AADB0-0x800ABACC) was split out and matches 20/20. Not written: `CParticleSystem`, the swoosh code and the geometry manager; `CLoadParticle` and `CParticle` were not looked at.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 97/267.
