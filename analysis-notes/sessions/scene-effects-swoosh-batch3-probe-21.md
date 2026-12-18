# CSounds probe 21: Lazy inverse getter and assignment expression

Neon, Moved the dirty-matrix refresh into an inline matrix-reference getter, tested a member call and reversed argument order, and tested by-value vector return. The ordinary getter/member/order variants retained 108/123; vector return grew to 516/492. Binding the real assignment expression returned 436/440 for implicit assignment and 428/440 for an explicit word-copy operator.

All builds in this probe use **diagnostic `-mps-float`**, with the existing ProDG compiler through `wibo`; this is not a production flag change or a promotion. Only the three listed functions were checked for each variant. The retained best candidate is independently rechecked across all 55 functions.

| Candidate | fn_80080610 | Microphone | Distance |
| --- | --- | --- | --- |
| `21-mic-getter` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `21-mic-getter-return` | OK 81/81 | FAIL size 516/492 | FAIL size 436/440 |
| `21-mic-getter-member` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `21-mic-getter-reverse` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `21-dist-assign-default` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `21-dist-assign-words` | OK 81/81 | FAIL 108/123 | FAIL size 428/440 |

Reproduction: `python3 analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/probe21.py` from the project root. The compiler requires the permitted host runner because the restricted runner terminates `wibo` with `Bad system call`. No source, flag, symbol-fixup, split, or dashboard promotion was made.

- [Raw results](../runs/sessions-work/scene-effects-swoosh-batch1/attempt21-results.txt)
- [Candidate generator](../runs/sessions-work/scene-effects-swoosh-batch1/probe21gen.py)
- [Compiler/verifier driver](../runs/sessions-work/scene-effects-swoosh-batch1/probe21.py)
