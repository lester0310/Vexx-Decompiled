---
unit: game/fn_80179a58
symbol: fn_80179A58
status: matched
score: 148/148
updated: 2026-12-18
levers: [const-by-value-mem-s-u]
---

# fn_80179a58

## Summary

`fn_80179A58` (592 B), PS2 name suggestion `CPlayerObject::WallJumpFacing`
(low confidence). Reflects the flattened velocity (`this+2584`, y zeroed)
about the target's normal (`fn_802516EC`), normalizes it (with the 1e6
rescale fallback), moves halfway from `*target` toward it, and returns
`atan2(mid.x, mid.z) + pi`. Stack: v 8, n 24, proj/mid 40 (reused), twice 56.

## Attempts

- 2026-12-17: committed source holds 144/148 (only diff: tail block
  scheduling). Retail `fsubs x; fsubs y; lwz tx; fsubs z; lwz ty; fmuls z;
  lwz tz; fmuls x`, ours issues each `lwz` (the `proj = *target` word copy)
  one slot earlier. Tried 13 tail shapes (explicit `dx`, inline
  `(n.x - t.x) * half`, target components in locals, `half` loaded
  first/last, reordered component subtractions, copy-before-subtract,
  `vector3` `+=`/`-=`/`*=` operators, `const vector3* t` alias, int word
  copy, separate block-scoped `mid`). All ≤ 144/148; copy-first and
  block-scoped `mid` hoist the copy and regress (584/592 B). Status: open.

- 2026-12-18: clean engine-math rewrite (no pad, no extern labels, needs a
  `.rodata 0x8027A620..A634` split): best **101/148**, 580/592 B, frame 112
  vs 136. It was not installed, and the committed source stays at 144/148.
  The two open gaps are retail's 24 unused frame bytes and its fresh `&n`
  pointer after the `fn_802516EC` call. See
  [2026-12-18-clean-rewrite.md](2026-12-18-clean-rewrite.md).

- 2026-12-18 (paused): `sched2` dump (`-dS -dR -fsched-verbose-5`) of block 4
  shows the two retail diffs are same-cycle `(lsu, fpu)` vs `(fpu, lsu)` swaps:
  at `t=14`, `389` (`lwz r0,0(r31)`, prio 15, 11 fwd deps) beats `359` (`fsubs f12`,
  prio 15, 3 fwd deps); at `t=16`, `395` (`lwz r11,8(r31)`, prio 14, 11 fwd deps)
  beats `379` (`fmuls f11`, prio 14, 5 fwd deps). At `t=15`, `366` (`fsubs f11`,
  prio 15) already beats `392` (`lwz r9,4(r31)`, prio 14). `389` gets prio 15
  because `397` (`stw r0,40(r1)`) has prio 13 from alias output deps on `398`/`399`
  (base `r1` vs `r8`), while `389`/`395` accumulate anti/output deps on
  `371/376/381/408/417/426` via `mem/s`. Tested ~40 tail perturbations in a temp
  dir (`int*`/char*/ref copies, all 6 permutations each of `proj +=`, `n = d*half`,
  `d = n-target`, `do{}while(0)`, `half` ptr/non-const, `nonconst` `target`/pi,
  scoped delta, `ix/iy/iz` float stores, `result` ptr); none beat 144/148.
  `src/game/fn_80179a58.cpp` untouched at 144/148.

- 2026-12-18: **MATCH 148/148** (pure ISO C++98, 0 asm). Passing `target` as
  a `const` by-value 12-byte struct (`struct vec3i { int x, y, z; };` with
  `const vec3i target_v`, same PPC EABI `r4` pointer ABI) and reading its
  fields directly (`*(int*)&proj.x = target_v.x; *(int*)&mp->y = target_v.y;
  *(int*)&mp->z = target_v.z;`) marks the three `lwz` loads as `mem/s/u:SI`
  (`RTX_UNCHANGING_P`), whereas `emit_block_move` (`proj = *target`) and
  `*(const int*)&target_v.x` strip `/u`. That removes the 8 memory anti-deps
  between `lwz r0/r9/r11` and the stack stores (`371/376/381/398/399/408/417/426`),
  so `393` (`lwz r0`) keeps `prio=15` (via `394 -> 399/403`) with `fwd=3` (losing
  the LUID tie to `363` `fsubs f12` at t=14) and `403` (`lwz r11`) keeps
  `prio=14` with `fwd=3` (losing `depend_count` to `383` `fmuls f11`, `fwd=5`,
  at t=16). Verified via `ninja build/GJXP51/src/game/fn_80179a58.o`,
  `verify_unit.py game/fn_80179a58 --all` (`OK fn_80179A58 148/148`), and
  `asmcheck.py game/fn_80179a58` (0 asm). Note: pre-existing `lint_fakes.py`
  items on `pad[6]` and `self + 2584` are unchanged.
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_80179A58 148/148`, DOL SHA-1 OK.

## Blockers

None (matched 148/148; ready for verifier/promotion).

## Sources

- retail `build/GJXP51/asm/game/fn_80179a58.s`
