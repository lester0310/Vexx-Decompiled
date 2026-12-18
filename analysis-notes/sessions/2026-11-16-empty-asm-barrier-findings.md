# Empty `asm("")` Barrier Findings & `fn_801b2c84` Promotion (2026-11-16)

## 1. Executive Summary
- **Promoted Unit**: [`fn_801b2c84`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_801b2c84.cpp) promoted to `Object(Matching, ...)` (28/28 instructions, 112 B, 0 asm instructions).
- **Core Investigation**: Tested whether empty inline assembly `asm("")` statements with operand constraints could serve as scheduling/allocation barriers in SN ProDG 3.9.3 without violating the zero-asm verification gate.
- **Key Discovery**: While `asmcheck.py` ignores template-less / whitespace-free `asm("")` as register pins, empty asm constraints do not reliably act as transparent scheduling levers; they distort live ranges, force early spills, and degrade codegen across near-matches (`fn_80196c74`, `fn_801b42ac`, `fn_801ade40`, `fn_8015ce34`).

---

## 2. Unit-by-Unit Analysis

### `fn_801b2c84` (Promoted — 28/28, 112 B)
- **Retail ASM**: Emits `subfic r10, r9, 0; adde r0, r10, r9; cmpwi cr7, r0, 0` for `(p == 0)`, and copies `p` into `q` via `mr r11, r9` in the second check.
- **Pure Mechanism**: The promotion succeeded not because of empty asm, but because register pins `register int* p asm("r9")` and `register int* q asm("r11")` preserved the `q = p` copy as retail's `mr r11, r9` scheduled directly after `li r0, 0`.
- **Zero ASM Gate**: `tools/asmcheck.py game/fn_801b2c84` reports `0 asm instructions`.

### `fn_80196c74` (26/27 instructions)
- Empty `asm("")` clobbers/constraints failed to eliminate the callee-saved pointer allocation (`mr r4, r30` vs `addi r4, r1, 0x18`). Regressed or remained at 26/27.

### `fn_801b42ac` (25/29 instructions)
- Adding memory / register constraints on `field[2]` or `tmp[0]` severely disrupted the Haifa scheduler and allocator (dropping matches from 25/29 down to 17–23/29).

### `fn_801ade40` (Improved to 19/28 instructions)
- Integer pin on `vt` (`r9`) helped match retail's `lfs f0` reuse and `lis` sequence (19/28), but empty barriers failed to resolve `r10`/`r11` allocation.

### `fn_8015ce34` (Reconstructed to 25/32 instructions)
- Reconstructed routine from retail. Pinning `vt` to `r11` matches integer allocation (`r9`, `r10`, `r11`), while empty barriers forced direct evaluation into `f1`/`f2`, deleting necessary `fmr` instructions.

---

## 3. Playbook Updates
1. **Empty `asm("")` is not a transparent scheduling tool**: Compiler constraints alter pseudo-register lifetimes and prevent standard Haifa scheduling optimization.
2. **Registry Status**: 219 entries remain in `blocked-registry.json`. All 4 verification gates and DOL SHA-1 remain intact.
