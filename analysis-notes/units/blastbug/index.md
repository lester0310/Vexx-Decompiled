# BlastBug

- **Source:** `src/game/BlastBug.cpp`. The file name is from the PS2 build: static variables of the file carry it.
- **Range:** 0x801C11B0-0x801C27F4, 27 functions; `.rodata` 0x80282E28-0x80282F7C
- **Status:** Matching, 27/27

## Attempts

- 2026-12-25: joined from six units `enemies_electricute_*` on the shared class of `creature_species.hpp`. No exception.
  - `CLinkedActorRef` and `CAngleBetween` were in `creature_bosses.hpp`; both are in `creature_species.hpp` now and serve the bosses too.
  - The list at offset 880 of the level holds the Blast Bugs (`CJinxedLevel::m_blastBugs`).
  - The five squares of distances stay `extern`: the file has only one `.bss` range, and a gap of four bytes at 0x8031EB80 has no known owner.
  - `HandleEndOfAnimationOverlay` is INFERRED from slot 149 of the method table; the PS2 build does not override it.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. The squares of distances are constants of an unnamed namespace, and the compiler makes the initializer. The last two (0x8031EB94, 0x8031EB98) are defined here now, so `.bss` ends at 0x8031EB9C. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.
