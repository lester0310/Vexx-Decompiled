# Rescue Brief: `game/player_shadow_energy.cpp` (82/89 insns, 92.1%)

**Compiler:** SN Systems ProDG 3.9.3 (PowerPC 750, GameCube) `-O2 -G0 -lang=c++`  
**Strict Constraint:** Pure ISO C++98, NO inline asm, NO register pins (`register ... asm("rN")`), NO empty asm barriers.

---

### 1. Overview & Verification Status
- **Target Unit:** `src/game/player_shadow_energy.cpp`
- **Symbol:** `fn_80188468` (`0x80188468` - `0x801885CC`, retail size: 89 insns, 356 B)
- **Stack Frame:** Exact 104 B (`stwu r1, -104(r1); stfd f31, 96(r1); stmw r29, 84(r1); stw r0, 108(r1)`)
- **Current Score:** **82 / 89 matching instructions (92.1%)**
- **Match Status:** Lines 0..29 match 100%, lines 37..88 match 100%. Only lines 30..36 (7 instructions) differ solely in instruction scheduling order.
- **DOL SHA-1 Verification:** Matches baseline GameCube DOL `8b48e23a123a4a5509f5ee924bda11bfc780b76e: OK`.

---

### 2. Assembly Comparison (Lines 24..38)

```asm
RETAIL (89 insns):                       CANDIDATE (Trial 2, 89 insns):
24: lis     r9, 0                        24: lis     r9, 0
25: lfs     f0, 8(r1)                    25: lfs     f0, 8(r1)
26: lfs     f12, 0(r9)                   26: lfs     f12, 0(r9)
27: mr      r4, r30                      27: mr      r4, r30
28: lwz     r5, 2660(r29)                28: lwz     r5, 2660(r29)
29: addi    r3, r1, 24                   29: addi    r3, r1, 24
30: fmuls   f0, f0, f12                  30: lfs     f13, 4(r31)       <<< MISMATCH (hoisted load)
31: stfs    f0, 8(r1)                    31: fmuls   f0, f0, f12       <<< MISMATCH
32: lfs     f13, 4(r31)                  32: stfs    f0, 8(r1)         <<< MISMATCH
33: lfs     f0, 8(r31)                   33: fmuls   f13, f13, f12     <<< MISMATCH
34: fmuls   f13, f13, f12                34: lfs     f0, 8(r31)        <<< MISMATCH
35: fmuls   f0, f0, f12                  35: stfs    f13, 4(r31)       <<< MISMATCH
36: stfs    f13, 4(r31)                  36: fmuls   f0, f0, f12       <<< MISMATCH
37: stfs    f0, 8(r31)                   37: stfs    f0, 8(r31)
38: bl      <fn_801EBA34>                38: bl      <fn_801EBA34>
```

---

### 3. Diagnosis & Compiler Mechanism

#### A. Register Allocation Parity (Solved)
In naive C++ (`loc.v8 *= scale`), `local-alloc.c` assigns `f13` to `loc.v8.x` and `f0` to `pv8->y` because `loc.v8.x` has a live range that spans across the argument setup `mr r4, r30; lwz r5; addi r3`.
In **Trial 2**, by evaluating:
```cpp
float scale = lbl_8027C2C4;
float y = pv8->y;
loc.v8.x *= scale;
float z = pv8->z;
pv8->y = y * scale;
pv8->z = z * scale;
```
the allocator priority equation `(floor_log2(refs) * refs * size) / (death - birth)` balances, matching retail's exact register assignment:
- `f0`: `loc.v8.x`
- `f12`: `scale` (`lbl_8027C2C4`)
- `f13`: `pv8->y`
- `f0`: `pv8->z`
- `f31`: `zero` (`lbl_8027C2C8`)

#### B. The Residual Haifa Scheduler Hoisting Gap
- In retail, `loc.v8.x` multiplication (`fmuls f0, f0, f12`) and store (`stfs f0, 8(r1)`) happen **before** `lfs f13, 4(r31)` is issued.
- In Candidate Trial 2, because `float y = pv8->y` is declared before `loc.v8.x *= scale`, the instruction scheduler (`sched1`) notices that `lfs f13, 4(r31)` is ready and hoists it into the latency slot right after `addi r3, r1, 24`.
- If `float y = pv8->y` is placed *after* `loc.v8.x *= scale`, the scheduler does not hoist the load, but `local-alloc` inverts `f0` and `f13`.

---

### 4. Next Experimental Levers for 89/89
1. **Pointer alias barrier:** Access `pv8` through a volatile pointer or intermediate pointer cast after `loc.v8.x` store to force strict sequencing.
2. **Intermediate vector method / copy:** Test if `loc.v8` was scaled via an inlined member method `loc.v8.Scale(scale)` or copy constructor where the front-end AST order naturally serializes X before loading Y.
3. **Compound block encapsulation:** Wrap `loc.v8.x` update in a separate inner scope `{ loc.v8.x *= scale; }` with pointer rebind.
