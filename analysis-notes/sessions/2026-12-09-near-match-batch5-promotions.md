# Near-match batch 5 promotions — 2026-12-09

This batch had 15 units, chosen because their remaining diffs matched levers from batches 3–4
([batch 3](2026-12-09-near-match-batch3-promotions.md), [batch 4](2026-12-09-near-match-batch4-promotions.md)).
14 matched and were promoted. Each passed all four gates:

- `verify_unit --all` reports OK N/N.
- `asmcheck` reports 0 asm instructions.
- The `main.dol` sha1 check passes.
- The report and dashboard regenerate.

Each commit stages only that unit's `configure.py` line. **fn_801ae968 is still open** (best 55/72, see below).

| Unit | Before → after | Commit | Levers |
|---|---|---|---|
| fn_801ae520 | 125/124 → 124/124 | 7161673 | Hoisted `&lbl` (fn_801ae710) + int-wise copy in/out. Both are needed; int-wise alone scores 80/124. |
| fn_8016de90 | 60/58 → 58/58 | 97f6595 | static inline wrapper on the first call + int-wise copy-in + `Vec3*` temp in the length. All three are needed. |
| fn_8019ac68 | 54/55 → 55/55 | ae141f7 | **Sibling fn_8019af9c template**: FrameStorage struct; mutable constants read once; reused local in f31 frees the zero from r29; tail-order sweep. |
| fn_8019b570 | 53/54 → 54/54 | b715daa | Same template, natural order. |
| fn_801bc8a8 | 109/106 → 106/106 | 9951f0d | if/else arm swap so the shared tail cross-jumps (`bgt`); `nv` assigned inside the condition; inline BuildAngles wrapper; int-wise copy-out. |
| bosses_cnormalyabu1_801b7fc0 | 121/124 → 124/124 | 161b020 | **Variadic `(void*, ...)` declarations → `crclr`**; iterator with an inline `operator!=` keeps the materialised bool; `long long` spacer (a pad *array* gets its slot first). |
| fn_80170598 | 76/78 → 78/78 | fa7833c | `Vec3* last` used across the call stays in r30; inline `operator+=`; **load-order sweep sets FPR assignment** (4 of 72 orders match). |
| fn_801607fc | 64/65 → 65/65 | 9ec4b09 | **`volatile char*` pointer for byte stores**; hoisted `const float*` keeps the address in r30 rather than the value in f31. |
| player_portal_enter | 71/70 → 70/70 | ed0491c | Pointer temp for the copy; second `&forward` gets the PRE `mr r30,r9`; inline wrapper on the first call; `volatile int pad[2]`. |
| player_swim_drift | 67/68 → 68/68 | 1dcc275 | `volatile int dummy[2]`; pointer temp with mixed stores; Y sum computed into a local first flips the `lis` order (permuter); hoisted `const float*`. |
| text_iterator_advance | 78/78 | 3a31422 | text_iterator_format tail reused as-is; **per-store locals decouple load order from store order** (two-list hill-climb). |
| fn_801ba744 | 74/74 | 5baaae0 | **Trivial inline `AsTimer()` hides the alias base from sched1** (permuter); leading Locals struct; zero read through a hoisted pointer. |
| fn_801ab980 | 72/72 | e92c882 | Semantic fix (`!= 0`); a per-arm block-local `const float*`; **identical if/else bodies leave the dead `cmpwi`**; **per-arm stores pinned before a later load, then merged**. |
| fn_801b2040 | 103/104 → 104/104 | 3131a3b | Shared `int one`; y zeroed through another base so cse re-reads it; mutable threshold; `x*x+y*y+z*z`; hoisted `const float*`. |
| fn_801ae968 | 73/72 → best 55/72 | — | **Open.** See below. |

## New levers

### 1. Per-store locals decouple load order from store order (text_iterator_advance)

**Use when** fixing the last pair of stores breaks the register allocation.

**How:**

1. Read every constant into its own local first, even when the same constant is used twice:
   `float f288 = lbl_X; ...`.
2. Do all the stores afterwards, in their own order.
3. Hill-climb the two lists separately. The template is `kit/work/text_iterator_advance/hill2.py`.

**Why it works:**

- The declaration order sets live ranges, which decide allocation.
- The store order sets the sched1 luid, which breaks `rank_for_schedule` ties in sched2.

**Limits:**

- Writing the constants directly into the stores in the same order drops the score to 67/78.
- Declaring the locals `const` defeats the lever. `update_equiv_regs` then moves single-use loads
  back to their use (seen on fn_801ae968).

### 2. Load-order sweep for FPR assignment (fn_80170598)

The order of the component reads sets each value's live range, which sets local-alloc priority.
Sweep the read order the same way you sweep store order.

### 3. Variadic declaration gives `crclr 4*cr1+eq` (bosses_cnormalyabu1)

Retail emits `crclr` before calls to variadic functions. Declare the callee as `(void* out, ...)`.

### 4. `volatile char*` pointer for byte stores (fn_801607fc)

Retail writes `addi r9,r1,56; stb 3(r9)/2(r9)/1(r9)`. Write
`volatile char* rp = range; rp[3] = ...;` to get this. A plain `char` array scores 63/65.

### 5. A trivial inline that returns its argument hides the alias base (fn_801ba744)

`static inline Timer* AsTimer(char* p) { return (Timer*)p; }` stops sched1 from moving a stack
store above a field store. This is the fn_801895c8 `AsVec` mechanism.

The two-set pointer form did *not* work here: cse and flow deleted the dead set.

### 6. Identical if/else bodies leave a dead compare (fn_801ab980)

**Symptom:** retail has a lone `cmpwi r9,0` with no branch after it.

**Fix:** write `if (c) { body } else { identical body }`. The post-sched2 jump pass merges the
two tails and deletes the branch, but leaves the compare in place.

**Related:** storing the result separately in each arm pins the store before a later load, and
cross-jump then merges the stores at the join.

### 7. Pad arrays get their stack slot first (bosses_cnormalyabu1)

`volatile int pad[2]` declared before address-taken scalars pushed those scalars to 16/20.
Use the `long long` spacer (fn_8019c3c8) when the temps must stay at 8/12.

## fn_801ae968: open

The best candidate is `kit/best/fn_801ae968.cpp` at 55/72, the correct size. It uses a shared
`int zero` and struct-typed stores. Most of the function matches; the float block at 0x40–0x8c
does not.

**What is still wrong:**

- Retail loads the constants in the order 514 (r10/f0), 51C (r8/f13), 518 (r9/f12). Ours loads
  518 first.
- `stfs 1432` and `stfs 8(r1)` come before `stb 947`/`stw 608`. Retail has them after.

**What was tried:**

- every `const` combination;
- hoisted pointers;
- the per-store-locals two-list hill-climb (7 seeds);
- a direct grid of 96 variants;
- the permuter.

**Diagnosis:** sched1 issues the 518 load first because it has two dependents (the 594 and 598
stores). The next experiment is to give those two stores separate, non-CSE'd loads.

**Follow-up experiment: giving 594 and 598 separate 518 loads (ruled out).**

Retail loads 518 only once: `stfs f12,1432` and `stfs f12,1428` both come from one `lfs f12`.
The 84 variants tried split into two outcomes:

- **Size changes.** Any variant that keeps two 518 reads emits a fourth `lfs`, giving 292 bytes
  instead of retail's 288. This covers a `volatile` read and a direct label read at the store.
- **Merged back.** Any variant that avoids the extra load is merged into one load before sched1.
  This covers a hoisted pointer, a two-set pointer, a `kd = kc` copy, and re-reading the stored
  field.

The fix probably needs a different source shape for the initialiser, such as a constructor or a
different member-init order. Variants are in `kit/work/fn_801ae968/v12/`.
