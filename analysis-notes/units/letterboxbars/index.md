# LetterBoxBars

- **Source:** `src/game/LetterBoxBars.cpp`, with `letter_box_bars.hpp` and `screen_sprite.hpp`. The file name is from the PS2 build.
- **Range:** 0x8015D128-0x8015D670, 9 functions; `.rodata` 0x802754F8-0x802755D8; `.bss` 0x8031D07C-0x8031D084
- **Status:** Matching, 9/9

## Attempts

- 2026-12-25: joined from 9 units (`fn_8015d128` to `fn_8015d644`) on a real class. No exception. The method table is compared with retail.
  - Constructor: a reference to `m_size` before the first call (two single floats: 24/79).
  - The small functions are `inline`, stand behind the static object, and `#pragma implementation` makes their separate copies.
