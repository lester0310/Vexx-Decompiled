# tree_file

- **Source:** `src/game/tree_file.cpp`
- **Range:** 0x80126960-0x80126BEC, 3 functions; .rodata 0x8026ED68-0x8026EDCC
- **Status:** Matching, 3/3

## Attempts

- 2026-12-26: real `CTreeFile` and `CFileEntry` (`tree_file.hpp`). The comparison object of the search has 3 bytes (an array): with 1 byte, two stack slots change places. No raw offsets are left.
