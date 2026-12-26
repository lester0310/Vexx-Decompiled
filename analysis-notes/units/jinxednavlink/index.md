# JinxedNavLink

- **Source:** `src/game/JinxedNavLink.cpp`
- **Range:** 0x80164050-0x80164074, 2 functions; .rodata 0x80276C80-0x80276D28
- **Status:** Matching, 2/2

## Attempts

- 2026-12-26: joined from `fn_80164050` and `fn_80164058`. `JinxedGame.cpp` makes the class, and its method table (0x802B3EC0) has both functions. No raw offsets are left.
- 2026-12-26: The compiler writes the method table of CGameNavLink; the table unit owns the bytes and symfix compares them with retail. The class had another name here. `verify_unit.py --all`: 2 of 2 functions exact.
