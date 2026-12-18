# CSounds probe 15

Tested single-vector transform loops and explicit distance failure-block placement, preserving not-greater behavior. No verifier improvement.

Diagnostic builds use -mps-float. Production flags and sound source are unchanged. Candidate sources, objects and reproducible probe drivers are in `analysis-notes/work/scene-effects-swoosh-batch1/`.

```text
15-mic-loop-index OK fn_80080610 81/81
15-mic-loop-index FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 512/492
15-mic-loop-index FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-mic-loop-increment OK fn_80080610 81/81
15-mic-loop-increment FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 520/492
15-mic-loop-increment FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-mic-copy-for OK fn_80080610 81/81
15-mic-copy-for FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 500/492
15-mic-copy-for FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-mic-copy-aggregate OK fn_80080610 81/81
15-mic-copy-aggregate FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
15-mic-copy-aggregate FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-dist-labels OK fn_80080610 81/81
15-dist-labels FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
15-dist-labels FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-dist-else-ret OK fn_80080610 81/81
15-dist-else-ret FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
15-dist-else-ret FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-dist-ternary OK fn_80080610 81/81
15-dist-ternary FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
15-dist-ternary FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
15-dist-negated OK fn_80080610 81/81
15-dist-negated FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
15-dist-negated FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440

```
