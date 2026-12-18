# CSounds probe 18: Vector type and assignment controls

Neon, Tested an empty destructor, a field base class, base-member copying, word-copy assignment return types, and constructor-body field initialization. None improved the two pending functions; explicit copy changes generally reduced instruction counts below retail.

All builds in this probe use **diagnostic `-mps-float`**, with the existing ProDG compiler through `wibo`; this is not a production flag change or a promotion. Only the three listed functions were checked for each variant. The retained best candidate is independently rechecked across all 55 functions.

| Candidate | fn_80080610 | Microphone | Distance |
| --- | --- | --- | --- |
| `18-empty-dtor` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `18-base` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `18-base-copy` | OK 81/81 | FAIL size 484/492 | FAIL size 420/440 |
| `18-assign-void` | OK 81/81 | FAIL 108/123 | FAIL size 432/440 |
| `18-assign-constref` | OK 81/81 | FAIL 108/123 | FAIL size 432/440 |
| `18-assign-selfref` | OK 81/81 | FAIL 108/123 | FAIL size 432/440 |
| `18-ctor-body` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |

Reproduction: `python3 analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/probe18.py` from the project root. The compiler requires the permitted host runner because the restricted runner terminates `wibo` with `Bad system call`. No source, flag, symbol-fixup, split, or dashboard promotion was made.

- [Raw results](../runs/sessions-work/scene-effects-swoosh-batch1/attempt18-results.txt)
- [Candidate generator](../runs/sessions-work/scene-effects-swoosh-batch1/probe18gen.py)
- [Compiler/verifier driver](../runs/sessions-work/scene-effects-swoosh-batch1/probe18.py)
