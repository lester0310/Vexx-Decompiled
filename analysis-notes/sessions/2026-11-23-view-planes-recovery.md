# View frustum plane recovery — 2026-11-23

Status: recovered source candidate, **not exact**. No source promotion or shared
file edits were made by this worker.

The member candidate is
`analysis-notes/runs/candidates/view-math-followup-2026-11-23/planes/ready.cpp`.
The original Windows ProDG 3.9.3 driver with unchanged `-O2 -G0` flags emits
1,392 bytes, matching retail size, but strict instruction verification is
**247/348** and correctly fails. Its object contains `.text` only.

```
python3 tools/verify_unit.py build/GJXP51/obj/game/view_math_suite.o \
  analysis-notes/runs/candidates/view-math-followup-2026-11-23/planes/ready.stock.o \
  --symbol fn_8000FAF0 --all
FAIL fn_8000FAF0 247/348 first@1020 reloc=None/None
```

The previous scaffold called `x_1oversqrt` for both normal lengths. Retail
calls `x_sqrt` twice and divides the named one constant by each result. The
candidate follows those operations and uses the function's observed constants
F0/F4/F8/FC (zero/half/one/minus-one). Its inline frustum calculation preserves
the half/one scalar lifetimes used by retail. It outputs all six normal vectors
before writing the six distances, following the original output sequence.
Eye, near point, and far point are converted to the requested coordinate
system, and normals subtract the converted eye before computing distances.

Explicit near/far point pointers keep their addresses live through the point
conversions and final dots, restoring retail's two saved pointer registers and
the corresponding output argument spills. Six bounded source-shape tests are
retained in `planes/shape-results.json`. The direct arithmetic with those
pointers is the best current candidate; member/global Dot helpers did worse.

Remaining mismatches include:

- 184-byte versus retail 224-byte stack frame; all three point offsets and
  the inline YFOV location already agree, but the saved register area is forty
  bytes earlier.
- Near/far pointer initialization order and direct stack stores versus stores
  through those pointers.
- Initial plane-normal and point-Z store scheduling.
- Near/far conversion argument setup and final dot-product register/scheduling
  choices.

The header's edge/plane eight-byte offset defect was fixed by the coordinator;
this candidate uses that corrected shared header without local offset hacks.
The focused host C++98 `planes/math-test.cpp` checks normal directions,
translation-adjusted plane distances, near/far distances, cache reuse, system
invalidation, and frustum invalidation through deterministic coordinate/FOV
stubs. These are limited mathematical checks, not a GameCube runtime
equivalence claim. The coordinator decides whether to integrate this correct
behavioral recovery and runs the complete suite/hash/report gates.
