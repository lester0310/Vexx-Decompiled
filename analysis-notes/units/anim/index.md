---
unit: game/skeleton
symbol: fn_800F4B08
status: match
score: 27/27
updated: 2026-12-24
levers: [assign-components-one-by-one, inline-setter-for-this-pointer, matrix-declared-at-loop-top, address-of-target-before-source]
---

# skeleton

## Summary

`Anim::CSkeleton` and `Anim::CSkeletonStream`. `range_check.py`: 14 EXACT, 11 CONST (equal except for constants that the unit does not own yet), 2 FAIL.
Open: `fn_800F5454` (Evaluate): written, exact with an assembly matrix product, 367 of 1749 instructions differ with a C++ product. It waits for the assembly decision.

## Attempts

- 2026-12-23: `fn_800F4B08` (EvaluateLocalRoot) written: 549/595 in `verify_unit.py`, CONST in `range_check.py`.
  - `blend` assigns `out.x`, `out.y`, `out.z`, `out.w` one after the other. With one `set(...)` call the size was 2252 of 2380 bytes.
  - `blendLinear(Vector3& out, ...)` fills a named vector, and `AlignedVector3(x, y, z)` (w = 0) is built from it.
- 2026-12-23: `fn_800F8DA0` stays equal with the shared `blendLinear`. Its constant 0.5683513f was one bit wrong (3F117F79): 0.56835127f gives retail's 3F117F78, FAIL → CONST.
- 2026-12-23: `fn_800F6FA8` written: 556/584, size right. The only difference besides constants is `bone` in r25 and `rotations` in r24; retail has them the other way round.
  - Same 556: `local` reference for the target in the second loop, `bone->parent` read twice, `++bone` before `++matrix`, declaration split from the assignment.
  - Worse: a second pointer `bone = bones` for the second loop (2340 bytes, all four orders), `bones[i]` (2348), `const Bone& bone = bones[i]` (254/584).
  - Next: raise the allocation priority of `bone` over `rotations` (`build/GJXP51/tmp/al.py` gives both).
- 2026-12-24: **complete**, `Object(Matching, ...)`, owns .rodata 0x8026A798-0x8026A9E8. The missing bytes were the strings (now literals) and six floats that nothing here reads: named constants
  before and after `fn_800F9048`; no `.stripped` code was needed, because that function is an ordinary one. `indexTranslations` as an inline function put the `anim.h` string before the error message,
  so its body is now written in both callers.

## Blockers

- **`.rodata` is not promoted.** The split 0x8026A798-0x8026A9E8 exists, but the strings (`lbl_8026A7A4`, `A814`, `A858`, `A8AC`, `A8D4`, `A8D8`, `A904`, `A934`) are still `extern`. Make them literals first.
- **Constants of copies that this object does not keep.** 0x8026A9C4-0x8026A9D3 (1.0, 0.25, 0.5, 0.0) are read only by `fn_802455A8` (quaternion from a matrix), and 0x8026A9E0 (1.0) only by
  `fn_80245818` (quaternion::Normalize). The retail code of both is in the range of `engine_camera_mesh_transform_suite`. INFERRED: they are inline functions whose first copy came from this file. 3.0 and 0.5 at
  0x8026A9D4 have no reader. The unit probably needs the `.stripped` method of `particle`; both functions can be recovered from retail, only the owner of 3.0 and 0.5 would be a guess. Not tested.
- **`fn_800F5454` has paired-single assembly in three places** (retail 0x27EC, 0x2C5C and 0x2D60 in the object): the same 50 instructions, from `li r0,0; mtgqr 7,r0` to the last `psq_st`, on the same registers
  f0-f13 with only the base registers different. No other game unit that is matched has it: those use `__builtin_ps_*`, which picks other registers and emits no `mtgqr`.

## Exception request (ready, not decided)

Assembly for the matrix product in `fn_800F5454`: see [`2026-12-24-evaluate-asm-request.md`](2026-12-24-evaluate-asm-request.md).

## Sources

- PS2: `python3 tools/names/ps2_disasm.py --funcs build/GJXP51/tmp/ps2f.tsv Evaluate__Q24Anim9CSkeleton` (also `EvaluateLocalRoot__...`, `EvaluateZeroPose__...`). On PS2 the two evaluators test a bone flag that GC does not.
- 2026-12-23 (night/matching-progress): fn_800F6FA8 556/584 (bone r25 vs retail r24, rotations r24 vs retail r25). Ruled out: resolve-after-allocs (533, worse); positions-before-rotations alloc (553); `const Bone* bones = bone` alias (556, folded). Restored.
- 2026-12-23 (night/matching-progress): fn_800F873C 129/133 — code-identical; only .rodata addresses (lbl_8026A9A0/8026A998 vs ours .rodata+0x68/0x60). Skeleton .rodata unowned in splits.txt; not edited here.
- 2026-12-24: `fn_800F6FA8` 584/584. `bones` for the first loop and `const Bone* bone = bones` directly before `root`: the second pointer has fewer references, so `rotations` gets r25 first
  (declared before the first loop or after `out`: one `mr` too many). `Quaternion& conjugate = rotations[i]` before `rotation.set(...)` gives the order of the two loop pointers.
- 2026-12-24: `fn_800F5454` (Evaluate) written, 1749 instructions. What helped, in this order (instructions different, with the assembly product):
  one pointer `at` for the whole function that is set again for each part (852 to 518: then cse reloads `a` and `b` after each store); `matrix`, `bone` and `at` set before `if (!callbacks)` (to 197);
  `bone` and `at` set after the last `fn_800F8950` of each branch, with a dead `++bone` in the loops (to 81); order of the increments `++bone, ++at, ++i` (to 10).
- 2026-12-24: 27/27 exact by `check.py` with the approved matrix block (`2026-12-24-evaluate-asm-request.md`).

The source file was `skeleton.cpp` until 2026-12-26; it is `Anim.cpp` now.
