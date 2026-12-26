# HobbleTrod

- **Source:** `src/game/HobbleTrod.cpp`. The file name is from the PS2 build: static variables of the file carry it.
- **Range:** 0x801D4A14-0x801D59EC, 19 functions; `.rodata` 0x80284D28-0x80284E6C
- **Status:** Matching, 19/19

## Attempts

- 2026-12-25: joined from four units `enemies_clinger_*` and `enemies_chobbletrod` on the shared class of `creature_species.hpp`. No exception.
  - The actor in field 1400 is the lightning between it and the player (`CLightning::FindFirstInstance`).
  - It has its own mode table but no mode hierarchy: that function is not overridden.
  - The five squares of distances stay `extern`, as in `BlastBug`.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. The squares of distances are constants of an unnamed namespace, and the compiler makes the initializer. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: `-finline-functions` tried, not used: `CheckForBackToCliff` has 60 instructions and would need 73. Eight wordings gave no change.
