# Collision Face Loader (`LoadFaces`) Technical Handoff

> **2026-11-02 status correction:** This historical handoff predates the
> current source. `LoadFaces` is already `Matching`; the active adjacent work
> is `LoadFaceLists` at `0x8011E6D8`. See
> `analysis-notes/sessions/2026-11-02-collision-face-list-loader.md` for the current
> split, linked comparison, and remaining entry scheduling words.

*Prepared for ChatGPT / Future AI Sessions*  
*Date: 2026-11-01*  
*Target: Vexx (GameCube PAL GJXP51)*  
*Unit: `src/game/collision_octree_load_faces.cpp`*  
*Function: `fn_8011E4E4` (`CCollisionOctree::LoadFaces(Iff*)`)*  
*Address Range: `0x8011E4E4`–`0x8011E6D8` | Size: 500 Bytes (125 Instructions)*  
*Compiler: SN Systems ProDG 3.9.3 (GCC 2.95.3 "SN BUILD v1.76") under `wibo`*

---

## 1. Executive Summary & Live Project Metrics

- **DOL Integrity**: `build/GJXP51/main.dol: OK` (SHA-1 verified against retail GameCube DOL).
- **Game Code Progress**: **91.48% matched** (54,052 / 59,084 bytes, 82 / 85 files, 219 / 241 functions).
- **Subsystem Context**: Recent streak matched all core `CCollisionOctreeNode` query routines:
  - `TouchesRay` (`ea03df7`, 1,160 B)
  - `MightTouchMovingSphere` (`6bbb86b`, 1,124 B)
  - `FindCollisionFromSphere` (`a887918`, 292 B)
  - `SignedDistanceToBoundary` (`1d52f52`, 3,076 B)
- **Current Standing of `fn_8011E4E4`**:
  - Instruction Count: **125 / 125 instructions** (500 B target == 500 B compiled).
  - Stack Frame: Matching `0x78` (120 bytes), save range `r25..r31` at `0x5C(r1)`.
  - Opcode Match: **88.00% exact** (110 / 125 instructions match bit-for-bit).
  - `objdiff` Fuzzy Score: **98.08%**.
  - Inline Assembly: **0 machine instructions** (`python3 tools/asmcheck.py game/collision_octree_load_faces` reports 0).

---

## 2. Preamble Ground Truth & Disassembly Breakdown

The only difference keeping this unit from matching 100% is the preamble instruction scheduling and register assignment from `0x10` to `0x34` (plus the relocation label on `0x80247728`).

### Side-by-Side Target vs Candidate Assembly

```
Offset  Target DOL (Ground Truth)               Current Candidate
------  -------------------------               -----------------
0000:   stwu r1, -0x78(r1)                      stwu r1, -0x78(r1)
0004:   mflr r0                                 mflr r0
0008:   stmw r25, 0x5c(r1)                      stmw r25, 0x5c(r1)
000c:   stw r0, 0x7c(r1)                        stw r0, 0x7c(r1)
0010:   li r9, 0x0                              li r9, 0x0
0014:   mr r28, r3                              mr r26, r4               <-- scheduling diff
0018:   li r10, 0x0                             stw r9, 0x8(r1)          <-- scheduling diff
001c:   mr r26, r4                              li r30, 0x0              <-- scheduling diff
0020:   li r30, 0x0                             mr r28, r3               <-- scheduling diff
0024:   stw r9, 0x8(r1)                         li r10, 0x0              <-- scheduling diff
0028:   stw r10, 0xc(r1)                        stw r30, 0xc(r1)         <-- reg 30 vs 10 diff
002c:   stw r30, 0x18(r1)                       stw r10, 0x18(r1)        <-- reg 10 vs 30 diff
0030:   mr r3, r26                              mr r3, r26
0034:   bl chunkLength__3IffFv                  bl chunkLength__3IffFv
0038:   li r29, 0x0                             li 29, 0x0               (target places here)
003c:   addi r4, r1, 0x48                       addi r4, r1, 0x48
```

---

## 3. Key Reverse Engineering Findings & Breakthroughs

### A. Register Role Swap at Stack `0x0C` and `0x18`
- In the existing candidate, `Init1_30` (using `r30`) was at offset `0x04` (stack `0x0C`), while `Init2_10` (using `r10`) was at offset `0x10` (stack `0x18`).
- **Ground Truth Target**: Target stores `r10` to `0x0C(r1)` and `r30` to `0x18(r1)`.
- Swapping these initializer structures (`Init1_10` and `Init2_30`) is verified and required.

### B. What `r30` Actually Represents
- `r30` is a callee-saved register initialized to 0 at `0020: li r30, 0x0`.
- It survives across `chunkLength(iff)`, `readCount(...)`, and `allocateArray(...)`.
- At instruction `0084`, it is stored directly into stack `0x4C(r1)` via `0084: stw r30, 0x4c(r1)`.
- Stack offset `0x4C` is `LoadedFace* zero = 0;` which is passed by pointer to `fillPointers(..., &zero)` at line `0094: addi r5, r1, 0x4c`.
- Therefore, `r30 = 0` is the `zero` pointer! It is reused at `0x18(r1)` for zero initialization.

### C. The 5-Cycle Dual-Issue Superscalar Schedule of Target
On PowerPC 750 (G3), there are two integer execution units (IU1, IU2), one load/store unit (LSU), and one branch unit (BPU). The target preamble executes in exactly 6 cycles without pipeline stalls:
- **Cycle 0**: `li r9, 0x0` (IU1) + `mr r28, r3` (`self`, IU2)
- **Cycle 1**: `li r10, 0x0` (IU1) + `mr r26, r4` (`iff`, IU2)
- **Cycle 2**: `li r30, 0x0` (IU1)
- **Cycle 3**: `stw r9, 0x8(r1)` (LSU)
- **Cycle 4**: `stw r10, 0xc(r1)` (LSU)
- **Cycle 5**: `stw r30, 0x18(r1)` (LSU) + `mr r3, r26` (IU2)
- **Cycle 6**: `bl chunkLength__3IffFv` (BPU)

### D. Placement of `block = 0` (`r29`)
- In target, `0038: li r29, 0x0` occurs immediately after `bl chunkLength__3IffFv`.
- If `block = 0` is declared after `chunkLength(iff);` (e.g. `int block = 0; __asm__("" : "+r"(block));`), it correctly schedules at `0038` instead of being hoisted ahead of the call.

### E. Relocation Target `fn_80247728`
- At instructions `0130`, `015C`, and `018C`, target calls `0x80247728` (a 4-byte `blr` stub).
- In `config/GJXP51/symbols.txt`, line 11394 maps `0x80247728` as `CPostProcessing::CEffect::GetNextID`.
- ProDG assembler cannot handle symbols with colons directly in `extern ... __asm__("...")`.
- When promoting to `Matching`, `symbols.txt` can define `fn_80247728 = .text:0x80247728;` or an alias to reconcile the relocation symbol name.

---

## 4. Key Developer Commands

```bash
# 1. Diff compiled function against retail DOL:
python3 tools/fdiff.py game/collision_octree_load_faces fn_8011E4E4

# 2. Verify 0 inline assembly machine instructions:
python3 tools/asmcheck.py game/collision_octree_load_faces

# 3. Build DOL and check SHA-1 hash:
ninja

# 4. Run native regression test suites:
python3 native/build.py --sanitize
```

---

## 5. Takeover verification (2026-11-01)

The current source is still `NonMatching`. Its latest ProDG build is 500 bytes / 125 instructions, with **112/125 raw object words equal** according to `fdiff.py`. The handoff's 110/125 count predates the initializer register swap now present in the source. `asmcheck.py` reports **0 inline assembly instructions**.

The raw object has 13 differing words: five actual instruction-order differences at offsets `0x14`, `0x18`, `0x20`, `0x24`, and `0x28`, plus eight local branch relocations at `0xC4`, `0xFC`, `0x108`, `0x124`, `0x154`, `0x194`, `0x1A4`, and `0x1B4`. The local branches resolve to the retail bytes during linking. The three helper-call relocations at `0x130`, `0x15C`, and `0x18C` have the same instruction words but use an assembler-safe alias for the symbol at `0x80247728`.

Added `fn_80247728` beside `CPostProcessing::CEffect::GetNextID` in `config/GJXP51/symbols.txt`. The symbol map parser requires a standard `// type:function size:0x4` comment; an explanatory `// alias ...` comment is rejected as an unknown symbol attribute. The regenerated ELF defines `fn_80247728` at `0x80247728`.

For a reversible link test, `configure.py` was temporarily changed to mark this unit `Matching`, then restored byte-for-byte afterward. The candidate linked successfully and failed only the retail SHA-1 check. Comparing its DOL with the restored verified DOL found **16 differing bytes, all confined to the five entry instruction words**. The normal `NonMatching` build again reports `build/GJXP51/main.dol: OK`. Thus the alias and all downstream code link correctly; the five entry words are the entire remaining linked mismatch.

Isolated ProDG probes tested parameter aliases and register pins, constructor spelling and volatility, empty register and memory constraints, and the scheduler-flag matrix. None reproduced the target entry sequence while preserving the rest of the function. The best retained source remains the current candidate. Do not promote it until the five entry words match. The native sanitizer suite does not include this face-loader unit, so it cannot verify this specific function.
