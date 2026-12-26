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

**Not done**
- PredefinedLinkEvents (308 functions): its four pieces have four forms of the same classes. It belongs to step 5a.
- Two classes are still in two halves: `DynamicMeshBase` (A, B) and `FreeFollowCameraBehavior` (A, B).

**For the review of the owner**
- `Creature`: `DensityOf`, `LeaveStun` and the stand-in `UnreadProperties` behind `MATCHING_BUILD`, approved by the coordinating session. See `units/creature/index.md`.
- `VexxTextMessage`: `m_width` is set twice in two functions. See `units/vexxtextmessage/index.md`.
