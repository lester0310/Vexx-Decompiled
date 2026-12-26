# Sumo

- **Source:** `src/game/Sumo.cpp`; the original file name, from the PS2 build. Classes in `src/game/creature_bosses.hpp`.
- **Range:** 0x801B0C6C-0x801B5D88, 181 functions; `.rodata` 0x8028164C-0x80281F48 (2,300 bytes), `.data` 0x802A7BD8-0x802A7C38, `.bss` 0x8031EADC-0x8031EAF4
- **Status:** Matching, 181/181, without an exception
- **Older notes:** [`bosses_csumo`](../bosses_csumo/index.md)

## Attempts

- 2026-12-25: joined from 181 units (`fn_801b0c6c` to `fn_801b5d5c`, `bosses_csumo*`) by writing the file again on the shared creature classes.
  The first form gave 163 of 181, the final one 181 of 181 and every constant, text and table. The tricks of the old units (`volatile`, `goto` into a loop, `do { } while (0)`) are gone.
  - Classes: `CSumo1` and `CSumo2` come from `CSumo`, which comes from `CBossCreature`. `CSumo` adds the slots 212 to 220 of the method table.
  - The two startup functions (`fn_801B5D30`, `fn_801B5D5C`) belong to the file. `fn_801B3204` was made by the compiler, for `CSumo1::m_pSumo` and a static variable of a header; it stays written by hand.
  - The loop of `CSumo1::Begin` is a normal `for` when the actor is read through `operator*` of the iterator. See the playbook.
  - Three constants (-2, 0.525, 0.75) come before those of an inline function that stands earlier in the code: named `const float` at the start of the block.
  - `.data` starts at a multiple of 8 in retail, so its first pointer has `aligned(8)`, as in `Whisper` and `GooBeast`. The section then ends at 0x802A7C38, not 0x802A7C34; with the shorter end everything after it moves by 4.
  - Constants of four functions whose separate copies the original linker removed stay as data: `lbl_80281E84` (`PlayerIsBehind`), `lbl_80281EA8` (`DoDashAttack`), `lbl_80281EE8` and `lbl_80281F28` (the constructors).
  - `rejected.tsv` had `BouncePlayer__Q26Bosses6CSumo1Fv` for 0x801B4AB0. That was wrong: slot 220 of the method table proves the name. `BouncePlayer` at 0x801B5720 is of `CSumo2`, not of `CSumo`.
  - `SUMO_SCORE` is the name in the PS2 build for the text "RoundStarted".
  - What the file does: the sumo must be pushed out of the ring. Only a hit from behind moves it; a hit from the front makes it bounce the player away. With each round that the player wins it moves, turns and dashes faster.
    `CSumo1` pulls the player near, picks them up, punches and throws them, and has won after three rounds. `CSumo2` throws three to five rocks in a row (one more than `m_rockCount`) and has won after one round. The rounds are counted in the file `Game.hst`.
- 2026-12-25: the last constant (0x80281F48, degrees to radians) moved to `Yabu`. The bias of the integer conversions needs 8 bytes of alignment, and in `Yabu` that fits only when the file starts there. Still 181/181.
- 2026-12-26: not converted to the form of `TikTok`: the copies of `PlayerIsBehind` and `DoDashAttack` were removed too, and the constant of the second (0x80281EA8) stands between constants of the compiler. The approval of 2026-12-26 covers constructors only.
- 2026-12-26: trial with `-finline-functions`: 181/181, constants and `main.dol` identical. Taken out again: the removed copies of `PlayerIsBehind` and `DoDashAttack` need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner: `-finline-functions`, 181/181, and the three method tables are linked from our source. `.rodata` ends at 0x80281F4C and `.bss` at 0x8031EB08.
- 2026-12-26: the file owns more of its data: .rodata 0x8028164C-0x80281F50 (was 0x8028164C-0x80281F4C). `verify_unit.py` -> 181/181 functions, `main.dol` identical.
