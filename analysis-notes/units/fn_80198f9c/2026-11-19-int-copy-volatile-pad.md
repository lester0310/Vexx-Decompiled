# fn_80198f9c — exact match via int-word copy, base re-materialisation and a volatile pad (2026-11-19)

## Result

```
python3 tools/verify_unit.py game/fn_80198f9c --all
  OK fn_80198F9C 46/46

python3 tools/asmcheck.py game/fn_80198f9c
  src/game/fn_80198f9c.cpp 0 asm instructions

ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1
  build/GJXP51/main.dol: OK
```

`report.json`: `complete: true`, 100.0% fuzzy match (184/184 bytes).

## Starting point

The reconstructed body compiled to 45/46 instructions (180/184 B) with two
independent differences:

1. The 12-byte rotation copy used `lfs`/`stfs` because the temporary was
   declared with `float` fields. Retail copies the same 12 bytes as raw
   words (`lwz`/`stw`, store order x, z, y).
2. Retail's `y += f` re-materialises the base pointer:

   ```
   addi r11,r31,264
   lfs  f0,4(r11)
   fadds f0,f0,f31
   stfs f0,4(r11)
   ```

   whereas the direct `*(float*)(c + 0x10C) += f;` folded the displacement
   into `268(r31)`, costing one instruction.
3. The frame was 40 bytes vs retail's 48, with the same saved set
   (`f31`, `r31`).

## Fix

```cpp
struct Quat { int x, y, z, w; };       // int fields -> lwz/stw copy
Quat q;
BuildAngles__15CSchizoRotationFRC10quaternion(&q, c + 0xF8);
int* dst = (int*)(c + 0x108);
dst[0] = q.x;
dst[1] = q.y;
dst[2] = q.z;
volatile float qp[2];                  // frame only, never accessed
(void)qp;
...
Vector3* p = (Vector3*)(c + 0x108);    // introduced at the += statement
p->y += f;                             // -> addi r11,r31,264; 4(r11)
```

* Declaring the temporary with `int` fields makes the copy a word copy while
  keeping the x, y, z source order.
* Declaring the `Vector3*` immediately before the `+=` (not at function
  scope, and not used by the copy) makes the compiler re-materialise the
  base after the call instead of keeping it in `r30`.
* An unused non-volatile pad was eliminated by the compiler in this unit.
  A `volatile` 8-byte array is retained and grows the frame to 48. It must
  be declared **after** the quaternion temporary so the temporary stays at
  `r1+8`; declaring it at function scope moved the temporary to `r1+16` and
  changed every copy offset.

## Files changed

- `src/game/fn_80198f9c.cpp` — int-field temporary, `Vector3*` for the `+=`,
  volatile 8-byte pad; `NONMATCHING` header removed.
- `configure.py` — switched from `NonMatching` to `Matching`.
- `analysis-notes/evidence/blocked-registry.{md,json}` — unit reconciled as resolved.
- `analysis-notes/evidence/compiler-lever-playbook.md` — volatile-pad note in §3.1.
- `analysis-notes/decomp_progress_dashboard.html` — regenerated.
