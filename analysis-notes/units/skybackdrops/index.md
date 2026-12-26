# SkyBackdrops

- **Source:** `src/game/SkyBackdrops.cpp`
- **Range:** 0x801AA3C0-0x801AA6D8, 13 functions
- **Status:** Matching, 13/13

## Attempts

- 2026-12-26: joined from 13 units. The table of actor types proves the class names: `AsteroidBelt`, `CentralIsland`, `Clouds`, `Meteor`, `OuterIsland`. The files stand between two others with their own blocks of strings, and have no constants, so it is likely, not proven, that this is one file. `CBackdrop` is in `backdrop_class.hpp` now, shared with `Sun.cpp`. No raw offsets are left.
