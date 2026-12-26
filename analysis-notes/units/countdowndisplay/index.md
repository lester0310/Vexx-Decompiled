# CountdownDisplay

- **Source:** `src/game/CountdownDisplay.cpp`, with `countdown.hpp`, `countdown_parts.hpp` and `owned_string.hpp`, on the real `CActor` and `CScreenSprite`. INFERRED: the file name, from the class.
- **Range:** 0x801E6E58-0x801E86D4, 19 functions; `.rodata` 0x80287298-0x802874B8
- **Status:** Matching, 19/19

## Attempts

- 2026-12-25: joined from 6 units (`countdown_slide_update`, `countdown_display_create`, `countdown_display`, `_end`, `_render`, `wall_climber_collision`). The method table is compared with retail.
  - **Exception carried over, not new:** the unread value in case 0 of the slide (`AGENTS.md`, 2026-12-24). Tried again without it: a helper `Enter(state, time, part)` gives the right order of the
    constants, but 49/54; 18 orders of its parameters and stores, and three other forms, are not better.
  - 0x80287484 (nine numbers) has no reader: they fit the separate copies of the inline functions of the slide, which the original linker removed.
  - The format, the slide and the string have constructors, so their members are set before the name (constructor 200/264 without).
  - `CWallClimber::SetCollision` (0x801E86D4) moved to `wall_climber`: it is a function of that class, and the first one of its file.
  - `screen_sprite.hpp`: the member at 40 is `m_isVisible` (`CScreenSprite::Render` draws only when it is set).
- 2026-12-26: The file owns its early variables (0x802A7E28). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 19 of 19 functions exact.
