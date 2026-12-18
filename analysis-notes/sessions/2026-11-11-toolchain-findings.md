# Compiler/toolchain findings from the RE4 decompilation (2026-11-11)

Received from the user (translated and verified). This records what the
GameCube decompilation community documents about SN ProDG, and what was
confirmed experimentally in this repository.

## Background from the RE4 decompilation

- Nintendo first-party titles (Sunshine, Melee, Pikmin) use Metrowerks
  CodeWarrior; third-party studios (Acclaim/Vexx, Capcom/RE4, Edge of Reality,
  Traveller's Tales) used **SN Systems ProDG**, which is GCC 2.95.2/2.95.3 with
  an SN backend and the `ngcas` assembler.
- The `decompme/compilers` ProDG 3.9.3 package ships **GCC 2.95.3 SN BUILD
  v1.76** (`ngccc.exe`). RE4 documents that late retail binaries use **v1.79**,
  built from the GPL source release **`NGC_GNU_SRC`** via
  `tools/sn-gcc/build.sh`.
- The v1.76 → v1.79 difference changes:
  - the reserved stack slot for `u32 → f64` conversion (the +8 frame),
  - how bias constants in `.rodata` are emitted (the constant-pool class),
  - dead `mr` copies after bool materialisation (the redundant-`mr` class).

This matches every class this project has closed as "compiler-internal".

## Experiments run in this repository (v1.76 / ProDG 3.9.3)

| Test | Result |
| --- | --- |
| `extern "C" int f() __asm__("A::B");` declaration alias | **accepted** |
| `__asm__("A<B>")` declaration alias | **accepted** |
| `__asm__("a,b")` declaration alias | **fails silently** (exit 0, no object) |
| `__asm__("a\\,b")` escaped comma | **fails silently** |
| Definition label `__asm__("A::B")` on a function | **fails silently** |
| Definition label `__asm__("A<B>")` | **fails silently** |
| Quoted symbol in a `.s` file (`.globl "a,b"`) | **ngcas segfaults** |

So class 5's actual trigger is **commas in symbol names** (plus `::`/`<` in
*definition* labels). Template instantiations nearly always contain commas, so
this is why class 5 grows with function size. `::` and `<` alone are fine.

| Test | Result |
| --- | --- |
| `fn_801a530c` (frame +8) with ProDG 3.5 | 19/27 (worse) |
| same with 3.5b140 | 19/27 |
| same with 3.7 | 19/27 |
| same with 3.8.1 | 19/27 |
| same with **3.9.3** | **26/27** |

3.9.3 is the closest; the older builds are systematically worse. This supports
the "retail used a *newer* build (v1.79)" theory rather than an older one.

| Test | Result |
| --- | --- |
| `register int x asm("r9") = a;` (local register pin) | **ignored** — x folds to `r3` |
| pin across a call | **ignored** — no `r9` use |
| `__asm__("")` barrier after a bool test | **no effect** (64/112 unchanged) |

The register-pin and empty-barrier idioms documented by RE4 are **not honoured
by this v1.76 build**. They require the patched front end (or v1.79).

## Consequences

1. Class 5 cannot be worked around with `__asm__` aliases for comma-bearing
   symbols. Options: post-assembly `objcopy --redefine-sym`, a linker-level
   alias, or an assembler patch.
2. The register-matrix and redundant-`mr` classes cannot be steered with pins
   or barriers under v1.76.
3. The frame/constant-pool classes are consistent with a v1.79 front end.

## Recommended next steps

1. **Acquire `NGC_GNU_SRC` and build v1.79** (`tools/sn-gcc/build.sh`). This is
   the only option that addresses frame, constant-pool, and redundant-`mr`
   simultaneously — roughly 50 parked functions plus a large share of the stub
   backlog.
2. In parallel, implement **`objcopy --redefine-sym` post-processing** for
   class-5 objects: compile with simple placeholder names, rename to the retail
   spelling after assembly. This bypasses the assembler entirely and would
   unblock the 7+ class-5 units.
3. Keep `asmcheck.py` policy unchanged: it already ignores register pins and
   symbol aliases; only instruction-emitting asm is rejected.
