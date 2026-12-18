---
unit: game/fn_801ae710
symbol: fn_801AE710
status: near-match
score: 144/150
updated: 2026-12-17
levers: []
---

# fn_801ae710

## Summary

Open near-match at 144/150. The only remaining diff is the load/multiply order
and FPR assignment in the `delta *= 5.0f` block.

## Attempts

- 2026-12-07: multiply order y, z, x. `verify_unit.py` → `144/150`
  (first mismatch `0x1a8`). Order y, x, z gives retail instruction order but
  swaps f11/f12 (`140/150`). Details: [2026-12-07-handoff.md](2026-12-07-handoff.md).
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_801AE710 150/150`, DOL SHA-1 OK.

## Blockers

- FPR allocation order for three tied quantities; see the playbook row "FPRs for several component loads permuted" (read-order sweep)

## Sources

- [2026-12-07-handoff.md](2026-12-07-handoff.md) (moved from `docs/handoff/`)
- `analysis-notes/sessions/2026-12-08-five-pending-pool-probes.md`
