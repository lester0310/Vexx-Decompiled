# MotionBlurFullscreenEffectPS2

- **Source:** `src/game/MotionBlurFullscreenEffectPS2.cpp`. INFERRED: the file name, from the class of the PS2 build; the GameCube file may have had another ending.
- **Range:** 0x801F10D4-0x801F1A6C, 9 functions; `.rodata` 0x80287B88-0x80287C78
- **Status:** Matching, 9/9

## Attempts

- 2026-12-25: joined from `motion_blur_draw` and `motion_blur`. No exception. The code is unchanged and still uses the plain structs of `minigame_decls.hpp`.
  - The texts "created" and "destroyed" stand before the constants of the drawing functions. The constructor and the destructor were probably inline functions of the class.
- 2026-12-26: on the real class `CMotionBlurFullscreenEffectPS2`, from the base classes in `fullscreen_effect_classes.hpp`. 9/9, `.rodata` identical, and the file makes its method table.
