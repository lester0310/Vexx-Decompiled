# PlayerAttack

- **Source:** `src/game/PlayerAttack.cpp`, with `player_attack.hpp` (`CPlayerAttack`), `recent_player_attacks.hpp` (`CRecentPlayerAttacks`, `CVexxFireBallMode`) and `attack_lists.hpp`,
  on the real `CPlayerObject`, `CCreature` and `CActor`. The file name is from the PS2 build.
- **Range:** 0x80164168-0x80167640, 28 functions; `.rodata` 0x80276DC8-0x80277078
- **Status:** Matching, 28/28

## Attempts

- 2026-12-25: joined from 28 units (`fn_80164168` to `fn_80167614`, `crecentplayerattacks_*`, `cvexxfireballmode_isactive`). No exception. The property table is in the source.
  - The static initializer is written out (`fn_80166F18`), as in `BlastBug`: 0x80277060 (0.0) stands between the constants of two small functions and has no reader. Only a source where the
    small functions are normal functions can have a named constant there. 0x80276FF0 (0.0) has no reader either. INFERRED: both belong to functions that the original linker removed.
  - `BuildBoundingBox`: the plain loop is exact (two local vectors). With an inline helper for the body: 17/83.
  - `BounceVictimBack` and `Update` of the fire balls: a constant that is a `const float` local before a call is loaded late (`perHit`, `powerPerSecond`). With the literal: 448/459 and 80/88.
  - `LaunchFireBall`: `CLevel::SpawnActor` returns an `int`. With `void`, `li r5,0` stands behind the other argument. `level.hpp` has the right type now.
  - `EvaluateTarget`: a copy of the actor for `find`; `FindLastObstacleCheck`: a reverse iterator object.
  - `CPlayerAttack` left `player.hpp` for a header of its own; `creature_class.hpp` uses it instead of its own short form. `SetMethodTable` is in `method_table.hpp`.
  - INFERRED: the names of the members from the letters of the properties ("pbb": player bounce back).
- 2026-12-25 (later): merged with the join of `PlayerObject`, which has both classes as members. 28/28 and `PlayerObject` unchanged.
