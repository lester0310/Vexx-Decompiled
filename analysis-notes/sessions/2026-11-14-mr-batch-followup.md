# Pointer-`mr` batch follow-up (2026-11-14)

The five units reopened by `mr-class-reopening-2026-11-14.md` were rebuilt
with the current C++ sources and compared with `tools/fdiff.py --no-color
--all`. None reached an exact linked/object match:

| Unit | Retail | Candidate | Exact opcode count |
| --- | ---: | ---: | ---: |
| `fn_80196B10` | 124 B / 31 insns | 120 B / 30 insns | 9/31 |
| `fn_801AD12C` | 264 B / 66 insns | 260 B / 65 insns | 9/66 |
| `fn_801AD038` | 244 B / 61 insns | 240 B / 60 insns | 15/61 |
| `fn_8019A1C0` | 224 B / 56 insns | 220 B / 55 insns | 15/56 |
| `fn_80193624` | 144 B / 36 insns | 140 B / 35 insns | 3/36 |

Two targeted lifetime experiments were tested and reverted because they did
not change the generated object:

* `fn_80196B10`: moved the `s2 = s` pointer copy to a function-scope
  temporary before the first guarded load; ProDG still coalesced the copy.
* `fn_801AD038`: moved `endList = list` after iterator construction to try to
  preserve the post-call pointer copy; ProDG still emitted the same 60
  instructions.

All five current sources pass `python3 tools/asmcheck.py` with zero emitted
assembly instructions. No unit was promoted and the dashboard was not
regenerated. The remaining one-instruction deltas therefore remain open
`cse1`/`REGNO_LAST_UID` hypotheses rather than verified matches.
