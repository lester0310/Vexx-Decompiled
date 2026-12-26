# Night plan, approved by the project owner on 2026-12-26 at about 1:10

The owner sleeps. The naming session (work tree `.claude/worktrees/joins`, branch `work/joins`) works alone in two windows of the 5-hour limit: 1:15 to about 6:10, and from 6:15.
**Weekly limit: stop at 80%** (this replaces the 60% of before). Stop at 95% of each 5-hour window with everything committed; a timer starts the next window.

## Order

1. **Step 6, joins:** `GC_VRAM` (4), `GC_MemoryCard` (3), `VexxTextMessage` (23), `x_string` (19), `PredefinedLinkEvents` (4), `Creature` (13).
   Not now: `Level`, `ShimmerEffectPS2`, `Actor` (unfinished functions), and the 15 files whose names stay.
2. **Step 6, splits:** the 26 rows "split first" of `source_files.tsv`; then the names with `rename_files.py`.
3. **Step 5a:** raw offsets become fields (144 files, engine and shared classes first); then placeholder fields get names, only with evidence.
4. **Step 5b:** texts and decimal numbers by a script; then method tables, one class at a time. Kept out: 0x8028B4E0, 0x8029B500, 0x8029E6A0.

## Rules

- After every batch: main.dol equal, no exact function lost, no score lower, tests, lint and asmcheck clean. Only then it lands on local `main`.
- Never: push, delete branches or files of the owner, change compiler settings, a new kind of exception, edit permissions. Skip and write it down.
- Known kinds of exception: request to the coordinating session with the three parts. Mark each for the review of the owner.
- A file that takes too long: note it, go on.
- Tell the coordinating session which files are in work. Ask it before a large change of `actor.hpp` or `actor_components.hpp`.
- At the end: a report here, under "Report", and in the chat.

## Report

Written as the night goes on.

**Done, all on `main`, `main.dol` identical after each step, 10,699 exact as before**
- Joins: VexxTextMessage (25 units), x_std_string (18), Creature (13, on the real `CCreature`).
- Names: ten more units have the name of their original file.
- Splits: swoosh unit (4 files), collision unit (3), LevelFragments, and five units of the engine into 14 original files.
- More splits: GameSettings, HostInfo, TreeFileManager; GC_MaterialManager, GC_ShadowManager; six files of post effects and sounds; eight files around the creatures.
- `x_math` was several files: `x_math` itself is whole, and 16 small units are `x_plus` now.
- 52 functions that were finished, but sat in an unfinished unit, are in the build now (post effects and sounds).

**Not done**
- Three classes are still in two halves: `DynamicMeshBase` (A, B), `FreeFollowCameraBehavior` (A, B), `Sounds` (`SoundsA`, `sounds_tail`). Their halves have different forms of the class, so they join in step 5a.
- Joins still open: `x_memory` (4 units, not clear if they are one file), `x_bitmap` with `x_init`. Split still open: `SampleManager` (26 units, most of them with another compiler).

**For the review of the owner**
- `Creature`: `DensityOf`, `LeaveStun` and the stand-in `UnreadProperties` behind `MATCHING_BUILD`, approved by the coordinating session. See `units/creature/index.md`.
- `VexxTextMessage`: `m_width` is set twice in two functions. See `units/vexxtextmessage/index.md`.

**How the borders of the original files were found** (for the rest of the work)
- Each original file has one block of the strings of `x_debug.hpp` in `.rodata`; the constants of its functions lie behind it (`borders.py`).
- PS2 addresses run on inside a file and jump between files (`ps2map.py`).
- A function that calls the static initializer with (1, 65535) is the last one of its file; the initializer stands before the late inline functions.
- The tools are in `analysis-notes/runs/joins-tools` of the work tree `joins` (not in Git): `dosplit.sh`, `autosplit.py`, `split.py`, `unite.py`, `autopair.py`, `sizes.py`, `undef.py`, `night.sh`, `nland.sh`.

**A mistake, repaired:** commit bc22829d landed on local `main` although it did not link (a name pair for `SlideOut` was missing). My command line hid the failed build. The next commit repairs it, and the
landing script now refuses to land when the build fails or `main.dol` differs. Nothing was pushed in between.

### Step 5a: raw offsets

Done, except for the memory managers (`x_memory_heap`, `DefraggingMemoryManager` and its helper file, `x_bitmap`), where bytes are the subject, and `PredefinedLinkEvents`. Only 51 files were left, not 144. Files on real
classes now: `Performance`, `EmitSimple`, `ScreenSprite`, `HotPoints`, `ActorInstanceValues`, `actor_tree`, `NamedItemSearchTree`, `Languages`, `tree_file`, `TimedDebugMessage`, `CompiledTextPart`, `AnimLink`,
`Fonts`, `EmitDef`, `Effect`, `SpawnParticle`, `EventCounter`, `FloatingPhysics`, `RenderCounter`, `DebugRenderCounters`, `TextGroups` and some smaller ones. Joined on the way: `PlayerParms` (23 files; every setting of
the player has the developers' name and its default value), `SkyBackdrops` (13), `ShardPickup` (5), `GameMaterial` (4), `JinxedNavLink` (2). 20 functions got names with `rename.py`.

### Step 5b: texts and numbers

A script (`runs/joins-tools/own.py`) writes the texts, property tables and numbers that a file reads into its source. It compares code and data of a copy with the retail image before it changes a file.

Result so far: 202 of 213 KB of `.rodata` have an owner (166 KB before). Data in the build: 37.9% at the start of the night, 42.8% now. Found on the way: `ResourceNames` (a file without code: all file names that the
game opens, 57 of them with the names of the PS2 build), `DebugEventCounters` (24 counters with their texts), the letter tables and the CRC table of `x_plus`.

Scripts for this step: `survey.py` (what is free, who reads it), `own.py` (dry run) with `ownw.py` (writes), `gaps.py` (free pieces that no code reads), `trim.py`, `words.py`. Still free and larger: the constants of `Level`
(unfinished file), `InputManager` (three tables), the first part of `Game`, `actor_hierarchy_behavior_suite` (unfinished file; its constants are literals already), `simple_particle` (its constants belong to `EmitSimple`).

Next in 5b: 57 KB of `.data` that are neither method tables (143 KB) nor the three large objects that stay out. The method tables follow the advice of the trial: one class at a time, only for real classes.

### PredefinedLinkEvents

Done: one file, 308 of 308 exact, on 71 real event classes (`predefined_link_events.hpp`). No text is a label any more: each inline function stands where its first text is in retail. 194 functions and 20 tables got names from it.

### Method tables

Files own 14,656 bytes of tables in 24 files; 21 of these files are new tonight (small actors, `YabuGuard`, `CountdownDisplay`, the shadow, fog and video managers, two effects, the two task classes, a mesh resource,
two files of the mini games). 30 more tables have the name of their class. Data in the build: 45.0%.
A class makes its table by itself when its functions stand in the order of retail. New tools: `vtown.py` (pairs and ownership), `vtsurvey.py`, and `symfix.py` accepts more than one own table in a file.

Wrong names corrected: `CTracker` was another class; it is `CCinemaDarby`, by the game's table of actor types. Also `CSynchronized`, `CAutoAdmin`, `CBossCreature`, `CCreature`, `CCompiledTextPart`, two of `CPerformance`, one of the player.

**Decisions for the owner**
- **To review:** four exceptions were approved that night, by the coordinating session: the spare copy of `ComputeLineEndPoints` in `PlayerLineMonitor`, and in `Creature` those of `DensityOf` and `LeaveStun` and the stand-in `UnreadProperties`. It refused the same for six other files and wants a better test for `YabuGuard`.
  Request, results and decision: [`2026-12-26-request-spare-copies.md`](2026-12-26-request-spare-copies.md).
- The tables of files before `YabuGuard` cannot be owned: 17 files own 684 bytes of `.data` in front of the table block, and dtk needs one order for both. A way around it would be a new kind of build step, so it was not tried.

### Where it stopped (04:45)

Not done, in the order that I suggest:
1. The three classes in two halves (`DynamicMeshBase`, `FreeFollowCameraBehavior`, `Sounds`): 4,100 lines, each half on its own types. The way is the one of `PredefinedLinkEvents`: one header with the real class first, then half by half.
2. Method tables that files could still own: `RingsGameAI`, the three blur effects, `water_warp`, `portal_renderer`, `static_mesh_resource`, `WaterMeshResource`, `GC_MaterialManager`, `HUD`, `Backdrop` and a few more. Most need real classes first.
3. `x_memory`, `x_bitmap` with `x_init`, the split of `SampleManager`.
4. About 15 KB of other `.data`, mostly of the Dolphin SDK and the sound library.
