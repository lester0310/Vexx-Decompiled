# ResourceNames

- **Source:** `src/game/ResourceNames.cpp`, only data
- **Range:** `.rodata` 0x80273B5C-0x80274DA4: 4 strings of `x_debug.hpp`, then 89 names of files
- **Status:** Matching

## Attempts

- 2026-12-26: found while the constants without an owner were sorted. 24 files read from this block, which has its own strings of `x_debug.hpp` but no code. The PS2 build has a class `ResourceNames` with 62 static
  members; 57 of the texts are the same, each only once, and in the same order. They have these names now (`data_names.tsv`). The other texts are not in that build.
