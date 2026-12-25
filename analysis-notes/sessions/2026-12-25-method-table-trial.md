# Trial: a method table that the source makes (2026-12-25)

Step 5b of the [naming phase](2026-12-25-naming-phase.md) asks whether method tables can come from the source. The project owner approved a trial with one table.
Result: **yes.** Two classes were done, in two ways.

| Class | File | Table | Bytes in the image come from |
|---|---|---|---|
| `CMascotInventory` | `mascot_inventory` | 0x802D0B28, 40 bytes | **our source**: the file owns them in `splits.txt` |
| `CPathNode` | `path_node` | 0x802A9E90, 32 bytes | retail; our table is only compared with it |

## CMascotInventory: the file owns its table

- The class derives from the real `CInventory` (`history_types.hpp`). Constructor, destructor and `ClearInventory` are plain C++, 3 of 3 exact in the first compile round.
- The table is 40 bytes: 5 slots of 8 bytes, 3 of them used, no this-offsets. Slot 1 is its own destructor; slots 2 and 3 are `ItemName` and `ItemId` of `CInventory`.
- `splits.txt` gives the unit `.data 0x802D0B28-0x802D0B50`. No compiler, flag or linker script changed.
- The compiler puts a table in `.gnu.linkonce.d._vt.<class>`, and the linker places those after the `.data` of all objects. The rest of the block is `.data` of dtk's objects, so our table came out at
  the end of the block (first full link: checksum wrong). Listing the sections together in the linker script did not help. The pair kind `own_vtable` renames the section to `.data`, after the comparison with retail.
- Time: about 5 minutes from the first look at the file, with one compile round for the code and two full builds of 100 seconds.

## CPathNode: why it cannot own its table

dtk stops with a cyclic link order. `path_node` comes early in the code, but files after it own `.data` that is before the tables. dtk needs one order for both.
In the original this was no problem, because the tables were a separate section that the linker placed last.

## What decides where a table comes out

- (Known behaviour of GCC, only seen here with these two classes.) GCC 2.95 emits it in the file that defines the first virtual function that is not inline. If there is none, every file that uses the class emits it.
- `#pragma interface` in a header stops this for the classes of that header (`history_types.hpp` has it). `CMascotInventory` is declared in its `.cpp`, so its table comes out there.
- The tables are nearly in the order of the code: 373 of 423 neighbours agree. So the original seems to have made them in the same way, one file after the other.
- With the table, the compiler also emits separate copies of inline functions of the class that need one. `CPathNode::Orientation()` was such a case.

## What was built

`tools/symfix.py` has a new kind of pair: `["_vt.9CPathNode", "__vt__9CPathNode", "vtable"]`.

1. It reads the table that the compiler made and replaces each function by its retail address.
2. It compares the size and every word with the retail image. A difference stops the build and deletes the object.
3. `vtable`: it removes our copy and refers to the retail symbol. `own_vtable`: our table stays, in `.data`. A unit that has other `.data` is refused for now.

Test of the check: with the two virtual functions swapped, the build stopped with `_vt.9CPathNode differs from retail at word 3`. Unit tests: `tests/test_symfix_vtable.py`.

## The unit

- `path_node`: 16 of 16 functions exact. The constructor and destructor are real C++ now, without a store of the table address by hand.
- `CGameClassAllocator` is a base class with its own `operator delete`. An `operator delete` in `CPathNode` itself is emitted as an extra function.
- `Orientation()` had to leave the class: the compiler emits a separate copy of such an inline method in the file that makes the table.

## Two wrong names found

The table showed that `__ct__9CPathNodeFv` was on the wrong function.

| Address | Old | New | Evidence |
|---|---|---|---|
| 0x8007934C | `__ct__9CPathNodeFv` | `__ct__5CPathFv` | 72 bytes allocated, called by `CreatePath`, stores the table 0x802A9E70 |
| 0x80079B30 | `fn_80079B30` | `__ct__9CPathNodeFv` | 172 bytes allocated, called by `CreatePathNode`, stores the table of `CPathNode` |

In `jinxed_game` the base classes had the same mistake and are corrected. The derived classes `CJinxedPathNode` (a path) and `CJinxedPathNodeLink` (a node) keep their names: those are guesses, and the PS2 names are not known.

## The other tables

The block 0x802A8190-0x802D3470 has 428 objects: 427 have the form of a method table, and 0x802AA7B0 (64 bytes) has not. None has a this-offset. Counted by script, before this trial; each table is in one group,
and its file is taken from the first function that no other table has.

| Group | Tables | Bytes |
|---|---:|---:|
| Ready to try (`CMascotInventory`, `CPS2Material`, `CMorphTargets` and two that first need their class in a header) | 5 | 288 |
| All own functions in one file, but a slot has no method name | 36 | 22,752 |
| The table has no name | 38 | 12,576 |
| The own functions are in several of our files: needs one shared class | 230 | 105,288 |
| Blocked by the link order (80 files): only the comparison (`vtable`) works | 115 | 31,688 |
| No function of its own: the file is not known | 3 | 4,208 |

- dtk confirmed three of the blocked and three of the free ones, plus the two classes above.
- 309 are free one at a time, but the tables that files own must also follow the order of the code. At most about 164 fit together; the others need a better file or the comparison only.
- A file that owns a table late in the block could block later `.data` splits of files after it. Do the table block last, or check with dtk.

## The four ready ones (approved by the owner on the same day)

| Class | Result |
|---|---|
| `CMorphTargets` (0x802D23A0, 32 bytes) | owned. The class has a header of its own now, because `#pragma interface` of the shared header stops the table |
| `CSuckHoleFullscreenEffectPS2` (0x802D1790, 80 bytes) | owned. Its base class moved to `suck_hole_effect.hpp`; the file is plain C++ now |
| `CStateHold` of `CTakeAwayUserControlAI<...>` (0x802B6C78, 72 bytes) | compared only: its file comes after `mascot_inventory` in the code, but its table comes before |
| `CPS2Material` (0x802D2068, 64 bytes) | not done. With the table the compiler also emits a copy of the inline constructor, which the original linker removed. It needs a "stripped" entry in `sym_fixups.json`: a decision |

The compiler removes the store of a base class's table when an inline constructor stores the table of the derived class right after it. So `new CStateHold` needs no special form.

## Recommendation

Do not move all tables for the sake of it. A port gets its tables from the C++ classes, whoever owns the bytes in this build. Useful order:

1. The four that are ready (three are done, see above).
2. Afterwards, add a table whenever a class becomes a real C++ class anyway. The comparison with retail then proves the order of its virtual functions, also for the 115 blocked ones. It found two wrong names here.
3. No separate campaign for the large tables (700 to 1,700 bytes) until the shared classes of actors and creatures exist.
