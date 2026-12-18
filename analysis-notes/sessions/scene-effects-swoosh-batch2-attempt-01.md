# CSounds batch 2: initial scratch candidate

Neon, the combined scratch source compiled to a nonempty object. Three symbol renames were applied to a copy for diagnostic verification. Source and objects remain under `analysis-notes/work/scene-effects-swoosh-batch1/`; no production sound source or split changed.

```text
OK fn_80080D24 20/20
OK fn_80080D74 19/19
OK fn_80080DC0 26/26
OK fn_80080E28 35/35
OK fn_80080EB4 35/35
OK fn_80080F40 22/22
OK fn_80080F98 30/30
OK fn_80081010 30/30
FAIL fn_80081088 26/31 first@0a94 reloc=None/None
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
FAIL CSounds::SetOffset 35/42 first@18e0 reloc=None/None
OK fn_80081F70 31/31
OK fn_80081FEC 38/38
OK fn_80082084 38/38
OK CSounds::SetPosition 29/29
OK fn_80082190 38/38
OK fn_80082228 32/32
FAIL fn_800822C8 32/38 first@1cb8 reloc=None/None
FAIL GetListenerPosition__7CSoundsFv 12/26 first@1dac reloc=None/None
```
