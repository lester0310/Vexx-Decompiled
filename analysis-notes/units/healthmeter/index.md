# HealthMeter

- **Source:** `src/game/HealthMeter.cpp`, with `health_meter.hpp`, `screen_sprite.hpp` and `text_params.hpp`. The file name is from the PS2 build.
- **Range:** 0x8015AB70-0x8015C578, 15 functions; `.rodata` 0x80275180-0x802753C0; `.bss` 0x8031D06C-0x8031D074
- **Status:** Matching, 15/15

## Attempts

- 2026-12-25: joined from 15 units (`fn_8015ab70` to `fn_8015c54c`) on a real class. No exception. The method table (`lbl_802B2EA8`) is compared with retail.
  - The table shows that `fn_8015AF68` is `Update`, `fn_8015B634` is `Render` and `fn_8015C3AC` is the destructor.
  - `Update`: inline `Health()`, `MaximumHealth()` and `SetFlashStep()` replace the old nested `do { } while (0)` blocks. The shake needs a reference, but its second `Set` goes through the member.
  - `fn_8015BE34`: take the reference to the item first, then `++m_trailCount` as a statement of its own. The old empty loop is gone.
  - `fn_8015C108`: one `Color` that is set twice, and plain assignments to the parameters.
  - 0x80275220 (3.0) has no reader. It is a named constant in the source.
  - The marker reads the player at 2088 and 2096. `player.hpp` calls 2088 `m_drowningTimer`; what the marker counts is not proven.
