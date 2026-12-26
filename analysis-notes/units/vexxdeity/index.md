# VexxDeity

- **Source:** `src/game/VexxDeity.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x80159BE0-0x80159E28, 4 functions; `.rodata` 0x80274F1C-0x80274FD8
- **Status:** Matching, 4/4

## Attempts

- 2026-12-25: joined from `hud_string_draw`, `hud_fade_alpha`, `hud_screen_bounds` and `astani_font_metrics`. No exception.
  - The list had two functions. `fn_80159BE0` (HandleCause) uses the strings behind the same header strings. `fn_80159BB4` before it is the static initializer that ends the allocator file.
  - The colour takes -1 and not 255 as the opaque value: retail has `li -1`, which a field write of 255 does not give.
- 2026-12-26: on a real class derived from the shared `CActor` (own header); the compiler writes the method table, linked as `VexxDeity_table`. `verify_unit.py` → 4/4, main.dol identical.
