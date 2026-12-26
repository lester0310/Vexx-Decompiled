# PostEffectLinkEvents

- **Source:** `src/game/PostEffectLinkEvents.cpp`. INFERRED: the file name, from the classes.
- **Range:** 0x8005A3BC-0x8005B6F0, 43 functions; `.rodata` 0x8025C3E8-0x8025C6C8; method tables 0x802A84F8-0x802A8798 (`PostEffectLinkEvents_table`)
- **Status:** Matching, 43/43

## Attempts

- 2026-12-26: **on real classes, 43/43, no exception.** The base class and six effects are in `post_effect_link_events.hpp`; the compiler writes their seven method tables.
  - `__vt__30CRadialBlurPostEffectLinkEvent` was two tables of 96 bytes. The second one (0x802A8738) is `__vt__30CFullScreenPostEffectLinkEvent`, a name of the PS2 build.
  - The text "Fred" comes before the property table of `CGaussianFilterPostEffectLinkEvent`, so its `EffectClassName` stands before the table in the source.
  - The constants at 0x8025C6A8 belong to `color_to_rgb` (`fn_8022b8e0`), a shared inline function. This file keeps them under their labels.
  - `CGaussianFilterPostEffectLinkEvent::Start` is empty in retail: the event exists ("PostGF"), but it does nothing.

## Blockers

- None.
