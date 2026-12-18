# Collision face-list chunk loader, GJXP51, 2026-11-02

## Current state

`LoadFaces` (`fn_8011E4E4`, `0x8011E4E4`–`0x8011E6D8`) was already promoted
to `Matching` before this pass. A fresh `fdiff.py` shows 125 matching target
instructions apart from eight local branch relocation displays; the normal
linked DOL has the retail SHA-1. Earlier face-loader handoffs describing four
or five remaining preamble words are stale.

The adjacent `LoadFaceLists` (`fn_8011E6D8`, `0x8011E6D8`–`0x8011E8DC`) now
has a function-aligned split and a source candidate in
`src/game/collision_octree_load_face_lists.cpp`. It remains `NonMatching`.
The isolated linked candidate matches **122/129 instruction words** (488/516
bytes). The seven differing words are all in the entry setup at offsets
`0x24`, `0x2C`, `0x30`, `0x34`, `0x38`, `0x3C`, and `0x40`. Every word from
offset `0x50` through the return matches, after branch relocations resolve.
The normal project DOL remains at retail SHA-1
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The isolated candidate DOL
has a different hash and is not installed in the normal link.

## Recovered behavior and source shape

The target starts a 0x58-byte frame, saves `r27..r31`, and computes whether
`faceCount <= 65535` before reading the chunk. It reads a 32-bit list count,
allocates `count * 4` bytes for face pointers, stores the table at object offset
`0x20`, and increases the byte counter at `0x64` by `count * 4`.

Each list entry is a little-endian face index, encoded in two bytes when the
face count is at most 65535 and three bytes otherwise. The chunk payload is
read into the end of the newly allocated table and decoded in place. The
index is divided by 5357 to select a face block from offset `0x14`; its
remainder selects a 28-byte face within that block. The resulting pointer is
written into the face-list table. These operations are visible in the target
instructions and reproduced by the candidate; the inferred meaning of
`faceCount` and the encoded index is supported by the surrounding object
layout but has no separate runtime observation here.

The candidate uses a 32-byte initial local area with three zero stores, two
eight-byte packed-index buffers at stack offsets `0x28` and `0x30`, and the
count at `0x38`. Preserving the allocated table pointer and loading the stored
count yields the target's full downstream instruction sequence. A pinned `r8`
face-count local and zero-register lifetime hints leave only the entry
scheduler permutation described above. The hints emit no machine instructions:
`tools/asmcheck.py game/collision_octree_load_face_lists` reports zero.

## Evidence and next matching step

`analysis-notes/runs/sessions-evidence/collision-face-loader/face-list-link-check.py`
links the candidate in an isolated ELF/DOL without changing `configure.py` or
the normal build. Its result is saved as `face-list-link-result.json`. The
40-variant isolated scheduling probe and its results are saved beside it as
`face-list-schedule-probe.py` and `face-list-schedule-results.json`. None of
those 40 variants improved the seven non-relocation object words remaining in
the entry sequence. The seven linked mismatch offsets are the definitive
comparison; raw `fdiff.py` also reports six local branch relocation displays.

The next useful work is to inspect ProDG's RTL scheduler dependencies for the
zero in `r11` and the `iff` move into `r28`, then test a source structure that
places `li r11` at `0x24`, `cmpw` at `0x2C`, and `mr r28,r4` at `0x30` while
keeping the stores at `0x40`, `0x44`, and `0x4C`. Avoid broad edits to the
decode loops: the isolated link proves they are already exact. Promote the
unit to `Matching` only after an isolated link reaches 129/129 and the normal
DOL retains the retail SHA-1.

An isolated `register`-bound `iffLocal` pointer used by the chunk calls
compiled to the same 516-byte body and the same seven non-relocation entry
mismatches. The repository source was not changed by this probe.

An isolated dependency probe between the existing zero local and `iff`
reduced the non-relocation entry mismatches to six while retaining 516 bytes;
it moved `mr r28,r4` from offset `0x40` to `0x3C`. This probe used an additional
empty inline-assembly constraint, so it was not copied into the source under
the pure-C++ rule. Moving zero declarations before the face-count comparison
without that constraint left the seven mismatches unchanged. The remaining
target order is `li r11` at `0x24`, `cmpw` at `0x2C`, and `mr r28,r4` at `0x30`.
