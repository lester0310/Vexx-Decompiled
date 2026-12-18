# CSounds batch 1: second scratch candidate

Neon, the alias compile returned exit 0 without producing an object. Removing only the alias produced a nonempty object; the `CSoundMgr_StopAudioObject` relocation therefore remains a placeholder in this diagnostic. Results:

```text
OK fn_80080D24 20/20
OK fn_80080D74 19/19
FAIL fn_80080DC0 size 100/104
OK fn_80080E28 35/35
OK fn_80080EB4 35/35
OK fn_80080F40 22/22
OK fn_80080F98 30/30
OK fn_80081010 30/30
FAIL fn_80081088 26/31 first@0a94 reloc=None/None
OK fn_80081104 17/17
FAIL fn_80081148 size 56/60
FAIL fn_80081184 size 60/64
FAIL fn_800811C4 size 60/64
FAIL fn_80081204 size 60/64
FAIL fn_80081244 size 104/108
FAIL fn_800812B0 size 104/108
FAIL fn_8008131C 30/31 first@0d48 reloc=('R_PPC_REL24', 'CSoundManager::StopAudioObject')/('R_PPC_REL24', 'CSoundMgr_StopAudioObject')
OK fn_80081D00 7/7
FAIL fn_800822A8 6/8 first@1ca8 reloc=None/None
OK fn_80082360 18/18
OK IsSoundSuppressed__7CSoundsFv 6/6
```

Candidate: `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/attempt02-noalias.cpp`.
