---
unit: morph_resource_manager
status: matched
score: 9/9
updated: 2026-12-24
---

# morph_resource_manager

`CMorphResourceManager` (0x800ABAD4-0x800ABF2C): loads morph files; the sister of `animation_resource_manager`, whose source was the model. The fields of `CMorph` (56 bytes) are not named yet.
Compiled with `-mps-float`.

## Attempts

- 2026-12-24: 9/9 from nothing. A constructor with an `__asm__` label stops the compiler; the two member constructors call plain functions instead.

The source file was `morph_resource_manager.cpp` until 2026-12-26; it is `MorphResourceManager.cpp` now.
- 2026-12-26: The compiler writes the method tables of CMorphResourceManager, CMorph and their bases; the table unit owns the bytes and symfix compares them with retail. lbl_802AA9C8 is the table of CMorph. `verify_unit.py --all`: 9 of 9 functions exact.
