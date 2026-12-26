# SkyColorSphere

- **Source:** `src/game/SkyColorSphere.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801AA6D8-0x801AAA58, 5 functions; `.rodata` 0x80280A38-0x80280B50
- **Status:** Matching, 5/5

## Attempts

- 2026-12-25: joined from `cskycolorsphere_setup`, `fn_801aa780`, `fn_801aa9a8`, `fn_801aa9f0` and `fn_801aaa34`. No exception.
  - The list had only `Update`. Raw offsets are fields now: the game clock, the materials and the stages. `Setup` calls `CMaterialManager::OverrideShaderOnSkybox` (slot 8).
- 2026-12-26: the class is real (`sky_color_sphere.hpp`, on `CBackdrop`) and the compiler writes the method table: 0x802B92C8, 800 bytes, linked from `SkyColorSphere_table`. All functions exact. The destructor stands in the block of shared destructors, so the class only declares it.
