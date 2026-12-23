---
unit: game/scene_materials_navigation_suite
symbol: scene_materials_navigation_suite
status: pending
score: 22/467
updated: 2026-12-23
levers: []
---

# scene_materials_navigation_suite

## Summary

Link events (second part), materials, navigation, post effects and sounds (0x8006C578-0x80080610). The suite holds many original files, so splitting by file is the route to promotion. The score above is the suite
source in the build. The sources below are written but not split and not in `configure.py`, so they do not count yet.

## New sources, compared with the retail suite object (2026-12-23)

CONST means equal except that constants are addressed through the new file's own `.rodata`, which a split should fix.
Measure again with `python3 tools/diff/range_check.py <suite> src/game/<source>.cpp -mps-float`. It also compares the constants' values. The notes call an earlier copy of it `rangecheck.py`.

| Source in `src/game/` | Exact | CONST | Not exact | Details |
|---|---|---|---|---|
| link_events_part2 | 130 | 0 | 32 | [note](2026-12-23-materials_links.md) |
| material_manager | 33 | 0 | 30 | [note](2026-12-23-materials_textures.md) |
| nav_data, nav_link, nav_node | 33 | 14 | 3 | [note](2026-12-23-materials_paths.md) |
| basic_physics, motion_blur_fullscreen_effect, post_effects, post_processing | 42 | 4 | 7 | [note](2026-12-23-materials_effects.md) |

`link_events_part2` is the second part of the file that starts in the suite before this one. Not written: 0x8007709C-0x8007A734 and 0x8007C52C-0x80080610, and the gaps listed in the notes.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 22/467.
