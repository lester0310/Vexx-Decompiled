# CSounds independent matching probes

The diagnostic aggregate `struct { float target; int reserved[4]; } frame` makes fn_80080610 exact at 81/81; its unexplained frame reserve remains a source-recovery limitation. The best integrated diagnostic candidate is `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/06-frame.cpp`. No production source was changed.

## Full combined verification

```text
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
OK fn_80081D00 7/7
OK fn_800822A8 8/8
OK fn_80082360 18/18
OK IsSoundSuppressed__7CSoundsFv 6/6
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
OK fn_800822C8 38/38
OK GetListenerPosition__7CSoundsFv 26/26
OK fn_80080610 81/81
OK fn_80080754 50/50
FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
OK fn_80080BC0 89/89
OK CSounds::UnSuppressSound 3/3
```

## Probe results

```text
06-frame OK fn_80080610 81/81
06-frame FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
06-frame FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
06-mic-scope OK fn_80080610 81/81
06-mic-scope FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
06-mic-scope FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
06-mic-diff-outside OK fn_80080610 81/81
06-mic-diff-outside FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 536/492
06-mic-diff-outside FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
06-mic-scalar-temp OK fn_80080610 81/81
06-mic-scalar-temp FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 468/492
06-mic-scalar-temp FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
06-dist-ref OK fn_80080610 81/81
06-dist-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
06-dist-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
06-dist-nested OK fn_80080610 81/81
06-dist-nested FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
06-dist-nested FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
07-mic-shared OK fn_80080610 81/81
07-mic-shared FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 496/492
07-mic-shared FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
07-mic-set OK fn_80080610 81/81
07-mic-set FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
07-mic-set FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
07-distance-ptr OK fn_80080610 81/81
07-distance-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
07-distance-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 448/440

```
