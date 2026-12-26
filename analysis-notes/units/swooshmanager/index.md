---
unit: game/swoosh_definition
symbol: swoosh_definition
status: matched
score: 15/15
updated: 2026-12-23
levers: []
---

# swoosh_definition

## Summary

`CRenderSwooshTable`, `CSimpleParticle`, `CSwooshDefinition` and `CSwooshManager`. 0x800A57D0-0x800A6174, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `15/15` and all gates pass (DOL SHA-1 OK, 0 asm). `Object(Matching)`.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).
- 2026-12-26: the unit was split into its original files, because retail has one block of `x_debug.hpp` strings for each: `RenderSwooshTable`, `SimpleParticle`, `SwooshParticle` (name is a guess) and `SwooshManager`. All functions stay exact.
