# GameHUD

- **Source:** `src/game/GameHUD.cpp`, with `game_hud.hpp` (`CGameHUD`, `CHudProxy`) and `hud.hpp` (`CHUD` on the real `CActor`). The file name is from the PS2 build.
- **Range:** 0x8015A148-0x8015AB70, 19 functions; `.rodata` 0x802750BC-0x80275180; `.bss` 0x8031D064-0x8031D06C
- **Status:** Matching, 19/19

## Attempts

- 2026-12-25: joined from 19 units (`astani_glyph_texture`, `hud_meter_fill`, `hud_meter_ticks`, `hud_timer_digits`, `hud_icon_render`, `cgamehud_*`, `fn_8015a668` to `fn_8015ab44`; the first
  five names were wrong). No exception. Two method tables are compared with retail.
  - `Make` of `CHudProxy` expands the constructor, and retail has no separate copy of it. The constructor is a **template**, so GCC does not write a copy next to the method table.
  - The dynamic cast needs a local pointer to the type of the target (`cmpw r0,r3`), and `TurnOn` a variable for its result inside the loop (61/86 without).
