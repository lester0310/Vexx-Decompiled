# Shark

- **Source:** `src/game/Shark.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801DD5FC-0x801DE720, 17 functions; `.rodata` 0x80285BAC-0x80285CF8
- **Status:** Matching, 17/17

## Attempts

- 2026-12-25: joined from `enemies_looker_create`, `enemies_looker_head` and `enemies_looker_modes` on the shared class of `creature_species.hpp`. No exception.
  - `HeadTrackCallBack` is close to the one of `Sliph`, with two angles.
  - `CCreature::PitchTowardsTarget` returns a value; the shared class had `void`.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.
