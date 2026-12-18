---
unit: game/player_shore_reach
symbol: fn_80179508
status: matched
score: 95/95
updated: 2026-12-17
levers: [stack-slot-declaration-order, plain-inline-vector-operators]
---

# player_shore_reach

## Summary

`CPlayerObject::PositionBetweenHandsOnPole` (`fn_80179508`, 380 B):
`point = leftHand + (rightHand - leftHand) * 0.5f + pole->position +
WorldDirection(lbl_8031E458)`. Hands at `this+2712`/`this+2724`, pole actor
pointer at `this+2704` (position at +72). Stack: point 8(r1), offset 24(r1),
worldDir 40(r1).

## Attempts

- 2026-12-17: best 93/95 (lever: volatile-qualified component reads), status: open
- 2026-12-17: best 93/95 (lever: fn_80196dec pointer-bound offset access), status: open
- 2026-12-17: best 93/95 (lever: volatile-read qualifier removal on offset.z), status: open
- 2026-12-17: **matched 95/95** (all gates: verify_unit, DOL SHA, asmcheck 0).
  Rewrote with no `volatile`: a local `vector3` with plain inline `+=`, `-=`,
  `*=`; `vector3 point;` declared **before** `vector3 offset = rightHand;`.
  The natural form with `point` declared after `offset` was 15/95 (slots
  swapped, which reshuffles everything); with the declaration order fixed the
  plain operators match exactly. The earlier "scheduler tie" was an artefact
  of the `volatile` scaffolding. The dead `offset.z` store before scaling is
  removed by flow, as in retail. `WorldDirection` is declared returning
  `vector3` (hidden return slot in r3).

## Blockers

None.

## Sources

- analysis-notes/evidence/compiler-lever-playbook.md (new row: volatile scaffolding vs slot order)
