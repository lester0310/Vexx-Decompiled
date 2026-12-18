# CSounds batch 1: attempt 03

Neon, the candidate compiles and produces a nonempty object. The StopAudioObject external uses a placeholder; its relocation is not a match. No production sound source changed.

```text
OK fn_80080D24 20/20
OK fn_80080D74 19/19
OK fn_80080DC0 26/26
OK fn_80080E28 35/35
OK fn_80080EB4 35/35
OK fn_80080F40 22/22
OK fn_80080F98 30/30
OK fn_80081010 30/30
FAIL fn_80081088 24/31 first@0a88 reloc=None/None
OK fn_80081104 17/17
OK fn_80081148 15/15
OK fn_80081184 16/16
OK fn_800811C4 16/16
OK fn_80081204 16/16
OK fn_80081244 27/27
OK fn_800812B0 27/27
FAIL fn_8008131C 30/31 first@0d48 reloc=('R_PPC_REL24', 'CSoundManager::StopAudioObject')/('R_PPC_REL24', 'CSoundMgr_StopAudioObject')
OK fn_80081D00 7/7
OK fn_800822A8 8/8
OK fn_80082360 18/18
OK IsSoundSuppressed__7CSoundsFv 6/6
```

Scratch source: `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/attempt03.cpp`.

## Symbol fixup follow-up

Applying `powerpc-eabi-objcopy --redefine-sym CSoundMgr_StopAudioObject=CSoundManager::StopAudioObject` to a separate scratch object yields `OK fn_8008131C 31/31`. This is the same kind of per-object rename supported by `tools/sym_fixups.json`; no production fixup has been added. With this diagnostic fixup, 20 of 21 requested functions verify; fn_80081088 remains 24/31.
