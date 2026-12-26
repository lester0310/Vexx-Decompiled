# StarField

- **Source:** `src/game/StarField.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801AAA58-0x801AAB50, 4 functions; `.rodata` 0x80280B50-0x80280BE8
- **Status:** Matching, 4/4

## Attempts

- 2026-12-25: joined from `fn_801aaa58`, `fn_801aaaa0`, `fn_801aaae4` and `fn_801aab2c`. No exception.
  - The list had two functions. The unused header strings between `SkyColorSphere` and `Sun` prove a file of its own; the factory and the setting belong to the class.
- 2026-12-26: the class is real (`star_field.hpp`, on `CBackdrop`) and the compiler writes the method table: 0x802B95E8, 800 bytes, linked from `StarField_table`. 4/4 exact.
