---
unit: game/scene_paths_physics_suite
symbol: scene_paths_physics_suite
status: exact, not promoted
score: 53/53
updated: 2026-12-24
levers: []
---

# scene_paths_physics_suite

## Summary

Paths and performance groups. Range 0x8007709C-0x8007A734. All 53 functions are exact (`check.py`, branch targets and constant values).

## Attempts

- 2026-12-23: made when `scene_materials_navigation_suite` was split by file. `verify_unit.py --all` → 0/53.
- 2026-12-24: 40 -> 53 of 53. What decided the last ones:
  - `CalculateSplineCoefficients`: Kochanek-Bartels tangents (tension 104, continuity 108, bias 112 of a node), written per component into local vectors. The arriving
    tangent uses the bias of the first node, as retail does.
  - `GetPosition`: the "copy one node" block is written out six times. As an inline function the copy through the temporary disappears. The search loop is
    `int i = 0; if (count > 0) do { } while (++i < count);`: a `for` loop keeps `cmpw i,count` before the loop, where retail has `ble` on the count itself.
  - `UnitTangent`: references to `cubic`, `square`, `linear`, and `(square + linear) + cubic` in that order.
  - `fn_800785A0`: `const vector3& start = self->NodePosition(0)`, a reference to a returned value.
  - `fn_8007A248`: the inline `Start` returns a variable that is set to 1 at its top.
  - `Load`: `CCompiledTextFileParser::OpenFile` returns `int` (argument order before the call).
- 2026-12-24: split into three complete units: [path](../path/index.md), [path_node](../path_node/index.md), [performance_group](../performance_group/index.md). `GetPosition` compared with 0.814; retail has 0.001. This unit is gone.

## Blockers

- Promotion: the unit has no `.rodata` range in `splits.txt`, and its strings are still `extern` labels (0x80260FF8 and after). `verify_unit.py` therefore fails on the
  addresses of constants, not on code.

## Sources

- Range split out of `scene_materials_navigation_suite` on 2026-12-23: [its history](../scene_materials_navigation_suite/index.md).
