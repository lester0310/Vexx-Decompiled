---
unit: game/load_particle
symbol: load_particle
status: pending
score: 11/19
updated: 2026-12-23
levers: []
---

# load_particle

## Summary

`CLoadParticle`: reads effects, emitters, particles, textures and meshes from text files. 0x8008E0C0-0x800946F4, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `11/19`. The project report counts 18/19, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-load_particle.md).

- 2026-12-23: not worked on. The unused string at 0x80264CF4 needs no stand-in: a named constant at the end of the file, as in `swoosh`, should do (not tested). The "Blocking on..." string at 0x80264D30 is probably also
  this file's end, so its `.rodata` would be 0x802633B8-0x80264D58; `symbols.txt` is already cut there. For `fn_8008FCF4` try branches that fold away (see `part_def`).

## Blockers

- `fn_8008FCF4` 2707/3158, size equal: r16-r19 permuted. After that, an unused retail string at 0x80264CF4 has no source; it may need a stand-in and the owner's approval.
