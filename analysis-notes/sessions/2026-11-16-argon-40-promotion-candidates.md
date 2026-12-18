# Forty promotion candidates — Argon handoff (2026-11-16)

> **Update, 2026-11-16:** `fn_80197a34` and `fn_80194668` are now promoted; all required checks passed. Their dossiers below preserve the earlier pre-promotion snapshot. The remaining 38 units are the current work queue. See [promotion evidence](../units/fn_80197A34/2026-11-16-fn-80194668-matches.md).

## Scope and confidence

These are 40 currently configured `NonMatching` game units with existing non-placeholder source, retail code size at most 340 bytes, and a build-report fuzzy score above 90%. The report score is a triage signal, not a byte or instruction match; size-mismatch results below do not establish a one-instruction-only semantic gap. This selection is a practical shortlist, not a proof that no other unit is easier. The full current report was used to select candidates; all 40 sources and existing registry notes were inspected. `ninja -n` reported all 40 compiled objects up to date. Verification results below are from `python3 tools/verify_unit.py game/<unit> --all` on 2026-11-16. Current source claims and historical blocker entries can be stale.

**Top priority:** `fn_80197a34` and `fn_80194668` each also passed fresh stock ProDG compilation, relocation-aware verification (31/31 and 27/27), and asmcheck (0 instructions). They are promotion candidates, not yet promoted: the project requires checking the linked DOL SHA and rebuilding the report and dashboard after configuration changes. The user requested a handoff, so no status was changed here.

Existing register pins are being left as they are at the user's request. New or edited game source must follow the current `AGENTS.md`: C++98, no register pins, inline asm, or empty asm barriers; use stock ProDG flags. `asmcheck` alone does not detect register pins. `fn_8019ec60` currently has pins, so its existing score is not a compliant unpinned baseline.

## How to work together

1. Start from the current source and retail split object, not historical score claims. Preserve ABI, exact function behavior, constants, relocations and call signatures; do not use arbitrary type or alias changes solely to force a score.
2. Make experiments in temporary files. Compile with the project stock ProDG 3.9.3 build flags (`-O2 -G0`) and compare using `python3 tools/verify_unit.py <retail.o> <candidate.o> --all`. Check instruction diffs and relevant relocation targets. Size failures give bytes, not matched instruction counts.
3. For a candidate to be promoted: verify all functions, run `python3 tools/asmcheck.py game/<unit>`, check source for pins/asm, promote in `configure.py`, build `ninja build/GJXP51/main.dol` and run `sha1sum -c config/GJXP51/build.sha1`; then run `ninja build/GJXP51/report.json` and `python3 tools/generate_dashboard.py`. Update blocker registry and write evidence after gates pass. Observe repository rules and preserve existing working-tree edits.
4. When reporting experiments, include candidate source shape, compilation flags, exact verifier output, code size, first differing offset and semantic caveats. Relocation-aware verifier and DOL SHA are the authorities, not fuzzy scores.

See [compiler lever playbook](../evidence/compiler-lever-playbook.md), [blocked registry](blocked-registry.md), [near-match triage](2026-11-12-near-match-triage.md), and [previous blueprint tests](2026-11-16-blueprint-candidate-tests.md). Earlier tmp harness paths in notes may no longer exist. `tools/ngccc.py` currently cannot find its documented native cc1plus in this checkout; the fresh checks here used the stock `ngccc.exe` command emitted by `ninja -t commands`, outside the sandbox because wibo needs a blocked syscall.

> **Update:** `fn_8019479c` was promoted at 44/44 after the split-pointer vector experiment. See [cluster sweep](2026-11-16-cluster-sweep.md).

> **Constant audit:** `fn_80161d70` retail and compiled bias bytes are equal, but frame and ownership remain unresolved; see [constant ownership investigation](../units/fn_80161D70/2026-11-16-constant-ownership.md).

## Next work groups from Argon

- Vector and structure copies: `fn_80194ca0`, `fn_8019479c`; examine aggregate copying and split member pointers.
- Booleanized null tests: `player_interact_push`, `player_attack_knockback`, `player_water_dampening`, `player_swim_stroke`, `fn_8019ed20`; investigate the `subfic`/`adde` form and pointer lifetimes.
- Floating-point allocation: `fn_801a87bc`, `fn_801a77a8`; compare f30/f31 live ranges and preserve call timing.
- Frame and prologue: `fn_80161d70`, `fn_801722f0`, `fn_801970a8`; inspect the current diff before testing stack layout or padding. The precise gap for `fn_801722f0` is not yet established as a frame mismatch.

These are experiment leads, not demonstrated fixes.

> Update: `fn_801ae42c` promoted at 61/61; [evidence](../units/fn_801AE42C/2026-11-16-match.md). The original queue now has 36 remaining units.

## Candidate dossiers

Order follows descending report fuzzy score, subject to the two already verified candidates above; it is not a claim that later candidates are necessarily harder. The evidence extracts are historical leads and can conflict with current verifier results.

### 1. `fn_80197a34`

- Source: [`fn_80197a34.cpp`](../../src/game/fn_80197a34.cpp); retail size 124 bytes; report fuzzy 100.00%.
- Current verification: `OK fn_80197A34 31/31`.
- Existing lead: ## fn_80197a34 — BLOCKED
- Source landmarks (declarations/calls): `BuildAngles__15CSchizoRotationFRC10quaternion, SetRotations__6CActorFRC7radian3, fn_80197A34`.
- Next experiment: Fresh source compile verified 31/31 and asmcheck 0. Run the linked DOL build and SHA-1 after promotion, refresh report/dashboard, and remove its stale blocker entry only after every gate passes.

### 2. `fn_80194668`

- Source: [`fn_80194668.cpp`](../../src/game/fn_80194668.cpp); retail size 108 bytes; report fuzzy 100.00%.
- Current verification: `OK fn_80194668 27/27`.
- Existing lead: ### fn_80194668
- Source landmarks (declarations/calls): `BuildAngles__15CSchizoRotationFRC10quaternion, x_ModAngle2__Ff, fn_80194668`.
- Next experiment: Fresh source compile verified 27/27 and asmcheck 0. Same promotion gates as the preceding unit; both use the same vector-copy source shape, so investigate together.

### 3. `fn_801ae42c`

- Source: [`fn_801ae42c.cpp`](../../src/game/fn_801ae42c.cpp); retail size 244 bytes; report fuzzy 99.97%.
- Current verification: `FAIL fn_801AE42C 59/61 first@0024 reloc=None/None`.
- Existing lead: Store ordering at 0x490 (+0x4 then +0x8 in retail vs +0x8 then +0x4 in compiled code)
- Source landmarks (declarations/calls): `x_frand__Fff, fn_801CF960, fn_801AE42C`.
- Next experiment: Inspect the two differing instructions starting at 0x24 and vector stores around self+0x490; compare aggregate vector copy with explicit stores, preserving the helper calls and values.

### 4. `fn_80161d70`

- Source: [`fn_80161d70.cpp`](../../src/game/fn_80161d70.cpp); retail size 280 bytes; report fuzzy 99.84%.
- Current verification: `FAIL fn_80161D70 57/70 first@0000 reloc=None/None`.
- Existing lead: fn_80161d70 | 57/70 | 280/280 | frame 48 vs 56 (+8 B bottom padding, systematic) + int->double magic in local .rodata vs shared lbl_80276530 (constant-pool); inline dynamic_cast body incl. isType r30 already matches
- Source landmarks (declarations/calls): `LogWarning__5CGameFPCce, dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type, fn_800F07F0, x_strlen__FPCc, fn_800D3F98, fn_80161D70`.
- Next experiment: Investigate the 8-byte frame discrepancy independently from the two constant-pool relocations. Try the documented unused local padding lever, then inspect ownership of the integer-to-double bias constant.

### 5. `fn_80196814`

- Source: [`fn_80196814.cpp`](../../src/game/fn_80196814.cpp); retail size 184 bytes; report fuzzy 99.57%.
- Current verification: `FAIL fn_80196814 42/46 first@0064 reloc=None/None`.
- Existing lead: `fn_80196814` | 46 | 42/46 words: identical code but `begin` in `r9` vs retail `r4` and length in `r11` vs retail `r9` (value already in `r0`). Permuter best (44/46, first@0x78) uses `selector = *begin` in the condition, which fixes begin=`r4`/count=`r9` but forces the compare value into `r30` (selector is live across the first call). Base-shaped source keeps value=`r0` but the allocator ties begin/count to `r9`/`r11`; no shape found that yields `r4`/`r9`/`r0`.
- Source landmarks (declarations/calls): `fn_80251790, fn_802519C4, fn_801978E4, fn_80196814`.
- Next experiment: Compare iterator begin and length live ranges near 0x64. Prior notes mention a 44/46 permuter variant using selector = *begin; locate or recreate it and validate its semantics before combining changes.

### 6. `fn_8019a1c0`

- Source: [`fn_8019a1c0.cpp`](../../src/game/fn_8019a1c0.cpp); retail size 224 bytes; report fuzzy 99.46%.
- Current verification: `FAIL fn_8019A1C0 51/56 first@005c reloc=None/None`.
- Existing lead: fn_8019a1c0 | 16/56 (220/224 B) | one short: retail copies obj to a second register (`mr r9,r10`) and schedule
- Source landmarks (declarations/calls): `Player__6CLevelCFi, fn_800D00AC, fn_800D5830, fn_8019A1C0`.
- Next experiment: Use the current 51/56 source, not the older 16/56 registry snapshot. Inspect BB4 local allocation and subfic scratch at 0x5c; vary the lifetime of intermediate pointers and booleans.

### 7. `fn_801a87bc`

- Source: [`fn_801a87bc.cpp`](../../src/game/fn_801a87bc.cpp); retail size 136 bytes; report fuzzy 99.26%.
- Current verification: `FAIL fn_801A87BC 29/34 first@0024 reloc=None/None`.
- Existing lead: FPR f30/f31 allocation priority swap (sister to fn_801a7a48)
- Source landmarks (declarations/calls): `UpdateEffectiveTime__9CParticleFv, fn_801A87BC`.
- Next experiment: Compare with fn_801a77a8 and the fn_801a7a48 rescue note: both live floating-point values swap f30/f31. Change expression lifetimes or use counts without changing arithmetic or call timing.

### 8. `fn_801a77a8`

- Source: [`fn_801a77a8.cpp`](../../src/game/fn_801a77a8.cpp); retail size 132 bytes; report fuzzy 99.24%.
- Current verification: `FAIL fn_801A77A8 28/33 first@0024 reloc=None/None`.
- Existing lead: FPR f30/f31 allocation priority swap (sister to fn_801a7a48)
- Source landmarks (declarations/calls): `UpdateEffectiveTime__9CParticleFv, fn_801A77A8`.
- Next experiment: Pair with fn_801a87bc; inspect FPR births, uses, and call-crossing lifetimes. Treat the documented f30/f31 allocation tie as an open research problem rather than assuming a simple fix.

### 9. `fn_80194ca0`

- Source: [`fn_80194ca0.cpp`](../../src/game/fn_80194ca0.cpp); retail size 152 bytes; report fuzzy 98.82%.
- Current verification: `FAIL fn_80194CA0 31/38 first@0060 reloc=None/None`.
- Existing lead: Store of returned vector3 to phys + 0x1c emits words in order +0x1c, +0x24, +0x20 (X, Z, Y) in retail vs X, Y, Z in compiler
- Source landmarks (declarations/calls): `AddPhysics__6CActorFv, fn_80194CA0`.
- Next experiment: Inspect returned-vector copy to physics fields +0x1c/+0x24/+0x20. Try the playbook aggregate-copy shape and compare the return ABI and field store sequence.

### 10. `fn_801ad12c`

- Source: [`fn_801ad12c.cpp`](../../src/game/fn_801ad12c.cpp); retail size 264 bytes; report fuzzy 98.14%.
- Current verification: `FAIL fn_801AD12C size 260/264`.
- Existing lead: - `fn_801ad12c` — 65/66 insns (260/264 B). Same single missing list-pointer `mr`. Class 4 register matrix.
- Source landmarks (declarations/calls): `list_size_safe, Info_safe, fn_801AD12C`.
- Next experiment: Inspect list traversal for the missing pointer copy. Apply the fn_80196b10 shared-pointer pseudo lifetime pattern only if the two guarded uses have equivalent semantics.

### 11. `fn_80177690`

- Source: [`fn_80177690.cpp`](../../src/game/fn_80177690.cpp); retail size 320 bytes; report fuzzy 98.12%.
- Current verification: `FAIL fn_80177690 size 316/320`.
- Existing lead: block placement; branch offsets +0x80/+0x74/+0xb8
- Source landmarks (declarations/calls): `Camera__6CLevelCFi, dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type, FollowBehavior__13CJinxedCameraCFv, fn_801AB47C, fn_80177690`.
- Next experiment: Compare branch placement and offsets at 0x80/0x74/0xb8. Experiment with equivalent if/else structure and shared return blocks; verify every branch target.

### 12. `player_interact_push`

- Source: [`player_interact_push.cpp`](../../src/game/player_interact_push.cpp); retail size 288 bytes; report fuzzy 98.12%.
- Current verification: `FAIL fn_80184B88 size 284/288`.
- Existing lead: Retail subfic/adde into CR7 (subfic r8, r9, 0; adde r0, r8, r9; mr r11, r9; cmpwi cr7, r0, 0); pure C++ eliminates redundant copy
- Source landmarks (declarations/calls): `fn_800D6328, fn_800D62F0, fn_80184B88`.
- Next experiment: Compare the null-test sequence and missing mr around the subfic/adde CR7 idiom. Try the documented shared pointer pseudo pattern while retaining the type checks and call order.

### 13. `fn_801a37a0`

- Source: [`fn_801a37a0.cpp`](../../src/game/fn_801a37a0.cpp); retail size 252 bytes; report fuzzy 98.02%.
- Current verification: `FAIL fn_801A37A0 size 248/252`.
- Existing lead: ## fn_801a37a0
- Source landmarks (declarations/calls): `UpdateEffectiveTime, fn_801A37A0`.
- Next experiment: Inspect the full instruction diff and the particle time-update control flow; isolate whether the missing word is branch layout, a copy, or a frame change before selecting a lever.

### 14. `fn_801a02d0`

- Source: [`fn_801a02d0.cpp`](../../src/game/fn_801a02d0.cpp); retail size 192 bytes; report fuzzy 97.54%.
- Current verification: `FAIL fn_801A02D0 size 196/192`.
- Existing lead: ## fn_801a02d0 — BLOCKED (class 2)
- Source landmarks (declarations/calls): `fn_8019ECF0, fn_801A0390, fn_801A02D0`.
- Next experiment: Inspect constant-pool relocations and branch shape separately; current output is one word longer. Check source constant ownership and floating-point comparison semantics.

### 15. `player_attack_knockback`

- Source: [`player_attack_knockback.cpp`](../../src/game/player_attack_knockback.cpp); retail size 168 bytes; report fuzzy 97.38%.
- Current verification: `FAIL fn_80181ECC size 164/168`.
- Existing lead: Retail subfic/adde booleanized null-check idiom with mr r11, r9 register copy
- Source landmarks (declarations/calls): `fn_800D01BC, get_val, fn_80181ECC`.
- Next experiment: Focus on the null guard and repeated reads from self+0x144. Try the fn_80196b10 pointer lifetime technique, verifying the get_val inlining and boolean semantics.

### 16. `player_water_dampening`

- Source: [`player_water_dampening.cpp`](../../src/game/player_water_dampening.cpp); retail size 180 bytes; report fuzzy 96.89%.
- Current verification: `FAIL fn_80177E28 size 176/180`.
- Existing lead: subfic/adde redundant mr after booleanized null test
- Source landmarks (declarations/calls): `fn_80197AB0, fn_80177D00, fn_801AC468, fn_80177E28`.
- Next experiment: Inspect the post-call pointer read, null flag, and guarded loads. Test a shared temporary pointer across guarded reads and compare the missing copy without changing call order.

### 17. `fn_8017fd6c`

- Source: [`fn_8017fd6c.cpp`](../../src/game/fn_8017fd6c.cpp); retail size 176 bytes; report fuzzy 96.70%.
- Current verification: `FAIL fn_8017FD6C size 172/176`.
- Existing lead: subfic/adde/mr booleanized null test sequence with r10/r11 swapped in condition register matrix
- Source landmarks (declarations/calls): `fn_80178218, fn_8017FD6C`.
- Next experiment: Compare the null-test scratch-register matrix and CR selection. Try adjusting when the pointer copy is born and last used, keeping both conditional paths intact.

### 18. `fn_8019479c`

- Source: [`fn_8019479c.cpp`](../../src/game/fn_8019479c.cpp); retail size 176 bytes; report fuzzy 96.66%.
- Current verification: `FAIL fn_8019479C size 172/176`.
- Existing lead: ### fn_8019479c — 0/44 (size 172/176, compiled one instruction short)
- Source landmarks (declarations/calls): `BuildAngles__15CSchizoRotationFRC10quaternion, SetRotations__6CActorFRC7radian3, fn_8019479C`.
- Next experiment: Inspect the retail 176-byte vector path against the 172-byte source output; identify the missing instruction before testing aggregate copy and temporary lifetime changes.

### 19. `fn_801b49c8`

- Source: [`fn_801b49c8.cpp`](../../src/game/fn_801b49c8.cpp); retail size 232 bytes; report fuzzy 96.55%.
- Current verification: `FAIL fn_801B49C8 56/58 first@003c reloc=None/None`.
- Existing lead: Irreducible single-schedule tie at 0x3c (li r4, 6; mr r5, r31 vs mr r5, r31; li r4, 6)
- Source landmarks (declarations/calls): `Player__6CLevelCFi, fn_800D3F30, fn_801B49C8`.
- Next experiment: Inspect the 0x3c pair li r4,6 / mr r5,r31. Test the playbook call-dependency lever and return type declarations only when supported by actual callee evidence.

### 20. `text_iterator_step`

- Source: [`text_iterator_step.cpp`](../../src/game/text_iterator_step.cpp); retail size 296 bytes; report fuzzy 96.49%.
- Current verification: `FAIL fn_801A0998 71/74 first@0040 reloc=None/None`.
- Existing lead: Retail uses record-form move mr. r3, r3 to test return value; ProDG always emits cmpwi r3, 0
- Source landmarks (declarations/calls): `fn_8023D040, fn_80083148, fn_80082FB4, fn_0x8022473C, fn_0x80226318, fn_802532B8, fn_802532F8, fn_801A0998`.
- Next experiment: Investigate retail record-form mr. r3,r3 versus cmpwi after the helper return. Try alternative boolean control flow in C++; preserve the iterator side effects and note that previous attempts called this a hard compiler limitation.

### 21. `fn_801b0c6c`

- Source: [`fn_801b0c6c.cpp`](../../src/game/fn_801b0c6c.cpp); retail size 248 bytes; report fuzzy 96.35%.
- Current verification: `FAIL fn_801B0C6C 35/62 first@0064 reloc=None/None`.
- Existing lead: Actor constructor calling fn_801CF80C with multi-level member stores
- Source landmarks (declarations/calls): `fn_801CF80C, __t8safe_ptr1Z6CActor, fn_8023F044, fn_801B0C6C`.
- Next experiment: Inspect the constructor diff beginning at 0x64; separate vtable, safe-pointer initialization, and float-store ordering into independent experiments. Current 35/62 is lower than fuzzy percentage suggests.

### 22. `fn_8019ed20`

- Source: [`fn_8019ed20.cpp`](../../src/game/fn_8019ed20.cpp); retail size 148 bytes; report fuzzy 96.35%.
- Current verification: `FAIL fn_8019ED20 size 144/148`.
- Existing lead: Retail subfic/adde bool idiom into CR7 (subfic r10, r3, 0; adde r0, r10, r3; cmpwi cr7, r0, 0) across enum checks
- Source landmarks (declarations/calls): `fn_80196720, fn_8019ED20`.
- Next experiment: Examine the booleanized null check and enum comparisons; test explicit shared flag and guarded-pointer scope variants, with special attention to CR7 and fallthrough.

### 23. `fn_80198a50`

- Source: [`fn_80198a50.cpp`](../../src/game/fn_80198a50.cpp); retail size 140 bytes; report fuzzy 96.26%.
- Current verification: `FAIL fn_80198A50 size 136/140`.
- Existing lead: fn_80198a50 | FAIL size 136/140 bytes (34/35 insns) | class 4 / 3 — constant address held in `r29` (extra save
- Source landmarks (declarations/calls): `fn_80198A50`.
- Next experiment: Examine the address lifetime of the constant held in r29, including the save/restore implications. Try splitting address calculation and use without altering global accesses.

### 24. `fn_8016f20c`

- Source: [`fn_8016f20c.cpp`](../../src/game/fn_8016f20c.cpp); retail size 308 bytes; report fuzzy 95.52%.
- Current verification: `FAIL fn_8016F20C size 312/308`.
- Existing lead: frame 48 vs 40, same saved set
- Source landmarks (declarations/calls): `AddPhysics__6CActorFv, BuildAngles__15CSchizoRotationFRC10quaternion, SetRotations__6CActorFRC7radian3, fn_80197AB0, fn_801AC824, fn_8019863C, fn_801782D8, UseUnderwaterSwimCam__13CJinxedCameraFi, fn_8016F20C`.
- Next experiment: Inspect stack allocation and vector temporary lifetime: compiled size is 312 vs 308 retail and older notes describe a frame mismatch. Compare the complete prologue before trying local layout changes.

### 25. `fn_801b60e4`

- Source: [`fn_801b60e4.cpp`](../../src/game/fn_801b60e4.cpp); retail size 336 bytes; report fuzzy 94.90%.
- Current verification: `FAIL fn_801B60E4 size 328/336`.
- Existing lead: No specific registry note located; inspect retail and current object.
- Source landmarks (declarations/calls): `__cl__Ct8safe_ptr1Z6CActor, fn_800CB864, fn_801CE574, fn_801B60E4`.
- Next experiment: The source comment says MATCHING but the current object is 328/336 bytes and verifier fails. Inspect the missing eight bytes and any stale source claim before considering a promotion.

### 26. `fn_801abf44`

- Source: [`fn_801abf44.cpp`](../../src/game/fn_801abf44.cpp); retail size 256 bytes; report fuzzy 94.81%.
- Current verification: `FAIL fn_801ABF44 52/64 first@0040 reloc=None/None`.
- Existing lead: Safe pointer + collision test register allocation across helper calls
- Source landmarks (declarations/calls): `FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f, SourcePosition__10CCollisionCFv, SetPosition__6CActorFRC7vector3, fn_8011A308, fn_801ABF44`.
- Next experiment: Investigate safe-pointer and collision-call live ranges starting at 0x40. Preserve collision output and vector ABI while varying temporary scopes; 52/64 leaves more than a one-word gap.

### 27. `astani_decode_char`

- Source: [`astani_decode_char.cpp`](../../src/game/astani_decode_char.cpp); retail size 252 bytes; report fuzzy 94.81%.
- Current verification: `FAIL fn_80159E28 size 256/252`.
- Existing lead: Haifa scheduler tie-breaking swap on lfs f1, 0x348(r31) and lfs f0, lbl_80275080
- Source landmarks (declarations/calls): `fn_800F07F0, compare__Q25x_std6stringCFPCc, __as__Q25x_std6stringFPCc, fn_800D6AB4, fn_800F02DC, fn_80159E28`.
- Next experiment: Compare the field and constant loads around the scheduler tie; inspect the current 256/252 size first, since the old note alone does not explain the whole discrepancy.

### 28. `bosses_cnormalyabu1`

- Source: [`bosses_cnormalyabu1.cpp`](../../src/game/bosses_cnormalyabu1.cpp); retail size 336 bytes; report fuzzy 94.69%.
- Current verification: `FAIL Begin__Q26Bosses12CNormalYabu1 size 332/336`.
- Existing lead: No specific registry note located; inspect retail and current object.
- Source landmarks (declarations/calls): `x_strcmp__FPCcT0, fn_801B5D88, link__t8safe_ptr1Z6CActorP6CActor, __rf__17safe_ptrCFv, SetActive__6CActorFi, fn_802256C0, link, Begin`.
- Next experiment: Inspect the whole constructor/function and current 332/336 diff; no blocker note was found. Identify the first missing instruction and validate each helper call and symbol.

### 29. `fn_801722f0`

- Source: [`fn_801722f0.cpp`](../../src/game/fn_801722f0.cpp); retail size 252 bytes; report fuzzy 94.52%.
- Current verification: `FAIL fn_801722F0 size 248/252`.
- Existing lead: ## fn_801722f0
- Source landmarks (declarations/calls): `fn_8016A064, fn_8017E50C, fn_801722F0`.
- Next experiment: Inspect the 248/252 diff and the conditional branches in the state transition. Establish whether the missing instruction is code shape or a relocation before permuting.

### 30. `fn_8016c84c`

- Source: [`fn_8016c84c.cpp`](../../src/game/fn_8016c84c.cpp); retail size 292 bytes; report fuzzy 94.41%.
- Current verification: `FAIL fn_8016C84C size 288/292`.
- Existing lead: fn_8016c84c | FAIL size 288/292 | 0 | 3
- Source landmarks (declarations/calls): `fn_801986F0, x_sqrt__Ff, fn_80181D9C, fn_8019801C, fn_8017A820, fn_8016C84C`.
- Next experiment: Compare frame and local vector lifetimes against the 292-byte retail body. A registry class label alone is insufficient to identify the missing instruction.

### 31. `fn_8019ec60`

- Source: [`fn_8019ec60.cpp`](../../src/game/fn_8019ec60.cpp); retail size 144 bytes; report fuzzy 94.28%.
- Current verification: `FAIL fn_8019EC60 33/36 first@0044 reloc=None/None`.
- Existing lead: Haifa sched1 priority tie: mr r4, r30 scheduled before stores 0x260 and 0x268; pure C++ prioritizes stores first
- Source landmarks (declarations/calls): `__nw__FUi, fn_801F06D0, SpawnActor__6CLevelFP6CActorP6CActor, fn_801936B4, fn_8019EC60`.
- Next experiment: This source already contains register pins; do not add more. Establish an unpinned baseline before testing the field-store / argument-copy scheduling tie. Source edits must satisfy the current no-pin rule.

### 32. `useunderwaterswimcam_13cjinxedcamerafi`

- Source: [`useunderwaterswimcam_13cjinxedcamerafi.cpp`](../../src/game/useunderwaterswimcam_13cjinxedcamerafi.cpp); retail size 212 bytes; report fuzzy 94.09%.
- Current verification: `FAIL UseUnderwaterSwimCam__13CJinxedCameraFi size 208/212`.
- Existing lead: ### useunderwaterswimcam_13cjinxedcamerafi — 52/53 (compiled 208 vs retail 212)
- Source landmarks (declarations/calls): `__opP6CActor__Ct8safe_ptr1Z6CActor, UseUnderwaterSwimCam__13CJinxedCameraFi`.
- Next experiment: Inspect the 208/212 diff for the underwater camera helper; compare the follow-camera type definitions and stack/vector copy lowering before adjusting source shape.

### 33. `fn_801934fc`

- Source: [`fn_801934fc.cpp`](../../src/game/fn_801934fc.cpp); retail size 248 bytes; report fuzzy 93.84%.
- Current verification: `FAIL fn_801934FC size 252/248`.
- Existing lead: fn_801934fc | 252 B vs 248 B | one extra saved register/constant live-range; retail keeps the zero constant in
- Source landmarks (declarations/calls): `BuildAngles, x_ModAngle2, SetRotations, fn_801934FC`.
- Next experiment: Inspect why a constant survives across calls and adds a callee-saved register. Try narrowing its live range and compare prologue, reloads, and store order.

### 34. `player_cliff_climb_up`

- Source: [`player_cliff_climb_up.cpp`](../../src/game/player_cliff_climb_up.cpp); retail size 304 bytes; report fuzzy 93.38%.
- Current verification: `FAIL fn_80169B70 size 300/304`.
- Existing lead: ## player_cliff_climb_up (`fn_80169B70`)
- Source landmarks (declarations/calls): `fn_80178218, fn_800D231C, fn_80169B70`.
- Next experiment: Compare the 300/304 output around x_std::max, damage information, and branch layout; isolate the missing word before exploring register allocation.

### 35. `fn_801671cc`

- Source: [`fn_801671cc.cpp`](../../src/game/fn_801671cc.cpp); retail size 188 bytes; report fuzzy 93.21%.
- Current verification: `FAIL fn_801671CC size 184/188`.
- Existing lead: ## fn_801671cc — BLOCKED (closed class 4)
- Source landmarks (declarations/calls): `fn_80250810, fn_801671CC`.
- Next experiment: Inspect the V3 copies and control-flow paths around the class-4 register gap. The historical closed-class label is a warning, not proof that no pure-C++ variant exists.

### 36. `fn_801af0f4`

- Source: [`fn_801af0f4.cpp`](../../src/game/fn_801af0f4.cpp); retail size 236 bytes; report fuzzy 93.14%.
- Current verification: `FAIL fn_801AF0F4 size 232/236`.
- Existing lead: `game/fn_801af0f4` | 58/59 (size 232/236) | Class 4 block placement: retail tests `q`, branches to an out-of-l
- Source landmarks (declarations/calls): `x_frand__Fff, Player__6CLevelCFi, fn_801CF914, fn_801AF0F4`.
- Next experiment: Compare the q-test, out-of-line branch and fallthrough layout. Try equivalent conditional nesting while preserving floating-point edge cases and symbol aliases.

### 37. `player_swim_stroke`

- Source: [`player_swim_stroke.cpp`](../../src/game/player_swim_stroke.cpp); retail size 192 bytes; report fuzzy 92.92%.
- Current verification: `FAIL fn_801782D8 size 188/192`.
- Existing lead: Retail subfic/adde bool null check idiom produces condition code in cr7; compiler emits 1 extra instruction (li r3, 0)
- Source landmarks (declarations/calls): `fn_801782D8`.
- Next experiment: Focus on repeated guarded reads from self+0x144 and the return-value materialization. Test the shared-temp diamond lever while checking the CR7/null behavior.

### 38. `fn_8019bb04`

- Source: [`fn_8019bb04.cpp`](../../src/game/fn_8019bb04.cpp); retail size 188 bytes; report fuzzy 92.89%.
- Current verification: `FAIL fn_8019BB04 size 184/188`.
- Existing lead: `fn_8019bb04` | 184/188 B, 23/47 | Stack-slot order differs: target puts `initialValue` at `r1+8` and both all
- Source landmarks (declarations/calls): `__ct__6CActorFv_800BA1C4, fn_80252578, fn_8023F044, fn_802525C0`.
- Next experiment: Compare stack offsets for initialValue and both allocations; try declaration order and nonoverlapping scopes without changing constructor calls. Re-check current output before trusting the historical 23/47.

### 39. `fn_801970a8`

- Source: [`fn_801970a8.cpp`](../../src/game/fn_801970a8.cpp); retail size 184 bytes; report fuzzy 92.83%.
- Current verification: `FAIL fn_801970A8 size 180/184`.
- Existing lead: fn_801970a8 | 0/46 | 184 | BLOCKED | class 3 frame size: retail `stwu r1,-0x20` vs compiled `-0x18`, same save
- Source landmarks (declarations/calls): `fn_8016B604, fn_8017F8D8, fn_801970A8`.
- Next experiment: Compare saved-register sets and stack slots; retail frame is reported 0x20 versus 0x18. Test the documented unused-local padding lever, then verify branches and all offsets.

### 40. `fn_80199df8`

- Source: [`fn_80199df8.cpp`](../../src/game/fn_80199df8.cpp); retail size 132 bytes; report fuzzy 92.79%.
- Current verification: `FAIL fn_80199DF8 size 128/132`.
- Existing lead: Nine-constant field initializer: retail loads self into r9 via mr r9, r3; compiler keeps self in r3
- Source landmarks (declarations/calls): `fn_80199DF8`.
- Next experiment: Inspect the missing mr r9,r3 and constant-load order. Try a separately scoped self pointer or aggregate stores, ensuring the same nine named constants and offsets.
