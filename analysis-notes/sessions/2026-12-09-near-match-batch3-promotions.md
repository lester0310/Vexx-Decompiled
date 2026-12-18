# Near-match batch 3 promotions — 2026-12-09

This batch was 15 units picked because their residual diffs looked like levers from batch 2
([near-match-batch2-promotions-2026-12-09.md](near-match-batch2-promotions-2026-12-09.md)).
All 15 are now matched and promoted. So are the backups `fn_8019e5bc` and
`chudlinkevent_apply`. Every promotion passed:

- `verify_unit --all` gives OK N/N;
- asmcheck finds 0 asm instructions;
- the `main.dol` sha1 check passes (`8b48e23a…`);
- the report and dashboard regenerate.

| Unit | Before → after | Commit | Levers |
|---|---|---|---|
| fn_8016e51c | 101/103 → 103/103 | 9921057 | two-set temp (fn_801af0f4) + `Vec3* p = &v` pointer temp for zero-init; both needed |
| fn_80196c74 | 29/27 → 27/27 | bd1062e | **static inline wrapper on the first call** (new) + pointer temp mixed stores + `== 0` bool + declaration order |
| fn_801aed2c | 141/141 → 141/141 | 4c725ef | **inverted early-out** (new) + early field read + leading locals struct + `Mat4*` temp + store-order hill-climb |
| fn_80170358 | 89/87 → 87/87 | cc4910a | **int-wise stack vector copy** (new) + `x*x + z*z` order |
| fn_801aef60 | 103/101 → 101/101 | 2a2a124 | int-wise copy in; copy-out loads all three words first, then stores |
| cspawnonlevelreloadlinkevent_apply | 104/102 → 102/102 | d3c26dc | int-wise copy; `Pair` 2-int block copy; `char**` pointer gives `lwzu`; NarrateLink takes a 4th `%s` argument |
| fn_8016062c | 118/116 → 116/116 | fc25f07 | inline dynamic cast (fn_80189be4); repeated address expression → PRE `mr`; int-wise copy |
| fn_801a330c, fn_801a33e8 | 55/55 → 55/55 | 823f0b3 | `0.0f` literal passed to `GetEffectiveTime(zero)` + 4-byte `.rodata` splits (0x8027F910, 0x8027F924). REG_EQUIV doubles live_length(zero), so t1 wins f31 |
| player_swim_surface | 73/74 → 74/74 | 5c0d198 | (promoted by the user) |
| fn_8019ad44 | 149/150 → 150/150 | ec6324f | (promoted by the user) |
| fn_8016eac8 | 91/94 → 94/94 | 1aa2900 | (promoted by the user) |
| fn_8017ad40 | 98/98 → 98/98 | 5ab537b | cache `rhs.y`/`rhs.z` in the compound operators; `x*x + y*y + z*z` sqrt order |
| fn_8015c578 | 73/76 → 76/76 | c855de4 | (promoted by the user) |
| fn_80179970 | 58/58 → 59/59 | fe5b1ed | (promoted by the user) |
| fn_8019e5bc (backup) | 84/85 → 85/85 | c4490e1 | (promoted by the user) |
| chudlinkevent_apply (backup) | 118/118 | 6ad5502 | (promoted by the user) |

## New lever 1: int-wise element copy of a stack vector (direct `N(r1)` stores)

**Symptom.** Retail writes a stack `Vec3` with `stw rX,8(r1)` / `12(r1)` / `16(r1)`. Ours first
does `addi r11,r1,8` and then stores through `0/4/8(r11)`.

**Mechanism.** A whole-struct copy (`v = *(Vec3*)src`) is expanded by `emit_block_move` with a
single base address. That address is a register holding `&v`. Separate element assignments,
each to `&v + k`, fold into `(plus r1 k)` addresses instead.

The elements have to be copied as `int`. Copies as `float` become `lfs`/`stfs` and change the
size.

```cpp
const int* s_ = (const int*)(self + 0x108);
((int*)&v)[0] = s_[0]; ((int*)&v)[1] = s_[1]; ((int*)&v)[2] = s_[2];
```

**Copy-out variant** (stack to heap, fn_801aef60). Load all three words into locals first,
then store them in order. If each word is stored right after its load, the loads and stores
interleave differently from retail.

**When to leave the struct copy alone.** Some copies already use retail's pointer form, such as
cspawn's `*(Vector3*)(task+0x1c) = angles`. Keep those as whole-struct copies.

## New lever 2: static inline wrapper on the *first* call keeps `&local` out of a CSE pseudo

**Symptom** (fn_80196c74). Ours has an extra callee-saved register and an 8-byte-larger frame.
`&world` is passed to two calls, and ours keeps it in a register across the first call.

**Mechanism.** For a direct call, the argument code first puts `&world` in a pseudo, then copies
it to r3. cse reuses that pseudo for the second `&world`, so it stays live across the call and
costs a callee-saved register. When the call goes through a `static inline` wrapper, the
inlined body writes `(plus r31 24)` straight into hard r3. With no pseudo to reuse, the second
use rematerialises `addi r4,r1,24`.

This is the same family as the fn_801abaa0 row in the playbook, applied to the earlier call.

## New lever 3: inverted early-out moves the fallback block to the function end

**Symptom** (fn_801aed2c). Retail does `bne` to a fallback call placed at the end of the
function. Ours puts the fallback right after the `cmpwi`.

**Lever.**

```cpp
if (fn_801555B4(g) == 0) { /* main body */ return out; }
else { return fn_801CC2F4(self, out); }
```

Written this way, the main body falls through and the else arm is emitted last.

## Reused levers that also held this batch

- **Two-set temp keeps an if/else.** fn_8016e51c, plus fn_8016eac8.
- **Repeated address expression makes PRE insert a `mr`.** On fn_8016062c, the alternative
  (pointer copy plus dead stores) had no effect.
- **Operand caching in compound operators.** fn_8017ad40 reads `rhs.y`/`rhs.z` into locals
  before the first store. Without that, they may alias `this` and must be loaded after it.
- **Sqrt-sum operand order.** `x*x + y*y + z*z` gives the y*y-first `fmuls`/`fmadds` chain
  (fn_8017ad40, fn_80170358).
- **Store-order hill-climb.** A random-swap search over store statements, scored with probe.py,
  found fn_801aed2c's 16-store order in minutes (about 0.1 s per compile).
- **Literal REG_EQUIV plus a 4-byte `.rodata` split.** Used for the fn_801a330c/fn_801a33e8
  twins; this is the fn_801ba86c lever applied to FPR allocation.
