# CSounds probe 13

Tested explicit Vec3 copy construction and assignment, plus distance control-flow shapes. Copy construction did not change the best code. Positive <= branches changed unordered-value handling and instruction shape; they are not substitutes for the retail not-greater branch.

Diagnostic builds use -mps-float. Production flags and sound source are unchanged. Candidate sources, objects and reproducible probe drivers are in `analysis-notes/work/scene-effects-swoosh-batch1/`.

```text
13-copyctor OK fn_80080610 81/81
13-copyctor FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-copyctor FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
13-assignment-members OK fn_80080610 81/81
13-assignment-members FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 484/492
13-assignment-members FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 420/440
13-assignment-words OK fn_80080610 81/81
13-assignment-words FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-assignment-words FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 432/440
13-dist-positive OK fn_80080610 81/81
13-dist-positive FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-dist-positive FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 11/110 first@0408 reloc=None/None
13-dist-retvar OK fn_80080610 81/81
13-dist-retvar FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-dist-retvar FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 444/440
13-dist-inverted OK fn_80080610 81/81
13-dist-inverted FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-dist-inverted FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 11/110 first@0408 reloc=None/None
13-dist-positive-copyctor OK fn_80080610 81/81
13-dist-positive-copyctor FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-dist-positive-copyctor FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 11/110 first@0408 reloc=None/None
13-dist-assignhelper OK fn_80080610 81/81
13-dist-assignhelper FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
13-dist-assignhelper FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440

```
