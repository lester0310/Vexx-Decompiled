# fn_801970a8 — exact match via a shared return-1 block and a nested final test (2026-11-19)

## Result

```
python3 tools/verify_unit.py game/fn_801970a8 --all
  OK fn_801970A8 46/46

python3 tools/asmcheck.py game/fn_801970a8
  src/game/fn_801970a8.cpp 0 asm instructions

ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1
  build/GJXP51/main.dol: OK
```

`report.json`: `complete: true`, 100.0% fuzzy match (184/184 bytes).

## Starting point

The threshold ladder compiled to 45/46 instructions (180/184 B). The frame
was 24 B vs retail's 32 B, and the tail differed:

```
retail                              compiled
lwz   r0,2220(r31)                  lwz   r0,2220(r31)
cmpwi r0,2                          cmpwi r0,2
bne   ret5                          beq   skip          ; inverted
lfs   f0,672(r31)                   li    r3,5
fcmpu cr0,f31,f0                    b     end
ble   ret1                          lfs   f0,672(r31)
li    r3,36                         li    r3,36          ; if-converted
b     end                           fcmpu cr0,f31,f0
li    r3,5      ; ret5              bgt   end
b     end                           li    r3,1           ; duplicated
li    r3,1      ; ret1
```

The compiled code inlined the first test's `return 1` and the final
`return 1` separately, so the final compare was if-converted. Retail routes
both to one `ret1` block placed after the return-5 block.

## Fix

The source needs to *share* the return-1 statement and *nest* the final test
inside the state check:

```cpp
float value = fn_8016B604(self) * fn_8017F8D8(self);
if (value < *(float*)((char*)self + 0x290))
    goto ret1;
if (value < *(float*)((char*)self + 0x294))
    return 2;
if (value < *(float*)((char*)self + 0x298))
    return 3;
if (value < *(float*)((char*)self + 0x29C))
    return 4;
if (*(int*)((char*)self + 0x8AC) == 2) {
    if (value > *(float*)((char*)self + 0x2A0))
        return 36;
    goto ret1;
}
return 5;
ret1:
    return 1;
```

* A single `ret1` label is the target of both the first test and the final
  fallthrough. The block is placed at the end, so the final test compiles to
  `fcmpu; ble ret1; li r3,36; b end` rather than the if-converted
  `li r3,36; fcmpu; bgt`.
* Writing the state gate as `if (state == 2) { ... } return 5;` keeps the
  return-5 block separate. The earlier `if (state != 2) return 5;` form was
  inlined and inverted to `beq skip; li r3,5; b end`.

The `volatile float stack_pad[2]` slot only reserves the extra 8 bytes of
the retail frame (32 vs 24) and emits no instructions; see playbook §3.1.

## Why other shapes failed

* Plain `if (...) return 1;` at the first test and `return 1;` at the end
  produced two separate return blocks (45 instructions).
* Result variables (`int result = ...; return result;`) added store/reload
  instructions (47-48).
* A `goto` label for the first test alone still left the final test
  if-converted; the final test also has to route to the label.
* Nested forms that use `value <= limit` as the branch condition produce
  `cror; bns` instead of `ble`, because GCC 2.95 lowers float `<=` that way
  in a `goto` context; keep `>` on the return-36 path.

## Files changed

- `src/game/fn_801970a8.cpp` — shared `ret1` label, nested state gate,
  volatile 8-byte pad; `NONMATCHING` header removed.
- `configure.py` — switched from `NonMatching` to `Matching`.
- `analysis-notes/evidence/blocked-registry.{md,json}` — unit reconciled as resolved.
- `analysis-notes/evidence/compiler-lever-playbook.md` — shared-return note in §3.5.
- `analysis-notes/decomp_progress_dashboard.html` — regenerated.
