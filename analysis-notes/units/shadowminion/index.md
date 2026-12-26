# ShadowMinion

- **Source:** `src/game/ShadowMinion.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801DC484-0x801DD5FC, 54 functions; `.rodata` 0x80285980-0x80285BAC
- **Status:** Matching, 54/54

## Attempts

- 2026-12-25: joined from `enemies_minion_update`, `enemies_minion_attack` and `enemies_minion_modes` on the shared class of `creature_species.hpp`. No exception.
  - The static initializer `fn_801DC458` belongs to `ShadowCreep` (now in `enemies_rex_hidden`).
  - The kind of the weapon is the first counter of the actor (`AddCounters(1)` in `Begin`).
  - The text "Minion did not have weapon" stands before the property table, long before the function that uses it. An earlier use was probably compiled away; here it is a constant of its own.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: `-finline-functions` tried, not used: `Begin` has 49 instructions before optimization and would need 73 to stand with the large functions, as in retail (`DoAttack` can be solved with an index helper in `WeaponKind`).
