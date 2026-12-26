# Puggle

- **Source:** `src/game/Puggle.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D774C-0x801D80F0, 18 functions; `.rodata` 0x802852A4-0x802853F8
- **Status:** Matching, 18/18

## Attempts

- 2026-12-25: joined from `enemies_predator_path` (one unit, which had private structs) on the shared class of `creature_species.hpp`. No exception.
- 2026-12-26: trial in the form of `TikTok` with `-finline-functions`: 18/18, constants and `main.dol` identical, method table compared. Taken out again: the removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner; the method table is linked from our source.
