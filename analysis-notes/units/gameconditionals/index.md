# GameConditionals

- **Source:** `src/game/GameConditionals.cpp`. INFERRED: the file name, from the code.
- **Range:** 0x8015FD14-0x801600E0, 3 functions; `.rodata` 0x80275CC8-0x80275E08
- **Status:** Matching, 3/3

## Attempts

- 2026-12-25: joined from `fn_8015fd14`, `fn_80160020` and `fn_80160078`. No exception.
  - The property table (0x80275D4C) gives the letters of the four fields: V, C, V1 and V2.
- 2026-12-26: on its real class, 3/3; the compiler writes its method table (`GameConditionals_table`, 0x802B3B38). The property table has its PS2 name.
  Correction: the two values are not the health and the hearts of the player. The code casts to `CCreature`, where 1140 is the stun count and 1144 the copy number.
