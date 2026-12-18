# CSounds batch 3: initial candidate

Neon, the combined candidate compiled in `analysis-notes/work/scene-effects-swoosh-batch1/`; three symbol fixups were applied to a diagnostic object. A missing listener forward declaration was added. No production source or split was changed.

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
FAIL fn_80080610 71/81 first@0000 reloc=None/None
OK fn_80080754 50/50
FAIL FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO size 568/492
FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel size 432/440
FAIL fn_80080BC0 size 336/356
symbol count target=1 compiled=0
```

## UnSuppressSound naming follow-up

The raw compiled symbol is `UnSuppressSound__7CSounds`; retail uses `CSounds::UnSuppressSound`. A fourth scratch-only objcopy rename produced `batch3-unsuppress-fixed.o` and verifies `OK CSounds::UnSuppressSound 3/3`. Counting this diagnostic rename, 51/55 functions pass; four remain NonMatching. No production fixup has been added.

## Existing type lookup

`src/game/view.hpp` defines `vector3`; `src/game/actor_internal.hpp` defines `CActor`. `Refresh__6CActorCFv` appears in several game source declarations. No `MicrophoneCount__6CLevelCFv` declaration was found in `src/game/*.hpp` by the targeted search. These findings do not prove the scratch layouts or signatures.
