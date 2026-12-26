---
unit: game/motion_blur_fullscreen_effect
symbol: motion_blur_fullscreen_effect
status: matched
score: 7/7
updated: 2026-12-23
levers: []
---

# motion_blur_fullscreen_effect

## Summary

`CMotionBlurFullscreenEffect`: switches the full-screen motion blur on and off (`fn_80006328`) and counts its render depth. The amount is 0.64. Range 0x8007B214-0x8007B340.

## Attempts

- 2026-12-23: split after the constant at 0x80261840 was given to the unit. `verify_unit.py --all` → 7/7 OK, `asmcheck.py` 0, DOL SHA-1 OK.
- 2026-12-26: the file owns more of its data: .rodata 0x8026178C-0x80261978 (was 0x8026178C-0x80261844). `verify_unit.py` -> 7/7 functions, `main.dol` identical.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_effects.md).

The source file was `motion_blur_fullscreen_effect.cpp` until 2026-12-26; it is `MotionBlurFullscreenEffect.cpp` now.
