# Rescue Brief & Compiler Dissection: `fn_8019A1C0` (51/56 Instructions)

## 1. Summary & Status
- **Unit**: `src/game/fn_8019a1c0.cpp` (`0x8019A1C0` - `0x8019A2A0`, size `0xE0` / 224 B, 56 instructions).
- **Current Best Verified Score**: **51/56 instructions (91.1%)** (`cand_test_natural_with_li.cpp`).
- **All Global Variables Match 100%**:
  - `self` in `r30`
  - `player` in `r31`
  - `sub` in `r29`
  - `result` in `r28`
  - `obj2` in **`r10`** (natively in `global-alloc`!)
  - `descriptor` in **`r8`**
  - `obj` in **`r9`**
- **Residual Mismatch (5 instructions in Basic Block 4, `005c..0074`)**:
  - `thisOffset`: `r0` (ours) vs `r11` (retail)
  - `isNull`: `r11` (ours) vs `r0` (retail)
  - `subfic` reload scratch: `r9` (ours) vs `r7` (retail)

---

## 2. Retail vs. Candidate Assembly Comparison

```text
Offset | Retail Assembly       | Candidate Assembly (51/56) | Analysis
-------+-----------------------+----------------------------+--------------------------------------------
0050   | lwz    r9, 0x260(r31) | lwz    r9, 0x260(r31)      | MATCH (vtable in r9)
0054   | li     r4, 0x0        | li     r4, 0x0             | MATCH (a = 0 in r4)
0058   | lwz    r10, 0x144(r30)| lwz    r10, 0x144(r30)     | MATCH (obj2 in r10!)
005c   | lha    r11, 0x288(r9) | lha    r0, 0x288(r9)       | thisOffset: r11 (retail) vs r0 (ours)
0060   | addi   r8, r9, 0x288  | addi   r8, r9, 0x288       | MATCH (descriptor in r8)
0064   | subfic r7, r10, 0x0   | subfic r9, r10, 0x0        | subfic scratch: r7 (retail) vs r9 (ours)
0068   | adde   r0, r7, r10    | adde   r11, r9, r10        | isNull: r0 (retail) vs r11 (ours)
006c   | mr     r9, r10        | mr     r9, r10             | MATCH (obj in r9)
0070   | add    r3, r31, r11   | add    r3, r31, r0         | input to add (thisOffset)
0074   | cmpwi  r0, 0x0        | cmpwi  r11, 0x0            | compare operand (isNull)
0078.. | (all instructions)    | (all instructions)         | 100% MATCH
```

---

## 3. Discovered Compiler Mechanics

### A. The Natural Allocation of `obj2` (`r10`)
Earlier experiments attempted to use artificial `07.combine` live-range extensions (`temp = thisOffset | 1; result = temp & 1;`), which inadvertently inflated `thisOffset`'s priority in `global-alloc` and pushed `obj2` into `r11`.
When written cleanly with `result = 1;` before `callback`:
`obj2` natively claims **`r10`** in `11.greg`.

### B. The `local-alloc` Tie-Breaker (`thisOffset` vs `isNull`)
From `x.i.lreg`:
```text
;; Register 93 in 9.
;; Register 96 in 0.
;; Register 99 in 11.
```
In `local-alloc.c`:
$$\text{pri}(q) = \left\lfloor \frac{\lfloor \log_2(n\_refs) \rfloor \times n\_refs}{(death - birth) \times size} \times 10000 \right\rfloor$$
- `reg 96` (`thisOffset`): $n\_refs = 2$, $span = 4$, $size = 1 \implies \mathbf{5000}$
- `reg 99` (`isNull`): $n\_refs = 2$, $span = 4$, $size = 1 \implies \mathbf{5000}$

Because their priorities are equal, `local-alloc` uses the tie-breaker `q1 - q2`. Because `thisOffset` was born earlier in the RTL insn list, it is allocated first to **`r0`**, leaving **`r11`** for `isNull`.

### C. Why `subfic` Took `r9` Instead of `r7`
In `reload`:
```text
Spilling for insn 92.
Spilling reg 9.
```
At `insn 92` (`0064: subfic`):
- `vtable` (`reg 93`) died at `0060: addi r8, r9, 0x288`.
- `obj` (`reg 88`) is not set until `006c: mr r9, r10`.
Because `r9` is dead at `0064`, `reload` picks `r9` as the first available register in `REG_ALLOC_ORDER` (`r0, r9, r11, r10, r8, r7`).
In retail, `r0`, `r9`, `r11`, `r10`, and `r8` were ALL busy at `0064`, forcing `reload` onto `r7`.

---

## 4. Best Candidate Source (Score 51/56)
Saved in `/tmp/cand_test_natural_with_li.cpp`.
