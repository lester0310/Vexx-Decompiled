# CSounds batch 1: initial scratch candidate

Neon, your numbered batch lists 21 functions. The scratch candidate compiles with ProDG. The `CSoundMgr_StopAudioObject` symbol is a placeholder declaration without an asm alias, so its relocation cannot match retail until a project-approved symbol mapping is used. No production source or split was changed.

Retail `nm` output: `CSounds::SetOffset`, `CSounds::SetPosition`, `CSounds::UnSuppressSound` (defined), `CSoundManager::StopAudioObject` (undefined). Existing splits demonstrate that object splitting is supported, but a split at 0x80082434 must be validated for text/data ownership and a full retail link before promotion.

## Relocation-aware results

```text
fn_80080D24 OK fn_80080D24 20/20
fn_80080D74 OK fn_80080D74 19/19
fn_80080DC0 FAIL fn_80080DC0 size 96/104
fn_80080E28 OK fn_80080E28 35/35
fn_80080EB4 OK fn_80080EB4 35/35
fn_80080F40 OK fn_80080F40 22/22
fn_80080F98 OK fn_80080F98 30/30
fn_80081010 OK fn_80081010 30/30
fn_80081088 FAIL fn_80081088 17/31 first@0a78 reloc=None/None
fn_80081104 OK fn_80081104 17/17
fn_80081148 FAIL fn_80081148 size 52/60
fn_80081184 FAIL fn_80081184 size 56/64
fn_800811C4 FAIL fn_800811C4 size 56/64
fn_80081204 FAIL fn_80081204 size 56/64
fn_80081244 FAIL fn_80081244 size 100/108
fn_800812B0 FAIL fn_800812B0 size 100/108
fn_8008131C FAIL fn_8008131C size 128/124
fn_80081D00 FAIL fn_80081D00 size 32/28
fn_800822A8 FAIL fn_800822A8 size 36/32
fn_80082360 OK fn_80082360 18/18
IsSoundSuppressed__7CSoundsFv OK IsSoundSuppressed__7CSoundsFv 6/6
```

Scratch candidate: `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/scene_effects_swoosh_runtime_suite.cpp`. Candidate objects are diagnostic; verify each function before promotion.
