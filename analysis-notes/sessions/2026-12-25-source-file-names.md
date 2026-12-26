# The original source files (2026-12-25)

Research for step 6 of the [naming phase](2026-12-25-naming-phase.md), asked by the project owner. **Nothing was renamed or joined.**
Table: [`tools/names/source_files.tsv`](../../tools/names/source_files.tsv), 256 original files with their range in our game, our units and what to do. Scripts and the row for each unit:
`analysis-notes/runs/file-names-2026-12-25/` (git-ignored; `write.py` makes the tables).

## Result

The code of our game stands in the same order as in the PS2 build, folder by folder and mostly in alphabetical order. So our 2,459 units can be sorted into the original files.

| Before 0x8021922C | Original files | Our units |
|---|---:|---:|
| One unit is one file already: **only a rename** | 141 | 141 |
| Several units are one file: **join** | 90 | 1,904 |
| A unit holds parts of two or more files: **split first** | 25 | 78 |
| Not assigned: 143 units with another compiler or no compile line (mostly SDK), 111 `fn_*`, 12 named | | 266 |

The 70 units from 0x8021922C on are no original files. The linker put the inline and template functions of all files there, so they can only keep names of our own.

## How sure are the names?

| Evidence in the table | Files | Meaning |
|---|---:|---|
| `PS2` | 76 | The name is in the PS2 build: in its start-up function (`__sinit_Actor.cpp`) or in a text that the file uses (`Morph.cpp`) |
| `class` | 153 | Named after the main class of the file. **A guess for the exact spelling** |
| `read` | 14 | Like `class`, but pieces were put together by reading |
| `platform` | 12 | PS2 file for the hardware. Our game had its own file; `GC_Engine` and the like keep their names |
| `none` | 1 | The 292 formulas of the particles (0x801A330C-0x801AA3C0) |

Test of the class rule on the 94 files of the PS2 build whose name is proven: 64 exact (68%). Most of the others are close (`GameCauses` holds `CHitByVexxCause`), but `Anim.cpp` holds `CSkeletonStream`.
So `class` and `read` names need the mark INFERRED, like the function names.

## How the borders were found

1. The PS2 build has relocations, and its symbol table lists the private symbols (texts, numbers, static functions) file by file. A function that uses a private symbol belongs to that file.
   This gives a border wherever no function before it shares a private symbol with one after it.
2. Neighbouring pieces with the same main class were joined, 44 places by reading.
3. Each of our functions with a name that is unique in both builds points to its PS2 file. 1,901 units have such a function; 274 more lie between two units of the same file.

A border next to small files or without named functions can be wrong by a few functions.

## The problem with joining: `-mps-float`

One original file had one set of flags. 1,736 of our units are compiled without `-mps-float`. Compiled with it, **1,612 give the same code and 124 do not**: the stack frame is 8 bytes larger for each saved float register.
So 18 joins hold units that need the flag next to units that refuse it, and one file cannot mix the two ([playbook](../evidence/compiler-lever-playbook.md)).

| | Files | Units |
|---|---:|---:|
| Joins and splits with more than one unit, no conflict | 80 | 443 |
| With a conflict | 18 | 1,522 |

The 18 include the largest: `PlayerObject` (555 units: 129 need the flag, 36 refuse it), the formulas (292: 17 and 39), `Sumo` (179: 13 and 6), `Yabu` (112: 23 and 15), `Mummy` (83: 6 and 4), `GameEvents` (58: 4 and 2).
Why the original has both kinds in one file is not known. Before any of these is joined, someone must find a form of one refusing function that is exact with the flag. If that works, the others may follow.

**Solved on the same day:** the 124 had fake stack padding. Without it, 123 are exact with the flag, and only `crt_format` (a C library file) is not. No join is blocked by the flag any more. See [`2026-12-25-paired-float-flag.md`](2026-12-25-paired-float-flag.md). Step 4 of the plan below is done.

## Plan

1. **Rename the 141 whole files.** 26 names are proven, 109 are guesses with the mark INFERRED, 6 are platform files that keep their name. No code changes. It touches `splits.txt`, `configure.py`, `sym_fixups.json`, the `units/` notes and the lists
   in `AGENTS.md`, so it needs a tool with a dry run, like `rename.py`, and nobody else may work at that time.
2. **Trial: join one small file without a conflict**, for example `Sliph` (4 units, proven name). Measure the time, and see whether the order of the constants in `.rodata` stays right. **Done, it works:** [`2026-12-25-join-trial-sliph.md`](2026-12-25-join-trial-sliph.md).
3. **Join the rest of the 80** if the trial is good, in batches, and split the 25 mixed ones on the way.
4. **Look at the flag** with one refusing function of `HealthMeter` or `Mummy`. Join the 18 only if that is solved. Otherwise the pieces get names by their file: `PlayerObject_<topic>`.

Start after the camera, level and collision classes of step 5a are done: they change the same files. A port gains little from the joins themselves. The file names help it more, because they show which code belongs together.

## Audit of the rows with "join" (2026-12-26)

Each original file has at most one block of x_debug strings in `.rodata`. A row whose units read several blocks is therefore several files. The table took them together, because it had only
class names from the PS2 build. Checked with that test:

| Row | Result |
|---|---|
| `PathFollower` (14 units) | 13 files. `Behaviour` is joined (2 units); the other 12 units are whole files already. Corrected in the table |
| `E_SMem` (3 units) | 3 files by their names (`accum_timer`, `INPUTQ`, `smem`). Corrected in the table. Less certain: the first two have no strings |
| `Creature` (13), `Actor` (41), `PredefinedLinkEvents` (4), `MiniGameCameraBehavior` (3) | One block: real joins |
| `PS2_Draw` (13) | 12 `view_*` units with one block are one file; `fullscreen_effects` has another block and is a different file. `view.cpp` is joined, and the table is corrected |
| `FrameTime` (2) | Two units with different blocks and three other units between them: not one file. The row is still to be corrected |
| `PS2_Engine`, `PS2_VRAM`, `VexxTextMessage`, `ShimmerEffectPS2`, `Game`, `Level`, `JinxedGame` | The units are far apart, with other files between them. The rows need a new reading before any join |

## The whole files have their names (2026-12-26)

The project owner asked for it. `python3 tools/names/rename_files.py` (dry run, then `--write`) renamed 148 files and 87 folders of notes. Three had their name already. No code changed: main.dol is equal and all functions keep their score.
Names from the class of a file have the comment "INFERRED: the file name, from the class" in the source.

- `fullscreen_effects` is `GC_Draw`, not `PS2_Draw`: the GameCube version of a `PS2_` file, as in `GC_Engine` and `GC_VRAM`.
- Not renamed: the six files of one platform, two whose name is not known (`particle_glue`, `static_mesh_resource`), and `quad_renderer` (nothing in it supports `ParticleRenderHelper`).
- On a Mac, `camera.cpp` and `Camera.cpp` are one file. After a merge, look with `ls` that the new name is there.

## The unclear rows, read again (2026-12-26)

Test for each unit: its block of x_debug strings, its neighbours, and the place of its functions in the PS2 build.

| Old row | What it is |
|---|---|
| `VexxTextMessage` | **Real join**, 23 units: 0x801A0E30-0x801A330C, one block (0x8027DDC8). The three units of the SN library were there by mistake |
| `PS2_VRAM` | **Two joins.** `GC_VRAM` with its three one-function neighbours, and the string library (0x80014AC8-0x80017560, 0x350E10-0x3524E0 in the PS2 build), here called `x_string` |
| `PS2_Engine` | Separate files, each with its own block: `GC_Engine`, `GC_Font`, `GC_Input`, `GC_Video`, `engine_states`. **One join:** `GC_MemoryCard`, `GC_MemoryUnit` and `platform_dvd_memory_bridge` read one block (0x80258108) |
| `Level` | **Real join** of two neighbours, `scene_level_management_suite` and `level_tail` (block 0x80259E00). It has two functions that do not match yet. `actor_tree` is another file |
| `ShimmerEffectPS2` | **Real join** of three units, after `PostRender` matches. `snapshot_effect` is another file |
| `Game` | Three separate files. `game_main_loop` reads two blocks of its own area (0x802591A0, 0x802592D4), so it is perhaps two files: split first |
| `JinxedGame` | `jinxed_game` is the whole file. The small `fn_801640xx` units are elsewhere |
| `FrameTime` | Two separate files. Their original names are not known |

