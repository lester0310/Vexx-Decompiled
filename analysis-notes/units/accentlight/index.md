# AccentLight

- **Source:** `src/game/AccentLight.cpp`, with `light.hpp` (`CLight` on the real `CActor`). INFERRED: the file name, from the class.
- **Range:** 0x8015EFA4-0x8015F358, 6 functions; `.rodata` 0x80275940-0x80275A80
- **Status:** Matching, 6/6

## Attempts

- 2026-12-25: joined from 6 units (`fn_8015efa4` to `fn_8015f2f0`). No exception. The property table is in the source.
  - `#pragma interface` before the class, for the same reason as in `ScreenSlash`. Method table compared by hand: slots 2, 46, 49 and 91.
  - `Update` computes a second place and a red colour that nothing uses. Retail has these instructions: what is left of a debug line.
  - `light_manager.cpp` still has its own older form of the class.
- 2026-12-25 (later): the constructor is a template now and the `#pragma interface` is gone, as in `GameHUD`. So the build compares the method table with retail. 6/6.
