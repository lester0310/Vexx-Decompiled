# water_warp

## Attempts

- 2026-12-26: on the real class `CWaterWarpFullscreenEffectPS2`, from the base classes in `fullscreen_effect_classes.hpp`. 8/8, `.rodata` identical, and the file makes its method table.
- 2026-12-26: The file owns its early variables (0x802A7E38). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 8 of 8 functions exact.
