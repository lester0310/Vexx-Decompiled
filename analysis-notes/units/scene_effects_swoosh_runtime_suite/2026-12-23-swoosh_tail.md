# scene_effects_swoosh_runtime_suite: the tail, 0x800A5B54-0x800ABACC (2026-12-23)

Scores are from `rangecheck.py` (new source against the retail suite object) or `verify_unit.py` (split units).

| Source | Range | Exact | Const | Total | State |
|---|---|---|---|---|---|
| `memory_hierarchy.cpp` | 0x800AADB0-0x800ABACC | 20 | 0 | 20 | split, `Object(Matching)`, `verify_unit.py --all` 20/20, asmcheck 0; DOL gate pending |
| `animation_resource_manager.cpp` | 0x800A9EDC-0x800AA664 | 10 | 0 | 11 | not in `configure.py`, not split |
| geometry resource manager | 0x800AA664-0x800AADB0 | - | - | 12 | no new source; the suite source is unchanged |
| swoosh manager, swoosh, swoosh system | 0x800A5B54-0x800A9EDC | - | - | 32 | no new source; the suite source is unchanged |

## Findings

- `memory_hierarchy` is `C:/Projects/NewTech/Shared/Support/ResourceSystem/MemoryHierarchy.cpp` (the path is a string of the unit, `lbl_802664A4`).
  A memory manager that owns two others: blocks live in main memory and the oldest ones move to a second manager. A binary heap orders the
  blocks by age.

- The suite without `memory_hierarchy` measures 97 OK / 170 FAIL with `verify_unit.py --all` (before: 104 of 287, 7 of them moved out).
- The first word group of `CMemoryManager` is a stack of byte counts. Each load pushes 0, adds the size of every allocation and pops the total.

## Open

- `fn_800AA02C` (LoadAndParsePAKFile), last run: `FAIL  fn_800AA02C 148/152`. What is left is the first call: retail has `lis r11` for "rb" and then
  `mr r3,r4`; ours has `mr r3,r4` and then `lis r4`. A string literal instead of the `extern` and `pak = 0` after the call change nothing.
  Not tried: `char* path`, a local copy of the path or mode, the function pointer in a local, assignment inside the `if`.
- Geometry resource manager: read, not written. `LoadResources` returns a counted handle by value (`HandleB` in `resource_table.hpp`).
  `_PreserveArgs` and `_FindArgs` call list helpers that need a trailing `...` (`crclr`). `AsyncCallback` has the shape of `fn_800A9EDC`.
- Swoosh code: read only up to the system functions. Retail puts `fn_800A981C`-`fn_800A9CEC` between the static initializer `fn_800A97A0` and its caller
  `fn_800A9EB0`. In `GC_Engine` that order came from `-finline-functions`. This is a hypothesis here: nothing was compiled with the flag, and it
  needs the owner's approval with the three-part evidence.

Next step: write `geometry_resource_manager.cpp` with `swoosh_tail_types.hpp`; then both managers can be split at the new back edge 0x800AADB0.

## New levers

| Symptom | Lever | Measured |
|---|---|---|
| `mr r0,r3` after a call whose result is added to a running pointer | Keep the result in a local and add it after the next call | `fn_800AA02C`: 151 to 152 instructions |
| Address of a stack object copied to a register | Declare the constructor and destructor and rename them in `tools/sym_fixups.json`; no inline wrappers around extern functions | `fn_800A9EDC`: 86 to 84 instructions, exact |
| Stores to a new object interleave with the copy source | Global `new` (renamed by fixup) instead of a class `operator new` that calls `__nw__FUi` | `fn_800AB5F0`: 67 to 64 instructions, exact |
| Heap index reloaded and shifted again in the loop condition | `operator[](unsigned)` and a `parent` local inside the loop | `fn_800AAEB4`: 50 to 51 instructions, exact |
