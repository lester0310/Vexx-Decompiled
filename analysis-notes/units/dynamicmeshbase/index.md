---
unit: game/hud_ui_overlay_suite
symbol: fn_8020860C
status: matched
score: 43/43
updated: 2026-12-22
levers: [ps2-dead-stores, reload-cse, pre-hash-order, by-value-iterator]
---

# hud_ui_overlay_suite

## Summary

Block pool, box transform, `CBackdrop`, `CHUD` and `CDynamicMeshBase` (0x8020860C-0x8020C050). All 43 functions match. Built with `-mps-float`.
The unit owns `.rodata` 0x80289CD0-0x80289EF0 (544 bytes). Despite the name of the unit, most of it is the animated mesh class.

The unit joins several original source files. `CHUD` and `CDynamicMeshBase` each repeat the `x_debug.hpp` strings. The zero of `fn_80208AD0`
(0x80289CCC) stays `extern`, because the section of this unit must start on an 8-byte boundary.

## Attempts

- 2026-12-22: written from the disassembly, with names from the PS2 list. `verify_unit.py` -> 43/43; `.rodata` is identical, `main.dol` SHA-1 OK.
  - `fn_802092D4` (Initialize): the PS2 code first sets a default animation (`current = 0; count = 1`) and then clears it, and it gives the order of
    the last stores. With both, 116/116. Without them the last uses of the constants move up in the schedule.
  - `fn_8020ABB4` (GetBoneMatrixAtGivenTime): the array pointers are set to 0 after `delete[]`. The compiler removes those stores, but they decide the
    registers (89% -> 99%). The last two registers were a tie; `short frame = static_cast<short>(position)` and a second conversion for the fraction settle it.
  - `fn_80208D58` (RemoveSprite): `erase` takes the iterator by value, as in the PS2 name.
  - `fn_8020B668` (GetFrustumClipTest): the size vector has its own block, so the transformed centre reuses its stack slot.
  - `fn_80209D04` (SetInitialAnim): chained assignments, and an inline function that returns the `vector4`.
  - `fn_802097B8` (GetCollisionHotPoint): the multiplication is in an inline function with the parent matrix as a reference parameter.
  - `fn_8020A77C`, `fn_80209F10`: only the order of two statements.

## Sources

- `analysis-notes/runs/ps2-gc-function-matches.tsv` (names).
- `tools/names/ps2_disasm.py` with `Initialize__16CDynamicMeshBaseFv`, `RemoveSprite__4CHUDF` and `GetBoneMatrixAtGivenTime__16CDynamicMeshBase`.
- 2026-12-26: `hud_ui_overlay_suite` was split into its original files: `Blending`, `Backdrop`, `HUD` and `DynamicMeshBase`. Each function's constants lie behind the string block of its own file, which gives the borders. All functions stay exact.
- 2026-12-26: both halves of `CDynamicMeshBase` are one file (`DynamicMeshBase.cpp`, 0x80209018-0x8020C94C), on the real class in `dynamic_mesh_base.hpp`, made from the real `CMesh`. `verify_unit.py` -> 47/47;
  `.rodata` 0x80289D80-0x80289F38 is identical, and the file makes its own method table (0x802D2A80).
  - `GetTranslateKey` gives an `Anim::CVector3`, as its PS2 name says; the conversion to `vector3` gives the copies through float registers.
  - The inline helpers of the class stand outside it: the compiler writes out inline members of a class whose method table it makes. Three of them belong to `CMesh` (`AnimationCount`, `SkeletonStream`, `MorphStream`).
  - `BoneOverride` returns a matrix (`const matrix4&`). `mesh.hpp` had a `void` function and an argument too many; the pair for `CMesh::InitializeBoneOverride` now has the same spelling as in retail.
