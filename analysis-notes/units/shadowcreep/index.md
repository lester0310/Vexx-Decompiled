# ShadowCreep

- **Source:** `src/game/ShadowCreep.cpp`. The file name is from the PS2 build: static variables of the file carry it.
- **Range:** 0x801DA3E4-0x801DC484, 77 functions; `.rodata` 0x802856B4-0x80285980
- **Status:** Matching, 77/77

## Attempts

- 2026-12-25: joined from six units `enemies_rex_*` on the shared class of `creature_species.hpp`. No exception.
  - Three classes: `CBaseShadowWraith` (slot 212 is `HandleSuccessfulAttack`, pure), `CShadowWraith` and `CShadowCreep`. The old notes called them variants of the Rex.
  - `DoRecover` returns `EnterMode(...)`, as other creatures do. The old source used `ChangeMode` without a return value.
  - The constructor of the base class stands twice: expanded in both `Make` functions and as a separate copy (0x801DB47C), which is written by hand here.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method tables, the destructors and the inline functions; the spare copies of the constructors go to `.stripped`. The separate copy of the constructor of `CBaseShadowWraith`, which was written by hand, comes from the compiler now. The two squares of distances are constants of an unnamed namespace. All functions, `.text` and `.rodata` exact; the tables are compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. `AdvanceHideMode` measures the distance through `Position()`, which makes it a large function, as in retail. All functions and constants exact.
