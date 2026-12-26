# Krunk

- **Source:** `src/game/Krunk.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D603C-0x801D6DD8, 22 functions; `.rodata` 0x80284F80-0x802850A8
- **Status:** Matching, 22/22

## Attempts

- 2026-12-25: joined from `enemies_brute_update`, `enemies_brute_charge` and `enemies_brute_modes` on the shared class of `creature_species.hpp`. No exception.
  - The border was wrong by one function: the static initializer `fn_801D6DAC` is the last function of `Krunk`. It was in `enemies_brute_follow` (Moddax).
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. The compiler makes the initializer. All functions and constants exact.
- 2026-12-26: trial in the form of `TikTok` with `-finline-functions`: 22/22, constants and `main.dol` identical, method table compared. Taken out again: the removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner; the method table is linked from our source.
