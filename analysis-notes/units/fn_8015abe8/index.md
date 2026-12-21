---
unit: game/fn_8015abe8
symbol: fn_8015ABE8
status: open
score: size 588/576
updated: 2026-12-18
levers: []
---

# fn_8015abe8

## Summary

`CHealthMeter::Initialize()` (PS2 name, high). A straight run of about 55 constant field stores,
then a virtual `SetPosition(x@740, y@744)`, a font text-width call, and a virtual
`SetSize(k, k)`. Control flow and call set match, but scheduling and FPR use do not.

## Attempts

- 2026-12-18: diagnosis, no source change kept. Retail differs in three linked ways:
  (1) the `SetPosition` arguments are **reloaded** from `744(r30)`/`740(r30)` rather than
  reusing the stored values; (2) every store, int and float, stays in strict source order
  (ours lets sched1 hoist the `stw r0` zero stores); (3) only one callee-saved FPR (f31) is used,
  while ours uses f29–f31. `vtbl` is also reloaded for the second virtual call.
  Tried without a match: a real struct with named fields (byte-identical to the casts);
  `volatile` accesses, as a diagnostic only (wrong: it serialises the constant loads too);
  `const float*` and `const vec2&` argument reads (the vec2 reference reloads only y);
  `vec3`/`vec4` references at 736/732 (keeps an `addi` base register); the 7xx stores
  moved into an inlined helper on `self+700`; reloading `vtbl` for the second call.
  Best is still the original source (size 588/576).

- 2026-12-21: no source change. Literals with an owned `.rodata` pool do not fix the store
  order. One real bug found: `_g_Game` is dereferenced once too often (retail loads
  `*(_g_Game)` then `+164`). Reloading `vtbl` for the second call helps. Loading 0.0 and
  1.0 first through locals gives the retail `lis` order; reading the position through a
  `const vec2&` reloads one of the two arguments. Untested: grouping the member stores
  into inline methods (see `fn_801a18cc`).

## Blockers

- Retail behaves as if the stores reach sched1/CSE through bases that alias analysis cannot
  relate (no CSE of the stored 740/744 values, stores never reordered), but the final code is
  all `r30`-relative. Candidates still untested: inlined base-class or member-object
  initialisers with their own `this` pseudo, and the `pending_lists_length > 32` flush in
  `haifa-sched.c` interacting with the load count.

## Sources

- `GC source code/NGC_GNU_SRC/NGC/gcc/cse.c` (`invalidate`, 1000-insn flush), `alias.c`
  (`true_dependence`, `write_dependence_p`), `haifa-sched.c:3445`.
