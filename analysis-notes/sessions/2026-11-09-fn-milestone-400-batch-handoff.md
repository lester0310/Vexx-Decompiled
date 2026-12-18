# Milestone 400 Batch Matching Handoff (2026-11-09)

## Overview

Achieved **Milestone 400** Matching Units in the Vexx GameCube (`GJXP51`) decompilation project, advancing configured matching units from **390 / 1,936** to **400 / 1,936** (**+10 units**, 468 bytes).

All 10 units are reconstructed in pure ISO C++98 without inline assembly (`__asm__`), matching the retail GameCube binary opcode-for-opcode, byte-for-byte, and relocation-for-relocation.

---

## Promoted Units

| Unit | Address | Symbol | Size | Relocations | Behavior Summary |
|---|---|---|---|---|---|
| `fn_8015d4f4.cpp` | `0x8015D4F4` | `fn_8015D4F4` | 116 B | 2 | Mode check / switch reset calling `fn_8015D624` with modes 2/3 on float threshold |
| `fn_8015d568.cpp` | `0x8015D568` | `fn_8015D568` | 92 B | 1 | Mode 1/3 threshold switch calling `fn_8015D624` with target mode 0 or 3 |
| `fn_8015d5c4.cpp` | `0x8015D5C4` | `fn_8015D5C4` | 96 B | 1 | Mode 0/2 threshold switch calling `fn_8015D624` with target mode 1 or 3 |
| `fn_8015ee54.cpp` | `0x8015EE54` | `fn_8015EE54` | 44 B | 1 | Sentinel reset forwarder passing `(1, 0xFFFF)` to `fn_8015EC44` |
| `fn_801aa534.cpp` | `0x801AA534` | `fn_801AA534` | 68 B | 1 | 12-byte transform copy (`Vec3` at `+0x48` to `+0x268`) and call to `Setup__6CActorFv` |
| `fn_801b4d04.cpp` | `0x801B4D04` | `fn_801B4D04` | 24 B | 2 | State flag setter (`+0x640 = 1`) and non-const float store (`+0x384 = lbl_80281EFC`) |
| `fn_801bcb5c.cpp` | `0x801BCB5C` | `fn_801BCB5C` | 12 B | 2 | Static `.rodata` address getter returning `lbl_80281FDC` |
| `fn_801bcb68.cpp` | `0x801BCB68` | `fn_801BCB68` | 12 B | 2 | Static `.rodata` address getter returning `lbl_80281FD4` |
| `fn_801bcc20.cpp` | `0x801BCC20` | `fn_801BCC20` | 12 B | 2 | Static `.rodata` address getter returning `lbl_80282084` |
| `fn_801bcc2c.cpp` | `0x801BCC2C` | `fn_801BCC2C` | 12 B | 2 | Static `.rodata` address getter returning `lbl_8028207C` |

Total: 10 units, 468 bytes.

---

## Technical Insights & Compiler Discoveries

1. **Switch Statement Density and Pivot Partitioning (`fn_8015d4f4`, `fn_8015d568`, `fn_8015d5c4`)**:
   - The subsystems handling actor modes 0..3 use explicit `switch (mode)` structures.
   - When modes 2 and 3 do not perform actions in `fn_8015d4f4`, explicitly listing `case 2: case 3: default: break;` causes ProDG GCC's switch lowering engine to select pivot 1 (`cmpwi r0, 1; beq case_1; bgt default; cmpwi r0, 0; bne default`).
   - In `fn_8015d568`, grouping `case 1: case 3:` alongside `case 0: case 2: default: break;` triggers the exact sequence `cmpwi r0, 1; beq; ble; cmpwi r0, 2; beq; cmpwi r0, 3; bne`.
   - In `fn_8015d5c4`, grouping `case 0: case 2:` alongside `case 1: default: break;` triggers `cmpwi r0, 1; beq; bgt; cmpwi r0, 0; beq; b; cmpwi r0, 2; bne`.

2. **Float Load Invalidation via Non-Const Declaration (`fn_801b4d04`)**:
   - Declaring `.data` float `lbl_80281EFC` as `const float` allowed GCC to hoist its address and value load across the integer store `stw r0, 0x640(r3)`.
   - Declaring `extern float lbl_80281EFC;` (non-const) forces GCC's alias analyzer to preserve store-to-load ordering, generating `stw r0, 0x640(r3)` followed by `lfs f0, lbl_80281EFC@l(r9)` and `stfs f0, 0x384(r3)`.

3. **Struct Block-Move Lowering (`fn_801aa534`)**:
   - Three contiguous 32-bit word loads and stores (`0x48`, `0x4C`, `0x50` $\to$ `0x268`, `0x26C`, `0x270`) were emitted via GCC's block copy expansion for a 12-byte struct `Vec3` (`*(Vec3*)(bytes + 0x268) = *(Vec3*)(bytes + 0x48)`).
   - This generated the characteristic load of word 0 followed by base pointer offset additions (`addi r11, r9, 0x48; addi r10, r9, 0x268`) and remaining word copies.

---

## Verification & Parity Audit

- **Build**: `ninja -j 1` successfully built `main.elf` and `main.dol`.
- **DOL SHA-1**: `sha1sum -c config/GJXP51/build.sha1` passed: `build/GJXP51/main.dol: OK`.
- **Empty Leaf Verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passed: `73/73`.
- **Inline Assembly Audit**: `python3 tools/asmcheck.py` confirmed `0 asm instructions` across all 10 promoted units.
- **Progress Report**:
  ```
  All: 2.87% matched, 1.41% linked (400 / 1972 files)
  Game Code: 2.96% matched, 1.45% linked (400 / 1936 files)
    Code: 69968 / 2366308 bytes (949 / 10260 functions)
    Data: 12708 / 12808 bytes (99.22%)
  ```
