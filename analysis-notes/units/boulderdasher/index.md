# BoulderDasher

- **Source:** `src/game/BoulderDasher.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801C27F4-0x801C3410, 42 functions; `.rodata` 0x80282F7C-0x80283108
- **Status:** Matching, 42/42

## Attempts

- 2026-12-25: joined from `enemies_leaper_modes`, `enemies_leaper_update` and `enemies_creature_attack_time` and moved from private structs to the shared class of `creature_species.hpp`. No exception.
  - `fn_801C27C8`, the static initializer before it, belongs to `BlastBug` (now in `enemies_electricute_modes`).
  - The last four bytes of `.rodata` are 0. No code reads them; they may be padding of the next file.
- 2026-12-26: trial in the form of `TikTok` with `-finline-functions`: 42/42, constants and `main.dol` identical, method table compared. Taken out again: the removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner; the method table is linked from our source.
- 2026-12-26: the file owns more of its data: .rodata 0x80282F7C-0x80283108 (was 0x80282F7C-0x80283104). `verify_unit.py` -> 42/42 functions, `main.dol` identical.
