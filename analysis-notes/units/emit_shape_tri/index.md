---
unit: game/emit_shape_tri
symbol: emit_shape_tri
status: pending
score: 22/27
updated: 2026-12-23
levers: []
---

# emit_shape_tri

## Summary

End of `CEmit`: the sphere and triangle shapes, the constructor and small methods. 0x8008CBE8-0x8008E0C0, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `22/27`. The project report counts 25/27, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-load_particle.md).

## Blockers

- `fn_8008CBE8` 2108/2112 bytes (one register copy missing), `__ct__5CEmitFv` 35/37 (two instructions swapped).
