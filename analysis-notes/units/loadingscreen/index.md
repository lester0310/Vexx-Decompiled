# LoadingScreen

- **Source:** `src/game/LoadingScreen.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x8015D670-0x8015DDF8, 4 functions; `.rodata` 0x802755D8-0x80275720
- **Status:** Matching, 4/4

## Attempts

- 2026-12-25: joined from `fn_8015d670`, `fn_8015d888`, `fn_8015dd20` and `fn_8015ddc8`. No exception.
  - One class for the four pieces, with real virtual calls for the sprites.
- 2026-12-26: the class is real (`loading_screen.hpp`, on `CHUD`) and the compiler writes the method table: 0x802B30B8, 792 bytes, linked from `LoadingScreen_table`. 4/4 exact. Corrected: `m_flags` of the sprites is `m_index`, `SetTexture` is `Load`, `SetSize` is `SetScale`.
