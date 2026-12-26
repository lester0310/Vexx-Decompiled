# CameraParms

- **Source:** `src/game/CameraParms.cpp` (the file name is from the PS2 build)
- **Range:** 0x801171C0-0x801175EC, 7 functions; `.rodata` 0x8026D768-0x8026D7D0
- **Status:** Matching, 7/7

## Attempts

- 2026-12-25: joined from `vector_interpolation`, `player_angle_smoothing` and `interpolation`. No exception.
  - `FloatBlend`: the limit 0.001 is a `const float` local before the loop. As a literal in the comparison the code is the same, but 0.0 comes first in `.rodata`.
  - `fn_80117474`: the inner `do { } while (0)` of the old source is gone; `if (steps > 0) do ... while` is exact. The name is still open.
  - The constants at 0x8026D790 and 0x8026D7B4 belong to functions that the original linker removed.
