# Snuffle

- **Source:** `src/game/Snuffle.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801E0944-0x801E10D0, 21 functions; `.rodata` 0x802860F8-0x802862D4
- **Status:** Matching, 21/21

## Attempts

- 2026-12-25: joined from `enemies_blower_push` and `enemies_blower_modes` on the shared class of `creature_species.hpp`. No exception.
  - Eight functions, the method table and the mode hierarchy have their PS2 names now, from the slots of the method table and the calls.
  - The scales of the properties (pi / 360 and 0.01) stand behind the constants of the functions, so they are defined at the end of the file.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. The two scales of the properties are plain `static const float`: the compiler writes them at the end by itself. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.
