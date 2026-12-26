# Hulk

- **Source:** `src/game/Hulk.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D59EC-0x801D603C, 15 functions; `.rodata` 0x80284E6C-0x80284F80
- **Status:** Matching, 15/15

## Attempts

- 2026-12-25: joined from `enemies_brute_walk` and `enemies_chulk_modes` on the shared class of `creature_species.hpp`. No exception.
  - The constructor is a normal one. The mode table and the property table are empty. The three animations to evade are at the end of the constants.
- 2026-12-26: the destructor is ordinary C++ and the compiler makes the method table, which is linked from our source (a unit of its own, link order). No exception: retail keeps the constructor. All functions, `.text` and `.rodata` exact.
