---
unit: game/fn_8019f818
symbol: fn_8019F818
status: matched-pending-promotion
score: 146/146
updated: 2026-12-18
levers: [mps-float, function-scope-locals-for-distinct-slots, inline-copy-helper-direct-source, reference-this-pointer-form]
---

# fn_8019F818

Suggested PS2 name (high): `MiniGame::CRingsGameReferee::SpawnRing(CActor*)`.
Spawns a ring actor either on `parent` (pos y = parent.y + 0.25, random
horizontal velocity) or around `self` at a random radius in
[self+920, self+916), then writes the velocity into the actor's physics
(`actor+276` -> `+28`, `AddPhysics` on demand). Needs `-mps-float` (already in configure.py).

## Attempts

- 2026-12-18: clean rewrite, `verify_unit.py --all` → `OK fn_8019F818 146/146`, asmcheck 0.
  Starting point was 580/584 mostly mismatched. Steps that mattered:
  1. Else branch as `if (r916 > zero) { if (r920 < r916) {...} } else Spawn(self,..,0,0)`
     (single `ble`, no `cror`), re-reading self+916/920 for `x_frand` args.
  2. Inline `Vec3::Set` for pos gives `addi rN,r1,8` + pointer stores (pos is at
     frame offset 0, so `this` is a plain REG pseudo shared with the `&pos` call arg).
  3. `pos, vel1, s1, c1, s2, c2` at function scope (declaration order = frame
     layout 8/24/56/60/64/68); vel2 block-scoped lands at 40. Block-scoped vel1/vel2
     shared one slot and cross-jumping merged both tails.
  4. Final copy through an inline `CPhysics::SetVelocity(const Vec3&)` → block-copy
     source loads become direct `lwz rN,24(r1)` (plain `*(Vec3*)p = v` put the
     source in `addi r9,r1,24` and the tails cross-jumped differently).
  5. vel2 zero init via `Vec3& vr = vel2; vr.Set(zero,zero,zero);` reproduces
     retail `addi r9,r1,40; stfs 40(r1); stfs 8(r9); stfs 4(r9)`. Calling
     `vel2.Set(...)` directly (vel2 at non-zero frame offset) lets integrate
     substitute `(plus fp 40)` so all three stores are direct.
  No `.rodata` split needed (floats are extern `lbl_8027DBB0/B4/B8`).

## Blockers

- None. Promotion to `Object(Matching, ...)` and DOL sha1 gate left to the coordinator.

## Sources

- `analysis-notes/runs/ps2-gc-function-matches.tsv` (name suggestion)
