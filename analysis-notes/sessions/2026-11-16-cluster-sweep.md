# Cluster candidate sweep — 2026-11-16

Tested 31 temporary source variants with stock ProDG 3.9.3 using the existing unit build flags (`-O2 -G0`, C++); comparisons below use relocation-aware `verify_unit.py --all` against retail split objects. A size failure gives compiled/retail bytes, not an instruction score. Candidates are in `/tmp/rea-clusters` while that temporary directory remains available. No empty asm, inline asm, or register pins were introduced.

## Promotion: fn_8019479c

The fallback vector copy now reads X directly from `self + 0x108`, then reads Y and Z through a `const Vec3*` pointing at that address. This split member pointer source matches retail at **44/44**; direct aggregate assignment produced 180/176 bytes. The production source was updated and configured Matching. After rebuilding, `verify_unit.py game/fn_8019479c --all` returned `OK fn_8019479C 44/44`, asmcheck reported 0 instructions, the linked DOL SHA-1 passed, and the regenerated dashboard shows 176/176 matched bytes.

## Results by candidate

| Unit | Variant | Result |
| --- | --- | --- |
| `fn_80161d70` | `pad2` | `FAIL fn_80161D70 57/70 first@0000 reloc=None/None` |
| `fn_80161d70` | `pad4` | `FAIL fn_80161D70 57/70 first@0000 reloc=None/None` |
| `fn_80161d70` | `pad6` | `FAIL fn_80161D70 57/70 first@0000 reloc=None/None` |
| `fn_80161d70` | `pad8` | `FAIL fn_80161D70 57/70 first@0000 reloc=None/None` |
| `fn_801722f0` | `pad2` | `FAIL fn_801722F0 size 248/252` |
| `fn_801722f0` | `pad4` | `FAIL fn_801722F0 size 248/252` |
| `fn_801722f0` | `pad6` | `FAIL fn_801722F0 size 248/252` |
| `fn_801722f0` | `pad8` | `FAIL fn_801722F0 size 248/252` |
| `fn_8019479c` | `aggregate` | `FAIL fn_8019479C size 180/176` |
| `fn_8019479c` | `split_pointer` | `OK fn_8019479C 44/44` |
| `fn_80194ca0` | `aggregate_direct` | `FAIL fn_80194CA0 31/38 first@0060 reloc=None/None` |
| `fn_80194ca0` | `split_xyz` | `FAIL fn_80194CA0 size 148/152` |
| `fn_80194ca0` | `split_xzy` | `FAIL fn_80194CA0 size 148/152` |
| `fn_801970a8` | `pad2` | `FAIL fn_801970A8 size 180/184` |
| `fn_801970a8` | `pad4` | `FAIL fn_801970A8 size 180/184` |
| `fn_801970a8` | `pad6` | `FAIL fn_801970A8 size 180/184` |
| `fn_801970a8` | `pad8` | `FAIL fn_801970A8 size 180/184` |
| `fn_8019ed20` | `bool_type` | `FAIL fn_8019ED20 size 144/148` |
| `fn_8019ed20` | `copy_rebirth` | `FAIL fn_8019ED20 size 144/148` |
| `fn_801a77a8` | `first_pointer_reuse` | `FAIL fn_801A77A8 28/33 first@0024 reloc=None/None` |
| `fn_801a77a8` | `load_before_pointer` | `FAIL fn_801A77A8 28/33 first@0024 reloc=None/None` |
| `fn_801a87bc` | `first_pointer_reuse` | `FAIL fn_801A87BC 29/34 first@0024 reloc=None/None` |
| `fn_801a87bc` | `load_before_pointer` | `FAIL fn_801A87BC 29/34 first@0024 reloc=None/None` |
| `player_attack_knockback` | `bool_int` | `FAIL fn_80181ECC size 196/168` |
| `player_attack_knockback` | `shared_copy` | `FAIL fn_80181ECC size 164/168` |
| `player_interact_push` | `bool_int` | `FAIL fn_80184B88 size 284/288` |
| `player_interact_push` | `copy_scoped` | `FAIL fn_80184B88 size 284/288` |
| `player_swim_stroke` | `bool_int` | `FAIL fn_801782D8 size 188/192` |
| `player_swim_stroke` | `shared_copy` | `FAIL fn_801782D8 size 188/192` |
| `player_water_dampening` | `bool_int` | `FAIL fn_80177E28 size 176/180` |
| `player_water_dampening` | `shared_copy` | `FAIL fn_80177E28 size 176/180` |

## Interpretation and next work

- Vector: `fn_80194ca0` aggregate-direct kept 31/38, while explicit XYZ and XZY member stores produced 148/152 bytes. The promoted unit demonstrates that split addressing is useful for its particular fallback copy, not that it transfers unchanged to returned-vector copies.
- Boolean tests: each of the five units received one integer-null-flag variant and/or a scoped/shared-pointer variant. None matched. `player_attack_knockback` integer flag produced 196/168 bytes. These are narrow tests, not exhaustion of shared-temporary forms; call order and null guards were preserved in the attempted variants.
- Floating point: reordering the first-time load relative to the second-particle pointer and introducing a first-time address local both retained 29/34 and 28/33 in the two respective functions. Neither moved the initial mismatch at 0x24. No arithmetic reordering was attempted.
- Frame: unused arrays of 2, 4, 6 and 8 floats did not change verifier results for each of the three units. This compiler removed these particular unused locals, so this test does not rule out other stack-layout techniques. For `fn_80161d70`, inspection of object relocations confirms the target's bias load at 0xd0/0xe0 references `lbl_80276530`, while the compiled object references local `.rodata`; target stack offsets also differ. No split or relocation ownership was changed. `fn_801722f0` was not established to have a frame-only blocker.

All other units remain NonMatching. Do not treat an unchanged instruction count as proof that every instruction or semantics is unchanged; inspect candidate objects before combining variants.
