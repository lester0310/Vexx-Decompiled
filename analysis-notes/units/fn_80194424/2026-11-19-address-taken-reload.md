# fn_80194424 — exact match via address-taken vector reload (2026-11-19)

## Result

```
python3 tools/verify_unit.py game/fn_80194424 --all
  OK fn_80194424 50/50

python3 tools/asmcheck.py game/fn_80194424
  src/game/fn_80194424.cpp 0 asm instructions

ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1
  build/GJXP51/main.dol: OK
```

`report.json`: `complete: true`, 100.0% fuzzy match (200/200 bytes).

## Starting point

`49/50` instructions (196/200 B). Retail computes the squared length from
the *stored* vector:

```
stfs  f31,12(r1)      ; v.y = c
lfs   f1,8(r1)        ; v.x
lfs   f0,4(r9)        ; v.y (reload)
lfs   f13,8(r9)       ; v.z
fmuls f0,f0,f0        ; y*y first
fmadds f1,f1,f1,f0    ; + x*x
fmadds f1,f13,f13,f1  ; + z*z
```

The direct `v.y = c; ... v.y * v.y ...` forwarded the constant and computed
`c*c` instead, removing one load and changing the multiply order. The frame
was also 40 B vs retail 48 B.

## Fix

Take the address of the local vector for the length expression:

```cpp
Vector3 v = *src;
volatile float pad[2];   // frame only; needs to follow v
(void)pad;

float c = lbl_8027CD2C;
v.y = c;

float* pv = &v.x;
float len = x_sqrt__Ff(pv[0] * pv[0] + pv[1] * pv[1] + pv[2] * pv[2]);
```

Taking the address forces all three components to be re-read from the stack
after the `v.y` store, reproducing retail's `y*y`-first contraction. The
compiler still keeps `v` at `r1+8`, which is required because retail reads
`v.x` at `8(r1)`.

The `volatile` 8-byte pad must be declared after `v` so that it occupies the
upper slot (retail frame has 12 unused bytes after the 12-byte vector). A
non-volatile pad is eliminated in this unit; see playbook §3.1.

## Symbol linkage note

`Vector3` is declared before the `extern "C"` block and the function has an
`extern "C"` prototype inside it. Without the prototype the unit compiles to
the mangled name `fn_80194424__FPc`, which fails the final link even though
the object verifies 50/50. Always check `nm` after promoting a unit whose
record type sits outside the `extern "C"` block.

## Files changed

- `src/game/fn_80194424.cpp` — `pv = &v.x` length expression, volatile pad,
  `extern "C"` prototype; `NONMATCHING` header removed.
- `configure.py` — switched from `NonMatching` to `Matching`.
- `analysis-notes/evidence/blocked-registry.{md,json}` — unit reconciled as resolved.
- `analysis-notes/evidence/compiler-lever-playbook.md` — address-taken reload note in §3.4.
- `analysis-notes/decomp_progress_dashboard.html` — regenerated.
