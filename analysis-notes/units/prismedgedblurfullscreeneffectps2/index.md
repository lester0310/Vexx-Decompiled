# PrismEdgedBlurFullscreenEffectPS2

- **Source:** `src/game/PrismEdgedBlurFullscreenEffectPS2.cpp`. INFERRED: the file name, from the class of the PS2 build; the GameCube file may have had another ending.
- **Range:** 0x801F1A6C-0x801F259C, 8 functions; `.rodata` 0x80287C78-0x80287D98
- **Status:** Matching, 8/8

## Attempts

- 2026-12-25: joined from `prism_blur_draw` and `prism_blur`. No exception. The code is unchanged and still uses the plain structs of `minigame_decls.hpp`.
  - The texts "created" and "destroyed" stand before the constants of the drawing functions. The constructor and the destructor were probably inline functions of the class.
- 2026-12-26: on the real class `CPrismEdgedBlurFullscreenEffectPS2`, from the base classes in `fullscreen_effect_classes.hpp`. 8/8, `.rodata` identical, and the file makes its method table.
- 2026-12-26: The file owns its early variables (0x802A7E30, 0x802A7E34). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 8 of 8 functions exact.
