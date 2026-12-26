---
unit: game/basic_physics
symbol: basic_physics
status: matched
score: 7/7
updated: 2026-12-23
levers: [literal-in-inline-member, real-property-table]
---

# basic_physics

## Summary

`CBasicPhysics`: mass, gravity, friction and elasticity of a simple body, and the collision response between two bodies. Range 0x8007A734-0x8007B214.

## Attempts

- 2026-12-23: `fn_8007A734` and the constructor were open. Sixty-one statement orders of the constructor gave at most 6/26. The mass constants sit in inline members (`SetInfiniteMass`, `ResetMass`), which also gives the constant order.
  The property table shows the real field names: Friction (20), Elasticity (24), Mass (4), Gravity (12). `verify_unit.py --all` → 7/7 OK, `asmcheck.py` 0, DOL SHA-1 OK.

## Blockers

None. The names `SetInfiniteMass` and `ResetMass` are descriptive guesses.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_effects.md).

The source file was `basic_physics.cpp` until 2026-12-26; it is `BasicPhysics.cpp` now.
