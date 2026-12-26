# CollisionOctree

- **Source:** `src/game/CollisionOctree.cpp`, with `collision_octree.hpp` (the class) and `collision_octree_parts.hpp` (faces, nodes, packed records, helpers). The file name is from the PS2 release.
- **Range:** 0x8011D718-0x8012223C, 34 functions; `.rodata` 0x8026DEC8-0x8026E140, `.data` 0x802A6478-0x802A64BC, `.bss` 0x8030A114-0x8030A468
- **Status:** Matching, 34/34

## Attempts

- 2026-12-25: joined from 14 units (`collision_octree_*` and `collision_octree`) on real classes. No exception. The older histories are in the folders `collision_octree*`.
  - **Texts that nothing reads** ("Load collision faces" and four more) are the names of the timers of the loaders: `CLoadTimer timer("...")` with an inline constructor that ignores the name. Only the zeros and the text stay. All of `.rodata` is byte-identical.
  - **Constants that nothing reads** (0x8026E078, 0x8026E0DC, 0x8026E0F0) repeat the constants of real functions (100000 and 0; 0, 0.01 and 1). They belong to functions that the original linker removed. Named `extern const` arrays at their place in the source hold them.
  - The unread values 0x802A647C (`m_DebugMaxRenderingDistance`) and 0x8030A134 (`m_DebugMaxRenderingPoint`) have INFERRED names: from the class of a related game, by type and place.
  - An inline function can not be expanded in a function that stands before it in the class: `Reset` of the timer, called by the constructor above it, became a real call.
  - `CollisionOctree::SetNonCollidingFaceFlags` and its partner are no class members: only `#pragma implementation` and `#pragma interface` directly before them make the compiler write them late.
  - `vertex = *m_vertices[0];`, not an initialization: the copy constructor of `vector3` copies floats, the assignment copies words (72 to 1102 of 1103).
  - `LoadFaceLists`: the packed 16-bit and 24-bit values are neighbours in one local structure (44 to 124 of 129; six forms with two locals fail).
  - `Iff::readString` returns `void`. Offset 32 of a node counts its children; the old header had it as flags.
