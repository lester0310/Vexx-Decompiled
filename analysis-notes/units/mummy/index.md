# Mummy

- **Source:** `src/game/Mummy.cpp`; the original file name, from the PS2 build. Classes in `src/game/creature_bosses.hpp`.
- **Range:** 0x801AE064-0x801B0C6C, 84 functions; `.rodata` 0x80281198-0x8028164C (1,204 bytes), `.data` 0x802A7BB0-0x802A7BD4, `.bss` 0x8031EAC4-0x8031EAD4
- **Status:** Matching, 84/84, without an exception

## Attempts

- 2026-12-25: joined from 84 units (`fn_801ae064` to `fn_801b0c40`, `bosses_cmummyball`, `bosses_cmummyball_801b07e0`) by writing the file again on the shared creature classes.
  The first form gave 67 of 84, the final one 84 of 84 and every constant, text and table.
  - Classes: `CMummy` and `CMummyBall` both come from `CBaseMummy`, which comes from `CBossCreature`. The overrides are the slots in which the three retail method tables differ.
  - `CBaseMummy::Update`, `HandleHey` and `Setup` exist as functions and also expanded in the derived classes, so they were inline in the original. Here the bodies are inline functions
    (`UpdateInArena`, `NoticePlayer`, `SetupBase`, names INFERRED), because the compiler would put a separate copy of an inline method in another place.
  - A text used in an inline function goes to `.rodata` where that function is **defined**, not where it is used. This places "ArenaBounds" and "MummyBall".
  - A comparison with a constant after a call (`f() < -5.0f`) needs `const float margin = -5.0f;` at the start of the block. See the playbook.
  - `fn_801B01D0` is slot 59, `CMummy::HandleDamage` (INFERRED: the PS2 list does not have it).
  - Constants of the separate copies of the two constructors, which the original linker removed, stay as data (`lbl_802815D4`, `lbl_80281610`), as in the other creature files. `lbl_8028163C` belongs to an unknown removed function.
  - What the file does: the mummy jumps to the player, or to the edge of the region "ArenaBounds" when the player is outside. It rolls up into the ball, which chases the player for a time that depends on the
    health of the mummy, bounces up to three times and turns back. Only every second hit counts while the mummy is stunned or recovers.
- 2026-12-26: not converted to the form of `TikTok`: the approval of 2026-12-26 covers `CMummy` and `CMummyBall`, but the method table of `CBaseMummy` also brings a copy of its constructor, which left no constants. All functions of `CBaseMummy` stand behind the initializer, so the compiler puts them into shared sections (measured: 6 `.gnu.linkonce` sections). Its destructor is pure virtual (slot 91 is `__pure_virtual`). See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: trial with `-finline-functions`: 84/84, constants and `main.dol` identical, three method tables compared. Taken out again; the flag and three more removed copies need the approval of the project owner. The constant 0x8028163C is of `GetMummyBallAttackTime`. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner: `-finline-functions`, 84/84, and the three method tables are linked from our source.
