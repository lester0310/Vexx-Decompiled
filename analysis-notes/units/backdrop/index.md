# backdrop

## Attempts

- 2026-12-26: on the real class (`backdrop_actor.hpp`), 6/6. The file now has only the two zeros of its own, so it owns the first one too (0x80289CCC, a stand-in name before) and its method table (0x802D2448).
- 2026-12-26: owns `.rodata` from 0x80289C34: also four texts of the shared headers, which nothing reads. `main.dol` OK.
