---
unit: texture_resource_manager
status: matched
score: 18/18
updated: 2026-12-24
---

# texture_resource_manager

`CTextureResourceManager` (0x800ACF5C-0x800AD6C0): loads textures from files and from PAK files; the sister of `animation_resource_manager`.
The entries of a PAK file come from a `CTreeFile`. The accessors `Count` and `Entry`, the flag `kInPak` and the fields of `x_bitmap` are guesses.
Compiled with `-mps-float`.

## Attempts

- 2026-12-24: 18/18 from nothing. What mattered in `fn_800AD0B0`: the open mode in a local variable, the entries read through methods of the tree (a direct
  member access keeps no pointer to them), and the padding computed in two statements.

The source file was `texture_resource_manager.cpp` until 2026-12-26; it is `TextureResourceManager.cpp` now.
- 2026-12-26: The compiler writes the method tables of CTextureResourceManager and its bases; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 18 of 18 functions exact.
