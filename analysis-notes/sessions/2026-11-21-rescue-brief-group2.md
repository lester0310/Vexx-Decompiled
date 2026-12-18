# Rescue Brief for Gemini Neon: Group 2 Near-Matches (4 Units)
Date: 2026-11-21
Compiler: SN Systems ProDG 3.9.3 (SN ProDG 3.9.3-v1.76 / GCC 2.95.3) for Nintendo GameCube (PowerPC 750)
Flags: `-O2 -G0 -lang=c++`
Strict Constraint: Pure ISO C++98, NO inline assembly, NO register pins (`register ... asm("rN")`), NO empty assembly barriers (`asm("")`).

---

## Executive Summary
Four units were probed across multiple C++ source structure variants:
1. **`game/fn_80198ccc.cpp` (35/35 insns, 140 B)**: **MATCHED & PROMOTED**.
   - Achieved bit-perfect match with clean vector assignment and virtual dispatch chain.
   - All 4 verification gates passed, verified bit-perfect DOL SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
   - Dashboard advances to **1,401 complete units**.

The following 3 units reached the 3-attempt limit and need Neon's deep GCC 2.95 analysis:
2. **`game/fn_801b49c8.cpp` (57/58 insns, 232 B, 98.3%)** — Single 1-insn scheduling tie at `0x3C`.
3. **`game/fn_8019331c.cpp` (51/53 insns, 212 B, 96.2%)** — Pre-call pattern copy into callee-saved registers and string search setup.
4. **`game/fn_801b0078.cpp` (29/36 insns, 144 B, 80.6%)** — Factory constructor store-scheduling tie on multiple zero stores (`1408..1432`).

---

## 1. `game/fn_801b49c8.cpp` (57/58 insns, 232 B, 98.3%)

### The Symptom:
Single 1-instruction scheduling inversion between integer literal load `li r4, 6` and register copy `mr r5, r31` right before virtual method dispatch.

### Assembly Diff:
```diff
 ori     r0,r0,65535
 stw     r0,2652(r3)
-li      r4,6
-mr      r5,r31
+mr      r5,r31
+li      r4,6
 lwz     r9,608(r31)
 lwz     r0,108(r9)
 lha     r3,104(r9)
```

### Current Best Candidate:
```cpp
extern "C" {
extern void* lbl_802A7C20;
void* Player__6CLevelCFi(void*, int);
int fn_800D3F30(void*);

int fn_801B49C8(void* thisPtr, void* arg2, int arg3) {
    char* p = (char*)thisPtr;
    if (arg3 == 8) {
        void* level = *(void**)(p + 0x58);
        char* player = (char*)Player__6CLevelCFi(level, 0);
        *(int*)(player + 0xA5C) = 0x7FFFFFFF;

        char* vtable = *(char**)(p + 0x260);
        short offset1 = *(short*)(vtable + 0x68);
        void (*fn1)(void*, int, void*, void*) = *(void (**)(void*, int, void*, void*))(vtable + 0x6C);
        fn1(p + offset1, 6, p, lbl_802A7C20);

        vtable = *(char**)(p + 0x260);
        typedef void (*VFunc2)(void*);
        VFunc2 vfunc2 = *(VFunc2*)(vtable + 0x3A4);
        short offset2 = *(short*)(vtable + 0x3A0);
        vfunc2(p + offset2);

        char* target = *(char**)(p + 0x144);
        *(int*)(p + 0x640) = 0;
        *(int*)(p + 0x638) = 0;
        *(int*)(p + 0x634) = 0;
        if (target != 0) {
            *(int*)(target + 0x24) = 0;
        }

        vtable = *(char**)(p + 0x260);
        short offset3 = *(short*)(vtable + 0x260);
        typedef void (*VFunc3)(void*, int);
        VFunc3 vfunc3 = *(VFunc3*)(vtable + 0x264);
        vfunc3(p + offset3, 0xD);
    } else {
        return fn_800D3F30(thisPtr);
    }
    return 0;
}
}
```

### Attempts Tested:
1. Passing `thisPtr` vs `p` vs named variable `selfArg`: Haifa places `mr r5, r31` first because `r31` is dead in this block after setup or has lower death weight than `li r4, 6`.
2. Variable `mode = 6` before or after vtable load: no change.
3. Direct single-expression invocation `(*(void (**)(void*, int, void*, void*))(...))(...)`: `mr r5, r31` still emits before `li r4, 6`.

### Question for Neon:
In GCC 2.95 Haifa `sched1`, what C++ parameter or expression structure causes `li r4, 6` to schedule ahead of `mr r5, r31`? Is this affected by the return type of the virtual method or member function pointer declaration?

---

## 2. `game/fn_8019331c.cpp` (51/53 insns, 212 B, 96.2%)

### The Symptom:
Prologue register saving and parameter saving order: retail saves `r28..r31` (16 bytes, `stmw r28, 136(r1)`), and loads `lbl_80279EC0` into `r30` before calling `x_strncpy`. Our candidate saves `r29..r31` (12 bytes, `stmw r29, 140(r1)`) and loads `lbl_80279EC0` later right before `x_strstr`.

### Assembly Diff:
```diff
 stwu    r1,-152(r1)
 mflr    r0
-stmw    r28,136(r1)
+stmw    r29,140(r1)
 stw     r0,156(r1)
 mr      r31,r3
-mr      r29,r4
-mr      r28,r5
-lis     r30,0
-    PPC_ADDR16_HA	lbl_80279EC0
+mr      r30,r4
+mr      r29,r5
+addi    r3,r1,8
 li      r5,127
-addi    r3,r1,8
-addi    r30,r30,0
-    PPC_ADDR16_LO	lbl_80279EC0
-bl      2c <fn_8019331C+0x2c>
+bl      24 <fn_8019331C+0x24>
     PPC_REL24	x_strncpy__FPcPCcUi
```

### Current Best Candidate:
```cpp
extern "C" {
extern const char lbl_80279EC0[];

void x_strncpy__FPcPCcUi(char *destination, const char *source, unsigned int count);
char *x_strupr__FPc(char *text);
const char *x_strstr__FPCcT0(const char *text, const char *search);
void fn_800D18A0(void *self, void *resource);
void fn_800D25F8(void *self, void *arg2, void *arg3);

void fn_8019331C(void *self, void *arg2, void *arg3) {
    char filename[128];
    const char* pattern = lbl_80279EC0;

    x_strncpy__FPcPCcUi(filename, (const char *)arg2, 0x7F);
    filename[0x7F] = 0;
    x_strupr__FPc(filename);
    int isJinxModel = x_strstr__FPCcT0(filename, pattern) != 0;

    if (isJinxModel) {
        void* resource = *(void **)((char *)self + 0xCB0);
        if (resource != 0) {
            fn_800D18A0(self, resource);
            *(void **)((char *)self + 0xCB0) = 0;
        }
    } else {
        void* resource = *(void **)((char *)self + 0xCB0);
        if (resource == 0) {
            void* res90 = *(void **)((char *)self + 0x90);
            *(void **)((char *)self + 0x90) = resource;
            *(void **)((char *)self + 0xCB0) = res90;
            fn_800D25F8(self, arg2, arg3);
            return;
        }
    }

    fn_800D25F8(self, arg2, arg3);
}
}
```

### Attempts Tested:
1. Declaring `const char* pattern = lbl_80279EC0;` before `x_strncpy`: GCC's `cse` notices `pattern` isn't used until after `x_strupr`, so it sinks the address generation until right before `x_strstr`, keeping only 3 callee-saved registers (`r29, r30, r31`) instead of 4 (`r28, r29, r30, r31`).
2. Creating a separate scope / helper function for the string work: did not prevent sinking.
3. Explicit dummy use / reference binding of `pattern` before `x_strncpy`: alters registers or introduces instructions.

### Question for Neon:
How can `pattern` (`lbl_80279EC0`) be loaded into a callee-saved register (`r30`) in the prologue before `x_strncpy` in pure C++98 without `cse` sinking it across `x_strncpy` and `x_strupr`?

---

## 3. `game/fn_801b0078.cpp` (29/36 insns, 144 B, 80.6%)

### The Symptom:
Post-call initialization of 7 consecutive zero-word fields and 1 byte field:
Retail store order:
```asm
stfs    f0,1424(r30)
stw     r0,1428(r30)
stw     r0,1408(r30)
stw     r0,1412(r30)
stb     r0,946(r30)
stw     r0,1416(r30)
stw     r0,1420(r30)
stw     r0,1432(r30)
```
Compiler output order (Haifa store scheduler rearranges by offset):
```asm
stfs    f0,1424(r30)
stw     r0,1432(r30)
stw     r0,1428(r30)
stw     r0,1408(r30)
stw     r0,1412(r30)
stb     r0,946(r30)
stw     r0,1416(r30)
stw     r0,1420(r30)
```
`1432` gets hoisted to immediately after `1424` (or `1428`), and `1408..1420` get sorted.

### Current Best Candidate:
```cpp
extern "C" {
extern const float lbl_802815D8;
extern void* lbl_802BA9B8;

void* __nw__FUi(unsigned int);
void fn_801CF80C(void*, void*, void*, void*);

void* fn_801B0078(void* arg1, void* arg2, void* arg3) {
    char* obj = (char*)__nw__FUi(1440);
    fn_801CF80C(obj, arg1, arg2, arg3);

    obj[947] = 1;
    *(void**)(obj + 608) = &lbl_802BA9B8;
    *(float*)(obj + 1424) = lbl_802815D8;
    
    *(int*)(obj + 1428) = 0;
    *(int*)(obj + 1408) = 0;
    *(int*)(obj + 1412) = 0;
    obj[946] = 0;
    *(int*)(obj + 1416) = 0;
    *(int*)(obj + 1420) = 0;
    *(int*)(obj + 1432) = 0;

    return obj;
}
}
```

### Attempts Tested:
1. Exact sequential assignment in retail order: Haifa sorts identical stores to the same base by offset.
2. Modeling as nested struct with member assignments: GCC allocates a sub-base pointer (`addi r9, r30, 1408`), changing instruction count and register assignments.
3. Chained assignment (`s->f1432 = s->f1420 = ...`): still scheduled identically.

### Question for Neon:
What source construct or struct layout produces the retail store sequence (`1428 -> 1408 -> 1412 -> 946 (byte) -> 1416 -> 1420 -> 1432`) without triggering Haifa's offset-based store grouping?

---

## 4. Neon Feedback Evaluation & Next-Step Experiments

### Evaluation of Neon's Suggestions:

#### 1. `fn_801b49c8.cpp` (`li r4, 6` vs `mr r5, r31`):
- **Test 1A (Non-void return):** Changed `fn1` return type from `void` to `int` and `bool`. Haifa scheduler still ordered `mr r5, r31` before `li r4, 6`.
- **Test 1B (True C++ virtual dispatch via class hierarchy):** Defined `Actor : BasePad, ActorVTable` and invoked `VFunc1(6, this, lbl_802A7C20)` as a member call. Because `this` is in `r31`, GCC emitted `mr r5, r31` before `li r4, 6` identically (`PPC_ADDR16_LO` for `val` -> `ori` -> `stw` -> `mr r5, r31` -> `li r4, 6`).
- **Core Insight:** In GCC 2.95's Haifa list scheduler, `mr r5, r31` has the same latency/priority as `li r4, 6`. `r31` is dead in this block after the argument copy, giving it a register death note (`REG_DEAD`). By GCC 2.95's `haifa-sched.c` tie-breakers, instructions freeing registers are preferred over constant loads.
- **Neon Follow-up Question:** How can `r31`'s live range be extended or tied across the virtual call in pure C++ so that `r31` does not die on `mr r5, r31`?

#### 2. `fn_8019331c.cpp` (String Sinking vs Prologue):
- **Test 2A (String literal `"JINX_MODEL.ATF"`):** Emitted a local `.rodata` entry rather than referencing `lbl_80279EC0`, and GCC still sank the load to right before `x_strstr`.
- **Test 2B (Control flow reconstruction):** Reconstructed the exact retail branching structure using `isJinx = x_strstr(...) != 0 ? 1 : 0;` and separate exit blocks.
- **Breakthrough:** The prologue saving was **completely solved**!
  - Retail: `stmw r28, 136(r1)`, `mr r31, r3`, `mr r29, r4`, `mr r28, r5`, `lis r30, lbl_80279EC0@ha`, `addi r30, r30, lbl_80279EC0@l`.
  - Ours: **Exactly matches retail!** (`stmw r28, 136(r1)`, registers `r28..r31` perfectly mapped, `lbl_80279EC0` anchored in `r30` in the prologue).
  - Residual now is **only 2 instructions** (51/53 insns, 96.2%):
    ```diff
    -li      r5,127
    -addi    r3,r1,8
    +addi    r3,r1,8
    +li      r5,127
    ```
- **Neon Follow-up Question:** In `x_strncpy(filename, arg2, 127)`, why does retail emit `li r5, 127` before `addi r3, r1, 8`? What expression evaluates the count parameter before computing the stack buffer address?

#### 3. `fn_801b0078.cpp` (Store Reordering):
- **Test 3A (Float literal):** Using float literals instead of `extern const float` did not affect integer zero stores.
- **Test 3B (Reordering source lines):** Moving `1432` earlier resulted in Haifa scheduling `1420` and `1432` into other positions (`1420 -> 1432 -> 1428 -> ...`).
- **Test 3C (Member initialization in helper):** Initializing fields in constructor/helper method produced `1432 -> 1428 -> 1408 -> 1412 -> 946 -> 1416 -> 1420`.
- **Core Insight:** Haifa's store scheduler sorts stores with identical values (`r0`) to the same base by offset when they are emitted in a single basic block.
- **Neon Follow-up Question:** Retail's order is `1428, 1408, 1412, 946, 1416, 1420, 1432`. Notice that `1408, 1412` and `1416, 1420` surround `946` in ascending 4-byte order, while `1428` precedes them and `1432` follows them. What struct inheritance or member containment boundary separates `1428` and `1432` from the `1408..1420` block?

---

## 5. Neon Second-Round Results & Live Updates

### 1. `game/fn_801b0078.cpp` — **MATCHED & PROMOTED (100% BIT-PERFECT)**
Neon's insight into Haifa LIFO rotation was completely spot on!
Moving `*(int*)(obj + 1428) = 0;` to the end of the zero-store block caused Haifa to rotate it into the leading store position:
```cpp
*(int*)(obj + 1408) = 0;
*(int*)(obj + 1412) = 0;
obj[946] = 0;
*(int*)(obj + 1416) = 0;
*(int*)(obj + 1420) = 0;
*(int*)(obj + 1432) = 0;
*(int*)(obj + 1428) = 0; // rotated by Haifa into offset 1428 first!
```
- **Result:** `OK fn_801B0078 36/36`, 0 asm instructions.
- **Promoted & Committed:** Commit `d80188b`.
- **Dashboard Progress:** Total Matching reached **1,402 complete units**.

### 2. `game/fn_8019331c.cpp` (51/53 insns — 2 insn residual `li r5, 127` vs `addi r3, r1, 8`):
- Tested `PathBuf` wrapper struct and inline `my_strncpy` helper.
- Passing `filename` by struct or pointer through a helper function forced `filename`'s address calculation into a callee-saved register (`r30`), inflating the stack frame from 152 to 160 bytes and saving `r27..r31` instead of `r28..r31`.
- When called directly, `addi r3, r1, 8` (setting up the destination buffer) is emitted before `li r5, 127` because `load_register_parameters` loads parameters in ascending register order (`r3 -> r4 -> r5`).
- **Target question for Neon:** What idiom in C++98 forces `r5` (the 3rd argument, constant `127`) to be loaded into `r5` *before* computing the stack offset `addi r3, r1, 8` for the 1st argument?

### 3. `game/fn_801b49c8.cpp` (57/58 insns — 1 insn residual `li r4, 6` vs `mr r5, r31`):
- Tested changing argument type of `6` on `fn1` to `enum`, `unsigned int`, and `short`: in all cases, Haifa emits `mr r5, r31` then `li r4, 6`.
- Tested eliminating `char* p` alias and using `thisPtr` directly: still emitted `mr r5, r31` then `li r4, 6`.
- **Target question for Neon:** Given that `r4` is an immediate constant (`li r4, 6`) and `r5` is a register copy (`mr r5, r31`), both feeding the indirect virtual call via `r12`/`CTR`, what source construct lowers the argument evaluation so that `li r4, 6` gets a lower `INSN_UID` or higher Haifa priority than `mr r5, r31`?

---

## 6. Neon Third-Round Analysis & Exact Diagnostic Evidence

### 1. `fn_8019331c.cpp` Diagnostic RTL & Sched Behavior:
- **RTL Trace:**
  - In basic block 0, the first call is `x_strncpy(filename, (const char*)arg2, 0x7F)`.
  - Parameters in PPC ABI: `r3 = filename`, `r4 = arg2`, `r5 = 0x7F`.
  - When `filename[127] = 0` was placed *before* `x_strncpy`, GCC emitted:
    ```asm
    li      r0, 0
    stb     r0, 135(r1)   # stores 0 early
    addi    r3, r1, 8
    li      r5, 127
    ```
    Notice that `addi r3, r1, 8` was STILL emitted before `li r5, 127`!
  - When `x_strncpy` prototype was declared with `int count` instead of `unsigned int count`:
    `addi r3, r1, 8` was STILL emitted before `li r5, 127`.
  - In retail, insns 7..11 are:
    ```asm
    lis     r30, lbl_80279EC0@ha
    li      r5, 127
    addi    r3, r1, 8
    addi    r30, r30, lbl_80279EC0@l
    bl      x_strncpy
    ```
    Haifa scheduled `li r5, 127` and `addi r3, r1, 8` interleaved directly between `lis r30` and `addi r30`!
  - In our output, it is:
    ```asm
    lis     r30, lbl_80279EC0@ha
    addi    r3, r1, 8
    li      r5, 127
    addi    r30, r30, lbl_80279EC0@l
    bl      x_strncpy
    ```
  - **Diagnostic question for Neon:** Both `li r5, 127` and `addi r3, r1, 8` are ready to issue after `stmw`. Why did Haifa prioritize `li r5, 127` at cycle 0 over `addi r3, r1, 8`? Is `r5` preferred over `r3` because `r5` defines the constant parameter before the stack frame reference, or is this related to register allocation order / `INSN_REG_WEIGHT`?

---

### 2. `fn_801b49c8.cpp` (57/58 insns — 1 instruction swap):
- **Exact side-by-side assembly inspection:**
  ```asm
  Retail:
    10: lis     r9, lbl_802A7C20@ha
    11: lis     r0, 32767
    12: lwz     r6, lbl_802A7C20@l(r9)
    13: ori     r0, r0, 65535
    14: stw     r0, 2652(r3)
    15: li      r4, 6
    16: mr      r5, r31
    17: lwz     r9, 608(r31)
    18: lwz     r0, 108(r9)
    19: lha     r3, 104(r9)
    20: mtlr    r0
    21: add     r3, r31, r3
    22: blrl

  Candidate:
    10: lis     r9, lbl_802A7C20@ha
    11: lis     r0, 32767
    12: lwz     r6, lbl_802A7C20@l(r9)
    13: ori     r0, r0, 65535
    14: stw     r0, 2652(r3)
    15: mr      r5, r31               <<< MISMATCH
    16: li      r4, 6                 <<< MISMATCH
    17: lwz     r9, 608(r31)
    18: lwz     r0, 108(r9)
    19: lha     r3, 104(r9)
    20: mtlr    r0
    21: add     r3, r31, r3
    22: blrl
  ```
- **Every other instruction in all 58 instructions (lines 0..14 and lines 17..57) is a 100% IDENTICAL bit-perfect match!**
- **Tested:**
  - `CPlayer` and `CActor` typed structs to enforce strict aliasing (`-O2`).
  - Pass-by-value vs pass-by-address on `lbl_802A7C20`.
  - Direct pointer accesses without `char*` casts.
- **Diagnostic question for Neon:**
  Look at lines 12–16:
  `lwz r6, 0(r9)` (defines `r6` for the call).
  `ori r0, r0, 65535` (defines `r0`).
  `stw r0, 2652(r3)` (stores `r0`).
  In retail, `li r4, 6` issues right after `stw r0, 2652(r3)`, followed by `mr r5, r31`.
  In candidate, `mr r5, r31` issues right after `stw r0, 2652(r3)`, followed by `li r4, 6`.
  What causes `mr r5, r31` to be prioritized ahead of `li r4, 6` in our RTL tree, and how can the source C++ force `li r4, 6` to issue immediately following the `stw`?
