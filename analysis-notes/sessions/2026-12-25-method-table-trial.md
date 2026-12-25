# Trial: a method table that the source makes (2026-12-25)

Step 5b of the [naming phase](2026-12-25-naming-phase.md) asks whether method tables can come from the source. The project owner approved a trial with one table.
Result: **yes for the source, no for the place in the image.** `CPathNode` now declares its virtual functions and the compiler makes the table; the build compares it with retail and then uses the retail bytes.

## Why the table cannot be linked from our object

- ProDG puts each table in its own section (`.gnu.linkonce.d._vt.9CPathNode`). The linker script places these sections after all other `.data`, which is where the retail tables are (from 0x802A8190).
- No unit owns a split in that block yet. A unit that has `.data` before the block and tables inside it needs the block in link order. dtk is expected to report that as a cyclic link order. This was not tried.

## What was built

`tools/symfix.py` has a new kind of pair: `["_vt.9CPathNode", "__vt__9CPathNode", "vtable"]`.

1. It reads the table that the compiler made and replaces each function by its retail address.
2. It compares the size and every word with the retail image. A difference stops the build and deletes the object.
3. Then it removes our copy and refers to the retail symbol.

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

## How far this reaches

308 tables have a name. In 47 of them every function has a real name, and in 19 of those all functions are in one file. Those 19 are the next candidates. The others need names or class declarations first.
A port gets normal C++ classes from this and does not need the retail table.
