# CollisionPart

- **Source:** `src/game/CollisionPart.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x8012223C-0x80122848, 9 functions; `.rodata` 0x8026E144-0x8026E224
- **Status:** Matching, 9/9

## Attempts

- 2026-12-25: joined from `collision_octree_part_info`, `collision_part_info_new`, `collision_part_ctor` and `collision_part_test`. No exception.
  - One `x_std::string` class for the whole file; the pieces had three different ones.
  - The property table gives the names of the fields in the level files: Pos, Size, c_mt and c_n; the code reads Flag, Bone and Type.
- 2026-12-26: the file owns more of its data: .rodata 0x8026E140-0x8026E2BC (was 0x8026E144-0x8026E2BC). `verify_unit.py` -> 9/9 functions, `main.dol` identical.
