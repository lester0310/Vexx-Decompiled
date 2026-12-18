---
unit: game/fn_8018b1a8
symbol: fn_8018B1A8
status: matched
score: 1440/1440
updated: 2026-12-18
levers: [mps-float, engine-math-inlines, shared-scale-var-global-pseudo, function-scope-vector-stack-slot, raw-output-address-psq-bases, direct-return-vector3, rodata-ownership, sym-fixups]
---

# fn_8018b1a8

## Summary

`fn_8018B1A8` (5760 B, `-mps-float`). PS2 name suggestion:
`CPlayerObject::ActualLeaningRootBoneCallBack` (medium). It smooths the ground
normal at `this+0x3858` toward a collision face normal (or the stored normal at
`this+0x98C`). Then it builds a tilt about the horizontal axis
`(-n.z, 0, n.x)`, plus an optional roll about the bone's forward axis
(`this+0x3878`). It compensates the 0.35 pivot through the inverse
orientation and stores `rotation * base` at `this+0xEB8`.

## Attempts

- 2026-11-23: behavioural recovery with scalar products: 5912/5760 B
  (see `2026-11-23-recovery.md`).
- 2026-12-18: **matched 1440/1440** (all gates: verify_unit, DOL SHA-1,
  asmcheck 0). Path:
  1. Rewrote with engine math inlines: `vector3`, chained `Identity`,
     `SetupAxisRotate(Angle, Axis)`, `InvertSRT` (the flinch copy), and
     `operator*(vector3)`. The matrix product is the paired-single affine
     product (`MulAffinePS` shape, as `operator*`). Added `-mps-float`. 5820 B.
  2. One function-scope `vector3 v` for both axis copies and both forward
     vectors (retail keeps sp+0xC8 busy, which pushes `pivot` to sp+0xE0):
     5816 B.
  3. Output matrix written as `*(matrix4*)(d + 0xEB8)` everywhere, not a
     `matrix4&`. The final product then loads through the seven hoisted
     `d+0xEC0..0xEF0` bases (r15–r21): 5844 B, 1229 equal.
  4. `operator*(vector3)` / `TransformNoTranslate` return `vector3(...)`
     directly; the engine `Rvec` local adds a copy. Result: 5764 B.
  5. `float horiz = x_sqrt(...)` before `x_atan2(tangent.Y, horiz)`, so
     `tangent.Y` is loaded after the call. Size exact, 1373/1440.
  6. `vector3::Normalize` declares `float S;` once and assigns it in both
     branches. `S` becomes a global pseudo in f1, so local-alloc no longer ties
     the last scaled product to it. Every Normalize copy is fixed: 1440/1440.
  7. `.rodata start:0x8027C42C end:0x8027C454` (0.0, 1.0, 0.26, 0.13, 0.07,
     -1.5, 1e-7, 1e6, 1e-4, 0.35), plus sym_fixups for the gcc-2.95 const
     manglings of `HasAnyModeFlags`, `FaceNormal`, `Refresh` and
     `FindClosestBlockingCollisionFromSphere`.

## Blockers

None.

## Sources

- Engine matrix inlines (`SetupAxisRotate`,
  `InvertSRT`, `operator*`), `x_math_v3_inline.hpp`.
- Retail Gekko disassembly: `build/GJXP51/asm/game/fn_8018b1a8.s`.
