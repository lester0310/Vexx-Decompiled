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
