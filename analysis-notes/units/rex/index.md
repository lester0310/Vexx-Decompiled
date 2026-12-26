# Rex

- **Source:** `src/game/Rex.cpp`. The file name is from the PS2 build: static variables of the file carry it.
- **Range:** 0x801D80F0-0x801DA3E4, 42 functions; `.rodata` 0x802853F8-0x802856B4
- **Status:** Matching, 42/42

## Attempts

- 2026-12-25: joined from `enemies_predator_create`, `enemies_predator_update`, `enemies_predator_modes`, `enemies_predator_path_choice`, `enemies_watcher_update` and the first two functions of `enemies_rex_jump` on the shared class of `creature_species.hpp`. No exception.
  - The border was wrong by two functions: `AdvanceStunnedMode` and the static initializer `fn_801DA3B8` end this file.
  - `CRex` derives from `CBossCreature` (1408 bytes): its constructor and destructor call those of the boss class.
  - The nine texts that `HandleHey` compares are messages of the level ("Approach: Entered", "getplayer", ...). They are pointers in `.data`.
  - INFERRED from the slots 99 and 115 of the method table: `BounceAndDamagePlayerOnCollision` and `EnterModeAfterCollisionWithPlayer`.
  - The navigation graph still uses plain structs: `nav_types.hpp` does not go together with `actor.hpp` yet.
- 2026-12-26: the destructor is ordinary C++ and the compiler makes the method table, which is linked from our source (a unit of its own, link order). No exception: retail keeps the constructor. `OwnNode` and `PlayerNode` are functions of the file: as inline methods they leave copies next to the table. All functions, `.text` and `.rodata` exact.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. The compiler makes the initializer. All functions and constants exact.
