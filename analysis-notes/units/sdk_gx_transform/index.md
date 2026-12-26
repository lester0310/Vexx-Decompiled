---
unit: game/sdk_gx_transform
symbol: fn_8002EE64
status: matched
score: 15/15
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_transform

## Summary

Dolphin SDK, graphics transforms: 0x8002EE64 - 0x8002F458. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: 12 of 15 functions are byte exact in the standalone comparison. The other three, `fn_8002EFB0`, `fn_8002EFE4` and `fn_8002F018`, copy matrices to the graphics pipe with paired-single loads and stores, which only assembly can produce; they need an approved entry in `docs/asm-exceptions.md`. The functions after them were compiled with the peephole optimizer off (`#pragma peephole off`): CodeWarrior leaves it off after an assembly function. The constants (0x803209F8 - 0x80320A10) are not claimed yet.
- 2026-12-22 (assembly exception): 15/15. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`. The unit owns `.sdata2` 0x80320A00-0x80320A10. The 0.5 before it belongs to a function that the linker removed in retail, so it is used through `lbl_803209F8`; as our own literal it is placed after 342.0.
- 2026-12-26: tried a literal `0.5f` in place of `extern const f32 lbl_803209F8`: two functions fail (29/30, 64/71), because the constants then come in another order. A removed function used 0.5 first. Put back; 0x803209C8 and 0x803209F8 stay open.
