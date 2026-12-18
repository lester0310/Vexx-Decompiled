# Near-match batch 2 promotions — 2026-12-09

Second batch of 15 units chosen from the stock-sweep queue
(`stock-sweep-2026-12-08.md`) whose residual looked like a lever from batch 1
(`near-match-queue-promotions-2026-12-08.md`). All 15 matched.

Every promotion passed `verify_unit --all`, `asmcheck` (0), the full `ninja`
build with `main.dol: OK`, and the report/dashboard step. Each commit holds only
the unit's source and its `configure.py` line (plus one `splits.txt` line for
`fn_801ba86c`).

| Unit | Function | Before | After | Commit |
| --- | --- | --- | --- | --- |
| `fn_801bc54c` | `fn_801BC54C` | 112/115 insns | **115/115** | `43ea5db` |
| `fn_801a3a8c` | `fn_801A3A8C` | 78/76 insns | **76/76** | `3aba094` |
| `player_death_trigger` | `fn_80188234` | 51/52 insns | **52/52** | `99c976c` |
| `fn_801b13b0` | `fn_801B13B0` | 164/165 insns | **165/165** | `e9b4d9b` |
| `fn_80189be4` | `fn_80189BE4` | 86/85 insns | **85/85** | `3b36b6a` |
| `player_cliff_climb_up` | `fn_80169B70` | 75/76 insns | **76/76** | `16ce104` |
| `fn_801b3dd4` | `fn_801B3DD4` | 48/50 insns | **50/50** | `0446878` |
| `fn_801ba86c` | `fn_801BA86C` | 95/98 insns | **98/98** | `b4f26f8` |
| `fn_801b2cf4` | `fn_801B2CF4` | 87/90 insns | **90/90** | `109599e` |
| `fn_8019c3c8` | `fn_8019C3C8` | 113/115 insns | **115/115** | `fa38b20` |
| `fn_801b0edc` | `fn_801B0EDC` | 169/172 insns | **172/172** | `2ab87a4` |
| `fn_8017e384` | `fn_8017E384` | 97/98 insns | **98/98** | `c8e904a` |
| `fn_801af0f4` | `fn_801AF0F4` | 58/59 insns | **59/59** | `6af18f1` |
| `fn_80179810` | `fn_80179810` | 86/88 insns | **88/88** | `d026191` |
| `fn_801895c8` | `fn_801895C8` | 38/40 insns | **40/40** | `65702d3` |

"Before" is compiled/retail instruction count from the stock sweep (size
differed for all of these).

## Levers reused from batch 1

- **Constant read once into a local** (keeps the value in a callee-saved FPR
  instead of an address register): `fn_801bc54c`, `fn_801a3a8c`, `fn_801b13b0`,
  `player_cliff_climb_up`.
- **Hoisted constant address** (`const float* pk = &lbl;`): `fn_801b13b0`,
  `player_cliff_climb_up`, and `player_death_trigger` (both of two adjacent
  constants, see below).
- **Pointer temps** (`T* p = &local; p->member` stores, mixed with direct
  stores): `player_death_trigger`, `fn_8019c3c8`, `fn_8017e384`.
- **Inline `Vec3` member operators** through `this` (mixed `8(r1)` /
  `4(r31)` addressing, `y*y`-first `fmuls`/`fmadds` chain from
  `x*x + y*y + z*z`): `fn_801bc54c`, `fn_801b2cf4`, `fn_80179810`.

## New levers

### Frame size and stack-slot order

- **Address-taken scalar temps get slots last.** Temps whose address escapes
  (e.g. arguments bound to `const T&` for `x_std::max`) are ADDRESSOF and get
  stack slots in `purge_addressof`, in the order their address first escapes.
  Any ordinary local, including a pad, is placed before them. Fixes:
  - `fn_801b13b0`, `fn_801ba86c`, `fn_8017e384`: declare every temp in one
    leading locals struct, e.g. `struct { float t0; float t1; float pad; } loc;`,
    and pass `loc.t0` etc.
  - `player_cliff_climb_up`: retail has unused space *after* the temps. Build
    the temps plus the pad as a struct inside a `static inline` helper, called
    from the initializer of the object that must come first in the frame.
  - `fn_8019c3c8`: allocators written as default-argument temporaries reproduce
    retail's slot order. An 8-byte spacer slot comes from `long long spacer;`
    read as `((char*)&spacer)[4]` in a two-variable cycle after the last
    escaping use. The cycle survives cse1's trivially-dead pass, so the slot
    is assigned; flow then deletes the cycle, so no code is emitted.
- **Unused local after the live aggregate** (`fn_801bc54c`): `Vec3 unused;`
  declared right after the live `Vec3` adds 16 bytes. Declared before it, the
  size changes differently. `fn_801a3a8c` used `float stack_pad[8];` (7 also
  works, 6 does not); `fn_80179810` used `float pad[6];`.

### Keeping copies the compiler would remove

- **Pointer copy plus two dead stores** (`fn_80189be4`, reused in `fn_8019c3c8`).
  Retail's extra callee-saved `mr` comes from `T* b = a;` with two dead stores:
  1. `a = 0;` inside the conditional block stops gcse copy propagation from
     replacing `b` with `a` at the join.
  2. `a = 0;` at the end of the outer block makes `a`'s last use later, so cse
     `make_regs_eqv` keeps `a` as the primary register.

  Flow deletes both stores.
- **Repeat the address expression** (`fn_801b0edc`). Writing `self + 0x580`
  again instead of reusing a pointer temp makes gcse PRE insert a copy of the
  register that already holds it, which is retail's `mr`.
- **Re-read a member behind `do {} while (0)`** (`fn_801b0edc`). The loop note
  ends cse1's extended-block path, so cse1 cannot fold the second read. PRE
  then removes it with a register copy (`mr r11,r9`) that survives. This works
  where the dead-store lever cannot, i.e. when the use is inside the
  conditional block.
- **Repeated global `lis` not merged** (`fn_801a3a8c`, found by the permuter).
  An empty `do {} while (0)` between uses of the same global address stops CSE
  from merging the last `lis` into the earlier pseudo, which gives retail's
  second address register.
- **Reload of a just-stored stack value** (`fn_80179810`). Retail shows
  `stfs fA ... fmr fB,fA`. Read the value through a single-use pointer at a
  nonzero offset (`(&s.y)[-1]`, or `p->y` with `p = &s`):
  - cse forwards `(mem (reg p))` but not `(mem (plus p k))`, so the load
    survives to sched1 and is ordered after the store;
  - combine folds the address back to `r1`-relative;
  - reload_cse turns the load into the `fmr`.

### Branch shape

- **If/else kept alive with a two-set temp** (`fn_801b3dd4`, `fn_801af0f4`).
  jump.c turns `if (c) x = a; else x = b;` into `x = b; if (c) x = a;` when the
  then-arm is one instruction. Write the then-arm as `tmp = mem; x = tmp;`,
  with `tmp` a function-scope variable assigned again *after the join*. With
  two sets, cse cannot merge the arm into one instruction, so the if/else
  survives and combine folds it later. A second set inside the else-arm or
  before the `if` does not work.
- **Literal constant blocks the same rewrite** (`fn_801ba86c`). A `0.0f`
  literal gets a REG_EQUAL note from cse, which also stops jump.c from moving
  the else value up, and the `lis` is re-emitted at each use instead of held in
  a callee-saved register. Retail's named label then needs a literal-ownership
  split: `.rodata start:0x80282A20 end:0x80282A24` for this unit, as for
  `fn_801667e0`.

### Scheduling and allocation

- **Ignored-result callee declared with a return value** (`fn_801b0edc` with
  `int`, `fn_8017e384` with `Mat4*`, found by the permuter). This flips the order of the
  argument moves before the call in sched2 (r3 vs r4 or f1). `fn_801b13b0` used
  the same idea on a virtual call to stop cross-jumping from merging two
  `add/mtlr/blrl` tails.
- **Two adjacent constant `lis` overlapping** (`player_death_trigger`).
  sched1 moved one constant's `high` above the consumer of the other, so they
  could not share r9. Hoisting both constant addresses fixes it; hoisting one
  is not enough.
- **sched1 store priority** (`fn_8017e384`). A store that is the last use of a
  register gets weight 0 and goes first; other ties follow source order. Write
  the zero stores in descending address order with the store that kills `zero`
  last.
- **const vs mutable extern** (`fn_801b3dd4`). A mutable extern float gives
  its `lfs` a true dependence on an earlier float store in sched2, while
  `const` lets it move above. `extern const` loses its read-only flag (`/u`)
  when read inside an inline function (`fn_801ba86c`).
- **Operand order of indexed loads and the copies in front of them.**
  `struct Arr { float v[3]; }` member indexing gives `lfsx` with the base
  first (`fn_801af0f4`); an inline `at()` member does the same for `lwzx`
  (`fn_8019c3c8`). Splitting `index -= 1; index %= 3;` makes the two share a
  register (`fn_801af0f4`). Operand caching inside an inline compound operator
  (`float ox = o.x, oy = o.y, oz = o.z;` before storing to `this`) removes the
  alias dependency, so all operand loads come before the stores
  (`fn_801b2cf4`).

### Pointer base hidden from alias analysis (`fn_801895c8`)

- **Reassign the pointer twice.** Before the result block, write
  `p = (T*)self; p = (T*)(self + off);`. cse cannot treat the second set as a
  no-op, so `a->y` and `a->z` are loaded again. Flow deletes the dead middle
  set, but at sched1 the pointer is still set twice, so alias analysis gives it
  no known base, and the reloads stay after the stack stores, as in retail.
  Post-reload cse removes the duplicate `addi`. Since the base is unknown, all
  `a` reads must come before the stores in source: compute each component into
  a float local first.
- **Pointer initialisers through a trivial `static inline`** (found by the
  permuter). `vector3* p = AsVec(self + off);` fixed an r8/r10 swap between
  `a` and `&res`. The likely cause is the inlined return value's extra pseudo
  copy changing register numbering; not confirmed with a dump.
- Caching `a->y` in a local before the z subtraction set the FPRs (`a->y` f13,
  `b->x` f0).
