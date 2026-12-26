# HotPoints

- **Source:** `src/game/HotPoints.cpp`
- **Range:** 0x80127114-0x8012757C, 9 functions; .rodata 0x8026EFF8-0x8026F080
- **Status:** Matching, 9/9

## Attempts

- 2026-12-26: rewritten on real classes, no raw offsets are left: real `CHotPoint` (hot_points.hpp) and `CHotPoints`. The position is set to 0 through a reference. The library vectors come from `library_vector.hpp`. The file owns its constants now.
