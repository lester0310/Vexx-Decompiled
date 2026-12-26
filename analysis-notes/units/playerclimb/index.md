# PlayerClimb

- **Source:** `src/game/PlayerClimb.cpp`, with `player_climb.hpp` (`CPlayerClimb`) and the types of `enemies_mascot.hpp`. The file name is from the PS2 build.
- **Range:** 0x801EB9D8-0x801EF838, 28 functions; `.rodata` 0x802876FC-0x80287928
- **Status:** Matching, 28/28

## Attempts

- 2026-12-25: joined from 5 units (`player_climb_drift`, `_hands`, `_bar_input`, `_update` and `player_climb`). No exception. The functions are methods of the class now.
  - The player is still the local form `ClimbingPlayer` of `enemies_mascot.hpp`, not the `CPlayerObject` of `player.hpp`.
  - **Open:** `ClimbingArmIKResolve` is still a free function with one byte view, `(char*)self->m_hands + offset`, as before the join. `lint_fakes.py` does not see it, because its rule
    knows `(char*)name + n` but not `(char*)object->name + n`. As a method the rule fires. About 20 typed forms tried; the best are 1496/1499 (`Vec3& last = m_hands[hand]` before the call) and
    **exact** with an unused `const Vec3& before = m_hands[hand];` before the call. That would be a new exception (a value that nothing reads) and needs approval.
  - 0x802877C8 (-0.05 and 0.05) has no reader. INFERRED: of code that left nothing else behind.
