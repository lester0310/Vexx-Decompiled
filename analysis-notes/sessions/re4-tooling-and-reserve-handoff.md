# RE4 Tooling Integration & `reserve.cpp` Technical Handoff

*Prepared for ChatGPT / Future AI Sessions*  
*Date: 2026-10-30*  
*Target: Vexx (GameCube PAL GJXP51)*  
*Compiler: SN Systems ProDG 3.9.3 (GCC 2.95.3 "SN BUILD v1.76/v1.79") under `wibo`*

---

## 1. Executive Summary & Live Project Metrics

During this sprint, we completed the secondary quest targeting `adonis-singh/re4` (G4BE08) to extract SN Systems GCC 2.95 matching patterns, ported essential diffing/verification tools to Vexx, promoted `x_string_resize.cpp` to an exact matching unit, and brought `x_string_reserve.cpp` to exact 432-byte size parity.

### Current Verified Numbers
- **Total Matched DOL Code**: **40,656 / 2,440,188 bytes** (1.67%, **129 / 10,714 functions**)
- **Game Units Complete**: **73 / 74 units** (**98.95%** of configured game units)
- **Target DOL Verification**: `build/GJXP51/main.dol: OK` (SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`)
- **Native Linux Host Tests**: **10 / 10 test suites PASS** clean with ASan/UBSan (`python3 native/build.py --sanitize`)
- **Automated Dashboard**: Generated on every `ninja` run at [`analysis-notes/decomp_progress_dashboard.html`](../decomp_progress_dashboard.html)

---

## 2. New Tooling Added to `tools/`

ChatGPT or any future agent can and should run these tools directly from the workspace root:

| Command | Purpose | When to Use |
| :--- | :--- | :--- |
| `python3 tools/fdiff.py <unit> [symbol] [--all] [-n LINES]` | Instant terminal side-by-side instruction & opcode diff. | Run after editing a source file to inspect differences against the split target in `< 1s` without GUI/TUI freezes. |
| `python3 tools/asmcheck.py <unit>` | Verifies inline asm / compiler levers emit **0 extra machine instructions**. | Run after using any `asm(...)` anchors or register pins to ensure clean C++ codegen. |
| `ninja` | Rebuilds modified units, relinks `main.dol`, checks SHA-1, updates `report.json`, and **auto-regenerates the HTML progress dashboard**. | Primary build command. |
| `python3 native/build.py --sanitize` | Builds and runs all 10 Linux native unit tests under AddressSanitizer and UndefinedBehaviorSanitizer. | Run before committing algorithmic or memory changes to ensure behavioral correctness. |

---

## 3. Reference Documentation Created

- **[`docs/sn_gcc_matching_guide.md`](../../docs/sn_gcc_matching_guide.md)**: Comprehensive reference manual covering:
  - **Haifa Scheduler Priorities**: Critical path latency, dependent counts, and stream order (LUID) tie-breaking rules.
  - **Codeless Register Laundering**: How `__asm__ ("" : "+r"(x))` breaks unwanted compiler optimizations (e.g. constant folding and GCSE frame-address hoisting) without generating instructions.
  - **Register Allocator Mechanics**: Local allocation (`local-alloc.c`, never assigns `r31`) vs Global allocation (`global.c`, assigns `r31`, `r30`, ... descending).
  - **The `REG_EQUIV` Trap**: Why single-assigned variables get rematerialized at reload instead of being allocated to callee-saved registers.
- **Reference Repository Clone**: Located at `tools/ref/re4/` for inspecting RE4's dual-link SDK headers (`include/card.h`, `include/dolphin/`).

---

## 4. Solved Unit: `src/game/x_string_resize.cpp` (100% Matched & Linked)

- **Address**: `0x80016020` | **Size**: `124 B` (31 instructions)
- **Symbol**: `resize__Q25x_std6stringFUic`
- **Issue**: Haifa scheduler swapped `mr r4, r28` before `subf r5, r30, r31` ahead of `bl x_memset`.
- **Solution Applied**: Inserted codeless register launder `__asm__ ("" : "+r"(count))` on the count calculation.
- **Status**: **100% exact match**, promoted to `Object(Matching, "game/x_string_resize.cpp")` in `configure.py`.

---

## 5. In-Flight Technical Status: `src/game/x_string_reserve.cpp`

- **Address**: `0x80014EA8` | **Target Size**: `432 B` (108 instructions)
- **Current Status**: **Exact 432-byte size parity (108 instructions)**.
- **Symbol**: `reserve__Q25x_std6stringFUi`
- **Current Source**: [`src/game/x_string_reserve.cpp`](../../src/game/x_string_reserve.cpp)
- **Remaining Instruction Difference**:
  Running `python3 tools/fdiff.py game/x_string_reserve --all -n 200` reveals that all branch targets, stack frames (`-0x20(r1)`), and registers are aligned, with only a minor scheduler tie around `bl x_memcpy_pointer`:

```assembly
Target (Left):                                 Ours (Right):
0138: addi r30, r31, 0x8                       0138: addi r30, r31, 0x8
013c: stb  r0, 0x8(r31)                        013c: stb  r0, 0x8(r31)
0140: stw  r0, 0x0(r31)                        0140: mr   r4, r29         <-- Scheduler swap
0144: mr   r4, r29                             0144: stw  r0, 0x0(r31)    <--
0148: mr   r3, r30                             0148: mr   r3, r30
014c: addi r5, r27, 0x1                        014c: addi r5, r27, 0x1
0150: bl   x_memcpy_pointer                    0150: bl   x_memcpy_pointer
0154: lis  r9, m_EmptyData@ha                  0154: stw  r30, 0x0(r28)   <-- Interleaved store
0158: mr   r4, r29                             0158: lis  r9, m_EmptyData@ha
015c: lwz  r0, m_EmptyData@l(r9)               015c: mr   r4, r29
0160: stw  r30, 0x0(r28)                       0160: stw  r27, 0x0(r31)
0164: stw  r27, 0x0(r31)                       0164: lwz  r0, m_EmptyData@l(r9)
```

### Analysis & Next Action for ChatGPT
In Target:
1. Both zeroing stores `stb r0, 0x8(r31)` and `stw r0, 0x0(r31)` occur back-to-back before argument preparation `mr r4, r29`.
2. The stores `*object = new_data` (`stw r30, 0x0(r28)`) and `base->length = length` (`stw r27, 0x0(r31)`) are issued in the load latency slot after `lwz r0, m_EmptyData@l(r9)`.

**Recommended Test for ChatGPT**:
In [`src/game/x_string_reserve.cpp`](../../src/game/x_string_reserve.cpp), apply a dependency anchor between the zeroing store and the `x_memcpy_pointer` arguments, or adjust the statement ordering around `old_data != m_EmptyData`:
```bash
python3 tools/fdiff.py game/x_string_reserve
```
Once the diff shows only local branch relocations, change `Object(NonMatching, "game/x_string_reserve.cpp")` to `Object(Matching, "game/x_string_reserve.cpp")` in [`configure.py`](../../configure.py), run `ninja`, and verify `main.dol: OK`.

---

## 6. Next Major Roadmap Milestones

1. **Finish Span 4 (100% of Game Code Baseline)**:
   Matching `x_string_reserve.cpp` completes all 74 currently configured game units (41,088 bytes).
2. **Launch Span 5**:
   Proceed to the next assembly span identified in [`analysis-notes/sessions/step-one-grounded-address-map.md`](step-one-grounded-address-map.md) (e.g. `0x80016B00` string helpers or `0x80015C30`).
