# Morph

- **Source:** `src/game/Morph.cpp`, with `morph.hpp`, `morph_substream.hpp`, `iff.hpp` and `uncompressed_animation_cache.hpp`. The file name is in the retail game: "C:/Projects/NewTech/Shared/World/Morph.cpp".
- **Range:** 0x800FBDA0-0x800FCD38, 15 functions; `.rodata` 0x8026AD88-0x8026B028
- **Status:** Matching, 15/15

## Attempts

- 2026-12-25: joined from 5 units (`morph_targets`, `morph_stream`, `morph_decode`, `morph_evaluate`, `animation_frame_blocks`) with the original namespace. No exception. The method table is compared with retail.
  - `Iff::readS16` and the other number readers return `void`: with `int`, `mr r3` stands last in the argument setup (86/304). `iff.hpp` and `iff.cpp` have the right type now, and `iff` stays exact.
  - Arrays come from `new T[n]` (`mr r0,r3` before the store); the substreams have a constructor and a destructor, which gives the 8 bytes before the array.
  - The calls of the memory manager have the file name and the line (157 and 671) as arguments. The name must be an argument at the call: a text inside the helper would come first in `.rodata`.
