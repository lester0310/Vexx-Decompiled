---
unit: game/player_interact_switch
symbol: fn_80184CA8
status: blocked
score: 970/1111
updated: 2026-12-18
levers: [mps-float, engine-math-inlines, hand-unrolled-invert, assign-not-init-copy, gcse-pre-address, rodata-tu-alignment]
---

# player_interact_switch

## Summary

`fn_80184CA8` (4444 B, `-mps-float`). The unit name is historical. The PS2
name suggestion (high) is `CPlayerObject::HeadTrackCallBack(const matrix4*,
const matrix4*, const vector3&, int, void*)`, and the code fits it. It is a
static head-bone callback: r3 = parent, r4 = local, r6 = bone, r7 = player.

- It blends `player+0xF58` towards 1 or 0 by 0.045, depending on the lock target.
- It aims at the look target, or at a point ahead of the bone.
- It clamps the per-bone pitch and yaw (`+0xE24/E48/E6C`).
- It slerps the local rotation towards that goal and returns `&player+0xEB8`.

Exact size, 970/1111 instructions equal. **Blocked on `.rodata` alignment**
(see Blockers), so it stays `NonMatching`.

## Attempts

- Before 2026-12-18: 40-byte placeholder (wrong behaviour).
- 2026-12-18: rewrote it from the PS2 shape using the engine math inlines from
  `player_damage_hazard` (MulPS, BuildMatrix, BlendSpherical with double ±1e-3).
  Added `-mps-float`, `.rodata 0x8027C20C..0x8027C240` and a `Refresh` sym fixup.
  - Invert as plain loops gave 3748 B (bdnz loops).
  - GC `matrix4::Invert` is hand-unrolled: init and copy-back as explicit
    statements, and the variable-start k loops as fall-through switches
    (`switch(i+1)` cases 1–7 for normalize and eliminate, `switch(i)` cases
    0–7 for back-solve). That gave 4472 B.
- 2026-12-18: const locals for 0.045/0.04/0.3 (pool order), `if (!tracking)`
  first, BuildAngles writes `&rot`, and `x_clamp` with `<=`/`>=`. Result:
  4384 B, 626 equal.
- 2026-12-18: row pointers in the Invert init loop (`float* w = ws[j];
  const float* m = M[j];`) gave 732 equal. Then **`quaternion qn; qn =
  BlendSpherical(...)`** and **`matrix4 cur; cur = MulPS(...)`** (assignment,
  not initialization) each add the retail copy through a temp. That gave exact
  size and 946 equal.
- 2026-12-18: `target = *(vector3*)(d+0xF10)` directly, and `GetLook(d)` as
  an inline accessor instead of a `look` local, gave 878 bytes.
  - Ternary `radian3 rot` with an engine copy constructor put every call in place.
  - **`CSchizoRotation::GetAngles()` inline** (`if (IsQuat) return
    BuildAngles(Quat); return Angles;`) over the `d+0xF4` object, scoped in a
    block, stops GCSE PRE from carrying `&rot` across the join. That gave 968.
  - A new `radian3 rot(PI - aim.Pitch, aim.Yaw, PI/2)` and separate
    `goal.X/Y/Z/W` stores gave **970/1111**, exact size. Source installed.

## Blockers

- **`.rodata` alignment across a TU boundary.** Retail's pool is 8 floats
  (0x8027C20C..C228), a zero pad word at C22C, then doubles at C230/C238.
  - The pad exists because the original TU's `.rodata` started 8-aligned at
    `player_carry_align`'s floats (C200/C204/C208). So
    `player_carry_align` + `player_interact_push` + `player_interact_switch`
    were one TU.
  - A standalone object 8-aligns its doubles at +0x20 (section 0x30 bytes,
    `2**3`). The `lfd` targets therefore resolve 4 bytes early, and verify
    counts them as mismatches. The section also can't be linked at C20C.
  - Fix: merge the three into one TU once `player_carry_align` is recovered.
    No source lever can add the pad.
- The remaining text differences are scheduling and allocation, not shape:
  - The `rot`/`goal` stores before the quaternion constructor are scheduled differently.
  - In Invert eliminate/back-solve, the hoisted `ws+4..` pointers go to different registers (r3/r9/r12).
  - In the copy-back and final copy, r9 and r11 are swapped.

## Sources

- Best candidate: `src/game/player_interact_switch.cpp`.
- [player_damage_hazard](../player_damage_hazard/index.md) and
  [fn_8018ca1c](../fn_8018ca1c/index.md) for the shared engine inlines.
