# Moddax

- **Source:** `src/game/Moddax.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D6DD8-0x801D7064, 9 functions; `.rodata` 0x802850A8-0x80285184
- **Status:** Matching, 9/9

## Attempts

- 2026-12-25: joined from `enemies_brute_follow` and the first four functions of `enemies_predator_types` on the shared class of `creature_species.hpp`. No exception.
  - Eight functions, the method table and the other tables got their PS2 names from the slots of the method table.
- 2026-12-26: trial in the form of `TikTok` with `-finline-functions`: 9/9, constants and `main.dol` identical, method table compared. Taken out again: the removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner; the method table is linked from our source.
