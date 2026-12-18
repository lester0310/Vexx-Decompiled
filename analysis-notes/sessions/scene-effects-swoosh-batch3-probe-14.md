# CSounds probe 14

Tested pointer/array transform parameters, live reference returns, and live listener-assignment returns. No verifier improvement. The listener pointer changed register allocation but did not restore the complete instruction sequence.

Diagnostic builds use -mps-float. Production flags and sound source are unchanged. Candidate sources, objects and reproducible probe drivers are in `analysis-notes/work/scene-effects-swoosh-batch1/`.

```text
14-mic-ptr OK fn_80080610 81/81
14-mic-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-mic-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-mic-array OK fn_80080610 81/81
14-mic-array FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-mic-array FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-mic-floatptr OK fn_80080610 81/81
14-mic-floatptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-mic-floatptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-mic-usedreturn OK fn_80080610 81/81
14-mic-usedreturn FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 98/123 first@0358 reloc=None/None
14-mic-usedreturn FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-dist-base-ptr OK fn_80080610 81/81
14-dist-base-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-dist-base-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-dist-base-ref OK fn_80080610 81/81
14-dist-base-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-dist-base-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
14-dist-positive-ptr OK fn_80080610 81/81
14-dist-positive-ptr FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-dist-positive-ptr FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 12/110 first@0414 reloc=None/None
14-dist-positive-ref OK fn_80080610 81/81
14-dist-positive-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
14-dist-positive-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 12/110 first@0414 reloc=None/None

```
