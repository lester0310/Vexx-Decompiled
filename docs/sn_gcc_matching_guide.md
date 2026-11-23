> **Project policy:** This historical research guide includes inline assembly and register-pinning examples. Do not use those examples in new or edited game source; Phase 2 candidates must follow the pure C++ rule. The original is preserved under `archived/before-local-workflow/`.

# SN Systems ProDG GCC 2.95.3 Matching Guide for Vexx (GameCube)

*Reference extraction and adaptation from `adonis-singh/re4` (G4BE08) and Vexx PAL (`GJXP51`).*
*Target Compiler: SN Systems ProDG 3.9.3 (GCC 2.95.3 "SN BUILD v1.76/v1.79") under `wibo`.*

---

## 0. When stuck: use the verified lever playbook

This guide is historical and includes asm/register-pin techniques that are
**not allowed in Phase 2 source**. For current, pure-C++ levers, start with
[`analysis-notes/evidence/compiler-lever-playbook.md`](../analysis-notes/evidence/compiler-lever-playbook.md).
It indexes the recurring GCC 2.95.3 symptom classes against verified source
mechanisms and links the dated evidence notes (notably
`fn_80196f8c-match-2026-11-13.md` for shared-`tmp` diamonds,
`container3` coalescing, and the two-argument-call prologue swap).

Also read [`AGENTS.md`](../AGENTS.md) for the project invariants and the
verification gates.

---

## 1. Executive Summary & Toolchain Architecture

The GameCube release of Vexx (`GJXP51`) is compiled using **SN Systems ProDG 3.9.3 (GCC 2.95.3)**. Unlike Metrowerks CodeWarrior, SN GCC 2.95 uses the Haifa instruction scheduler, GCC register allocation (`local-alloc.c` and `global.c`), and classic GCC RTL passes (CSE, GCSE, loop optimization, reload).

### Key Tooling
- **`tools/fdiff.py <unit> [symbol]`**: Fine-grained side-by-side terminal diff showing instruction-by-instruction alignment, opcodes, and relocation differences.
- **`tools/asmcheck.py <unit>`**: Verifies that any inline assembly constructs (`asm(...)`) emit **0** extra machine instructions.
- **`tools/generate_dashboard.py`**: Automated progress dashboard generator for tracking matching functions, assembly spans, and bytecode parity.

---

## 2. Haifa Instruction Scheduling & Sched1/Sched2 Ties

### Mechanism
In GCC 2.95, `haifa-sched.c` determines instruction order inside each basic block:
1. **Critical Path**: Instructions with the highest latency to the end of the block are scheduled first.
2. **Dependents**: Ties are broken by the number of dependent instructions.
3. **LUID (Stream Order)**: Remaining ties are broken by the original RTL instruction order (the order emitted by the C/C++ frontend).

### Symptom: Swapped Independent Instructions
When two independent instructions in the same block are emitted in reverse order (e.g., preparing arguments for a function call):
```assembly
# Target:
  subf r5, r30, r31     # arg 3 computed
  mr   r4, r28          # arg 2 moved
  add  r3, r3, r30      # arg 1 computed
  bl   x_memset

# Ours:
  mr   r4, r28          # arg 2 moved first!
  subf r5, r30, r31     # arg 3 computed second
  add  r3, r3, r30
  bl   x_memset
```

### Levers & Solutions
- **Statement & Expression Order**: Change the order in which arguments or sub-expressions are written or declared. For example:
  ```cpp
  // If moving arg2 before arg3:
  int fill_count = new_length - old_length; // Evaluated first -> gives subf higher priority
  x_memset(ptr, value, fill_count);
  ```
- **Codeless Dependency Anchor**: If expression reordering is insufficient, create a one-way dependency edge without emitting instructions:
  ```cpp
  // Forces 'x' to be scheduled before 'anchor' is read/written:
  __asm__ ("" : "=m"(anchor) : "r"(x));
  ```
  *Note:* Never use an output-less `asm("")` unless a full barrier is intended, as output-less asm is treated as volatile and blocks all motion.

---

## 3. Register Allocation Mechanics (Local vs Global)

### GCC 2.95 Allocation Rules
1. **Local Allocation (`local-alloc.c`)**:
   - Handles quantities that do not live across basic blocks.
   - Priority formula: `refs * size / (death - birth)`.
   - **Crucial Rule**: `local-alloc` NEVER hands out `r31`.
2. **Global Allocation (`global.c`)**:
   - Handles values that live across function calls or basic blocks.
   - Priority formula: `floor(log2(refs)) * refs / len * size`.
   - Registers are handed out descending: `r31`, `r30`, `r29`, `r28`, ...
3. **`REG_EQUIV` Trap**:
   - A variable assigned only once to a constant or pointer gets `REG_EQUIV`, which doubles its perceived lifetime `len` and lowers its priority.
   - If the compiler fails to keep a value in a callee-saved register, making the variable multi-set (e.g. assigning it in multiple branches or adding a second assignment) kills `REG_EQUIV` and forces global allocation.

### Register Pinning Guidelines (`register T x asm("rN")`)
- Pinning can be used to resolve register swaps, e.g.:
  ```cpp
  register unsigned int old_length __asm__("r30") = ...;
  ```
- **Caution with Callee-Saved Registers (`r14`–`r31`)**:
  Pinning a variable to `r30` forces the compiler to allocate that specific register. If another variable was competing for `r30`, it may spill or push into lower registers (`r27`–`r29`), altering the function's prologue (`stmw r28` instead of `stmw r27`). Always check the function prologue after applying a pin.

---

## 4. CSE & GCSE Optimization Levers

### Frame-Address Hoisting (`(plus fp N)`)
- GCC 2.95 GCSE PRE hoists frame address calculations (`addi rX, r1, N`) to earlier blocks if an address-taken local is used across multiple blocks.
- **Levers to stop unwanted hoisting**:
  - Declare the local in an inner scope rather than at the top of the function.
  - Pass `&local` through a `static inline` wrapper function.
  - Launder the pointer at the block boundary:
    ```cpp
    __asm__ ("" : "+r"(ptr));
    ```

### Loop-Invariant Hoisting (`loop.c move_movables`)
- Invariants are hoisted to loop preheaders only when `thr * savings * lifetime >= insn_count`.
- Wrapping code in `do { ... } while (0)` increases nesting depth and alters reference weighting, preventing unwanted hoisting across loop boundaries.

---

## 5. C++ Standard Library & Idioms in Vexx

### `x_std::string` Storage Layout
- Buffer header layout:
  - `data[-8]` (offset `-0x8`): `length` (unsigned int, 4 bytes)
  - `data[-4]` (offset `-0x4`): `capacity` (unsigned int, 4 bytes)
  - `data[0..length]`: character payload followed by null terminator `\0`.
- Empty string:
  - Points to `m_EmptyData__Q25x_std6string` with length `0` and capacity `0`.
- Memory deallocation:
  - Deallocation checks `_deallocator_function`. If non-null, calls it with pointer `data - 8`.

---

## 6. Verification Checklist
- [ ] Build passes clean: `ninja build/GJXP51/src/<unit>.o`
- [ ] Function diff verified: `python3 tools/fdiff.py <unit>` shows 100% or expected diff
- [ ] Zero inline asm instructions emitted: `python3 tools/asmcheck.py <unit>` reports `0 asm instructions`
- [ ] Full DOL link check: `ninja` passes with `build/GJXP51/main.dol: OK`
- [ ] Native Linux unit tests pass: `python3 native/build.py --sanitize`
