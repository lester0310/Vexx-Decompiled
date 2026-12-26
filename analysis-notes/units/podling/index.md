# Podling

- **Source:** `src/game/Podling.cpp`. The file name is from the PS2 build.
- **Range:** 0x801D7064-0x801D774C, 22 functions; `.rodata` 0x80285184-0x802852A4
- **Status:** Matching, 22/22

## Attempts

- 2026-12-25: joined from `enemies_predator_types` and `enemies_predator_path_start` on the shared class of `creature_species.hpp`. No exception.
  - The two lists of animation overlays (evade and flank) have one entry each and stand at the end of the constants.
- 2026-12-26: the destructor is ordinary C++ and the compiler makes the method table, which is linked from our source (a unit of its own, link order). No exception: retail keeps the constructor. All functions, `.text` and `.rodata` exact.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. `AdvanceApproachMode` uses `ModeAge(this)` and the place of the prey, which makes it a large function, as in retail. The compiler makes the initializer. All functions and constants exact.
