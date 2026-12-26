---
unit: game/post_processing
symbol: post_processing
status: matched
score: 29/29
updated: 2026-12-23
levers: [shared-iterator, counter-in-inline-function, class-under-pragma-interface]
---

# post_processing

## Summary

`CPostProcessing`: the manager of the effects that run before and after a frame, and the base classes of those effects. Range 0x8007B84C-0x8007C52C.

## Attempts

- 2026-12-23: `GetEffect` and `GetFullscreenEffect` use one iterator variable for both of their loops (56 → 60/60 and 58 → 62/62; fourteen other forms did not match). The effect id comes from an inline function
  (`fn_8007B84C`, `__ct__Q215CPostProcessing7CEffectFPCc`). `fn_8007BA64` uses the members directly, with no named references. `CEffectUser` moved to the header, so its table is not emitted here. `verify_unit.py --all` → 29/29 OK, `asmcheck.py` 0, DOL SHA-1 OK.
- 2026-12-26: The compiler writes the method tables of CPostProcessing::CEffect, ::CFullscreenEffect and CEffectUser (lbl_802A9F88); the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 29 of 29 functions exact.

## Blockers

None. 0x8007C528 is an empty function that shares the symbol `CGame::RemoveThreading`.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_effects.md).

The source file was `post_processing.cpp` until 2026-12-26; it is `PostProcessing.cpp` now.
