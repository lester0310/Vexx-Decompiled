# View edge rays exact reconstruction — 2026-11-23

The candidate `analysis-notes/runs/candidates/view-math-followup-2026-11-23/edges/ready.cpp`
compiles under the original Windows ProDG 3.9.3 driver, unchanged `-O2 -G0`
flags, to **764 bytes / 191 instructions**, matching retail `fn_8001020C`.
Only its ordinary member mangling is renamed to the existing retail entry for
the standalone check. The retained `edges/ready.stock.o` contains `.text` only,
with no new static data, assembly, or register pins.

```
python3 tools/verify_unit.py build/GJXP51/obj/game/view_math_suite.o \
  analysis-notes/runs/candidates/view-math-followup-2026-11-23/edges/ready.stock.o \
  --symbol fn_8001020C --all
OK fn_8001020C 191/191
```

The old scaffold used `x_1oversqrt` for the corner-ray length. Retail instead
calls `x_sqrt` and divides the named one constant by the result. The new source
follows that arithmetic and its exact rounding/call sequence. Function-local
frustum expansion uses the observed half/one/zero constants at 0x80258A10,
0x80258A14, and 0x80258A18.

This recovery exposed the shared header's misplaced eight bytes: retail edge
vectors start at view+0x118, edge system at +0x148, and plane system at +0x1AC.
The old header placed the eight-byte gap at the tail, leaving these fields
eight bytes early while preserving total size and dirty flags at +0x1B0. The
coordinator moved the padding to +0x110..0x118; this candidate uses the corrected
shared header, without private offset workarounds.

Declaring the eye vector before the inline frustum call retains its lifetime
at stack+8. Initializing it only after sqrt follows retail's stores, avoids an
extra saved pointer, and lets the YFOV temporary reside at stack+24. The
seven-float YFOV local extent reproduces the 120-byte frame. Chaining the eye
initialization as `EY.X=EY.Y=EY.Z=zero` fixes the last two stock-compiler store
ordering differences. Twenty-four bounded lifetime/extent probes and twelve
store-order probes are retained in `edges/init-results.json` and
`edges/order-results.json`.

The focused host C++98 `edges/math-test.cpp` checks ray signs/normalization,
translation cancellation, cache reuse, coordinate-system invalidation, and
frustum invalidation using deterministic GetYFOV/ConvertPoint stubs. It does
not execute the GameCube engine. Full-suite verification, build hash,
asmcheck, report/dashboard regeneration, and promotion belong to the
coordinator.
