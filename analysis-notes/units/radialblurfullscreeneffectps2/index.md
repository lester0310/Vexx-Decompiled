# RadialBlurFullscreenEffectPS2

- **Source:** `src/game/RadialBlurFullscreenEffectPS2.cpp`. INFERRED: the file name, from the class of the PS2 build; the GameCube file may have had another ending.
- **Range:** 0x801F259C-0x801F3208, 8 functions; `.rodata` 0x80287D98-0x80287EA8
- **Status:** Matching, 8/8

## Attempts

- 2026-12-25: joined from `radial_blur_draw` and `radial_blur`. No exception. The code is unchanged and still uses the plain structs of `minigame_decls.hpp`.
  - The texts "created" and "destroyed" stand before the constants of the drawing functions. The constructor and the destructor were probably inline functions of the class.
- 2026-12-26: on the real class `CRadialBlurFullscreenEffectPS2`, from the base classes in `fullscreen_effect_classes.hpp`. 8/8, `.rodata` identical, and the file makes its method table.
