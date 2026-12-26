# Referee

- **Source:** `src/game/Referee.cpp`, with the class in `src/game/minigame_referee.hpp`. The file name is from the PS2 build (static variables).
- **Range:** 0x8019CDCC-0x8019EF88, 45 functions; `.rodata` 0x8027D6B8-0x8027D948; `.data` 0x802A7B40-0x802A7B68
- **Status:** Matching, 45/45

## Attempts

- 2026-12-25: joined from 45 units (`fn_8019cdcc` to `fn_8019ef5c`) on real classes. No exception.
  - The list ended at 0x8019EEE0. The nine small functions after it are methods of the three states and the static initializer.
  - The build compares four method tables with retail: the referee (0x802B68B8) and its states (0x802B6828, 0x802B6858, 0x802B6888). INFERRED: the names of the states.
  - The old pieces had `volatile` copies of a byte at offset 745 of a new opponent. The opponents are policy classes: a constructor with
    `m_behavior(), m_policy(policy)` in its list copies the empty policy as one byte. Without `m_behavior()` in the list the byte goes through r0 and not r9.
  - `goto` in `DetermineAttackResult` and three `do { } while (0)` in `Update` are gone too.
  - Property names: KnockupStrong, KnockupWeak, UppercutKnockAway and Punch3KnockAway (648-660).
  - Retail bug, kept: for the third punch, `KnockPlayerBack` scales x twice and z not at all.
- 2026-12-26: the three stand-in classes of the macro `TAKE_AWAY_CONTROL` are the real template of `take_away_control_ai.hpp` now; 45/45.
