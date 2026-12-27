# x_plus

- **Source:** `src/game/x_plus.cpp`: the small functions of the `x_files` library. INFERRED: the file name.
- **Range:** 0x80138964-0x80139F10, 29 functions; `.rodata` 0x80271C08-0x802722A0
- **Status:** Matching, 29/29

## Attempts

- 2026-12-26: joined from 16 units without a change of the code. All constants lie behind one string block of `x_debug.hpp` (0x80271BC0), so it is one original file.
  `x_qsort` and `x_memcpy` stand directly before it and have no constants, so there is no evidence yet which file they belong to.
- 2026-12-26: `x_qsort` (with `PseudoQuickSort`) and `x_memcpy` joined, 29/29, main.dol identical. INFERRED, by decision of the project owner: the join is not proven. A match says nothing here, because the three
  functions have no constants. The one hint: in the PS2 build a template function (`UNREF<Ui>`) stands directly before `x_qsort`, and about 62% of the templates stand at the end of their file. Earlier notes: `units/x_qsort`, `units/x_memcpy`.
