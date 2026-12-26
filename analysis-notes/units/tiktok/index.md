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

## Request: the spare copy of the constructor goes to `.stripped` (2026-12-26, open)

Asked of the coordinating session, for `TikTok` first and then for the other creature files with the same trace. Not applied: the source is as before.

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
