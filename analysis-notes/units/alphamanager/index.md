# AlphaManager

- **Source:** `src/game/AlphaManager.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800F3958-0x800F413C; `.rodata` 0x8026A690-0x8026A728; `.bss` 0x8030A0B4-0x8030A0B8
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`alpha_manager.hpp`); the method table (0x802AF370, 32 bytes) comes from our source. All functions exact, no exception. `fn_800F3A08` is `RadixSortTriangles(SortTri*, int)` and `fn_800F3B58` is `PreProcess(const matrix4&)` of the PS2 build (the only two of the class without a symbol; they match by arguments and use).
