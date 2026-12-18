# fn_80179a58: clean engine-math rewrite (2026-12-18)

The committed source (144/148) relies on a `volatile int pad[6]`, extern
rodata labels and pointer tricks (`d = 0`, `p = 0`). This note records a clean
rewrite from the engine math `vector3` operators
(the engine headers). Its best score is
**101/148**, 580/592 B, frame 112 vs 136. It was not installed. It needs
`.rodata start:0x8027A620 end:0x8027A634` (0, 1e-7, 1e6, 0.5, PI).

## What is established

- `fn_802516EC` is an out-of-line "normalized copy" (struct return in r3,
  source in r4, unit-length or a default vector): `n = fn_802516EC(target)`.
- The reflection is `vel -= proj + proj` with a named `proj = n * vel.Dot(n)`.
  `proj * 2.0f` gives identical code: gcc folds `x * 2.0` to `x + x`.
  `proj` must live in a block, so the tail's `mid` reuses its slot (40).
- Tail: `n = vel; n -= target; n *= 0.5f; vector3 mid = target; mid += n;`
  then `x_atan2(mid.X, mid.Z) + PI`. In-place operators are needed; any
  `a - b` or `v * s` temporary changes the frame and the code.

## Two open gaps

1. **Frame: 24 unused bytes at 72..96 in retail.** Retail's slots are v 8,
   n 24, proj 40 and twice 56. These do not change the frame: the
   const-float& operator parameters, an inline velocity getter (by value or
   by reference), a wrapper around `fn_802516EC`, `n` as a reference, and
   member `operator*`/`operator+`.
2. **`&n` handling around the call.** Retail passes `addi r3,r1,24`
   directly, then recomputes `addi r9,r1,24; mr r28,r9` after the call. So
   `n * dot` reloads `n.Y`/`n.Z` through r9, separately from `Dot`'s direct
   `28/32(r1)` loads. Ours keeps the return-slot pseudo (`mr r28,r3`) and
   CSEs those loads, leaving 3 instructions fewer.
   - Retail Dot reads `vel` through `this` (r30) and `n` directly. Normalize
     uses r29 = r30.
   - Next step: read `x.i.cse` and `x.i.gcse` to see where the struct-return
     address pseudo comes from, and why retail has none.

## Best clean candidate (j1), function body

```cpp
extern "C" vector3 fn_802516EC(const vector3& v);

extern "C" float fn_80179A58(const char* self, vector3 target) {
    vector3 vel = *(const vector3*)(self + 0xA18);
    vel.Y = 0.0f;
    vector3 n = fn_802516EC(target);
    {
        vector3 proj = n * vel.Dot(n);
        vel -= proj + proj;
    }
    vel.Normalize();
    n = vel;
    n -= target;
    n *= 0.5f;
    vector3 mid = target;
    mid += n;
    return x_atan2__Fff(mid.X, mid.Z) + 3.1415927f;
}
```
