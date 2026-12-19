---
unit: game/wallinfrontofplayer_13cplayerobjectcfrc10ccollision
symbol: WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision
status: matched
score: 88/88
updated: 2026-12-18
levers: [own-rodata-literals, inline-abs, non-const-data-global, unused-local-frame, mps-float]
---

# WallInFrontOfPlayer

## Summary

`CPlayerObject::WallInFrontOfPlayer(const CCollision&) const`. It sweeps a sphere from the
player's feet toward the collision point (XZ only) and returns the level's blocking-collision
result. Matched 88/88 and promoted on 2026-12-18.

## Attempts

- 2026-12-18: matched, `verify_unit.py` → `OK 88/88` (was size 344/352). Steps:
  - `0.0f`, `0.05f` and `0.25f` are **literals** owned by this unit
    (`.rodata 0x8027A684–0x8027A690`, split added). With `extern const` labels, CSE kept 0.0
    in f30 for the final call argument; retail reloads it after the if/else join.
    A `float zero` local had the same problem.
  - `lbl_8031E3AC` is a **non-const** `extern float` (a data global, not rodata). Const let
    sched move its load (72 → 78/88).
  - `|lbl_8031E3AC|` goes through an inline `AbsF(x) { return x < 0 ? -x : x; }`. Written
    in place (if/negate or a ternary) it put the 0.0 load after the `pos` copy load
    (78 → 88/88).
  - `dir.x -= pos.x; dir.z -= pos.z; dir.y = 0.0f;` in that order, and the length as
    `x*x + y*y + z*z` (y*y folds to `+0.0`).
  - An unused `Vec3` local after `dir` gives retail's 16 extra frame bytes (playbook row:
    unused local fixes frame size). A by-value accessor temp does not reproduce it.
  - `-mps-float` was already configured.
- 2026-12-18: promotion hit an `ngcld` bus error. Making this object Matching split a 5-object
  retail run in the link chunker (`tools/project.py`) and pushed the link past the input
  limit (~2000). Fix: the chunker also merges 3-object runs that contain no auto
  bss/data/rodata objects; merging any 3-run broke the DOL SHA. Inputs 2003 → 1998,
  SHA OK.

## Blockers

- None.
