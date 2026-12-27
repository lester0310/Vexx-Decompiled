# Naming phase: plan

**State on 2026-12-26:** steps 1 to 4, 5b, 6 and 7 are done. All 10,715 functions have a name (2,020 of them are ours), and all planned data is in the source. All 330 original files are one file again.
The place of `x_qsort`, its helper and `x_memcpy` in `x_plus.cpp` is INFERRED (decision of the project owner, 2026-12-26): they have no constants, and no build shows the border to `x_memory.cpp`. 15 files have our own name, because the original name is not known.
Open: step 5a (real classes and fields), and names for the data (2,162 of 14,827 objects have one).

The last 44 functions: 11 names are proven by the PS2 build (`StopRecording`, `PreRender` of `CPortal`, `PatformRestartStreamPlay` and others), 33 are ours. Nine of these are unreachable instructions in SN's debugger stub.
The same comparison showed that 0x8014BAC0 was `PlatformPostLoadOperation`, not `PlatformGetSoundMemHeader`; that one is 0x8014D7AC.

Status: **approved by the project owner on 2026-12-24**, including renames in batches under the rules below. This lifts the rule "do not rename symbols in bulk" of `AGENTS.md`
for this plan only; the first commit of the naming phase changes that sentence. Starts after the Fable run on the last open functions has ended and its work is in `main`.

Found later and applied: 831 names from tables of `main.dol` that the PS2 build has too, 21 of them corrections. The disc also names the history values and sounds: [`2026-12-25-disc-survey.md`](2026-12-25-disc-survey.md).

Data names: 796 of 1,023 proposals from the PS2 build are applied with `rename.py --data`, [`2026-12-25-data-names.md`](2026-12-25-data-names.md).

## Result of steps 0 to 2 (2026-12-25)

This is the approved plan `2026-12-24-naming-plan.md`, committed under a new name because an uncommitted copy of that file is in the owner's checkout.

| | Before | After |
|---|---|---|
| Functions with a real name | 1,581 of 10,715 | 2,608 of 10,715 |
| Functions called `fn_XXXXXXXX` | 9,134 | 8,107 |
| Exact functions | 10,698 | 10,698 |

`main.dol` equals retail after every batch. The five functions gained that day come from the exceptions approved on `main`, not from the naming.

**Names added: 1,027** of the 1,281 functions that the source named (the plan counted 1,278). 868 are `PS2` (691 high, 150 medium, 27 low) and 159 are `INFERRED`:
the class or the library is known, but the method name or the argument types are ours. Low means: our source gives a name that the PS2 build has, but the code looks different and nobody read it again.

**Tools** (`tools/names/`, tests in `tests/test_names.py`)

- `mangle.py` converts the GCC spelling to the PS2 one. Checked against the pairs that existed before.
- `rename.py` applies `names.tsv`. It does not touch `splits.txt` and `configure.py`: those hold unit names, which belong to step 6.
- `verify_names.py` compares a name with the PS2 code. `--measure` before the renames, on 864 known pairs: "agrees" for 70.3% of the right partners
  and for 0.8% of wrong partners of the same size. "unclear" means: read it.
- `symfix.py` now accepts two spellings of one function in one object.

**The 51 functions with more than one name:** 32 resolved, 19 open. In most cases one name used a stand-in class of one file (`LevelObject`, `ClockEvents`, `PortalObject`)
and the other the real class (`CLevel`, `CCalculator`, `CPortalManager`), which the PS2 build and the matcher confirm. The open ones are nearly all small copies of
`x_std::vector` functions, whose code is the same for every element type.

**Found on the way**

- dtk knows some SDK functions by name. After `DVDGetDriveStatus` got its name, dtk renamed `OSDisableInterrupts`, `OSRestoreInterrupts` and four data objects in `symbols.txt`
  itself, and the link failed with code 99. So check `git diff config/GJXP51/symbols.txt` after each build. For the SDK functions this is useful evidence.
- The class that our source calls `CLightManager` at 0x800708D8-0x80070C20 is `CAmbientVolumeManager`. The real `CLightManager` is at 0x800DE324-0x800E0CF4. The source still has to follow.

### Functions of step 2 that keep their address (254)

- **The class in our source is a stand-in, or a template name is not complete (no allocator) (195):** 80052B60, 80070C20, 800711DC, 80079B30, 8007A440, 8007B84C, 8007BCB0, 8008459C, 80084628, 800AAA80, 800AD76C, 800B3BB0, 800D8A10, 800D8EB8, 800E8090, 800EC2D4, 800EC828, 800EC8A8, 800F3958, 800FB484, 80101CFC, 80101E18, 8010E164, 8010F338, 80113490, 80123B10, 80123F84, 80123FA0, 80123FC0, 8012595C, 80125990, 80126F20, 801592F0, 80159328, 80163EFC, 8019B670, 8019E768, 801A001C, 80203F88, 8020860C, 80216ABC, 80218D2C, 80218DE8, 80219124, 8021914C, 8021917C, 802191B0, 802191B4, 802191C0, 802191DC, 80222F10, 80222FF0, 80223058, 802239A4, 80223A48, 80223C78, 80223D10, 802240B4, 80224150, 802241EC, 80224288, 80224324, 802243C0, 8022587C, 802258DC, 80225914, 8022593C, 80225974, 8022599C, 802259D4, 80225A34, 80225A5C, 80225AE8, 80226A14, 80226A3C, 802290EC, 80229600, 8022A0DC, 8022A13C, 8022A8C0, 8022DBF4, 8022DE9C, 8022F230, 8022F29C, 8022F308, 8022F3A4, 802305F8, 802307A0, 80230A08, 80230B04, 80230CC4, 80230CFC, 80230D24, 80230DCC, 802315B8, 80233D40, 80233DF4, 802340C4, 80234200, 8023502C, 8023586C, 8023619C, 802361C4, 80238E5C, 80239104, 8023D884, 8023DA40, 8023EC28, 8023EEE4, 8023F57C, 8023F618, 8023F74C, 8023F99C, 8023F9C4, 8023FE54, 8023FEF0, 80241784, 802417AC, 802417D4, 802417FC, 802418D8, 80241944, 80241954, 80241964, 802419F0, 80241A00, 80241B38, 80241C4C, 80241CFC, 80241EE4, 8024213C, 8024227C, 80242318, 802424D8, 80242820, 802428E4, 8024290C, 8024335C, 8024342C, 8024359C, 802435E4, 80243674, 802437B4, 80243D6C, 80243F2C, 80244230, 8024443C, 802444DC, 8024454C, 80244840, 80244C1C, 80244CB4, 80244D50, 80244EAC, 802451C4, 80245328, 802454F4, 80245598, 80245A34, 80245B58, 80245D2C, 80246370, 80246570, 80246CD4, 80247550, 80247728, 802477E8, 8024783C, 80247928, 80247998, 8024BAB4, 8024C4C4, 8024CB50, 8024D4F0, 8024DA48, 8024E274, 8024E3C4, 8024E458, 8024E92C, 8024EA6C, 8024EC3C, 8024EF44, 8024F284, 8024F35C, 8024F544, 8024F5B4, 80252244, 802524CC, 80255730, 802565D4, 80256B34, 80256B6C, 80256B7C, 80256BA0, 80256EDC
- **Our name says nothing (`Slot2`, `Virtual64`) or disagrees with the matcher (28):** 80076B18, 80076B20, 80076B28, 80076B30, 80076B38, 8009DC00, 8009DC08, 8009DC10, 8009DD90, 8009DDA0, 80110ED8, 80110EE0, 80110EF4, 80110EFC, 80143180, 80147D2C, 80147D58, 80200450, 80200C74, 80201E30, 80201E34, 80204658, 80204678, 80218C5C, 80218C60, 80218C68, 80218C6C, 80218D28
- **Plain names or function templates that `mangle.py` does not convert (14):** 8000511C, 80117748, 80117A20, 8011843C, 8011A498, 80203F48, 8023F010, 80243870, 802438DC, 80243FC8, 80244404, 80244464, 802477C8, 802525E8
- **Single cases: contradicting evidence (6):** 80008508, 8003C3E8, 8007BB98, 800FBBE4, 8015A148, 80244524
- **Empty functions of `CAmbientVolumeManager`; which is which is not proved (5):** 80070B74, 80070B78, 80070B7C, 80070B80, 80070B84
- **Source and matcher disagree (5):** 801171C0, 801474B0, 80218A28, 8023F85C, 8023F8B8
- **`DVDGetDriveStatus`: right name, but dtk then renames more by itself (see above) (1):** 80023B28

### What step 3 needs

1. The owner's go-ahead.
2. A new run of `match_ps2_gc_functions.py`: the new names are fixed points for it. Measure its accuracy again with hidden names. `INFERRED` names do not count as evidence.
3. More evidence for the matcher: classes, field offsets and the order inside a file. That is needed for the `x_std::vector` copies above.
4. No other session may change sources while a batch goes in.

## Result of step 3 (2026-12-25)

The matcher now suggests a name for **4,163** functions without one, up from 3,082 with the names of step 2 alone. Two additions made the difference:

- **More fixed points (2,135, was 1,734).** Older names are written `CActor::SetMode` or in the GCC spelling. The matcher now uses them when exactly one PS2 function fits.
- **Method tables.** The PS2 build names its 449 tables. A GameCube table is paired with the PS2 table that has the same known methods in the same order; the unknown
  slots between them are read across. This gives 884 names and also corrected swapped classes (`CGame` and `CJinxedGame`).

Accuracy on hidden names, three runs, scored only on names that do not come from this matcher:

| Method | Right |
|---|---|
| string, table, vtable, global | 98-100% |
| caller | 97% |
| callee | 94% |
| order | 92% |
| caller-order | 80% |
| order-aligned, fingerprint | about 29% each (17 and 7 cases): `low`, not used without other proof |

All rows of `names.tsv` were hidden once as a test: the reliable methods found 717 of the `PS2` rows again and gave the same name for 703. They also showed one wrong name
(0x80111150 is `IgnorePath`, not `Pause`) and real names for about 20 `INFERRED` rows. Step 4 corrects these first.

**A correction of the counts:** 86 functions are called `fn_0x8022B1A4` and so on. The plan and the table above count them as named. Without them, the numbers are 1,495 before
step 2 and 2,522 after it.

## Result of step 4 (2026-12-25)

**2,519 functions got their PS2 name and 20 earlier names were corrected.** Now 5,041 of 10,715 functions have a real name (47%); 5,674 still have an address.
`main.dol` equals retail after every batch, and the 10,698 exact functions are unchanged.

A name of the matcher was used only when `verify_names.py --suggest` graded it `strong` or `fair`. The grade comes from the code: shared texts, callees and callers, constants, size, the class of
`self` and the number of parameters in our source, and the place in a method table. With hidden names (6 runs, no name of this step as a fixed point) 1,077 of 1,080 accepted names were right.
`strong` is `high` in `names.tsv`, `fair` is `medium`.

That test has a limit: it cannot see mistakes in a family of functions that has no known member. Three checks of all applied names found such mistakes, and all are corrected:

- **Float constants on both sides.** 23 particle formulas (`Formula_...`) had the name of a neighbour. All 201 formula names were assigned again by their constants and calls, and each one agrees.
- **Constructors that call `new` first.** 17 were factories (`Make...`) with the constructor inlined.
- **Number of parameters.** `ENG_SetActiveView` (0x8003A850) is a number formatter: taken back. `FindHistory` (0x8015637C) is `CJinxedGame::GameHistory`.

These checks are part of the grade now. About 50 random names were also read against our source. None contradicted the code. 70 functions named `__dt__...` have the hidden parameter that GCC gives a
destructor: a second proof for them.

**Left out on purpose at first:** the 1,726 `weak` suggestions (about 90% right in the test; see the next section), file initialisers (`__sinit_...`, step 6), names with PS2 hardware types for classes that the GameCube has of its own
(`PS2MemoryUnitManager`, `CPs2Joystick`), and `PermuteText`, which was suggested twice.

**Found on the way:** a start-up stub is called `_GLOBAL_.I.<first symbol of the file>`, so its pair must change with that symbol. `rename.py` does this now. Before, the link failed with code 99.

**Comments in the source.** Each function whose name is `INFERRED` has a line directly above its definition: `// Name INFERRED (not recovered): ...`, or
`// Name from the official library, ...` for the six library functions. The owner asked for it on 2026-12-25, so that a port does not take our names for the original ones.
`mark_inferred.py` writes these lines from `names.tsv`; `rename.py` calls it, and `tests/test_names.py` fails when a line is missing or out of date.

## Result of the weak suggestions (2026-12-25)

All 1,726 weak suggestions were read, and the matcher was run again after them. **It has converged: it has no open suggestion left.** Now 6,695 of 10,715 functions
have a real name (62%); 4,020 still have an address. `main.dol` equals retail after every batch, and the 10,698 exact functions are unchanged.

- **How they were read:** for each function its parameters, our comment, its first lines, its texts and calls, next to the suggested name. Functions with a doubt were opened.
  This is less than a full comparison with the PS2 code, so these rows are `medium` in `names.tsv`.
- **Neighbours help.** A weak suggestion whose neighbours are also neighbours in the PS2 build was right in 97% of the test cases, without that in about 70%.
- **Container functions** (`x_std::vector`, `list`, `TResourceManager`) have the same code for every element type, so reading cannot settle the type. Placed by their callers they were
  right in 149 of 149 tests. They were accepted when our code does the same operation.
- **Turned down: 374.** `tools/names/rejected.tsv` has each one with its reason, and `verify_names.py --suggest` leaves them out. Do not check them again without new evidence.
- **Method tables of the game as a check.** In related classes the same slot is the same method. This showed that `DetectAndTargetPlayer` sits in slot 97 of the PS2 enemy tables but in slot 117 of
  ours, so that 20 names of `CCreature` and its subclasses were one slot off, and that a subclass that overrides a method had the name of the base class. All are corrected.
  `verify_names.py --slots` finds such names, and a test runs it. The slots also gave 106 new names: the method from the slot, the class from the table, and exactly that function in the PS2 build.
- **Reading found names that the matcher had put one function off:** the constructors of three camera behaviours, `CCollisionTestTask::Set`, and `NewParticle`, `NewEmitter` and `NewEmitterSimple`,
  of which one was wrong since before the naming phase.

### What comes next

1. The 4,020 functions without a name have no usable counterpart in the PS2 build, or it was turned down. For about 240 of them the method is known from the slot
   in the method table, also where the PS2 build has no such override: use that name first. By the owner's wish of 2026-12-25 they get a name that describes what they do instead
   of `fn_XXXXXXXX` (step 7), marked as `INFERRED` with the comment above. It starts only with the owner's go-ahead.
2. Steps 5a (classes and fields) and 5b (data values) also need the go-ahead. 5a can change registers, so every file needs its matching check.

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

Step 5 was split into 5a and 5b on 2026-12-25, by the owner's wish, because a port needs both and the plan only covered the names of data. Adding them is not the go-ahead to start.

**5a. Classes and fields.** With real method names, plain functions with a `self` parameter become class methods, and `unknownN` fields get names from their accessors.
- **Goals for a port:** no raw memory offsets (`*(float*)(self + 0x814)` becomes `self->timer`; an offset is wrong when pointers have 8 bytes), normal virtual functions instead of
  hand-built method tables, and no fixed symbol names (`__asm__("...")` labels) where a normal C++ call gives the same code.
- **Order:** the classes that most files share first (`CActor`, `CPlayerObject`, then camera, collision and resources), then their subclasses.
- **Fields come from evidence:** accessors, constructors, and the same class in other files. One header for each class; stand-in classes of single files go away. A field without evidence stays `unknownN`.
- **Risk:** turning functions into methods can change registers. Every file needs its matching checks, and a file that does not match keeps its old form with a note.
- **Trial with `CActor` done on 2026-12-25:** 20 of 20 files exact. Results and estimate: [`2026-12-25-cactor-trial.md`](2026-12-25-cactor-trial.md). The rest of 5a still needs the go-ahead.
- **Creatures, 2026-12-25:** 37 files use `CCreature`; 22 of the list have no creature code. Results and wanted additions to `actor.hpp`: [`2026-12-25-creature-classes.md`](2026-12-25-creature-classes.md).
- **`CPlayerObject` and two hard files, 2026-12-25:** 58 player files, `region` and `portal` exact; 16 files went back. Results and new estimate: [`2026-12-25-cplayerobject.md`](2026-12-25-cplayerobject.md). The rest still needs the go-ahead.

Trial for 5b with method tables (`CMascotInventory` owns its table, `CPathNode` is compared only), 2026-12-25: [`2026-12-25-method-table-trial.md`](2026-12-25-method-table-trial.md). The rest of 5b has no go-ahead yet.

Step 5a, second round: the collision classes are shared, see [`2026-12-25-collision-classes.md`](2026-12-25-collision-classes.md). The level class too, see [`2026-12-25-level-class.md`](2026-12-25-level-class.md). The camera classes too, see [`2026-12-25-camera-classes.md`](2026-12-25-camera-classes.md).

**5b. Data values.** Write the data of `main.dol` in the source, with its type, its name and in the file that owns it. Until now the source mostly points to an address (`lbl_8025C6B4`), and the build takes the value
from the owner's own copy.
- **Names:** static members, method tables and globals from the 8,285 PS2 data symbols. Constants and strings that only one function uses need no name.
- **Order:** (1) what the compiler makes from the classes of step 5a, mainly method tables; (2) text and decimal numbers, moved by a script; (3) small tables; (4) variables that start at zero, which only need
  a size and a type; (5) what is not identified yet, by reading the code that uses it.
- **Rule for original content:** small constants, texts and tables that the code needs go in the source. Large blocks of original content stay out of this repository; a port reads them from the player's own
  `main.dol` and converts byte order and addresses. Each such block gets an entry here with its address, size and use. In doubt, ask the owner.
- **Survey done on 2026-12-25** (what each piece is, which file owns it, risks, recommended order): [`2026-12-25-data-survey.md`](2026-12-25-data-survey.md). Kept out: 0x8028B4E0 (65,536, debug font), 0x8029B500 (5,408, its glyph table),
  0x8029E6A0 (7,968, Nintendo's AX sound program). Try one method table before the rest of 5a: all 428 lie in one block, which may give a cyclic link order.
- **Check:** `main.dol` stays identical, and `complete_data` in `report.json` rises. Changing who owns `.rodata` can break the link order: see the note on `.rodata` in `AGENTS.md`.

Data that is not complete in the source, measured on 2026-12-25 (complete: 234,052 of 828,936 bytes, 28.2%). The kinds come from an automatic sorting and are estimates:

| Kind | Bytes | Way |
|---|---:|---|
| Lists of functions, nearly all method tables | 168,000 | step 5a |
| Text | 57,000 | script |
| Decimal numbers | 25,000 | script |
| Tables of addresses, and zeros | 7,000 | mostly made by the compiler |
| Not identified; 65,536 of them are one block, `lbl_8028B4E0` | 134,000 | reading |
| Memory that starts at zero (`.bss`) | 188,000 | only size and type |

**6. Files.** Give the `fn_*` files real names and join pieces of one original file, using the 88 PS2 file names. This includes the 300-unit player file behind `fn_8018f87c`, whose plan is in its unit notes.
Joining changes the order of code and constants, so it goes one file at a time and last.
The list of the original files and the plan for this step: [`2026-12-25-source-file-names.md`](2026-12-25-source-file-names.md).

**7. The rest.** Functions without a PS2 counterpart (GameCube code, copies, removed features) get an INFERRED name from what they do, or keep their address.
860 names for the two areas with the fewest names were applied on 2026-12-25, with 15 corrections of wrong names: [`2026-12-25-name-proposals.md`](2026-12-25-name-proposals.md).

## Goals

| After step | Result |
|---|---|
| 2 | about 2,850 of 10,715 functions have a name (1,581 today) |
| 4 | up to about 5,800, more if the second matcher run finds more |
| 5a | shared headers with named fields; no raw offsets in the files that are done |
| 5b | the data that a port must link is in the source, or listed as a block to read from the player's copy |
| 6 | readable files with their original names |
| 7 | every function has a name or a recorded reason for not having one |

The counts after steps 2 and 4 are upper limits: some suggestions will fail the check.

## Order for the port

A port needs steps 1 to 4 for the engine core, actors, player, camera and collision. Steps 5a and 5b come next for the same areas, because a 64-bit build cannot use raw offsets
or link data from the GameCube file. Step 6 can follow while the port starts. Enemies, menus and mini games can wait.
