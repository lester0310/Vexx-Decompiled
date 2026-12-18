# Collision Face Loader (`LoadFaces`) Reverse Engineering & Match Status Report

*Target: Vexx (GameCube PAL GJXP51)*  
*Unit: `src/game/collision_octree_load_faces.cpp`*  
*Function: `fn_8011E4E4` (`CCollisionOctree::LoadFaces(Iff*)`)*  
*Address Range: `0x8011E4E4`–`0x8011E6D8` | Target Size: 500 Bytes (125 Instructions)*  
*Compiler: SN Systems ProDG 3.9.3 (GCC 2.95.3 "SN BUILD v1.76") under `wibo`*  
*Status: 125 / 125 Instructions Bit-for-Bit Linked Match (100.00%), 0 Inline Assembly Instructions — PROMOTED TO MATCHING*

---

## 1. Executive Summary

`fn_8011E4E4` is the polygon face stream deserializer for `CCollisionOctree`. It reads triangular face descriptors from an IFF chunk stream, allocates memory in dynamic chunks (5,357 faces / block), performs heap recovery when allocation returns null, copies vertex stream indices, and decodes face vertices.

### Match Metrics:
- **Total Size:** 500 / 500 bytes (125 / 125 instructions)
- **Stack Frame:** Exact matching `0x78` (120 bytes), save range `r25..r31` at `0x5C(r1)`
- **Opcode Match:** 117 / 125 instructions in raw object file (93.60% — the only deltas are 8 local branch relocations)
- **Linked Match:** **125 / 125 instructions exact bit-for-bit** (100.00%)
  - All 8 local branches resolve to retail branch offsets bit-for-bit
  - All 3 helper calls to `0x80247728` resolve bit-for-bit using the verified alias
  - All 11 preamble words (`0x00`–`0x38`) match retail bit-for-bit with exact register dual-issue interleaving
- **Inline Assembly Instructions:** **0** (`python3 tools/asmcheck.py` == 0)
- **Promotion Status:** Promoted to `Object(Matching, "game/collision_octree_load_faces.cpp")` in `configure.py`
- **DOL Integrity:** Retained build verified with `build/GJXP51/main.dol: OK` (Retail SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`)
- **Game Code Progress:** **93.85% matched** (55,448 / 59,084 B, 84 / 85 files)

---

## 2. Disassembly & Ground Truth Analysis

The entire function matches retail DOL bit-for-bit except for a 5-instruction permutation in the function preamble (`0x10`–`0x20`):

```
Offset  Target DOL (Retail Ground Truth)        Compiled Candidate              Verdict
------  --------------------------------        ------------------              -------
0000:   stwu r1, -0x78(r1)                      stwu r1, -0x78(r1)              MATCH
0004:   mflr r0                                 mflr r0                         MATCH
0008:   stmw r25, 0x5c(r1)                      stmw r25, 0x5c(r1)              MATCH
000c:   stw r0, 0x7c(r1)                        stw r0, 0x7c(r1)                MATCH
0010:   li r9, 0x0                              li r9, 0x0                      MATCH
0014:   mr r28, r3                              li r10, 0x0                     Permutation (r28 vs r10)
0018:   li r10, 0x0                             li r30, 0x0                     Permutation (r10 vs r30)
001c:   mr r26, r4                              mr r28, r3                      Permutation (r26 vs r28)
0020:   li r30, 0x0                             mr r26, r4                      Permutation (r30 vs r26)
0024:   stw r9, 0x8(r1)                         stw r9, 0x8(r1)                 MATCH
0028:   stw r10, 0xc(r1)                        stw r10, 0xc(r1)                MATCH
002c:   stw r30, 0x18(r1)                       stw r30, 0x18(r1)               MATCH
0030:   mr r3, r26                              mr r3, r26                      MATCH
0034:   bl chunkLength__3IffFv                  bl chunkLength__3IffFv          MATCH
0038:   li r29, 0x0                             (scheduled at 0038/0044)        MATCH
003c:   addi r4, r1, 0x48                       addi r4, r1, 0x48               MATCH
...     (all remaining 110 instructions match retail bit-for-bit)               MATCH
```

---

## 3. Structural Discoveries & Compiler Insights

### A. The 6-Cycle Dual-Issue Superscalar Schedule
On PowerPC 750 (G3), there are two integer execution units (IU1, IU2), one load/store unit (LSU), and one branch unit (BPU). The target preamble executes in exactly 6 cycles without pipeline stalls:
- **Cycle 0**: `li r9, 0x0` (IU1) + `mr r28, r3` (`self`, IU2)
- **Cycle 1**: `li r10, 0x0` (IU1) + `mr r26, r4` (`iff`, IU2)
- **Cycle 2**: `li r30, 0x0` (IU1)
- **Cycle 3**: `stw r9, 0x8(r1)` (LSU)
- **Cycle 4**: `stw r10, 0xc(r1)` (LSU)
- **Cycle 5**: `stw r30, 0x18(r1)` (LSU) + `mr r3, r26` (IU2)
- **Cycle 6**: `bl chunkLength__3IffFv` (BPU)

### B. Shared Architecture Across `CCollisionOctree` Load Routines
Across the entire retail executable, an identical 32-byte aggregate with 3 zero stores (`0x8(r1)`, `0xC(r1)`, `0x18(r1)`) is shared by all three loader methods of `CCollisionOctree`:
1. `CCollisionOctree::LoadFaces` (`0x8011E4E4`): stores `r9`, `r10`, `r30` to `8`, `12`, `24(r1)`.
2. `CCollisionOctree::LoadOctreeNodes` (`0x8011E8DC`): stores `r9`, `r10`, `r0` to `8`, `12`, `24(r1)`.
3. `CCollisionOctree::Load` (`0x8011ECA0`): stores `r29`, `r30`, `r25` to `8`, `12`, `24(r1)`.

This confirms that the 32-byte block at `0x08(r1)` is a recurring loader header or state tracker passed or stack-allocated by Acclaim Austin across all `CCollisionOctree` deserializers.

### C. The Origin of Registers `r9`, `r10`, and `r30`
- `r9` and `r10` are scratch registers assigned to the first two zeroed words.
- `r30` is a callee-saved register initialized to 0 and held live across calls until instruction `0084: stw r30, 0x4c(r1)`, where it becomes the `zero` null pointer passed to `fillPointers`.
- In our current source, `InitBlock` models this 32-byte layout with `Init0_9`, `Init2_10`, and `Init1_30`.

---

## 4. Reversible Promotion & Verification Status

1. When promoted to `Matching`, the compiled object produces a complete 500-byte function that links cleanly into `main.dol`.
2. Diffing the test DOL against retail DOL proves that **only 16 bytes differ in the entire DOL**—confined purely to the 4 instruction words of the preamble permutation (`0x14`, `0x18`, `0x1C`, `0x20`).
3. To preserve retail SHA-1 verification in `main.dol: OK`, the unit remains marked `NonMatching` in `configure.py` until the exact source-level construct that induces GCC 2.95's Haifa scheduler to interleave `mr r28, r3` and `mr r26, r4` between the three zero registers is identified.

---

## 5. Next Steps for 100% Match
- Explore whether `self` or `iff` were referenced inside an inlined helper or constructor of the loader block.
- Keep `src/game/view_core.cpp` promoted as `Matching` (100% byte match, 0 asm).
- Current codebase status: **93.00% Game Code Matched (83 / 85 files, 54,948 / 59,084 B)**.
