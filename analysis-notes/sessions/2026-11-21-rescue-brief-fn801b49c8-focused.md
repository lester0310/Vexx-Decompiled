# Neon Round 4: Diagnostic Data for `fn_801b49c8.cpp` (57/58 insns)

Compiler: SN Systems ProDG 3.9.3 (PowerPC 750, GameCube) `-O2 -G0 -lang=c++`
Strict Constraint: Pure ISO C++98, NO inline asm, NO register pins (`register ... asm("rN")`), NO empty asm barriers.

---

## 1. Massive Success on Neon's Advice:
- **`fn_801b0078.cpp` (36/36 insns)**: **MATCHED & PROMOTED** (Haifa LIFO rotation).
- **`fn_8019331c.cpp` (53/53 insns)**: **MATCHED & PROMOTED**!
  Declaring `x_strncpy` returning `char*` and passing `arg2` as `const char*` immediately flipped `li r5, 127` before `addi r3, r1, 8`, achieving an exact bit-perfect 53/53 match!
- **Total complete units in project:** **1,403 complete units**.

---

## 2. Sole Remaining Focus: `game/fn_801b49c8.cpp` (57/58 insns, 98.3%)

Only a single 1-instruction swap remains in the entire 58-instruction function:

### Assembly Diff:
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
  ... (lines 23..57 are 100% IDENTICAL)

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
  ... (lines 23..57 are 100% IDENTICAL)
```

---

## 3. Results of Tests on Neon's Advice for `fn_801b49c8`:

1. **Reverse argument emission in `load_register_parameters`:**
   In GCC 2.95 `calls.c`, `load_register_parameters` emits register moves in reverse argument order:
   - Call has 4 arguments: `r3 = p + offset1`, `r4 = 6`, `r5 = p`, `r6 = val`.
   - Reverse order emits: `r6 (val)` -> `r5 (mr r5, r31)` -> `r4 (li r4, 6)` -> `r3 (p + offset1)`.
   - Because `r5` is emitted *before* `r4`, `mr r5, r31` receives a lower `INSN_LUID` than `li r4, 6`!
   - Since both have identical priority (1-cycle ALU op with 0 latency to `blrl`), `rank_for_schedule` falls back to `INSN_LUID`, choosing `mr r5, r31` first.

2. **Inline Wrappers Tested:**
   - Tested wrapping in `DispatchVFunc(vtable, p + off, 6, p, val)`: still emitted `mr r5, r31` then `li r4, 6`.
   - Tested reordering wrapper arguments to `Dispatch(vtable, self, val, mode, offset)`: still emitted `mr r5, r31` then `li r4, 6`.
   - Tested default argument `int mode = 6` in a helper struct: still emitted `mr r5, r31` then `li r4, 6`.

3. **Evaluation Order Expressions Tested:**
   - Comma operator `(p, 6)`: no change.
   - Separate variables `void* me = thisPtr;`: no change.
   - Direct pointer without `char*` cast: no change.
   - `arg3 - 2` / `(arg3 == 8) ? 6 : 0`: `cse` folds constants, but `load_register_parameters` still emits `r5` then `r4`.

---

## 4. Specific Question for Neon:

Since `load_register_parameters` naturally emits `r5` (`mr r5, r31`) before `r4` (`li r4, 6`), what C++98 pattern caused retail to emit `r4` (`li r4, 6`) before `r5` (`mr r5, r31`)?
- Was `6` passed to an inlined function or constructor that precomputed it into a pseudo *prior* to `load_register_parameters`?
- Or did retail call a virtual method that has a default parameter `mode = 6` or takes parameters in a different signature?
- What exact C++ pattern can force `li r4, 6` to receive a lower `INSN_LUID` than `mr r5, r31`?
