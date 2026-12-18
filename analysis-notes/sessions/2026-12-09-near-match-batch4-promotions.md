# Near-match batch 4 promotions — 2026-12-09

These 15 units were chosen because their residual diffs matched levers from batches 2–3
([batch 2](2026-12-09-near-match-batch2-promotions.md), [batch 3](2026-12-09-near-match-batch3-promotions.md)).
All 15 are now matched and promoted. Each promotion passed four checks:

- `verify_unit --all` reported OK N/N.
- asmcheck found 0 asm instructions.
- The `main.dol` sha1 check passed.
- The report and dashboard regenerated.

Each commit stages only that unit's `configure.py` line. This left the user's separate,
uncommitted `view_horizontal_look` flip untouched; the user committed it later as `4bae41c`.

| Unit | Before → after | Commit | Levers |
|---|---|---|---|
| fn_801b2574 | 50/50 | 551451b | **`goto` into the middle of `for(;;)`** (new) + initial value computed in an inline helper + `char**` pointer temp |
| fn_8016e194 | 72/77 → 77/77 | a787f2b | `vector3*` pointer temp for the y/z reads; an `int stop` flag for the mfcr bool; `volatile int pad[2]` after `delta`; hoisted `&lbl` + inline physics re-read |
| fn_8017c5cc | 102/104 → 104/104 | 4f3f92e | pointer temp; `const T* src` declared early for the block copy → `mr r9,r6`; `volatile int pad[2]`; init store-order sweep |
| player_attack_recovery | 62/62 | fe7d29a | **`!(a > b)` instead of `a <= b`** → plain `ble`; member array for base-first `lwzx`; store-order sweep |
| fn_8017dfc0 | 76/80 → 80/80 | e818efd | **inline `bool` member function** keeps the materialised bool (new); first result stored into `best`; `long long` spacer |
| fn_80165fb0 | 79/85 → 85/85 | 7328eaa | `Vec3*` pointer temp keeps a store alive; `x*x + z*z` order |
| fn_80189790 | 62/63 → 63/63 | 26c9a33 | offset pointer kept live; **`do{}while(0)` macro → static inline** (new); int-wise copy-out; tail order sweep |
| fn_8017f8d8 | 102/101 → 101/101 | b81cc01 | **re-read the same variable from memory after a store-free loop** (new); switch case order |
| conditionistrue_19chitbycreature… | 95/93 → 93/93 | 2e5c882 | 16-byte iterator; **nested ifs instead of an early return** (new); one OR condition; `q = &it` inside the loop |
| csun_setup | 71/72 → 72/72 | b5b348c | leading locals struct; mixed pointer stores; **constant read through a hoisted pointer** (new) |
| player_swim_idle | 73/72 → 72/72 | f106dc6 | constant read after the call; `BBox*` temp; **inlined constructor → direct member init** (new) |
| player_heart_absorb | 102/106 → 106/106 | 11751a3 | **`ok2 = ok` copy keeps the CR in `cr4` across the calls** (new); **by-value struct return** (new); pad declaration order |
| fn_801609dc | 99/99 | 06ef07d | separate `Colour` copied whole; **int-widened byte components keep `rlwinm`** (new); computation-order sweep |
| player_swim_input | 63/64 → 64/64 | c6b7360 | hoisted constant address; **shared function-scope float temp** flips FPR priority; mutable extern; ternary min |
| text_iterator_format | 77/77 | 18c072c | store-order hill-climb; **struct-typed field stores (MEM_IN_STRUCT_P)** (new); repeated dead store |

## New levers

### 1. `goto` into the middle of a loop stops loop-invariant hoisting (fn_801b2574)

**Symptom.** Ours hoists the constant `lis` instructions into callee-saved registers, which
gives a larger frame and an extra `stmw`. Retail recomputes them inside the loop.

**Fix.** Use this loop shape:

```cpp
goto test; for (;;) { ...body...; test: if (!cond) break; }
```

The working explanation, not yet confirmed in a dump, is that loop.c won't optimise a loop
entered by a jump into its middle. The `b` to the bottom test also matches retail's layout.

### 2. A `do{}while(0)` macro inflates REG_N_REFS (fn_80189790)

**Mechanism.** The macro body sits between loop notes, so every use inside it is weighted at
loop depth. Here that raised a `lis` pseudo's refs from 3 to 5, which beat a pointer in
global-alloc. The `.lreg` dump confirmed it.

**Fix.** Turn the macro into a `static inline` function. This is the reverse of the batch-2
use of `do{}while(0)` to split a `lis`: the same mechanism works as a lever in both directions.

### 3. An inline `bool` member function keeps a materialised bool (fn_8017dfc0)

**Symptom.** Retail materialises the bool with `li r9,1; andi.; bne; li r9,0; cmpwi r9,0`.

**Fix.** Do the test through `struct Flags { bool Has(unsigned m) const { return (v & m) != 0; } }`.
A `bool` local or a `static inline` free function still branches straight on `andi.`.

### 4. Re-read the same variable after a store-free loop (fn_8017f8d8)

**Fix.** Re-assign the variable from memory after the loop, as `p = *(int**)(self+0x144);`.

**Mechanism.** gcse PRE then copies the *load* rather than the earlier compare's CC result:

- `mcrf` becomes `mr`.
- The `== 0` test folds into `subfic/adde`.

**What does not work.** A separate local, or a `bool`.

### 5. Nested ifs instead of an early return (conditionistrue)

**Symptom.** Ours emits `li r3,0; b` on the fall-through path.

**Mechanism.** With `if (r == 0) return r;` on that path, cse1 knows `r == 0` there and
rewrites the return to `li r3,0`.

**Fix.** Put the body inside `if (r != 0) {…}`. The return is then reached only by a branch to
its own label, so it stays the shared `mr r3,r31`.

### 6. Read a constant through a hoisted pointer to keep it after member stores (csun_setup)

**Mechanism.** A direct read of an extern float is a fixed-address scalar MEM.
`fixed_scalar_and_varying_struct_p` declares it independent of struct stores through `this`, so
sched1 hoists the `lfs`. Dropping `const` does not help. A read through
`const float* p = &lbl;` has a varying address, so it stays ordered after the stores.

### 7. Struct-typed field stores free a later load (text_iterator_format)

**Mechanism.** Writing fields through a small struct makes the stores MEM_IN_STRUCT_P. The
`_g_Game` scalar load then no longer has a false dependency on them, and drops the 2-cycle
store→load latency wait.

This is the same alias.c rule as lever 6, used in reverse. The sibling `text_iterator_advance`
has the same blocker.

### 8. `ok2 = ok` copy keeps a compare in a CR across calls (player_heart_absorb)

**Pattern.**

```cpp
int ok = 1;
if (call() == 0) ok = 0;
if (ok) { calls…; }
int ok2 = ok;
if (ok2) return;
```

**Mechanism.** The copy stops cse from proving the second test true. The second test can still
reuse the first compare's CR, so that CR stays live across the calls and goes to `cr4`, with
the `mfcr`/`mtcrf` save and restore.

### 9. A by-value struct return gives a fresh `addi r3,r1,8` (player_heart_absorb)

Declare the callee as returning `Vec3`. The mangled name has no return type, so the symbol does
not change. `Vec3 v = f(self);` passes the hidden return slot as a fresh `addi`, where
`f(&v)` gives `mr r3,rN`.

### 10. Smaller ones

- **Direct member init (player_swim_idle).** Replace an inlined constructor with direct member
  assignments to get `stw rX,N(r1)` stores instead of stores through the `this` pseudo.
- **Int-widened byte components (fn_801609dc).** Write `int g = (raw >> 8) & 0xFF;` to keep
  `rlwinm`. Storing straight into a byte field gives `srwi`.
- **Plain `ble` for a float compare (player_attack_recovery).** `!(a > b)` gives a single `ble`;
  `a <= b` adds NaN handling with `cror; bso`.
- **Shared function-scope float temp (player_swim_input).** Reusing one float for two values
  raises its refs and live length, which flips FPR priority against a constant. This is the
  same family as the fn_80196f8c shared-`tmp` lever.
- **Loose frame pad.** `volatile int pad[2]` gives a +8 frame (fn_8016e194, fn_8017c5cc,
  player_swim_input). Where it is declared matters: placed before an address-taken local, it
  moves that local's slot.
