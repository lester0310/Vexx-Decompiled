# Whisper

- **Source:** `src/game/Whisper.cpp`. The file name is from the PS2 build: static variables of the file carry it.
- **Range:** 0x801E17C4-0x801E3218, 53 functions; `.rodata` 0x802863F4-0x80286638
- **Status:** Matching, 53/53

## Attempts

- 2026-12-25: joined from `enemies_cghost_reappear`, `enemies_cghost_fade_away`, `enemies_lunge_target`, `enemies_lunger_modes` and `enemies_cghost_modes` on the shared class of `creature_species.hpp`. No exception.
  - Three classes: `CGhost`, and `CWhisper` and `CSnicker`, which derive from it. `CGhost` adds the slots 212 to 214 (enter, advance and exit of the mode FadeAway).
  - All 53 functions were exact in the first compile. `CSnicker::ExitFadeAwayMode` and `CWhisper::Update` got their PS2 names from the method tables.
  - The word at 0x802A7E0C is padding: every `.data` range of the project starts at a multiple of 8, ours is only aligned to 4, so the four pointers landed 4 bytes early. No function score shows this, only
    the check of `main.dol`. A symbol for the padding does not help (dtk takes four zero bytes for alignment); `aligned(8)` on the first pointer does.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. A named constant in `CWhisper::EnterAttackMode` makes it a large function (72 instructions are the limit). The compiler makes the initializer. All functions and constants exact.
- 2026-12-26: trial in the form of `TikTok` with `-finline-functions`: 53/53, constants and `main.dol` identical, method tables compared. Taken out again: the removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner; the method tables are linked from our source.
