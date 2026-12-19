---
unit: game/fn_8016b6c0
symbol: fn_8016B6C0
status: near-match
score: 371/375
updated: 2026-12-18
levers: [mps-float-frame, inline-param-copy, constant-address-pointer, anim-params-mixed-base]
---

# fn_8016b6c0

## Summary

`CPlayerObject::IdleAdvance(CActor&, float)` (PS2 name match, high confidence). It turns
the player toward `+0x59C` (yaw delta), picks idle-turn animations 227/228/225, and
then dispatches the move-mode change. Same size as retail (1500 B). The only remaining
difference is a sched2 order swap, `fmr f0,f1` / `fcmpu cr7,f1,f13`, inside both
inlined `TurnTowards` copies (4 words).

## Attempts

- 2026-12-18: full rewrite. Needs `-mps-float` (frame 136: 32 unused bytes for f28-f31;
  **configure.py still needs `extra_cflags=["-mps-float"]` on this unit**).
  `verify_unit.py --all` (compiled with -mps-float) → `371/375`, asmcheck 0.
  Old source was 1560/1500 B. What I learned:
  - The two turn blocks are one inline, `TurnTowards(char*, float step)`, whose body
    begins `float maxStep = step;` and later does `step = -maxStep`. Retail's
    `fmuls f30; fmr f29,f30` (two FPRs) comes only from the inline parameter copy.
    Writing it straight in the caller lets CSE merge the two values.
  - Anim blocks: use the `fn_80173190` idiom, with `struct { AnimParams params; } loc`,
    `int mode = 4`, `AnimParams* p`, and some fields set through `loc.` and some through
    `p->` (this gives the mixed r1/r30 bases). Block 2 (anim 225) has to be written
    directly in the caller, in store order f08,f0c,f10,f14,f18 and with the 2620 store
    before `float blend`. As a shared inline, `p->f14` folds to an r1 base.
  - Block 1's `lis` for 0.25 took r10 instead of r9 because sched1 hoisted its `high`.
    Fix: `const float* pq = &lbl_8027A068;` before the `cur` check, then use `*pq`
    (playbook rows 123/127). Gained 3 instructions.
  - In `TurnTowards`, `float a; if (d < 0) a = -d; else a = d;` gives retail's
    registers (zero in f13, abs in f0), but jump puts the `a = d` copy after the
    compare, so sched2 emits `fcmpu` before `fmr`. The form `float a = d; if (d<0) a=-d;`
    gives retail's order, but global priority then gives zero f0 (zero 4 refs / 11 insns
    = .727 against a 3 refs / 5 insns = .6). Tried with no gain: ternaries, an `Abs`
    inline, `a=-a`, gotos, a `zero` local before the d store, a pointer to zero, and
    float literals (the .rodata order comes out wrong: pi before 0.25).
  - Process note: `$TMPDIR` is shared with parallel agents. My `$TMPDIR/cc.sh` was
    overwritten mid-run, which gave false frame results. Keep scratch in a private
    `mktemp -d`.

## Blockers

- 2 × (`fmr f0,f1` ↔ `fcmpu cr7,f1,f13`) at 0x128 and 0x20c: the order and the
  register assignment conflict (see above). A possible fix is a vanishing insn in
  zero's live range (playbook §2.8) to push its priority below `a`'s.

## Sources

- `src/game/fn_80173190.cpp` (AnimParams idiom), playbook rows 123/127/201.
