# scene_materials_navigation_suite, 0x800756FC-0x8007A734 (slug materials_paths)

Stopped early at the coordinator's request (usage limit). Nothing is split or promoted; `verify_unit.py`, `asmcheck.py` and the DOL gate were not run.

## Scores

Measured with a private copy of `rangecheck.py`, with `-mps-float`. CONST = equal except that constants are addressed through our own `.rodata`.

| Source | Range | Exact | Const | Fail | Functions in range |
|---|---|---|---|---|---|
| `src/game/nav_data.cpp` | 0x800756FC-0x800769AC | 15 | 9 | 3 | 29 |
| `src/game/nav_link.cpp` | 0x800769AC-0x80076C80 | 11 | 1 | 0 | 12 |
| `src/game/nav_node.cpp` | 0x80076C80-0x8007709C | 7 | 4 | 0 | 11 |

The copy fixes a fault in the shared script: relocations of `lis`/`lfs`/`addi` sit at offset +2 of the instruction, but the script looks them up
at +0, so functions that are CONST are printed as FAIL. Scores of other ranges from the shared script may therefore be too low.

## Open functions

- `fn_800756FC` (DoAStarPathfind), 712 of 716 bytes. The inlined `GetConnectedNodes` loop is rolled up to its `break`; retail tests `i < 12` at the bottom
  and keeps `&m_Links` in a register. Retail also takes the next node's position before the current one, and adds `m_Cost + cost` in that operand order.
  Not tested: loop variables declared outside the loop, and the clamped cost in an inline helper that returns it.
- `fn_80075C0C` (FillPathfindList), 200 of 196 bytes. Retail compares the first loop with the register of `node = 0` and keeps the shift loop's counter.
  Not tested: a separate `i` that both loops share.
- `fn_80075FF0` (SetupNegotiatedLink), 472 of 480 bytes. Retail computes `1.0f / 2.0f` at run time (an inline vector `operator/`) and tests the iterator's
  node directly. Not tested: that operator, and `it.node` as the loop condition.
- `fn_800761D0` and `fn_80076980` (static initializer: `lbl_803078FC = lbl_802A4AD8` squared) are not written.
- 0x8007709C-0x8007A734 (CBasePath, CPath, CPaths, CPathNode, CPerformanceGroup, CPerformanceGroups) is not started.

Next step: try the untested forms above, then write `path_node.cpp`, `path.cpp` and `performance_groups.cpp`.

## New levers

- Frame 8 bytes too small per saved FPR (`fn_800767E4`: 1 FPR, +8; `fn_800759C8`, `fn_800768B0`: 2 FPRs, +16): the files need `-mps-float`.
  With it all three frames match.
- An `__asm__` label on a function that the file *defines* makes `ngcas` crash without a message (the local label becomes `.L_f*name_s`). It works
  on functions that are only referenced. For definitions use the plain member name and an entry in `tools/sym_fixups.json`.
- An `__asm__` label on a destructor does not compile in a normal class (`no matching function for call to __dt`). Rename it in the fixup table.
- `lwzx rD,rBase,rIndex` with swapped operands: index through an inline `operator[]` of the list, not `list.first[i]` (`CNavData::GetNode` 3/4 to 4/4).
- `#pragma interface` must be in the header that declares the class; then the class table is not emitted and can be renamed to the retail symbol.
- A class derived from the empty `CGameClassAllocator` has its first member at offset 4.
- The PS2 store order of `ClearPathfindData__8CNavNodeFv` gave the GameCube order (`fn_80076F94`, 3/16 to equal except constants).
