---
unit: game/scene_post_processing_sounds_suite
symbol: scene_post_processing_sounds_suite
status: pending
score: 2/58
updated: 2026-12-23
levers: []
---

# scene_post_processing_sounds_suite

## Summary

Further full-screen effects and the sound manager. Range 0x8007C52C-0x80080610. The source in the build is still the old draft of the suite.

## Attempts

- 2026-12-23: made when `scene_materials_navigation_suite` was split by file. `verify_unit.py --all` → 2/58.

## Blockers

- No function of this range has been rewritten yet. `CEffect` and `CFullscreenEffect` are in `src/game/materials_effects_types.hpp`.

## Sources

- Range split out of `scene_materials_navigation_suite` on 2026-12-23: [its history](../scene_materials_navigation_suite/index.md).
