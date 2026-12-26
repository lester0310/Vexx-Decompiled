# MemoryBucket

- **Source:** `src/game/MemoryBucket.cpp`, with `memory_bucket.hpp`, `bucket_page_list.hpp` and `bucket_pool.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x80207978-0x8020860C, 11 functions; `.rodata` 0x802896E0-0x80289AF8. Built without `-mps-float`.
- **Status:** Matching, 11/11

## Attempts

- 2026-12-25: joined from 8 units (`bucket_page`, `_destroy`, `_core`, `_stats`, `_create_page`, `_available`, `_report`, `_reset`). No exception.
  - The file starts at 0x80207978 and ends at 0x8020860C: `fn_80207978` reads the texts of this block, and `fn_8020858C` works on the empty pages. The list of source files had left out both.
  - The texts of `ShowIntro` come before those of `ShowStats`, but its code comes later: it is an inline function that stands above `ShowStats` in the source.
  - Six texts belong to a function that printed the addresses in a bucket ("====== Bucket:"). The original linker removed it. `ShowIntro` shares its new line.
  - The branches for a normal compiler are kept, and `Print` has one now. The whole file passes a syntax check with the compiler of the host (C++17).
  - `bucket_pool.cpp` and the allocator files still use the plain structure `MemoryBucket`.
