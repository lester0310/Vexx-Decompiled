# Near-match queue promotions — 2026-12-08

Source: the ranked same-size queue in [stock-sweep-2026-12-08.md](stock-sweep-2026-12-08.md)
(first 15 rows). Each promotion below passed every gate under stock SN ProDG 3.9.3:
`verify_unit.py game/<unit> --all` N/N, `asmcheck.py` 0, and
`ninja && sha1sum -c config/GJXP51/build.sha1` (`main.dol: OK`).

| Unit | Function | Before | After | Commit |
| --- | --- | ---: | ---: | --- |
| `fn_801b263c` | `fn_801B263C` | 37/51 | **51/51** | `a26e07a` |
| `fn_8019aa64` | `fn_8019AA64` | 112/129 | **129/129** | `a26e07a` |
| `fn_801abc10` | `fn_801ABC10` | 75/85 | **85/85** | `f64318f` |
| `fn_8017c76c` | `fn_8017C76C` | 117/128 | **128/128** | `f64318f` |
| `fn_8016d41c` | `fn_8016D41C` | 74/80 | **80/80** | `449b383` |
| `fn_801b49c8` | `fn_801B49C8` | 56/58 | **58/58** | `ac4cb10` |
| `player_angle_smoothing` | `fn_80117474` | 31/38 | **38/38** | `18cc10d` |
| `fn_8015ce34` | `fn_8015CE34` | 21/32 | **32/32** | `18cc10d` |
| `fn_8015cf2c` | `fn_8015CF2C` | 21/32 | **32/32** | `18cc10d` |
| `fn_8015d024` | `fn_8015D024` | 21/32 | **32/32** | `18cc10d` |
| `fn_8019af9c` | `fn_8019AF9C` | 45/53 | **53/53** | `18cc10d` |
| `fn_801ade40` | `fn_801ADE40` | 19/28 | **28/28** | `93cb27c` (2026-12-09) |
| `fn_801ae710` | `fn_801AE710` | 144/150 | **150/150** | `eafc4ff` (2026-12-09) |
| `player_shadow_energy` | `fn_80188468` | 83/89 | **89/89** | `09908d5` (2026-12-09) |

## Levers

### fn_8019aa64 — store/load ordering in a direction normalize
1. Compute `dx2`/`dz2` into locals before any store (125/129).
2. Store x as a plain float lvalue (`*(float*)dir = dx2;`) while y and z stay struct
   members; the untyped store moves ahead of the dz `fsubs` (127/129).
3. Declare the threshold as `extern float lbl_8027D500[1];` and read `lbl_8027D500[0]`.
   As an array element the load can no longer move above the y/z stores (129/129).
   `*(float*)((char*)&lbl + 0)` and a local `struct { float v; }` wrapper also match.
Ruled out: `const` threshold, `(&lbl)[0]`, pointer-local y/z stores, store reordering,
an inline `Set()` helper, a temporary `Vec3` copy.

### fn_801b263c — shared null test plus pointer copy
Playbook §2.4 pattern: one `int isNull = (m == 0)` shared by all four id checks, plus a
`Mode* m2` copy born after the first guarded load, set to `m` for the 27/28 checks,
invalidated before the 24 check and touched afterward. Keeps retail's `mr r11,r9`.

### fn_801abc10 — frame wrapper and argument-register order
- 48-byte frame: wrap the pair and its padding in one local struct
  (`struct { Pair pair; int pad[2]; } fr;`) so `pair` stays at 8(r1). A separate
  `volatile int pad[2]` gets the size but moves `pair` to 16(r1).
- Retail sets up `fn_80253ECC` as `fmr f1; mr r3; mr r4`. Argument moves follow parameter
  order on ties, so declare it `void fn_80253ECC(void*, float, void*)`.

### fn_8017c76c — FPR placement in a normalize
Split the sum of squares (`t = x*x; t += y*y; sq = t + z*z;`) to keep it in f0; define
`sx, sy, sz` in order; share one function-scope `inv` across both normalization paths
(existing "shared inverse variable" lever).

### fn_8016d41c — mutable constant
`extern float lbl_802A7A3C;` (no `const`) loaded right before the `fn_80196F8C` call.
Same lever as `fn_8016cd20`.

### fn_801b49c8 — scheduler single-set (birthing) boost
`adjust_priority()` in `haifa-sched.c` raises a ready insn to max priority when it sets a
live register with `REG_N_SETS == 1` (`birthing_insn_p`). With a one-argument fallback
call, `mr r5,r31` was the only set of r5 and jumped ahead of `li r4,6`. Passing all three
arguments (`return fn_800D3F30(thisPtr, arg2, arg3);`) adds a second set of r5 that reload
deletes as a no-op, removes the boost, and restores source order.

### fn_8015ce34 / fn_8015cf2c / fn_8015d024 — dead reassignment keeps reloads
Pass the 0x5C/0x60 fields directly to `fn_80130264` and add a dead `a = b = 0;` after
the earlier use. CSE keeps the field reloads; post-reload CSE turns them into the
retail `fmr` copies.

### player_angle_smoothing (fn_80117474) — float-first parameters
Floats first in the parameter list (`current, target, fraction, result, steps`) puts the
incoming FPR copies before the pointer copy, matching the retail prologue. Register
assignment is unchanged (floats in f1–f3, pointer/int in r3/r4). Also a 32-byte local pad
for the frame and a local copy of `current` for the f30/f29 allocation.

### fn_8019af9c — mutable constants read early
Declare both constants mutable (`extern float`), read them into locals once, before the
vector stores; the loads then keep a memory dependence on the vtable store as in retail.

### fn_801ade40 — alias asymmetry decides a sched2 store tie (2026-12-09)
The 26/28 source (loop-note barriers, mutable `lbl_8028116C`, `zero` local,
`fn_802547A8` returning `void*`) already gets retail's order out of sched1:
`stfs 0x2d0; addi r4; stw 0x260`. sched2 then breaks the tie between the two
stores on `depend_count` in `rank_for_schedule`: the vtable store is the last
use of r9, and a CALL_INSN adds anti-deps on the last uses of every call-used
register without clearing them, so `fn_801ADEB0` depends on it. The 0x2d0
store's f0 use is cleared by the second `lfs f0`, so it has one fewer
dependent and loses.

Fix: make the two stores differ in priority instead. Store the vtable through
a struct field (`((VtableSlot*)self)->vtable = pv;`), keep the 0x2d0 store a
plain `*(float*)` scalar, and read `lbl_8028116C` directly instead of `*pw`.
`fixed_scalar_and_varying_struct_p` in `alias.c` then rules out the vtable
store against the constant load, so only the 0x2d0 store feeds it and gets the
longer critical path. Reading through `*pw` defeats this (the address varies),
but `pw = &lbl_8028116C` must still be taken early: without it CSE does not
hoist the high part and the score drops to 18/28.

A real-class constructor (base ctor, compiler vptr store, mem-initializers,
allocator temp with a user-declared `Alloc() {}`) reached only 21/28.

### `fn_801ae710` — hoisted constant address moves the `lis` out of sched1's view

Only the scale block (`loc.delta *= 5.0f`) differed. Written y, x, z, the schedule
matched retail but y/z swapped FPRs (ours y=f11/z=f12, retail y=f12/z=f11). Each
component is one local-alloc quantity {load, mul, add} with 7 refs, so priority is
decided by span alone: in sched1's order y spanned 40 half-insns and z 38, so z won
f12. Written y, z, x, the FPRs were right but the x/z loads stayed in z, x order.
sched2 keeps sched1's order there, because the two loads tie on priority and
dependent count and fall back to LUID.

Loop notes cannot add refs here. Any barrier in the block would stop the argument
`mr`s from being hoisted. `REG_N_REFS` is recounted from real insns just before
local-alloc. So the fix had to change sched1's order.

Fix (found by `decomp-permuter`, C-mode session `fn_801ae710`): take the constant's
address early, next to `pneg5`, and read through it in the scale block:

```cpp
const float* pfive = &lbl_80281364;   // before Player__6CLevelCFi
...
float five = *pfive;
loc.delta.y *= five;
loc.delta.x *= five;
loc.delta.z *= five;
```

The `high(lbl_80281364)` pseudo is now set in an earlier block, so sched1's view of
the scale block has no `lis`. The 5.0f load issues at t1 and the y load moves after
`mr r3`. Local-alloc's `update_equiv_regs` then sees a multi-block, set-once/use-once
register with a `REG_EQUIV` constant. It re-inserts the `lis` just before the 5.0f
load (`local-alloc.c` ~1010). y's span is now no longer than z's, and y keeps the lower
quantity number, so y takes f12. sched2 runs on the hard-register RTL, which has the
`lis` back in the block, and reproduces retail's order exactly.

### `player_shadow_energy` — hoisted constant address plus a deleted-copy spacer

Starting point: 83/89, with y/z FPRs swapped (ours y=f0/z=f13, retail y=f13/z=f0). The cached
`int idx` before the scale block left a deleted `mr r5` copy between the x store and the
y load. That kept x from conflicting with y, but y and z then tied at 4 refs over 4 insns,
and y won on quantity number.

Two changes give 89/89 (the second found by `decomp-permuter`, C-mode session
`player_shadow_energy`):

1. Drop the cached `idx` and take `&lbl_8027C2C4` in the entry block
   (`const float* pscale = &lbl_8027C2C4;` ... `float scale = *pscale;`). This is the
   `fn_801ae710` lever. sched1 sees no `lis` in the scale block, and `update_equiv_regs`
   re-inserts it before local-alloc. With x and y conflicting again, x now outranks y.
   Local-alloc then gives x f0, y f13 (conflicts with x) and z f0, which is retail.
2. Step 1 removes the `lis` from `sub`'s live range in the scale block, so `sub`'s live
   length drops from 20 to 19. Global-alloc then ranks `sub` (8/19 = 0.421) above `pv8`
   (30/72 = 0.417), and they swap r30/r31. Reading the first call's index into
   `int idx0` between the `pv8->y` and `pv8->z` zero stores adds a `mr r5` copy inside
   `sub`'s range. Reload deletes it, and `sub` is back to 20 insns (0.400), so `pv8` keeps r31.

## Not yet matched

  Dropping `const` on each constant, alone and in pairs, stays at 144 or lower.
- `correctworldandheartcounters` 121/123 — retail orders `cmpwi r11,0; li r31,0`. The
  hoisted `li` has no dependences in either schedule pass, so retail needs a barrier such
  as a loop note between the compare and the conditional jump. About 60 probes
  (`do{}while(0)`/`for(;;)break` in every slot, goto, bool temps) reached 116–121.
