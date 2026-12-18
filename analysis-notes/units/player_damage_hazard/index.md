---
unit: game/player_damage_hazard
symbol: fn_801867B0
status: matched
score: 692/692
updated: 2026-12-18
levers: [mps-float, engine-math-inlines, gcse-hash-table-size, rodata-ownership, sym-fixups, inline-wrapper-call]
---

# player_damage_hazard

## Summary

`fn_801867B0` (2768 B, `-mps-float`). The unit name is historical. The PS2
name suggestion (high) is `CPlayerObject::ActualArmTrackEnemyCallBack(const
matrix4*, const matrix4*, const vector3&, int, ePlayerCurrentlyMovingHand)`,
and the code fits it: an arm bone callback that aims at the target position
at `this+0x3834`. Hand 1 copies the parent matrix into `this+0xEB8`.
Otherwise it builds `arm = bone(this+0x148) * local`, lifted by `this+0xC0`
along the bone's Y. It forms `world = arm * (parent + offset)` with the
out-of-line product `fn_802213BC`, and takes pitch and yaw to the target. It
then inverts `world`'s rotation, adds a rotation `(PI, yaw - PI/2, pitch)`
(engine `Rotate(radian3)`), and stores `parent * world * rot`.

## Attempts

- Before 2026-12-18: 128-byte placeholder (wrong behaviour).
- 2026-12-18: **matched 692/692** (all gates). Path:
  1. Reused the fn_8018ca1c engine inlines (ps `MulPS`, `InvertSRT` with
     `x_abs`, `Identity`, `TransformNoTranslate`) and added engine
     `SetRotation`/`Rotate(radian3)`. `fn_802213BC` is declared
     `extern "C" matrix4 fn_802213BC(const matrix4&, const matrix4&)`.
     Added `-mps-float` and `.rodata 0x8027C254..0x8027C268`. Result: 2860 B.
  2. `x_abs` has to stay an inline function. An open-coded ternary
     duplicates the determinant compare (+7 insns).
  3. Build `vector3(0, h, 0)` as a temporary inside the
     `TransformNoTranslate` call. `GetTranslation` returns a constructed
     `vector3`. `pos` is a named local, so it gets slot 72 before `delta`
     gets 168. The `x_sqrt` distance is a local before `x_atan2`. Result: 2764 B.
  4. Assign the aim fields as `Roll = Pitch; Pitch = PI; Yaw -= PI/2`. This
     puts PI before PI/2 in the pool, as in retail.
  5. `world.PreTransform(arm)`, an inline wrapper around `fn_802213BC`,
     instead of a direct call. Retail keeps `&arm` in one register up to the
     call. Exact size, 681/692.
  6. The last 3 registers (r16..r18 for `OUT+0x30`, `OUT+0x38` and the
     `sz` sincos slot) are the GCSE bucket-order tie (see fn_8018ca1c). We had
     797 insns after cse (399 buckets); retail's order needs 401. Two bool
     locals, `bool isLeft = (hand == 1);` and
     `bool inverted = world.InvertSRT();`, add 2 insns each (801 insns, 401
     buckets). Several other cosmetic changes add none; see the playbook row.
  7. sym_fixup `x_sincos__FfRfT1` → `x_sincos__FfRfRf` (gcc 2.95 `T1` repeat
     mangling). Result: 692/692.

## Blockers

None.
