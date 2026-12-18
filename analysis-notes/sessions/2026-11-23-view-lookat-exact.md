# View LookAt exact reconstruction — 2026-11-23

The member-method candidate `lookat.ready.cpp` in
`analysis-notes/candidates/view-math-followup-2026-11-23/` compiles under the
original Windows ProDG 3.9.3 driver with the unchanged `-O2 -G0` project flags
to **600 bytes / 150 instructions**, matching retail `fn_8000F160` completely.
The stock object is retained as `lookat.ready.stock.o`; the verification copy
`lookat.ready.aliased.stock.o` applies only the existing symbol spelling aliases
for LookAt and Clean, with no instruction/data edits.

```
python3 tools/verify_unit.py build/GJXP51/obj/game/view_math_suite.o \
  analysis-notes/runs/candidates/view-math-followup-2026-11-23/lookat.ready.aliased.stock.o \
  --symbol fn_8000F160 --all
OK fn_8000F160 150/150
```

The prior stock candidate already matched 146 instructions. Its four remaining
differences were the result registers and corresponding stores in the small
vector normalization fallback. Returning a single shared inverse variable from
the inline normalization helper, although the caller ignores the result,
changes the old frontend's temporary creation/allocation and produces retail's
FPR choices. Initializing that inverse to `0.0f` preserves the exact match and
makes the failed-normalization return defined. No register pins, inline
assembly, volatile accesses, or compiler flag changes are used.

Earlier prerequisites retained in the winner are the XYZ squared-length source
tree, byte-offset accesses for the stock compiler's field alias information,
an inline basis-column setter, and the 24-byte unused local tail preserving the
retail 128-byte stack frame. The body keeps the original member API and uses
unique `ViewLookAt...` helper names for safe integration in the combined suite.

Host C++98 syntax compilation passes. The retained `lookat.math-test.cpp`
checks ordinary/tiny/zero normalization and the simple forward-axis LookAt
case with a stubbed Clean callback. Those tests are supplementary and do not
claim GameCube runtime execution. Whole-suite matching, DOL hash, asmcheck,
report generation, and any promotion remain the coordinator's responsibility.
