---
unit: game/fn_80179a58
symbol: fn_80179A58
status: open
score: 144/148
updated: 2026-12-18
levers: []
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

## Blockers

- sched2 (post-reload) rank tie at t=14/15: ready list ranks insn 389
  (`lwz r0,0(r31)`) above 359 (`fsubs y`) even though 359 has the lower
  LUID from sched1, so this is a priority difference, not LUID. Dumps:
  `analysis-notes/runs/sessions-work/fn_8018a40c-2026-12-10/cc1plus-dump.sh
  <src> <dir> -dS -dR`, then read block 4 "Ready list" lines in
  `x.i.sched2`. The `lwz` loads depend (true mem) on the earlier
  `stw [r28+4/8]` through `result`, and the call has ANTI deps on every
  insn. Next idea: print `INSN_PRIORITY` (or compute it from the dump) to
  see which chain makes 389 outrank 359, or run the permuter in C mode
  (see sessions/2026-11-12-near-match-triage.md).

## Sources

- retail `build/GJXP51/asm/game/fn_80179a58.s`
