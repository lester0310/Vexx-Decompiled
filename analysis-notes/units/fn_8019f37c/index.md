---
unit: game/fn_8019f37c
symbol: fn_8019F37C
status: matched
score: 234/234
updated: 2026-12-18
levers: [mps-float, loop-movable-user-var, high-lifetime-hoist, inline-wrapper-addr-hoist, mask-variable-bool, separate-base-do-while-0, nested-do-while-0-fpr-weight]
---

# fn_8019f37c

## Summary

Suggested PS2 name `MiniGame::CRingsGameReferee::Update` (high). The code fits that name:
a per-player ring timer at `this+952` (fires after 3.0 s, updates the score history
`FindHistoryItem("", slot+30)`), then a spawn pump (`fn_8019F818`) and, once the game
is over, a one-shot actor-tree sweep that sends message 6. Same size and control flow
as retail. What is left is register numbering, coming from one base register (see Blockers).
**Needs `-mps-float`**: the retail frame is 120 bytes with f28–f31 saved. Without the flag
it is 88 bytes (198/234).

## Attempts

- 2026-12-18: full rewrite from 876 B (about 230/234 wrong) to 936 B, `verify_unit.py` → `212/234` with
  `-mps-float` (198/234 without). The flag still has to be added to configure.py
  (`extra_cflags=["-mps-float"]`). What was learned (all of it measured):
  - Hoisted constants: retail loads 0.0/3.0/-1.0 once each, before the loop (f30/f28/f29). Writing
    `lbl_` externs straight into the expressions gives separate loads that are never merged.
    Copy them into loop-top locals (`float zero = lbl_8027DBA8;` …) instead: loop.c then hoists one pseudo for each.
  - String `lis r22` hoist: loop.c moves a HIGH only if `threshold*savings*lifetime >= insn_count`.
    Passing `lbl_80273C84` straight to the call gives the HIGH a lifetime of 1 ("not desirable"). Naming it
    one line earlier (`const char* name = lbl_80273C84;` after `game = _g_JinxedGame`)
    makes the second loop pass hoist it (−28 mismatches).
  - In-block `addi r28,r31,952`: loop.c (2.95) won't move a set that is used outside its
    basic block when it sits after a conditional (`maybe_never`). So declare `float* t`
    inside the guarded block, and do the compare and else-path stores through an inline `Timers(self)[slot]`.
    That keeps the `lfsx base,idx` form (a direct `((float*)(self+952))[slot]` turns into `add; lfs 952(rX)`).
  - Spawn loop: `if (a<b) { x += dt; if (x >= y) do { x -= y; f(); } while (a<b && x>=y); }`
    reproduces retail's reloads. The `while (a<b && x>=y)` form lets GCSE reuse the 940 load (−43).
  - Actor sweep: `First(tree)` inline (gives `li r11,0` then a conditional load into one store), and `Next(it)`
    inline wrapper with `char** it = &curr;` (gives the hoisted `addi r30,r1,8`). A `goto test; body: … test: if (HasPtr(curr)) goto body;`
    loop has no loop notes, so the `lbl_802A7B68` HIGH stays in the body as in retail (a `while`
    hoists it).
  - Branchy bool `li r9,1; andi.; bne; li r9,0`: `(x & 512) != 0` with a literal mask becomes
    a single-bit store-flag that combine folds into `andi.`/`beq`. Putting the mask in a local
    (`unsigned int m = 512; return (x & m) != 0;`) keeps the branchy form (+14, 198/234 → size exact).
- 2026-12-18 (matched 234/234, promoted): three levers in pure ISO C++98:
  1. Fixed `fn_8019D5DC` prototype/call to `(void*, float)` passing `dt` → fixes `li r26, 0` scheduling after `bl fn_8019D5DC` (212 → 214/234).
  2. Separated compare base (`r25`, hoisted `self+952`) from local `t` (`r28`): bound `float& cur = Timers(self)[slot];` before an empty `do {} while (0);`, then declared `TimerArr* t = (TimerArr*)(self + 952);` with `struct TimerArr { float v[4]; };` and accessed `t->v[slot]`. Prevents `cse1` from merging the compare base into `t`, restoring `r23/r24/r25`, `r28/r29`, `lfsx`/`stfsx` operand order, and `slwi`/`addi` order.
  3. Wrapped the `*(float*)(self + 976) += dt; if (...)` spawn-pump block in 3 nested single-pass `do { ... } while (0);` loops (same idiom as sibling `src/game/fn_8019d5dc.cpp`), raising `dt`'s global-alloc weight to win `f31` (`dt=f31, zero=f30, off=f29, limit=f28`) while preserving `0x228-0x234` scheduling. `verify_unit.py --all` → `OK fn_8019F37C 234/234`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 234/234).

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md` (mps-float row, inline-wrapper `&local` row).
- Sibling idioms: `src/game/fn_8019e5bc.cpp` (IsDead flag), `src/game/fn_801a0390.cpp` (score history).
