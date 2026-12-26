# PlayerParms

- **Source:** `src/game/PlayerParms.cpp`, `CPlayerParameters` in `src/game/player_parms.hpp`. The file name is from the PS2 build.
- **Range:** 0x80199674-0x8019A1C0, 23 functions; `.rodata` 0x8027D010-0x8027D340; `.bss` 0x8031E39C-0x8031E740
- **Status:** Matching, 23/23

## Attempts

- 2026-12-26: joined from 23 units. 21 of them were the constructors of the groups of settings in `CPlayerParameters`; the other two are what the compiler makes for the global objects of the file. The names of
  the settings are those of the property table (0x8027B5E0), and the default values fit them (speeds 1.5, 3, 4.5 and 6; the angle to the wall 15 degrees). `CPlayerParameters` has the groups as members. With
  base classes the compiler does not make a constant address of a setting, and the table of the modes in `PlayerObject.cpp` (0x8018F87C) is not exact.
- The 41 constants at 0x8027D0D8 belong to a copy of the full constructor that the linker removed; retail has the function at 0x80251558, with constants of its own. They stand in the order of the groups.
- `fFuryMaxPunches` is written as a whole number (12) and read as one, although its property has the kind of a fraction (13): a mistake of the original. A level file that sets it would give a huge number.
