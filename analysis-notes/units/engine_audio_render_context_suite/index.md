---
unit: engine_audio_render_context_suite
status: near-match
updated: 2026-12-24
---

# engine_audio_render_context_suite

0x80246370-0x8024F6EC.

## Attempts

- 2026-12-24: 22 to about 230 of 294 (instructions compared one by one). Most of the unit is separate copies of the members of `x_std::vector` and `x_std::list`
  for elements of different sizes, and accessors of drawing objects. `src/game/x_vector.hpp` gives the vector members directly. Element types and the
  objects behind the accessors are only known by size, offset and kind. Open: `fn_8024CB50` (registers), the copies with reallocation, and the longer functions.
