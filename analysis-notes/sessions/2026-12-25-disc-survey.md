# What the game disc offers for names and data (2026-12-25, research only)

Asked by the project owner. Nothing in the source was changed. Files, only on the owner's computer in `analysis-notes/runs/disc-survey-2026-12-25/` (git-ignored):
`functions-next-to-text.tsv`, `history/`, `VexxAudio.h`, `filelist.txt`, `props.json` and the scripts. The content of the disc itself must not be committed.

## Result

- **No symbols, map files, debug data, source code or other game executables** on the disc. The `main.dol` on it equals the one that we use.
- The disc names **numbers** (history values, sounds), not functions directly.
- The best source for function names turned up on the way and is in `main.dol`: tables that put a text next to functions.

## Function names from tables in `main.dol` (measured, not applied)

618 functions called `fn_XXXXXXXX` stand next to a text in a table:

| Table | Functions | Notes |
|---|---:|---|
| Creature and boss modes (0x80280000-0x80287000) | 333 | each table still needs its class |
| Player modes (0x80277FAC, 222 rows of 32 bytes) | 168 | 137 belong to one mode, 31 are shared by several modes |
| Particle formulas | 54 | the text is the formula, for example `6*sin(t*180)` |
| Actor types | 51 | functions that stand next to the name of an actor type; what they do was not read |
| Other | 12 | `lc_mode`, `lc_hist` ...: calculator functions |

A row of the player table is number, name, setup, advance, exit. The functions of it that already have a PS2 name confirm the order: 71 `Advance` in the second place,
50 `Setup` in the first (2 `Exit`), and 41 `Exit` in the third. So `WALK` gives `WalkSetup` for 0x8019387C and `WalkExit` for 0x801938AC.
These would be `INFERRED` names with strong evidence. A shared function needs a look at the code: PS2 names one after a single mode or after what it does.

## The archive `supertree0.tre`

- Big endian. Word 0 is the number of files, then 16 bytes per file: offset from the start of the archive, size, CRC-32 of the name, and a second hash (not identified).
- The name is the path in lower case with backslashes, without the drive: `data\history\game.hst`. The CRC is the standard one. All 4,217 names of the file list in the archive (`tempfiles.txt`) fit.
- 105 of the files are such archives themselves: one per level in `data\precachelists\autolists\`, and `sound0.tre`. They add 20,209 different files; 19,955 got a name from paths found in the data.
- `data\actors\jinx\jinx.atr` (the player) is only in the archives of the levels.

## What helps us

| Source | Content | Use |
|---|---|---|
| `data\history\*.hst` (24) | number and name of every history value. The files say that the numbers are "used in the code" | constants in place of numbers |
| `VexxAudio.h` | 2,082 sounds with their numbers, and the variants of each (material and so on) | constants in place of numbers, where code uses one |
| `.atr`, `.ati` | actors and levels: 883 property names, of which 826 are also in `main.dol`; modes with their animation files | names of members, meaning of modes |
| `.parx`, `.emi`, `.eff`, `swooshes.swh`, `.pcl`, `.txm` | text files | field order and value ranges for the particle and swoosh classes |

Checked against the source: `jinxed_game.cpp` limits item 96 of the game history by item 97 and tests item 98. `game.hst` calls them "Power level", "Power limit" and "Power is on". Items 7, 8 and 9 are
"Current Shard Count", "Current Souljar Count" and "Number of Hearts Collected", which fits our names. Item 6 of the options is "Language", so `CJinxedGame::unknown216` is the language.

A search for sound numbers in calls gave almost only false hits. Most sounds are chosen by the actor files, not by code.

## Limits

- `.atr` was read with a pattern for names, not with a full reader of the format.
- The open data of `main.dol` (step 5b) is not on the disc in another form, so the disc does not replace that work. It helps to name it.
- A few texts in the data differ from the ones in `main.dol`: the data was made with a slightly different version.
