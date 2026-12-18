# Five selected near-match units — 2026-11-23

## astani_decode_char — promoted

Retail assembly loads the current value from `self + 0x348` into `f1`, compares it with zero in `f0`, and calls `fn_800D6AB4` with `f1` unchanged. The prior source instead passed zero, causing a persistent constant address in `r28` and an extra load. Capture `current` and pass it to the call.

Validation after integration: `verify_unit.py game/astani_decode_char --all` reports `OK fn_80159E28 63/63`; retail DOL SHA-1 passes (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`); `asmcheck.py` reports zero asm instructions; ObjDiff report and dashboard regenerated. Configuration has 1,417 Matching entries.

Isolated candidate sources, baseline comparisons, and probe results are preserved in `analysis-notes/candidates/five-focus-2026-11-23/`.

## fn_801b60e4 — promoted

The original address-taken `f31` local was spilled before the virtual call. Copying the scalar into a separate local after the call preserves `f31` across it. Initializing through a pointer to that local emits the retail early `addi r3,r1,8` and `stfs` sequence. A three-word Frame keeps argument temporaries at +8/+12 and reserves the retail 48-byte frame, without volatile accesses or added instructions.

Validation: strict `OK fn_801B60E4 84/84`, zero asm instructions, retail DOL SHA-1 passes, report/dashboard regenerated. Configuration now has 1,418 Matching entries.

## text_iterator_step — promoted

Explicitly normalize the loaded unsigned-short start value inside its zero branch, then assign it to `start` on both branches. This produces retail's `lhz; cmpwi; li; beq; mr`, where initializing `start` with a ternary had scheduled `li` before `cmpwi`. The function otherwise stays unchanged.

Validation: strict `OK fn_801A0998 74/74`, zero asm instructions, retail DOL SHA-1 passes, report/dashboard regenerated. Configuration now has 1,419 Matching entries.

## collision_octree_load_face_lists — promoted

Replace the first two separate volatile integer fields with a two-word `ZeroPair` member and copy a zero-initialized `ZeroPair` into it, followed by the separate third zero store. This aggregate copy produces separate zero registers, including the target `r9/r10` pair, and restores `r8` for faceCount and all prologue scheduling. A 64-bit diagnostic first identified paired-word lowering; the integrated source uses only C++98 structs and ints, with no volatile fields or long-long extension.

Validation: strict `OK fn_8011E6D8 129/129`, zero asm instructions, retail DOL SHA-1 passes, report/dashboard regenerated. Configuration now has 1,420 Matching entries.

## fn_801b49c8 — reviewed, still NonMatching

Fresh strict comparison is **56/58**, with only +0x3c and +0x40 swapped. Retail has `li r4,6` before `mr r5,r31`; the candidate has the reverse. Historical notes counted this swap as 57/58; registry corrected to the authoritative instruction-position count.

81 focused probes covered native C++ virtual dispatch, scalar call/return and formal parameter types, command pseudo reuse, inline expression evaluation, aggregate arguments and local packets, typed member accesses, and volatile entry diagnostics. None matches. All rejected variants stay isolated; the production source and NonMatching configuration are unchanged. No codegen flags, toolchain files, or verifier tolerances were altered.

Fresh stock RTL/sched1/sched2 dumps are preserved under `analysis-notes/candidates/five-focus-2026-11-23/fn_801b49c8.stock.*`. The raw scalar call setup and scheduler dependence graph remain the next focused investigation. Current evidence does not establish that no valid source solution exists.

## Final validated state

Four selected units promoted in separate commits, adding **1,400 complete code bytes**. The report records **1,420 complete units** and **179,672 complete code bytes**. Dashboard regenerated after every promotion. Final retail SHA-1 passes. The fifth unit remains explicitly blocked; this batch is not claimed as five completed promotions. All 192 isolated probe results (including five compiler errors) are retained in `results1.json` through `results15.json` in the candidate directory.
