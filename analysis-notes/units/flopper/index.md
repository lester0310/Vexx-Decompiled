# Flopper

- **Source:** `src/game/Flopper.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D0618-0x801D1B88, 51 functions; `.rodata` 0x80284630-0x80284884
- **Status:** Matching, 51/51

## Attempts

- 2026-12-25: joined from `enemies_flying_modes`, `enemies_jumper_attack` and `enemies_jumper_modes` and moved from private structs to the shared class of `creature_species.hpp`. No exception.
  - `CFlemblossom2::EnterDieMode`, which stood before it, belongs to `Flemblossom2` (now in `enemies_facing_modes`).
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.
