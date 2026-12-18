# CSounds attempt 24: microphone exact match

Neon, the method-binding hypothesis succeeded. `24-mic-method-helper` and `24-mic-method-direct-ref` both pass **123/123 relocation-aware words** for FindSoundVirtualMicrophone. All 15 former differences are gone; there is no remaining transform scheduling diff to diagnose.

The helper variant moves the reference binding before the dirty refresh branch, retaining a separate inner transform helper. The direct variant only passes when `const Matrix4Stub& m=invMat` is retained; direct `invMat.M` and pointer variants are 488/492 bytes. This supports the specific inline reference-binding mechanism; it does not establish an original retail source declaration with certainty.

The distance tests with `int ret=0` and the requested getters, late reference, and reference helper remain **436/440 bytes**. Passing soundPos by value grows it to 468/440. Therefore the proposed return-variable shell did not restore the missing instruction with this compiler. No winner exists for the distance function yet.

All builds use the existing diagnostic `-mps-float` and four scratch symbol renames. No production source or flags changed, and no unit was promoted. The conditional combined-winner/non-mps test was not triggered because distance still fails.

## Targeted results

```text
24-mic-method-helper OK fn_80080610 81/81
24-mic-method-helper OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
24-mic-method-helper FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-mic-method-direct OK fn_80080610 81/81
24-mic-method-direct FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 488/492
24-mic-method-direct FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-mic-method-direct-ref OK fn_80080610 81/81
24-mic-method-direct-ref OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
24-mic-method-direct-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-mic-method-ptr OK fn_80080610 81/81
24-mic-method-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 488/492
24-mic-method-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-dist-getters OK fn_80080610 81/81
24-dist-getters FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
24-dist-getters FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-dist-getters-yz OK fn_80080610 81/81
24-dist-getters-yz FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
24-dist-getters-yz FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-dist-late-ref OK fn_80080610 81/81
24-dist-late-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
24-dist-late-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-dist-helper OK fn_80080610 81/81
24-dist-helper FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
24-dist-helper FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
24-dist-helper-value OK fn_80080610 81/81
24-dist-helper-value FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
24-dist-helper-value FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 468/440
```

## Complete 55-function verification of the microphone winner

```text
OK fn_80080610 81/81
OK fn_80080754 50/50
OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
OK fn_80080BC0 89/89
OK fn_80080D24 20/20
OK fn_80080D74 19/19
OK fn_80080DC0 26/26
OK fn_80080E28 35/35
OK fn_80080EB4 35/35
OK fn_80080F40 22/22
OK fn_80080F98 30/30
OK fn_80081010 30/30
OK fn_80081088 31/31
OK fn_80081104 17/17
OK fn_80081148 15/15
OK fn_80081184 16/16
OK fn_800811C4 16/16
OK fn_80081204 16/16
OK fn_80081244 27/27
OK fn_800812B0 27/27
OK fn_8008131C 31/31
OK fn_80081398 42/42
OK fn_80081440 42/42
OK fn_800814E8 36/36
OK fn_80081578 36/36
OK fn_80081608 36/36
OK fn_80081698 36/36
OK fn_80081728 38/38
OK fn_800817C0 38/38
OK fn_80081858 38/38
OK fn_800818F0 38/38
OK fn_80081988 32/32
OK fn_80081A08 32/32
OK fn_80081A88 47/47
OK fn_80081B44 47/47
OK fn_80081C00 32/32
OK fn_80081C80 32/32
OK fn_80081D00 7/7
OK fn_80081D1C 37/37
OK fn_80081DB0 38/38
OK fn_80081E48 32/32
OK CSounds::SetOffset 42/42
OK fn_80081F70 31/31
OK fn_80081FEC 38/38
OK fn_80082084 38/38
OK CSounds::SetPosition 29/29
OK fn_80082190 38/38
OK fn_80082228 32/32
OK fn_800822A8 8/8
OK fn_800822C8 38/38
OK fn_80082360 18/18
OK GetListenerPosition__7CSoundsFv 26/26
OK IsSoundSuppressed__7CSoundsFv 6/6
OK CSounds::UnSuppressSound 3/3
```

Candidate: `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/24-mic-method-helper.cpp` and `24-mic-method-helper-fixed.o`. Reproduce with `probe24gen.py`, `probe24.py`, and `recheck24.py` in that folder.
