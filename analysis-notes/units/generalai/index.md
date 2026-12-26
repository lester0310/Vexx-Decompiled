# GeneralAi

- **Source:** `src/game/GeneralAi.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801D3288-0x801D35AC, 6 functions; `.rodata` 0x80284A84-0x80284B28
- **Status:** Matching, 6/6

## Attempts

- 2026-12-25: joined from `enemies_player_angle` and the first three functions of `enemies_goobeast_head` on the shared class of `creature_species.hpp`. No exception.
  - `CAngleBetween::ComputeAngleBetween` and the functions of `CGeneralAi::CTarget`. `fn_801D3518` is `Set(CActor*)`; it keeps its address as its name because many files use it.
