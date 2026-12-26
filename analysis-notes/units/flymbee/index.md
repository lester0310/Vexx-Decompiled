# Flymbee

- **Source:** `src/game/Flymbee.cpp`. The file name is from the PS2 build.
- **Range:** 0x801D1B88-0x801D3288, 41 functions; `.rodata` 0x80284884-0x80284A84
- **Status:** Matching, 41/41

## Attempts

- 2026-12-25: joined from `enemies_cflymbee_approach`, `enemies_carrier_flight` and `enemies_cflymbee_modes` and moved from private structs to the shared class of `creature_species.hpp`. No exception.
  - Two classes: `CFlymbee` and `CFlink`. The static initializer `fn_801D325C` is the last function (it was in `enemies_player_angle`).
  - `fn_801D2AB8` (returns 0) has no name yet.
