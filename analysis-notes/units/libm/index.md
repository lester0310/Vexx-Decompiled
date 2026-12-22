---
unit: game/libm_*
symbol: fn_8003C6E0 (0x8003C6E0-0x8003E2D0)
status: matched
score: 17/17 functions
updated: 2026-12-22
levers: [library-compiler]
---

# SN libm units

One page for all `libm_*` units: newlib 1.8.2's fdlibm, built with the library compiler and `cflags_libm`. `libm.h` maps the
library names to the project's symbols.

## Attempts

- 2026-12-22: all 15 functions exact, constants included. `fn_8003C6E0` is `fmod` (not `sqrt`), `fn_8003CA6C` `log10`,
  `fn_8003CE60` `log`. `libm_sinf` is data only: four bytes that a dropped `sinf` left behind (an inference). Earlier
  attempts with 3.9.3 are in [platform_game_main_loop_suite](../platform_game_main_loop_suite/index.md).
- 2026-12-22: `libm_powf` (`fn_80153704`, `__ieee754_powf`) and `libm_sqrtf` (`fn_80153E34`, `__ieee754_sqrtf`) exact with the same compiler and flags, constants included. They follow `crt_malloc` in the image.
