# Assembly exceptions

`AGENTS.md` forbids inline assembly in game source. This page lists the functions
that are exempt, why, and how to add another one. The project owner approved the
first four on 2026-12-21.

An exception covers **one function**, not a file or a unit. The list that the
tools enforce is `ASM_EXCEPTIONS` in [`tools/asmcheck.py`](../tools/asmcheck.py): each function has
the exact number of asm instructions it may contain. A different number, or asm in
any other function, still fails the gate.

## Approved functions

| Function | Address | Source | Asm instructions | What is asm |
|---|---|---|---:|---|
| `x_sqrt__Ff` | `0x80136288` | `src/game/x_math.cpp` | 11 of 25 | Paired-single square root |
| `x_asin__Ff` | `0x80135B40` | `src/game/x_math.cpp` | 11 of 59 | The same square root, inlined |
| `x_1oversqrt__Ff` | `0x801364CC` | `src/game/x_math.cpp` | 6 of 19 | Paired-single reciprocal square root |
| `x_MemoryInit` | `0x801368EC` | `src/game/x_memory_heap.cpp` | 1 of 101 | `.long 1` trap when no memory is left |

Everything else in these functions is C++. The square roots live in two inline
helpers, `PairedSqrtEstimate` and `PairedInvSqrt`.

## Evidence

### Square roots (`x_sqrt__Ff`, `x_asin__Ff`, `x_1oversqrt__Ff`)

- The code uses `ps_rsqrte`, `ps_res`, `ps_mul` and `ps_sub` on plain `float`
  values. Standard C++ has no way to ask for them.
- All three functions run the same sequence on the same fixed registers
  (`f0`-`f3`), although the code around them is different.
- Inputs are moved out of those registers first (`fmr f10,f1`), and the constants
  land in `f11`-`f13`. That is what GCC does when an `asm` block lists `f0`-`f3`
  as clobbered.
- SN's paired-single builtins (`__builtin_ps_*`) were tried first. They emit the
  right operations, but the compiler picks other registers and another order,
  and all three functions come out the wrong size.
- With the asm block, `x_1oversqrt__Ff` matched on the first attempt, and the other
  two matched after changes to the C++ around it.

### Out-of-memory trap (`x_MemoryInit`)

- The loop that looks for the largest free block contains the word `0x00000001`
  at `0x80136A24`. It is not a valid PowerPC instruction, so it stops the console.
- No C++ statement compiles to it. It is reached only when the size drops to zero.

## Adding an exception

Assembly is the last resort, not a way to finish a near match. Before you ask:

1. Show that the original was assembly. Good evidence: instructions the compiler
   never emits from C++, fixed registers repeated across functions, or a raw data
   word in the code. "I could not find the C++" is not evidence.
2. Try the compiler's own builtins and record the result.
3. **Get the project owner's approval** for that function by name.

Then:

1. Keep the asm as small as possible: only the instructions that need it, in an
   inline helper if it is used more than once. Use operands (`%0`, `"f"(x)`) for
   inputs and outputs. No `register ... asm("rN")` pins and no empty constraints.
2. Put a comment above it: `// ASM EXCEPTION (docs/asm-exceptions.md): <reason>`.
3. Add the function and its exact instruction count to `ASM_EXCEPTIONS`.
4. Add a row and an evidence section here. `tests/test_asm_exceptions.py` fails if
   a listed function is missing from this page.
5. Run every gate in `AGENTS.md`. `asmcheck.py` must report `0 asm instructions`
   plus the allowed count.

Older asm pins in nine units are a separate decision; see `LEGACY_PIN_EXCEPTIONS`
in [`tools/lint_fakes.py`](../tools/lint_fakes.py).
