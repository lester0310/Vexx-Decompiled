# Yabu

- **Source:** `src/game/Yabu.cpp`; the original file name, from the PS2 build. Classes in `src/game/creature_bosses.hpp`.
- **Range:** 0x801B5D88-0x801C11B0, 365 functions; `.rodata` 0x80281F48-0x80282E28 (3,808 bytes), `.data` 0x802A7C38-0x802A7CF0, `.bss` 0x8031EB08-0x8031EB40
- **Status:** Matching, 365/365, without an exception
- **Older notes:** the folders of the old units, such as [`bosses_cbasenormalyabu`](../bosses_cbasenormalyabu/index.md) and [`bosses_yabu_final_encounter`](../bosses_yabu_final_encounter/index.md)

## Attempts

- 2026-12-25: joined from 112 units (`fn_801b5d88` to `enemies_burrower_return`) by writing the file again on the shared creature classes. 365 of 365 functions and every constant, text and table are exact.
  - Classes: `CNormalYabu1` and `CNormalYabu2` come from `CBaseNormalYabu`; it and `CMonsterYabu` come from `CBaseYabu`, which comes from `CBossCreature`. The wraiths are `CBaseYabuShadowWraith`, `CYabuShadowWraith` and
    `CYabuShadowWraith2`, the fireballs `CYabuSmallFireball` and `CYabuBigFireball`.
  - The last five old units had names of other files (`enemies_cshadowminion`, `enemies_cshark`, `enemies_burrower_*`). They were wrong: the functions are of Yabu.
  - The two startup functions (0x801C1158, 0x801C1184) belong to the file. `fn_801BCA50` was made by the compiler, for `m_pCitadelRegion`, `m_pYabu`, the five attack distances and a static variable of a header; it stays written by hand,
    so those variables (0x8031EB40-0x8031EB78) stay in the data of the game.
  - The first constant, 0x80281F48, was given to `Sumo` before. The alignment shows that it is the first one of this file.
  - Constants of functions whose separate copies the original linker removed stay as data (`lbl_80282CF8`, `lbl_80282D0C`, `lbl_80282D28`, `lbl_80282DFC` and others). Which function each one belongs to follows from its place only.
  - The text "transform1" (`lbl_802825AC`) stands in a structure, because the compiler made a second copy of a plain array.
  - Names: 28 rows in `names.tsv`. Six are INFERRED from the method tables and one (`PushPlayerFromPillar`) from the code. The constructor at 0x801B7C10 is of `CNormalYabu1`, and `EnterDisappearMode` at 0x801BE9D4 too; both had the name of `CBaseNormalYabu`.
    `HandleEndOfSummonAttack` (slot 239) follows from its place after `HandleSummonDefeat` in the PS2 build.
  - New levers are in the playbook, in the section on large files.
- 2026-12-26: not converted to the form of `TikTok`: four more constructors would need it, which left no constants: `CBaseYabu`, `CBaseYabuShadowWraith`, `CYabuShadowWraith2` and `CYabuSmallFireball`. The approval of 2026-12-26 does not cover them.
- 2026-12-26: `.rodata` starts at 0x80281F50: 0x80281F48 belongs to `Sumo`, and 0x80281F4C is padding.
- 2026-12-26: trial with `-finline-functions`: 365/365, constants and `main.dol` identical, ten method tables compared. Taken out again: nine removed copies need approval. See `sessions/2026-12-26-inline-functions-flag.md`.
- 2026-12-26: the trial is in, after approval by the project owner: `-finline-functions`, 365/365, and the ten method tables are linked from our source. `.bss` ends at 0x8031EB78.
