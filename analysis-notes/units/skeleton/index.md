---
unit: game/skeleton
symbol: fn_800F4B08
status: in-progress
score: 14/27
updated: 2026-12-23
levers: [assign-components-one-by-one, inline-setter-for-this-pointer, matrix-declared-at-loop-top, address-of-target-before-source]
---

# skeleton

## Summary

`Anim::CSkeleton` and `Anim::CSkeletonStream`. `range_check.py`: 14 EXACT, 11 CONST (equal except for constants that the unit does not own yet), 2 FAIL.
Open: `fn_800F6FA8` (EvaluateZeroPose, only two registers swapped) and `fn_800F5454` (Evaluate, not written, needs an assembly decision).

## Attempts

- 2026-12-23: `fn_800F4B08` (EvaluateLocalRoot) written: 549/595 in `verify_unit.py`, CONST in `range_check.py`.
  - `blend` assigns `out.x`, `out.y`, `out.z`, `out.w` one after the other. With one `set(...)` call the size was 2252 of 2380 bytes.
  - `blendLinear(Vector3& out, ...)` fills a named vector, and `AlignedVector3(x, y, z)` (w = 0) is built from it.
- 2026-12-23: `fn_800F8DA0` stays equal with the shared `blendLinear`. Its constant 0.5683513f was one bit wrong (3F117F79): 0.56835127f gives retail's 3F117F78, FAIL → CONST.
- 2026-12-23: `fn_800F6FA8` written: 556/584, size right. The only difference besides constants is `bone` in r25 and `rotations` in r24; retail has them the other way round.
  - Same 556: `local` reference for the target in the second loop, `bone->parent` read twice, `++bone` before `++matrix`, declaration split from the assignment.
  - Worse: a second pointer `bone = bones` for the second loop (2340 bytes, all four orders), `bones[i]` (2348), `const Bone& bone = bones[i]` (254/584).
  - Next: raise the allocation priority of `bone` over `rotations` (`build/GJXP51/tmp/al.py` gives both).

## Blockers

- **`.rodata` is not promoted.** The split 0x8026A798-0x8026A9E8 exists, but the strings (`lbl_8026A7A4`, `A814`, `A858`, `A8AC`, `A8D4`, `A8D8`, `A904`, `A934`) are still `extern`. Make them literals first.
- **Constants of copies that this object does not keep.** 0x8026A9C4-0x8026A9D3 (1.0, 0.25, 0.5, 0.0) are read only by `fn_802455A8` (quaternion from a matrix), and 0x8026A9E0 (1.0) only by
  `fn_80245818` (quaternion::Normalize). The retail code of both is in the range of `engine_camera_mesh_transform_suite`. INFERRED: they are inline functions whose first copy came from this file. 3.0 and 0.5 at
  0x8026A9D4 have no reader. The unit probably needs the `.stripped` method of `particle`; both functions can be recovered from retail, only the owner of 3.0 and 0.5 would be a guess. Not tested.
- **`fn_800F5454` has paired-single assembly in three places** (retail 0x27EC, 0x2C5C and 0x2D60 in the object): the same 50 instructions, from `li r0,0; mtgqr 7,r0` to the last `psq_st`, on the same registers
  f0-f13 with only the base registers different. No other game unit that is matched has it: those use `__builtin_ps_*`, which picks other registers and emits no `mtgqr`.

## Exception request (NOT ready, not approved)

Kind: assembly for the 50-instruction matrix product in `fn_800F5454`.

1. Levers: **not tested in this function**, because its C++ is not written. Write the function first, with the builtin product of `fn_802213BC.cpp`, and measure it.
2. Earlier approvals of the same kind: `x_sqrt__Ff`, `x_asin__Ff`, `x_1oversqrt__Ff` (paired-single blocks in game code, `docs/asm-exceptions.md`). Like them, fixed registers repeat in different surroundings.
3. Effect: it multiplies two bone matrices. It runs every frame for every bone. A port must replace it with a normal matrix product.

## Sources

- PS2: `python3 tools/names/ps2_disasm.py --funcs build/GJXP51/tmp/ps2f.tsv Evaluate__Q24Anim9CSkeleton` (also `EvaluateLocalRoot__...`, `EvaluateZeroPose__...`). On PS2 the two evaluators test a bone flag that GC does not.
- 2026-12-23 (night/matching-progress): fn_800F6FA8 556/584 (bone r25 vs retail r24, rotations r24 vs retail r25). Ruled out: resolve-after-allocs (533, worse); positions-before-rotations alloc (553); `const Bone* bones = bone` alias (556, folded). Restored.
- 2026-12-23 (night/matching-progress): fn_800F873C 129/133 — code-identical; only .rodata addresses (lbl_8026A9A0/8026A998 vs ours .rodata+0x68/0x60). Skeleton .rodata unowned in splits.txt; not edited here.
