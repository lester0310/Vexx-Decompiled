# CSounds probe 17

Tested constructor-return matrix multiplication wrapped by assignment helpers and placement construction. Assignment wrappers retained 108/123. Placement-construction variants were 488/492 bytes and did not pass; an undersized candidate is not an improvement in verified matching.

Diagnostic builds use -mps-float. Production flags and sound source are unchanged. Candidate sources, objects and reproducible probe drivers are in `analysis-notes/work/scene-effects-swoosh-batch1/`.

```text
17-mic-direct OK fn_80080610 81/81
17-mic-direct FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-mic-direct FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-mic-local OK fn_80080610 81/81
17-mic-local FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-mic-local FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-mic-returnref OK fn_80080610 81/81
17-mic-returnref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-mic-returnref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-mic-localref OK fn_80080610 81/81
17-mic-localref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-mic-localref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-mic-placement-ref OK fn_80080610 81/81
17-mic-placement-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 488/492
17-mic-placement-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-mic-placement-ptr OK fn_80080610 81/81
17-mic-placement-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 488/492
17-mic-placement-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-dist-x-first OK fn_80080610 81/81
17-dist-x-first FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-dist-x-first FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
17-dist-zy-ref OK fn_80080610 81/81
17-dist-zy-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
17-dist-zy-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440

```
