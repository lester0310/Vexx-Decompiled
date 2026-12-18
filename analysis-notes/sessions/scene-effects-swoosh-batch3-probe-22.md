# CSounds probe 22: Trivial vector storage and boolean return context

Neon, Tested trivial-vector factories with plain/array/backing storage, aggregate initialization of the original one-element class array, and bool versus int return contexts for the distance predicate. Corrected the scratch generator’s constructor replacement before obtaining valid objects for every variant. Factory forms grew the microphone function to 536–540 bytes and distance to 456 bytes. The initialized class array was 488/492; bool/int context variants retained 436/440.

All builds in this probe use **diagnostic `-mps-float`**, with the existing ProDG compiler through `wibo`; this is not a production flag change or a promotion. Only the three listed functions were checked for each variant. The retained best candidate is independently rechecked across all 55 functions.

| Candidate | fn_80080610 | Microphone | Distance |
| --- | --- | --- | --- |
| `22-mic-array-initialized` | OK 81/81 | FAIL size 488/492 | FAIL size 436/440 |
| `22-dist-bool` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `22-dist-tail-bool` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `22-dist-tail-int` | OK 81/81 | FAIL 108/123 | FAIL size 436/440 |
| `22-mic-pod` | OK 81/81 | FAIL size 540/492 | FAIL size 456/440 |
| `22-mic-pod-array` | OK 81/81 | FAIL size 536/492 | FAIL size 456/440 |
| `22-mic-pod-array-backing` | OK 81/81 | FAIL size 540/492 | FAIL size 456/440 |

Reproduction: `python3 analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/probe22.py` from the project root. The compiler requires the permitted host runner because the restricted runner terminates `wibo` with `Bad system call`. No source, flag, symbol-fixup, split, or dashboard promotion was made.

- [Raw results](../runs/sessions-work/scene-effects-swoosh-batch1/attempt22-results.txt)
- [Candidate generator](../runs/sessions-work/scene-effects-swoosh-batch1/probe22gen.py)
- [Compiler/verifier driver](../runs/sessions-work/scene-effects-swoosh-batch1/probe22.py)
