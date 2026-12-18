# Rescue Brief: Group 1 Actor Constructors & High-Yield Near Matches

This rescue brief catalogs the units analyzed in the recent matching sprints that reached >= 90% instruction match or hit specific GCC 2.95 / Haifa scheduler edge cases, ready for deep triage with Gemini Neon.

---

## 1. Overview of Target Units

| Unit | Address Range | Size / Insns | Best Match | Core Blocker Class |
| :--- | :--- | :--- | :--- | :--- |
| **`game/fn_8019ac68.cpp`** | `0x8019AC68..0x8019AD44` | 220 B (55 insns) | **43/55 (78.2%)** | Haifa FPR Priority Inversion (`f31` cross-call liveness) |
| **`game/fn_8019af9c.cpp`** | `0x8019AF9C..0x8019B070` | 212 B (53 insns) | **45/53 (84.9%)** | Haifa FPR Priority Inversion (`f31` cross-call liveness) |
| **`game/fn_8019b570.cpp`** | `0x8019B570..0x8019B648` | 216 B (54 insns) | **50/54 (92.6%)** | Register Allocation Anti-Dependence (`r11` reuse) |
| **`game/fn_801b3d4c.cpp`** | `0x801B3D4C..0x801B3DD4` | 136 B (34 insns) | **34/34 on Native ProDG (30/34 on ngccc.py)** | Haifa Sched1 Idle LSU Hoisting |
| **`game/fn_80193624.cpp`** | `0x80193624..0x801936B4` | 144 B (36 insns) | **32/36 (88.9%)** | Prologue register move `mr r10, r3` position |
| **`game/fn_80196c74.cpp`** | `0x80196C74..0x80196CE0` | 108 B (27 insns) | **27/28 (96.4%)** | Return buffer address rematerialization across call |

---

## 2. Unit Deep-Dives

### A. `game/fn_8019ac68.cpp` & `game/fn_8019af9c.cpp` (The Actor Constructor Twin)

#### Sibling Success Baseline:
`fn_8019bb04.cpp` (47/47 insns, 188 B) matched 100% cleanly by bundling locals into:
```cpp
struct FrameStorage {
    unsigned int initialValue;
    char allocatorStorage;
    char secondAllocatorStorage;
};
```
and declaring `void* fn_8023F044(...)`.

#### The Residual Blocker in `fn_8019ac68` & `fn_8019af9c`:
In `fn_8019bb04`, the float constants loaded into registers are purely ephemeral (loaded into volatile `f0` and `f13`, dying before `fn_8023F044`).
In `fn_8019ac68` and `fn_8019af9c`, constant `lbl_8027D508` / `lbl_8027D530` is held in callee-saved FPR `f31` because it is live across **two downstream calls** (`fn_8023F044` and `fn_802525C0`) and stored to the object again in the epilogue (`stfs f31, 748(r30)`).

Because `f31` has a long multi-call live range and 5 stores, Haifa `sched1` assigns `lfs f31` a higher critical path priority (priority 13) than integer address calculations (`lis r10`, priority 11).

#### Disassembly Diff (Insns 20–33):
```asm
# Retail Target:
20: lis     r9, lbl_802B51C0@ha
21: lis     r8, lbl_8027D508@ha
22: addi    r9, r9, lbl_802B51C0@l
23: lis     r10, lbl_8027D50C@ha
24: stw     r9, 608(r30)
25: addi    r11, r30, 648
    ... (9 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
# Candidate Output (Haifa priority inversion):
20: lis     r11, lbl_8027D508@ha
21: lis     r10, lbl_8027D50C@ha
22: lfs     f31, lbl_8027D508@l(r11)    # Hoisted early!
23: lis     r9, lbl_802B51C0@ha
24: addi    r9, r9, lbl_802B51C0@l
25: lfs     f0, lbl_8027D50C@l(r10)
    ... (9 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

#### Challenge for Neon:
Can the C++ structure express the tail stores (e.g. `0x2EC` / `0x2E8`) such that `f31`'s live range does not span across Stage 2, or can the inner components be modeled as constructor member initializers to drop `f31`'s priority below `lis r10`?

---

### B. `game/fn_8019b570.cpp` (The Anti-Dependence Hard-Register Reuse)

#### Status:
50/54 instructions matching (92.6%). Frame size (24 B), stack slot assignments (`r1+8`, `r1+12`, `r1+13`), and tail stores match 100%.

#### Disassembly Diff:
```asm
# Retail Target:
4c: lis     r9, lbl_802B51C0@ha
50: lis     r8, lbl_8027D550@ha
54: addi    r9, r9, lbl_802B51C0@l
58: lis     r10, lbl_8027D554@ha
5c: stw     r9, 608(r30)
60: addi    r11, r30, 648
    ... (8 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
# Candidate Output:
4c: lis     r11, lbl_8027D550@ha        # Assigned to r11!
50: lis     r10, lbl_8027D554@ha
54: lfs     f0, 0(r11)                  # Must be loaded before r11 is overwritten!
58: lis     r9, lbl_802B51C0@ha
5c: lfs     f13, 0(r10)
60: addi    r9, r9, 0
    ... (5 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

#### Mechanism:
`REG_ALLOC_ORDER` is `{11, 10, 9, 8, ...}`. Pseudo 99 (`lbl_8027D550@ha`) is assigned to `r11`. When it dies, pseudo 97 (`this + 0x288`) is born and also assigned to `r11`. This hard-register reuse creates an anti-dependence (`REG_DEP_ANTI`) forcing `lfs f0, 0(r11)` before `addi r11, r30, 648`.
In retail, `lbl_8027D550` is placed in `r8`, so no anti-dependence exists.

#### Challenge for Neon:
How to write the C++ expressions so that GCC allocates `r8` (or preserves another register live across this point) to prevent `r11` from being assigned to the float constant address?

---

### C. `game/fn_801b3d4c.cpp` (The Haifa LSU Latency Idle-Slot Hoist)

#### Status:
- Native ProDG 3.9.3 `cc1plus`: **34/34 OK (100% Byte-Exact Match)**!
- Stock `ngccc.py`: **30/34** (`first@0048`).

#### Disassembly Diff:
```asm
# Retail & Native cc1plus (34/34 OK):
40: lfs     f0, 1524(r30)
44: lis     r9, lbl_80281EC8@ha
48: addi    r3, r30, 1532
4c: addi    r4, r1, 8
50: fadds   f0, f0, f1
54: stfs    f0, 8(r29)
58: lfs     f31, lbl_80281EC8@l(r9)
5c: stfs    f31, 8(r1)
60: bl      max__H1Zf_5x_stdRCX01T1_RCX01

# Stock ngccc.py (30/34):
40: lfs     f0, 1524(r30)
44: lis     r9, lbl_80281EC8@ha
48: lfs     f31, lbl_80281EC8@l(r9)     # Hoisted into idle LSU cycle!
4c: addi    r3, r30, 1532
50: fadds   f0, f0, f1
54: addi    r4, r1, 8
58: stfs    f0, 8(r29)
5c: stfs    f31, 8(r1)
60: bl      max__H1Zf_5x_stdRCX01T1_RCX01
```

#### Challenge for Neon:
This identical 2-instruction swap exists in `fn_801b42ac.cpp`. In pure C++98 without `asm("")`, can a data dependence or side-effect prevent `lfs f31` from being hoisted into the LSU slot while `fadds` waits for `lfs f0`?

---

### D. `game/fn_80193624.cpp` (Prologue Move & Register Migration)

#### Status:
32/36 instructions matching (88.9%). All 36 instructions present, exact 8-byte frame.

#### Disassembly Diff:
```asm
# Retail Target:
00: stwu    r1, -8(r1)
04: mflr    r0
08: stw     r0, 12(r1)
0c: mr      r10, r3                     # mr r10, r3 at insn 3
10: lis     r9, lbl_8027CCA8@ha
14: lfs     f13, 2816(r10)              # Read via r10
18: lfs     f0, lbl_8027CCA8@l(r9)

# Candidate Output:
00: stwu    r1, -8(r1)
04: mflr    r0
08: stw     r0, 12(r1)
0c: lis     r9, lbl_8027CCA8@ha
10: lfs     f13, 2816(r3)               # Read via r3
14: lfs     f0, lbl_8027CCA8@l(r9)
18: mr      r10, r3                     # mr r10, r3 at insn 6
```

#### Challenge for Neon:
How to structure the function parameters or initial pointer casts so that `self` is copied to `r10` immediately in insn 3 before any field loads occur?

---

### E. `game/fn_80196c74.cpp` (Return Buffer Address Rematerialization)

#### Status:
27/28 instructions matching (96.4%).

#### Disassembly Diff:
```asm
# Retail Target (Frame size 48 B):
stwu    r1, -48(r1)
mflr    r0
stmw    r30, 40(r1)                     # Only r30, r31 saved!
...
addi    r3, r1, 24                      # Hidden return buffer at r1+24
mr      r4, r30                         # actor
bl      WorldPosition__6CActorCFRC7vector3
lwz     r3, 88(r30)                     # actor->level
addi    r4, r1, 24                      # REMATERIALIZED addi r4, r1, 24!
bl      FluidRegionContaining__6CLevelCFRC7vector3
```

#### Mechanism:
`worldPos` is returned by value and passed by const reference to the next call. GCC 2.95 creates a pseudo for `&worldPos` that spans the `WorldPosition` call boundary, storing it in callee-saved register `r29` (inflating frame from 48 to 56 bytes).
Inserting `__asm__ ("" : : "m"(worldPos))` breaks the live range and matches 100% byte-exact, but inline asm is forbidden.

#### Challenge for Neon:
Is there a pure C++98 expression (e.g. wrapper class, distinct scopes, member method) that prevents GCC 2.95 from preserving `&worldPos` in a callee-saved register across the call?
