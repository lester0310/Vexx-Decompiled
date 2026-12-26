# x_plus

- **Source:** `src/game/x_plus.cpp`: the small functions of the `x_files` library. INFERRED: the file name.
- **Range:** 0x80138EE4-0x80139F10, 26 functions; `.rodata` 0x80271C08-0x80271C58
- **Status:** Matching, 26/26

## Attempts

- 2026-12-26: joined from 16 units without a change of the code. All constants lie behind one string block of `x_debug.hpp` (0x80271BC0), so it is one original file.
  `x_qsort` and `x_memcpy` stand directly before it and have no constants, so there is no evidence yet which file they belong to.
