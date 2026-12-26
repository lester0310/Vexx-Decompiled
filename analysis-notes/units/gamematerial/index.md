# GameMaterial

- **Source:** `src/game/GameMaterial.cpp`. The file name is from the PS2 build.
- **Range:** 0x80163EFC-0x80163FAC, 2 functions; `.rodata` 0x80276BB0-0x80276C80
- **Status:** Matching, 2/2

## Attempts

- 2026-12-25: joined from `fn_80163efc` and `fn_80163f44`. No exception.
  - A real class with a base class, and `m_noise` set by an inline function, gives the constructor. With the assignment in the constructor itself the constant loads before the method table is set (13/18).
    The spare 0.0 at 0x80276C74 is the constant of the separate copy of that function.
- 2026-12-26: joined from 4 units: the static initializer (0x80163ED4), the class and the last function (0x80164024). The class functions are inline functions after the initializer. No raw offsets are left.
- 2026-12-26: The compiler writes the method table of CGameMaterial; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 5 of 5 functions exact.
