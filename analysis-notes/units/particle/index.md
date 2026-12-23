---
unit: game/particle
symbol: particle
status: pending
score: 39/72
updated: 2026-12-23
levers: []
---

# particle

## Summary

`CParticle`: spawning, movement, bouncing, colour, alignment, animation and drawing. 0x800955A4-0x8009FFDC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `39/72`. The project report counts 66/72, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle.md).

## Blockers

- `Spawn`, `fn_80095FD0`, `fn_800965C8`, `fn_8009829C`, `fn_80099A58` and `fn_8009F5E8` (its helpers are inlined at the retail position; 576/579 CONST when defined after `Render`).
