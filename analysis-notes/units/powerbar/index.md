# PowerBar

- **Source:** `src/game/PowerBar.cpp`, with `power_bar.hpp` and `screen_sprite.hpp`. The file name is from the PS2 build.
- **Range:** 0x8015DDF8-0x8015EE80, 10 functions; `.rodata` 0x80275720-0x802758A8; `.bss` 0x8031D084-0x8031D08C
- **Status:** Matching, 10/10

## Attempts

- 2026-12-25: joined from 10 units (`fn_8015ddf8` to `fn_8015ee54`) on a real class. No exception. The method table is compared with retail.
  - Constructor: `ResetPulses` as an inline function (the 0 is loaded late), and `vector2::Set` for the two places. Single assignments give 89/119.
  - 0x80275888 (0 and 0.01) has no reader. INFERRED: they belong to the separate copy of `ResetPulses`, which the original linker removed. They are named data in the source; no stand-in code.
  - The timer at 120 hides the bars while it is above 0 (0x8015EE2C sets it).
