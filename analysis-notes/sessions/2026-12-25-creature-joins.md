# Step 6: joins of creature files (2026-12-25)

Method: [`2026-12-25-join-trial-sliph.md`](2026-12-25-join-trial-sliph.md). The pieces share the classes of `creature_species.hpp`.

| File | Units before | Functions |
|---|---|---|
| `Snuffle.cpp` | 2 | 21 |
| `Hulk.cpp` | 2 | 15 |
| `Krunk.cpp` | 3 | 22 |
| `TikTok.cpp` | 3 | 23 |
| `YabuGuard.cpp` | 3 | 41 |

All functions exact, no exception. Each file owns its whole range of constants, without a gap.

## The pattern of a creature file

1. Constants: the three strings of `x_debug.hpp` and an empty one, the mode hierarchy, the names of the modes, the mode table, the property table, the constants of the large functions,
   the string "Blocking on an async load", the constants of the small functions, and last the constants that a table or an array index reads.
2. Functions: the large ones, `Make` and the tables, the destructor, then the small ones. A static initializer (44 bytes, it calls a function with 1 and 0xFFFF) ends the file.
3. A normal constructor and `return new CName(...)` in `Make` match at once. The method table needs the pair `_vt.<class>` in `sym_fixups.json`.

**Trap:** `source_files.tsv` can be wrong by one function at the end of a file (`Sliph`, `Krunk`, `Ghost`, `YabuGuard`). Look for the initializer of 44 bytes in the first piece of the next file.

**Not joined yet:** `VexxDeity`, `GameMaterial`, `RingPickup` and `StarField` (two functions each). Their borders are not proved: the constructor of `CStarField` calls `fn_801AAB2C`, which is behind the end in the list.

**For the port:** `CTikTok::EnterApproachOrNextBestMode` calls itself without an end outside mode 18, in both builds. See [its note](../units/tiktok/index.md).
