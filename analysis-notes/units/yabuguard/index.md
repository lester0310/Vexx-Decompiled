# YabuGuard

- **Source:** `src/game/YabuGuard.cpp`. The file name is from the PS2 build.
- **Range:** 0x801E3218-0x801E41A0, 41 functions; `.rodata` 0x80286638-0x80286804
- **Status:** Matching, 41/41

## Attempts

- 2026-12-25: joined from `enemies_flink_update`, `enemies_cyabuguard_attack` and `enemies_flink_modes` on the shared class of `creature_species.hpp`. No exception.
  - Both borders were wrong by one function. The static initializer `fn_801E31EC` belongs to `Ghost` (now in `enemies_cghost_modes`), and `fn_801E4174` belongs here (it was in `enemies_respawner_update`).
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method tables, the destructors and the inline functions; the spare copies of the constructors go to `.stripped`. The file has an ordinary constructor again and still owns its table. Its last four strings (0x80286804-0x8028689C) belong to a source file without code; they stand in `Attachment.cpp` now, as with the strings before `Flemblossom`. All functions, `.text` and `.rodata` exact.
- 2026-12-26: `-finline-functions` tried, not used: `EnterRecoverOrNextBestMode` has 88 instructions, and only 72 are allowed for a small one. The shorter wordings give other code (160 or 172 bytes, retail 168).
