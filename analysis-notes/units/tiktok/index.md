# TikTok

- **Source:** `src/game/TikTok.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801E10D0-0x801E17C4, 23 functions; `.rodata` 0x802862D4-0x802863F4
- **Status:** Matching, 23/23

## Attempts

- 2026-12-25: joined from `enemies_ctiktok_update`, `enemies_ctiktok_contact` and `enemies_ctiktok_modes` on the shared class of `creature_species.hpp`. No exception.
  - The last two units used private structs. They are methods of `CTikTok` now.
  - **Mistake of the original:** outside mode 18, `EnterApproachOrNextBestMode` calls itself through the method table (slot 103), without an end. The PS2 build does the same. A port should decide what to do there;
    the call of `CCreature::EnterApproachOrNextBestMode` was probably meant.
