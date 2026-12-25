---
unit: game/scene_materials_navigation_suite
symbol: scene_materials_navigation_suite
status: pending
score: 19/19
updated: 2026-12-24
levers: []
---

# scene_materials_navigation_suite

## Summary

Ambient volumes and the material manager (0x800708D8-0x800756FC, 89 functions). The suite had 467 functions in many original files until 2026-12-23, when it was split by file.
The score above is the old draft that is in the build. The new sources do not count until they are split.

## Files of the original suite (0x8006C578-0x80080610)

| Range | Unit or source | Functions | State |
|---|---|---|---|
| 0x8006C578-0x800708D8 | [link_events_part2](../link_events_part2/index.md) | 162 | matched |
| 0x800708D8-0x80070C98 | `cambientvolumemanager.cpp` (not written) | 11 | in this suite |
| 0x80070C98-0x800756FC | `src/game/material_manager.cpp`, [note](2026-12-23-materials_textures.md) | 78 | in this suite: 33 exact, 30 not exact, 15 not written |
| 0x800756FC-0x8007709C | [nav_data](../nav_data/index.md), [nav_link](../nav_link/index.md), [nav_node](../nav_node/index.md) | 52 | matched |
| 0x8007709C-0x8007A734 | [scene_paths_physics_suite](../scene_paths_physics_suite/index.md) | 53 | not written |
| 0x8007A734-0x8007B214 | [basic_physics](../basic_physics/index.md) | 7 | matched |
| 0x8007B214-0x8007C52C | [motion_blur_fullscreen_effect](../motion_blur_fullscreen_effect/index.md), [post_effects](../post_effects/index.md), [post_processing](../post_processing/index.md) | 46 | matched |
| 0x8007C52C-0x80080610 | [scene_post_processing_sounds_suite](../scene_post_processing_sounds_suite/index.md) | 58 | not written |

Measure a source that is not split yet with `python3 tools/diff/range_check.py scene_materials_navigation_suite src/game/<source>.cpp -mps-float`.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 22/467.
- 2026-12-23: eight files (267 functions) were finished and split into matching units, and two more suites were made for the ranges behind them. What is left here: `verify_unit.py --all` → 10/89.
- 2026-12-24: split. These files have their own units now, checked by `verify_unit.py` and the report: material_manager (0x800711DC-0x800756FC). This unit keeps the rest.
- 2026-12-24: 19/19 in `check.py`, 0 wrong branches, 0 of 10 constants different. Rewritten as classes (`CLightManager` INFERRED, `CMaterial`, `CMaterials`). Levers: a 64-bit member at 104 of
  `fn_800708D8`; the float members of `CMaterial` are set in an inline `Clear()` (the constants are then loaded late); `IsEmpty()` of the bounce behaviour in `fn_80070C98`. Left for the coordinator: `.rodata` split
  (0x802607C0-0x80260A90, with the property table and the unused strings of x_debug.hpp) and the promotion.
- 2026-12-24: split into two complete units: [ambient_volume_manager](../ambient_volume_manager/index.md), [material](../material/index.md). This unit is gone.
