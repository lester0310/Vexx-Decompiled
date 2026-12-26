# ActorGrid

- **Source:** `src/game/ActorGrid.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x800D7084-0x800D90D4, 25 functions; `.rodata` 0x80267D28-0x80267F18
- **Status:** Matching, 25/25

## Attempts

- 2026-12-25: joined from `actor_grid_setup` and `actor_grid_traversal`. No exception.
  - The second piece uses the structs of the first now.
- 2026-12-26: the file owns more of its data: .rodata 0x80267CD0-0x80267F18 (was 0x80267D28-0x80267F18). `verify_unit.py` -> 25/25 functions, `main.dol` identical.
