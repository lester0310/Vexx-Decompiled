---
unit: game/fn_8016d55c
symbol: fn_8016D55C
status: matched
score: 257/257
updated: 2026-12-20
levers: [mps-float, shared-tmp-vector3, inline-vec3-helpers, hoisted-vel-pointer]
---

# fn_8016d55c

## Summary

`fn_8016D55C` (1028 B, 257 insns). Matches 257/257 in pure ISO C++98 with
`extra_cflags=["-mps-float"]` (0 asm, no `do{}while(0)` barriers, no splits or
`sym_fixups.json` changes needed).

## Attempts

- 2026-12-20 (matched 257/257, promoted): pure ISO C++98, 0 asm:
  1. Added `extra_cflags=["-mps-float"]` in `configure.py` (`-88` frame with `f30`/`f31` paired-single saves).
  2. Semantic fixes: `!inp.IsZero(self)`, `fn_80197AB0(self)` for `AddFollowAdditionalMovement`/`fn_801AC6D0`, explicit `extern const float lbl_8027A14C/A150/A154`.
  3. Inline helpers `CallBA`, `CopyVec3` (int-copied), `SetVec`, `SubAssign`; shared `vector3 tmp` across both branches and diff tail.
  4. In flag-1 boost: `f13 *= lbl_8027A150; f12 *= lbl_8027A150;` (fixes `f30`/`f31` order at `0x274`/`0x278`).
  5. In else (`ForwardInWorld`) block: hoist `vector3* vel = (vector3*)(pPhys + 28);` before `ForwardInWorld__6CActorCFv(self);` with `x/y/z` temps stored to `tmp` and added via `*(float*)(pPhys + 28) += x; vel->y += pt->y; vel->z += pt->z;` — fixes `local-alloc` `f0`/`f13` assignment with exact `sched2` order.
  6. `verify_unit.py --all` → `OK fn_8016D55C 257/257`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 257/257).
