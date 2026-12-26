---
unit: game/render_particle_table
symbol: render_particle_table
status: matched
score: 16/16
updated: 2026-12-23
levers: [region-size-notes]
---

# render_particle_table

## Summary

`CRenderParticleTable`: sorts particles by depth, texture and blend mode. 0x800A49EC-0x800A57D0, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `14/16`. The project report counts 15/16, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).

- 2026-12-23: **Matched, 16/16, DOL SHA-1 OK, no exception.** `fn_800A5220` 25 to 60/60: the loop must be larger than 100 for `too_large` in `haifa-sched.c`, or it is one scheduling region and the arguments of
  the call move above the branch. The count is `INSN_LUID` of the last minus the first instruction of each block, and **deleted instructions and notes count**. Each expanded inline accessor adds 4 to 12.
  Measured in the loop with the `-dc` dump: 71 (no accessor, 25/60), 97 (three getters and a setter, 25/60), 101 (plus an accessor for the entry, 60/60). The names of the five accessors are INFERRED.
  `.rodata` 0x80265A28-0x80265AF0 split and equal (200 bytes). The strings of `x_debug.hpp`, "Blocking on..." and the last 0.0 and int-to-float bias (0x80265AE4, 0x80265AE8) are named constants that no function reads.

## Blockers

- None.

The source file was `render_particle_table.cpp` until 2026-12-26; it is `RenderParticleTable.cpp` now.
