# CSounds FPR-layout diagnostic

The best standard-flag combined candidate remains 06-frame.cpp (53/55). The 08-mic-disthelper probe improves the microphone to 100/123 at its exact instruction count, with a 72-byte frame vs retail 80. The isolated 09-fpr-layout.cpp removes the artificial target reserve and uses -mps-float; fn_80080610 stays exact without padding, and the microphone improves to 108/123 with the retail frame. This is a flag diagnostic, not a production flag change or proof of historic configuration.

## Full flag-diagnostic verification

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
FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
OK fn_80080BC0 89/89
OK CSounds::UnSuppressSound 3/3
```

## Other probes

```text
08-mic-mat-local OK fn_80080610 81/81
08-mic-mat-local FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 496/492
08-mic-mat-local FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
08-mic-mat-assign OK fn_80080610 81/81
08-mic-mat-assign FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 516/492
08-mic-mat-assign FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
08-mic-disthelper OK fn_80080610 81/81
08-mic-disthelper FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 100/123 first@020c reloc=None/None
08-mic-disthelper FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
08-dist-ref OK fn_80080610 81/81
08-dist-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
08-dist-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
08-dist-ref-bound OK fn_80080610 81/81
08-dist-ref-bound FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
08-dist-ref-bound FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
08-dist-value-sound OK fn_80080610 81/81
08-dist-value-sound FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
08-dist-value-sound FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 468/440
08-dist-nested OK fn_80080610 81/81
08-dist-nested FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 95/123 first@020c reloc=None/None
08-dist-nested FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 448/440

```
