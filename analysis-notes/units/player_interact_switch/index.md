---
unit: game/player_interact_switch
symbol: fn_80184CA8
status: matched
score: 1111/1111
updated: 2026-12-21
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

Promoted with `-mps-float`. All 4,444 bytes of code and all 64 bytes of the aligned constant pool match.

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

- 2026-12-21 — **1111/1111**. An inline matrix-to-quaternion constructor restored the argument registers and removed the allocation differences across Invert and the copies. Moving the four identity stores into `quaternion::Identity()` fixed the remaining 17 scheduled instructions. The named fields in the partial player layout compile identically to the original offset accesses.

## Constant pool

The old split started at 0x8027C20C. The compiler aligned the two doubles at relative offset 0x20, four bytes too early. Referencing the double symbols externally and ending the float split at 0x8027C22C worked as a test. The final split owns the full pool from 0x8027C200 through 0x8027C23F.

The first three floats have external linkage because the bone setup routine `fn_801847CC` loads them at +0x340, +0x350 and +0x378. The callback contributes eight floats. ProDG then inserts the four alignment bytes at 0x8027C22C and emits the doubles at 0x8027C230 and 0x8027C238. Both neighboring text splits stay separate.

## Register allocation

With a direct call to `fn_802455A8`, GCSE reused previously computed addresses. At +0xCA8 the compiler copied r28 into r4 and reloaded r3 from the stack. The inlined constructor puts both addresses directly in the argument registers in the first RTL dump. This gives the retail `addi r3,r1,344` and `addi r4,r1,280` and removes the register preferences that affected the earlier matrix loops and final copy.

## Retail behavior

The callback expects bones 2, 3 or 4. It subtracts the player's roll at +0x3EC even though the aim calculation assigns only pitch and yaw. The roll result is unused. Initializing it or removing the subtraction changes the generated code.

## Verification

The Ninja build passed `verify_unit.py --all` at 1111/1111, the independent 64-byte pool comparison, asmcheck (zero) and fake-match lint (zero findings). The linked DOL SHA-1 is `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

## Sources

- [Matched source](../../../src/game/player_interact_switch.cpp).
- [player_damage_hazard](../player_damage_hazard/index.md) and
  [fn_8018ca1c](../fn_8018ca1c/index.md) for the shared engine inlines.
