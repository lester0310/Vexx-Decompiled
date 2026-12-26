# InventoryCounters

- **Source:** `src/game/InventoryCounters.cpp`, with `inventory_counters.hpp`, `screen_sprite.hpp` and `text_params.hpp`. The file name is from the PS2 build.
- **Range:** 0x8015C578-0x8015D128, 20 functions; `.rodata` 0x802753C0-0x802754F8; `.bss` 0x8031D074-0x8031D07C
- **Status:** Matching, 20/20

## Attempts

- 2026-12-25: joined from 20 units (`fn_8015c578` to `fn_8015d0fc`, and `cheartcounter_valuetoshow`) on real classes. No exception. Four method tables are compared with retail.
  - `ValueToShow` is pure virtual in the base class: its slot has the handler of the library (`fn_80153F40`).
  - The place of the fragment counter is `0.12f + 0.08f` (one bit below `0.2f`). The three counters stand in steps of 0.08.
  - `Render`: the place of the number is a copy of the place of the picture, and `restY` (0) is a variable. With the literal: 3/132.
