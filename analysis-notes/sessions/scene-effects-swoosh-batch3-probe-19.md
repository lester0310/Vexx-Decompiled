# CSounds probe 19: Wrapper and aligned-storage controls

Neon, Tested a single wrapper, early/late reference binding, aligned POD and float-array placement storage, and listener backing-X/result-lifetime variants. Wrapper/reference variants were 488/492 bytes; the late wrapper and direct wrapper retained 108/123. Listener variants remained 436/440 bytes. The one-element array control from probe 10 emits a constructor loop; these tests remove that loop but also lose the separate pointer copy and change register allocation.

All builds in this probe use **diagnostic `-mps-float`**, with the existing ProDG compiler through `wibo`; this is not a production flag change or a promotion. Only the three listed functions were checked for each variant. The retained best candidate is independently rechecked across all 55 functions.

| Candidate | fn_80080610 | Microphone | Distance |
| --- | --- | --- | --- |
| `19-mic-wrapper-ref` | OK 81/81 | FAIL size 488/492 | FAIL size 436/440 |
| `19-mic-wrapper-direct` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `19-mic-wrapper-late` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `19-mic-wrapper-after-set` | OK 81/81 | FAIL size 488/492 | FAIL size 436/440 |
| `19-mic-pod-ref` | OK 81/81 | FAIL size 488/492 | FAIL size 436/440 |
| `19-mic-float-ref` | OK 81/81 | FAIL size 488/492 | FAIL size 436/440 |
| `19-dist-x-backing` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `19-dist-initial-result` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |

Reproduction: `python3 analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/probe19.py` from the project root. The compiler requires the permitted host runner because the restricted runner terminates `wibo` with `Bad system call`. No source, flag, symbol-fixup, split, or dashboard promotion was made.

- [Raw results](../runs/sessions-work/scene-effects-swoosh-batch1/attempt19-results.txt)
- [Candidate generator](../runs/sessions-work/scene-effects-swoosh-batch1/probe19gen.py)
- [Compiler/verifier driver](../runs/sessions-work/scene-effects-swoosh-batch1/probe19.py)
