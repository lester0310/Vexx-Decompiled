# fn_8017f78c promotion — 2026-12-07

Promoted `game/fn_8017f78c.cpp` to Matching with pure C++98 and unchanged
stock ProDG 3.9.3 flags (`-O2 -G0 -lang=c++`).

## Symptom

The unit compiled to 83 instructions and matched 76/83. All seven mismatches
were FPR names in the first position-add block (insns 25–34): retail kept
`pos.x` in `f13`, `pos.z`/z-sum in `f12`, and `tmp.z` in `f11`; stock emitted
`pos.z`/z-sum in `f13`, `tmp.z` in `f12`, and `pos.x` in `f11`.

## Mechanism

These floats are allocated by `local-alloc.c`, which orders quantities by

```
floor_log2(n_refs) * n_refs / (death - birth)
```

with ties broken by the lower quantity number (earlier birth). For the baseline
shape the relevant quantities were:

| quantity | refs | span | priority | reg |
| --- | --- | --- | --- | --- |
| `{pos.y, y-sum}` | 4 | 6 | 1.333 | `f0` |
| `{pos.z, z-sum}` | 4 | 8 | 1.000 | `f13` |
| `tmp.z` | 2 | 3 | 0.667 | `f12` |
| `pos.x` | 2 | 3 | 0.667 | `f11` |

`pos.x` tied `tmp.z` on priority and lost the tie-break because its quantity
was born later, so it fell to `f11`.

## Fix

Materialize `pos.x` in a user-variable local *before* the y/z expressions and
make it the first operand of the x sum:

```c
float px = pos->x;
new_var = pos->y + pTmp->y;
back1.z = pos->z + pTmp->z;
back1.y = new_var;
back1.x = px + pTmp->x;
```

The x-sum output now ties to `px`, producing a `{px, x-sum}` quantity with
4 references over 6 instructions (priority `8/6 = 1.333`). That places it
between the y quantity (`8/5 = 1.6`, keeps `f0`) and the z quantity
(`8/7 = 1.143`), so `px` takes `f13`, the z pair takes `f12`, `tmp.z` takes
`f11`, and all seven FPR references match retail.

The early `px` declaration alone is not sufficient: with
`back1.x = pTmp->x + px;` (temporary first) the unit stays at 76/83. The
operand order controls which dying input ties to the sum output.

## Verification

- `python3 tools/verify_unit.py game/fn_8017f78c --all` → `OK fn_8017F78C 83/83`
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → OK,
  `8b48e23a123a4a5509f5ee924bda11bfc780b76e`
- `python3 tools/asmcheck.py game/fn_8017f78c` → 0 asm instructions
- `report.json`: `complete: true`, fuzzy 100.0%, 332/332 code bytes; dashboard
  regenerated.
