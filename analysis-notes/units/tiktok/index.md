# TikTok

- **Source:** `src/game/TikTok.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801E10D0-0x801E17C4, 23 functions; `.rodata` 0x802862D4-0x802863F4
- **Status:** Matching, 23/23

## Attempts

- 2026-12-25: joined from `enemies_ctiktok_update`, `enemies_ctiktok_contact` and `enemies_ctiktok_modes` on the shared class of `creature_species.hpp`. No exception.
  - The last two units used private structs. They are methods of `CTikTok` now.
  - **Mistake of the original:** outside mode 18, `EnterApproachOrNextBestMode` calls itself through the method table (slot 103), without an end. The PS2 build does the same. A port should decide what to do there;
    the call of `CCreature::EnterApproachOrNextBestMode` was probably meant.
- 2026-12-26: trial for the method tables of the creatures. The compiler makes the table of `CTikTok` (all 211 slots agree with retail) and 23/23 stay exact, but the file cannot own it: link order. Recipe, results and options:
  [`2026-12-26-method-tables-and-link-order.md`](../../sessions/2026-12-26-method-tables-and-link-order.md). The source was put back.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.

## Request: the spare copy of the constructor goes to `.stripped` (2026-12-26, approved and landed for `TikTok`)

Asked of the coordinating session, for `TikTok` first and then for the other creature files with the same trace. Approved for `TikTok` only, and landed on 2026-12-26.

### 1. Levers tested

Measured on scratch copies, compared with the retail code and constants (relocations left out):

| Form | Functions in `.text` | `.text` (retail 0x6F4) | `.rodata` (retail 0x120) | By hand |
|---|---|---|---|---|
| Now: table not made | 23 | exact | exact | the constants of the removed copy, the destructor, the static initializer |
| Ordinary constructor, no exception | 24 | 0x754: one copy of 96 bytes too many | 0x128 | constants |
| Constructor as a template | 23 | exact | exact | constants, initializer |
| Constructor written out in `Make` | 23 | exact | exact | constants, initializer |
| Spare copy in `.stripped`, the other functions as now | 23 | exact | 2 words in another order | initializer |
| **Spare copy in `.stripped`, the functions behind the initializer `inline`, the destructor declared `inline` in the class** | 23 | **exact** | **exact** | **nothing** |

In all forms the compiler makes the table and it agrees with retail.

### 2. Earlier approvals

The same kind: `Particle` (owner, 2026-12-23), `Creature` and `PlayerLineMonitor` (delegated, 2026-12-26, to be reviewed by the owner). Like them, retail keeps the constants of a copy that the linker removed: -1 and 0 at 0x802863E0, which nothing reads. They
stand between the constants of the destructor and those of `Make`, just where the compiler writes the copy. Unlike them, nothing is a guess: the PS2 build has this constructor, `__ct__7CTikTokFPCcPCcPCc`, with these arguments.

Not on the approved list, but in use: the template form in `TextIterator`, `ScreenSlash`, `game_hud.hpp` and `AccentLight` (since 2026-12-25). The PS2 build has ordinary constructors for `CScreenSlash` and `CAccentLight`, so the template is only a means to suppress the copy.
Those comments say why it is there, but not that it is INFERRED.

### 3. What the code does, and a port

The constructor sets four fields of a new TikTok. The game runs the copy that is expanded in `Make`; the spare copy was never called, and retail does not have it. The attribute sits behind `MATCHING_BUILD`. A port leaves that undefined and has an ordinary class: nothing to replace or to drop.

The scratch files are in `analysis-notes/runs/joins-tools/tiktok-forms` (`d_inline` is the last form).

### The file with and without the pragmas (condition of the approval)

Ordinary constructor, no exception, the other functions `inline`; measured on scratch copies. "Copy" is a separate copy of the constructor that retail does not have.

| Form | `TikTok` | `Krunk` (no trace) |
|---|---|---|
| no pragma, constructor behind the class | copy, 96 bytes | copy, 60 bytes |
| no pragma, constructor in the class | copy, 96 bytes | copy, 60 bytes |
| `#pragma implementation` and `interface` in the source file, both places | copy, 96 bytes | copy, 60 bytes |
| `#pragma interface` in a header, `implementation` in the source file, both places | copy, 96 bytes | copy, 60 bytes |
| only `#pragma interface` | no copy, but no method table and no inline functions either | the same |

With the pragmas in the source file the code is 12 bytes longer still, in both files; the reason was not looked for.

So each form that makes the table and the inline functions writes the copy too, and `TikTok` needs the exception. The test also fails for the files without a trace: they stay as they are.

### Decision (coordinating session, by delegation, for the owner's review)

- `TikTok`: approved in the last form of the table above.
- The other 14 files: approved by the project owner on 2026-12-26. Done in all 14. `Mummy`, `Sumo` and `Yabu` needed more removed copies, which the owner approved too (see `AGENTS.md`).
- Files without a trace: refused. The template form: no new use; the four places are marked INFERRED.

State: **landed on 2026-12-26**, after the row was added to `AGENTS.md` (95be8202); the coordinating session reported the owner's agreement to it. Measured on the merged state: 23/23, `.text` 0x6F4 and `.rodata` 0x120 identical to retail outside relocations, all gates passed, `main.dol` identical. The method table is compared: a deliberately wrong pair stopped the build. Without `MATCHING_BUILD` the file compiles, has no `.stripped` section and has an ordinary constructor.

### For the owner: the 14 files with the same trace

20 constructors. For each, retail holds constants that no code reads, and the PS2 build has the ordinary constructor. "No code reads" was tested over all of retail's code (address pairs), with a control: the test finds `Make` as the reader of its own constants right behind the trace.

| File | Class | Unread constants | Values | PS2 constructor |
|---|---|---|---|---|
| `BlastBug` | `CBlastBug` | 0x80282F50 | -1 | `__ct__9CBlastBugFPCcPCcPCc` |
| `Flemblossom` | `CFlemblossom2` | 0x80284610 | 0 | `__ct__13CFlemblossom2FPCcPCcPCc` |
| `Flopper` | `CFlopper` | 0x80284854 | 0 | `__ct__8CFlopperFPCcPCcPCc` |
| `GooBeast` | `CBaseGooBeast` | 0x80284CA8 | -0.8727, -1.0472, 0, 0.8727, 1.0472, -1 | `__ct__13CBaseGooBeastFPCcPCcPCc` |
| `GooBeast` | `CGooBeast` | 0x80284CC0 | the same six | `__ct__9CGooBeastFPCcPCcPCc` |
| `HobbleTrod` | `CHobbleTrod` | 0x80284E50 | -1 | `__ct__11CHobbleTrodFPCcPCcPCc` |
| `Mummy` | `CMummy` | 0x802815D4 | -1 | `__ct__Q26Bosses6CMummyFPCcPCcPCc` |
| `Mummy` | `CMummyBall` | 0x80281610 | -1, 0, 7.5, 3.1416, 8, 2 | `__ct__Q26Bosses10CMummyBallFPCcPCcPCc` |
| `ShadowCreep` | `CShadowWraith` | 0x8028593C | 0, -1 | `__ct__13CShadowWraithFPCcPCcPCc` |
| `ShadowCreep` | `CShadowCreep` | 0x80285954 | 0, -1 | `__ct__12CShadowCreepFPCcPCcPCc` |
| `ShadowMinion` | `CShadowMinion` | 0x80285B80 | 0 | `__ct__13CShadowMinionFPCcPCcPCc` |
| `Shark` | `CShark` | 0x80285CCC | -0.1745, -0.6109, 0, 0.1745, 0.6109, -1 | `__ct__6CSharkFPCcPCcPCc` |
| `Sliph` | `CSliph` | 0x80286084 | -1, 0, -1.0472, 1.0472, 1.5708 | `__ct__6CSliphFPCcPCcPCc` |
| `Snuffle` | `CSnuffle` | 0x802862BC | 0 | `__ct__8CSnuffleFPCcPCcPCc` |
| `Sumo` | `CSumo1` | 0x80281EE8 | 0 | `__ct__Q26Bosses6CSumo1FPCcPCcPCc` |
| `Sumo` | `CSumo2` | 0x80281F28 | 0 | `__ct__Q26Bosses6CSumo2FPCcPCcPCc` |
| `Yabu` | `CYabuShadowWraith` | 0x80282D0C | 0 | `__ct__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc` |
| `Yabu` | `CBaseNormalYabu` | 0x80282D28 | -1 | `__ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc` |
| `Yabu` | `CYabuBigFireball` | 0x80282DF8 | 0 | `__ct__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc` |
| `YabuGuard` | `CYabuGuard` | 0x802867B4 | 0 | `__ct__10CYabuGuardFPCcPCcPCc` |

The class of each trace comes from its place: the constants stand before those of the `Make` function of the class, or the source names the class there. The forms were compiled for `TikTok` and `Krunk` only, not for these 14 files.
The label of the trace of `CYabuBigFireball` was one word too far in `Yabu.cpp` (0x80282DFC, which `Make` reads); corrected.
