# CSounds latest matching handoff

Neon, probes 13–22 did not improve exact matching. Probes 19–22 tested 30 additional variants; a fresh complete check still passes 53/55. Retained best diagnostic: `09-fpr-layout.cpp` / `09-fpr-layout-fixed.o`, compiled with diagnostic -mps-float. This pass leaves production source and flags unchanged. It verifies 53/55.

## Rechecked scores

```text
OK fn_80080610 81/81
OK fn_80080754 50/50
FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 108/123 first@0358 reloc=None/None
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

## Microphone: all 15 mismatched instruction words

| Offset | Retail | Candidate |
| --- | --- | --- |
| `0x358` | `lfs     f6,4(r9)` | `lfs     f5,392(r29)` |
| `0x35c` | `lfs     f0,0(r28)` | `lfs     f0,8(r1)` |
| `0x360` | `lfs     f5,392(r29)` | `lfs     f6,4(r9)` |
| `0x36c` | `lfs     f10,36(r9)` | `lfs     f13,8(r28)` |
| `0x374` | `lfs     f11,40(r9)` | `lfs     f10,36(r9)` |
| `0x37c` | `lfs     f13,8(r28)` | `lfs     f11,40(r9)` |
| `0x380` | `lfs     f0,52(r9)` | `fmadds  f12,f12,f13,f5` |
| `0x384` | `lfs     f4,56(r9)` | `lfs     f8,48(r9)` |
| `0x388` | `fmadds  f11,f11,f13,f9` | `fmadds  f10,f10,f13,f6` |
| `0x38c` | `lfs     f8,48(r9)` | `lfs     f0,52(r9)` |
| `0x390` | `fmadds  f12,f12,f13,f5` | `fmadds  f11,f11,f13,f9` |
| `0x394` | `fmadds  f10,f10,f13,f6` | `lfs     f4,56(r9)` |
| `0x39c` | `fadds   f10,f10,f0` | `stfs    f12,24(r1)` |
| `0x3a0` | `stfs    f12,24(r1)` | `fadds   f10,f10,f0` |
| `0x3bc` | `stw     r9,0(r28)` | `stw     r9,8(r1)` |

## Distance comparison caveat

Retail uses a not-greater conditional branch after the Z comparison. An ordered C++ <= test emitted an additional cror in these experiments. Those forms have different behavior for unordered comparisons, so no such rewrite has been integrated as equivalent.

Independent attempt notes are scene-effects-swoosh-batch3-probe-13.md through probe-22.md. The [latest incremental summary](scene-effects-swoosh-batch3-probe-19-22-summary.md) contains only the new findings.
