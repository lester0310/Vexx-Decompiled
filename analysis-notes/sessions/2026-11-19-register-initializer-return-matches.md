# Self-returning initializers resolve a register-copy blocker — 2026-11-19

Four constant-field initializer units now pass strict relocation-aware
verification and are configured Matching:

| Unit | Previous production size | Retail size | Strict result |
| --- | ---: | ---: | --- |
| `fn_80199df8` | 128 B | 132 B | `OK fn_80199DF8 33/33` |
| `fn_80199e7c` | 132 B | 136 B | `OK fn_80199E7C 34/34` |
| `fn_80199f04` | 180 B | 184 B | `OK fn_80199F04 46/46` |
| `fn_80199fbc` | 136 B | 140 B | `OK fn_80199FBC 35/35` |

## Mechanism and source change

The retail functions copy the incoming destination from `r3` to `r9`,
write the fields through `r9`, and leave the original pointer in `r3`
through the return. The production reconstructions declared these functions
`void`. That removed the return-value lifetime and allowed the compiler to
use `r3` as the destination throughout, losing the retail `mr r9,r3`.

Returning the input pointer reproduces the observed return-register behavior:

```cpp
extern "C" void* initializer(void* self) {
    float* p = static_cast<float*>(self);
    p[0] = first_constant;
    p[1] = second_constant;
    // Remaining fields, in ascending field order.
    return self;
}
```

For `fn_80199f04`, the only code changes required were changing the return
type from `void` to `void*` and adding `return p;`. The full 46-instruction
sequence then matched, including constant loads, saved registers, stores,
and relocations. This is a controlled demonstration of the return lifetime
causing the missing copy.

The other three use sequential field assignments with the same pointer
return. For `fn_80199e7c` and `fn_80199fbc`, preserving the previous manually
reordered stores/local constants gave 14/34 and 10/35 respectively even
after adding the return. Natural ascending field assignments gave 34/34 and
35/35. Repeated-constant store order is recovered by the compiler; it should
not be manually transcribed from the final assembly.

This is a source model consistent with the complete observed machine code.
It does not establish the original C++ class name or field types. The retail
caller at `0x8025161C` invokes `fn_80199F04` during a sequence of member
initializers and does not consume its return value.

## Verification

Candidates were compiled with `tools/ngccc.py`, stock optimization flags and
the installed native compiler. Production Ninja then rebuilt all four with
its configured ProDG driver. The rebuilt production objects pass
`python3 tools/verify_unit.py game/<unit> --all` with the results above.

- Combined retail DOL: `sha1sum -c config/GJXP51/build.sha1` passes.
- Expected SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
- `python3 tools/asmcheck.py game/<unit>`: zero assembly instructions for
  all four units.
- No compiler flags, retail bytes, split ranges, symbol aliases or target
  objects were changed for these promotions.
- Matching game units advance from 1,376 to 1,380.

Candidate sources and test records are in
`../candidates/register-blocker-2026-11-19/initializers/`. The final strict
and assembly checks are recorded in
`../candidates/register-blocker-2026-11-19/final-verification.json`.

## Separate prototype diagnostic: `fn_801981dc`

This diagnostic is superseded by the [36/36 shared-exit promotion](../units/fn_801981DC/2026-11-19-matching.md), which supplies the required argument and uses the correct return declaration. The following paragraphs describe the earlier, unpromoted experiments.

This unit remains NonMatching; its production source was not changed.
The original reconstruction declares `fn_800D5944` as returning `void`,
but retail `0x800D59D0`–`0x800D59DC` explicitly materializes a zero/one
result in `r3`. Changing that declaration to an integer return removes
the extra call-result copy and yields a diagnostic 36/36 match.

That diagnostic still inherits another incorrect declaration: the source
calls `fn_80183AE4()` without arguments, whereas the callee reads its
incoming `self` pointer (including `self + 0x504`). Supplying the required
argument introduces a redundant pre-call copy. Pointer-lifetime candidates
recover the correct 144-byte size and reach 34/36, with the float load and
store at offsets `0x2c` and `0x40` using `r3` instead of retail `r31`.
These candidates were not promoted. Their remaining differences must be
resolved with the real call signature preserved.

The general rule is to audit both incoming arguments and the return type
before treating a register-allocation mismatch as a compiler limitation.
A byte match obtained with a known missing argument is insufficient for
promotion.

## Registry reconciliation

Four additional entries in the register-matrix table were already Matching:
`fn_80189668` (74/74), `fn_80194550` (26/26), `fn_80196b10` (31/31), and
`fn_801a7a48` (35/35). Each was rechecked with the strict verifier and
`asmcheck`, and all are included in the passing retail build. They are now
marked resolved in the Markdown registry and removed from the unresolved
JSON list.

The initializer return pattern closes one family. Other register, pointer
lifetime, scheduling and FPR-allocation families still require their own
source reconstruction and strict verification.
