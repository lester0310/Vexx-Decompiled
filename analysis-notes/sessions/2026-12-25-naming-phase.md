# Naming phase: plan

Status: **approved by the project owner on 2026-12-24**, including renames in batches under the rules below. This lifts the rule "do not rename symbols in bulk" of `AGENTS.md`
for this plan only; the first commit of the naming phase changes that sentence. Starts after the Fable run on the last open functions has ended and its work is in `main`.

## Where we are (measured on 2026-12-24)

| What | Count |
|---|---|
| Functions in `symbols.txt` | 10,715 |
| still called `fn_XXXXXXXX` | 9,134 |
| of these: the source already uses a real name, paired in `tools/sym_fixups.json` | 1,278 (51 with more than one name) |
| of the other 7,856: PS2 suggestion with high / medium / low confidence | 2,076 / 540 / 301 |
| of the other 7,856: no suggestion yet | 4,939 |
| Data objects called `lbl_XXXXXXXX` | 13,939 of 14,124 |
| Source files called `fn_*` | 1,549 of 2,461 |
| Fields called `unknownN` | 1,774 uses |

Evidence: the PS2 build has symbols for 12,653 functions, 8,285 objects (1,042 static members, 449 method tables), about 580 classes and 88 source file names.
The matcher `tools/names/match_ps2_gc_functions.py` was last improved before most functions were written, so it can now do more.

## Rules

1. **The image never changes.** Every batch ends with the normal gates: `main.dol` SHA-1, report without lost functions, tests, lint.
2. **Every name has a source.** `tools/names/names.tsv` records for each address: name, evidence, confidence, date. Three grades:
   `PS2` (proved by the PS2 symbol and the code), `STRING` (the game's own text names it), `INFERRED` (described from what the code does).
3. A PS2 name is used only when the code agrees: same calls, constants and field order. The matcher's confidence alone is not enough.
4. An INFERRED name says what the function does, never invents a class, and is marked in `names.tsv`. If the purpose is unclear, the function keeps its address.
5. No name is used twice for different functions. Separate copies of one inline function get the same name with the address as a suffix.
6. One tool does all renames. Nobody edits names by hand in several files.

## Steps

**0. Preparation (small).** Wait for the Fable run; `main` clean, no open `match/*` work. A rename touches almost every file, so nothing else may run at the same time.

**1. Tools (small to medium).**
- `tools/names/rename.py`: reads `names.tsv` and changes `symbols.txt`, all sources and headers, `sym_fixups.json`, `splits.txt` and `configure.py` in one step. Dry run first; refuses duplicates and unknown addresses.
  It must handle the two spellings: GameCube GCC (`SetHideTime__6CActorf`) and PS2 CodeWarrior (`SetHideTime__6CActorFf`). The spelling used for retail symbols today is the PS2 one, with a pair in `sym_fixups.json`.
- `tools/names/verify_names.py`: compares a suggestion with the PS2 code (calls, constants, order) and gives a grade.
- Tests for both. Trial with 20 functions and a full image build.

**2. Names that the source already has: up to 1,278 functions.** Resolve the 51 conflicts by hand first. No guessing is needed, so this is the first real batch.

**3. Run the matcher again.** The names of step 2 are new fixed points. Add the written C++ as evidence: class, field offsets and order inside a file.
Measure its accuracy again with hidden names, as in `2026-12-17-ps2-name-matcher.md`. Repeat steps 3 and 4 until a run adds few names.

**4. PS2 names, by area.** High confidence first (2,076), then medium (540), then low (301), each checked by `verify_names.py` and doubtful ones by reading.
Areas in the order of their use for a port: engine core, actors, player, camera, collision, resources, audio, enemies, menus and mini games.
This part can use subagents, one per area. They only write lines for `names.tsv`; the coordinator applies them, one area per commit.

**5. Classes, fields and data.** With real method names, plain functions with a `self` parameter can become class methods, and `unknownN` fields can get names from their accessors.
Data: static members, method tables and globals from the PS2 symbols. Constants and strings that only one function uses need no name.
Turning functions into methods can change registers, so this step needs the matching checks for each file. It is the only step with that risk.

**6. Files.** Give the `fn_*` files real names and join pieces of one original file, using the 88 PS2 file names. This includes the 300-unit player file behind `fn_8018f87c`, whose plan is in its unit notes.
Joining changes the order of code and constants, so it goes one file at a time and last.

**7. The rest.** Functions without a PS2 counterpart (GameCube code, copies, removed features) get an INFERRED name from what they do, or keep their address.

## Goals

| After step | Result |
|---|---|
| 2 | about 2,850 of 10,715 functions have a name (1,581 today) |
| 4 | up to about 5,800, more if the second matcher run finds more |
| 5-6 | readable classes and files, ready for the port |
| 7 | every function has a name or a recorded reason for not having one |

The counts after steps 2 and 4 are upper limits: some suggestions will fail the check.

## Order for the port

A port needs steps 1 to 4 for the engine core, actors, player, camera and collision. Steps 5 and 6 can follow area by area while the port starts. Enemies, menus and mini games can wait.
