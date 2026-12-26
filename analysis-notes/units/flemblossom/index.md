# Flemblossom

- **Source:** `src/game/Flemblossom.cpp`. INFERRED: the file name, from the two classes.
- **Range:** 0x801CFB68-0x801D0618, 24 functions; `.rodata` 0x802844A0-0x80284630
- **Status:** Matching, 24/24

## Attempts

- 2026-12-25: joined from `enemies_facing_attack`, `enemies_straight_projectile`, `enemies_projectile_step`, `enemies_facing_modes` and the end of `enemies_projectile_throw` on the shared class of `creature_species.hpp`. No exception.
  - One file for two classes. The large functions of `CFlemblossom1` and `CFlemblossom2` stand first, then the small ones of both, and there is only one set of header strings (0x802844A0).
  - `CFlemblossom1::Update` is INFERRED from slot 2 of the method table; the PS2 build does not override it.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method tables, the destructors and the inline functions; the spare copies of the constructors go to `.stripped`. Only the copy of `CFlemblossom2` is removed; retail keeps the one of `CFlemblossom1`. All functions, `.text` and `.rodata` exact; the tables are compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. `Position()` in place of `m_position` in `CFlemblossom2::Update` makes it a large function, as in retail. All functions and constants exact.
