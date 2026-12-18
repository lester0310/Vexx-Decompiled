# CSounds probe 20: Transform loads and vector field representation

Neon, Tested cached XYZ values in three declaration orders, X-only caching, one volatile X read as a diagnostic, a non-const matrix reference, actual array-backed vector fields, direct position construction, and an explicit distance-result variable. All nine variants retained the original pending-function scores. These source changes do not address the compiler’s differing treatment of the first vector component.

All builds in this probe use **diagnostic `-mps-float`**, with the existing ProDG compiler through `wibo`; this is not a production flag change or a promotion. Only the three listed functions were checked for each variant. The retained best candidate is independently rechecked across all 55 functions.

| Candidate | fn_80080610 | Microphone | Distance |
| --- | --- | --- | --- |
| `20-mic-cache-xyz` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-cache-yxz` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-cache-yzx` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-x` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-volatile-x` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-nonconst` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-array-fields` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-mic-pos-ctor` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `20-dist-result` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |

Reproduction: `python3 analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/probe20.py` from the project root. The compiler requires the permitted host runner because the restricted runner terminates `wibo` with `Bad system call`. No source, flag, symbol-fixup, split, or dashboard promotion was made.

- [Raw results](../runs/sessions-work/scene-effects-swoosh-batch1/attempt20-results.txt)
- [Candidate generator](../runs/sessions-work/scene-effects-swoosh-batch1/probe20gen.py)
- [Compiler/verifier driver](../runs/sessions-work/scene-effects-swoosh-batch1/probe20.py)
