# CSounds probe 16

Tested vector accessors. Reference indexing altered microphone instructions but did not improve the score. Several distance value/const accessor probes failed to compile because initialization needed writable lvalues; they have no verification result.

Diagnostic builds use -mps-float. Production flags and sound source are unchanged. Candidate sources, objects and reproducible probe drivers are in `analysis-notes/work/scene-effects-swoosh-batch1/`.

```text
16-dist-index-ref OK fn_80080610 81/81
16-dist-index-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
16-dist-index-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
16-mic-index-ref OK fn_80080610 81/81
16-mic-index-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 107/123 first@0338 reloc=None/None
16-mic-index-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
16-mic-index-value OK fn_80080610 81/81
16-mic-index-value FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 107/123 first@0338 reloc=None/None
16-mic-index-value FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
16-mic-get-ref OK fn_80080610 81/81
16-mic-get-ref FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 107/123 first@0338 reloc=None/None
16-mic-get-ref FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440
16-mic-get-value OK fn_80080610 81/81
16-mic-get-value FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
16-mic-get-value FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 436/440

```
