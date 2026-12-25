# What the game disc offers for names and data (2026-12-25)

Asked by the project owner. The survey changed no source; the names below were applied after it. Files, only on the owner's computer in `analysis-notes/runs/disc-survey-2026-12-25/` (git-ignored):
`functions-next-to-text.tsv`, `history/`, `VexxAudio.h`, `filelist.txt`, `props.json` and the scripts. The content of the disc itself must not be committed.

## Result

- **No symbols, map files, debug data, source code or other game executables** on the disc. The `main.dol` on it equals the one that we use.
- The disc names **numbers** (history values, sounds), not functions directly.
- The best source for function names turned up on the way and is in `main.dol`: tables that put a text next to functions.

## Function names from tables in `main.dol`

618 functions called `fn_XXXXXXXX` stand next to a text in a table:

| Table | Functions | Notes |
|---|---:|---|
| Creature and boss modes (0x80280000-0x80287000) | 333 | |
| Player modes (0x80277FAC, 222 rows of 32 bytes) | 168 | 137 belong to one mode, 31 are shared by several modes |
| Particle formulas | 54 | the text is the formula, for example `6*sin(t*180)` |
| Actor types | 51 | functions that stand next to the name of an actor type; what they do was not read |
| Other | 12 | `lc_mode`, `lc_hist` ...: calculator functions |

A row of the player table is number, name, setup, advance, exit. The table of a creature has enter, advance and exit in the same places.

### Applied on the same day: 831 names

The PS2 build has the same tables, and its functions have symbols. So no name had to be inferred:

1. Rows with the same text in the same order were paired between both builds; formulas by their exact text. The place in the row gives the function.
2. A creature function of a table often only passes the call on. If both builds make exactly one call, the callee has the PS2 name of the callee (`EnterRollUp` calls `EnterRollUpMode`).

| | Functions |
|---|---:|
| New names from the tables | 611 |
| New names from the only call | 199 |
| Earlier names corrected | 21 |

Tests: of 365 functions in the tables that had a name already, 349 had the same one. The other 16 were wrong or incomplete on our side, for example `SkidAdvance` and `CrouchedIdleAdvance` were exchanged.
For the callees 58 of 63 were equal; the other 5 were read and were also ours to correct. No PS2 name was given twice. Two of the names to correct already said the same in another spelling and stay.
`verify_names.py` says "differs" for 382 of the rows: nearly all because our functions are longer than the PS2 ones (32 bytes against 8 for one passed-on call). It compares code and does not know the tables.

18 of these names stood in `rejected.tsv` for the same function ("read: not supported by the code"). The tables show that they were right, so those rows are gone.

Without a name in these tables: `fn_8019C80C` (`MiniGame: TriggeredPlatform`) and five formulas (`0.04`, `10`, `1*sin(t*720)`, `75*sin(t*360)+1`, `sin(t*720)`). The PS2 tables have no single row with that text.

The scripts are in `analysis-notes/runs/disc-survey-2026-12-25/mode-tables/`.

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
