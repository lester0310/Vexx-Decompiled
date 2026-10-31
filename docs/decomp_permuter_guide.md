# Decomp-Permuter Guide for Vexx (GameCube / SN ProDG GCC 2.95)

## Overview
The `decomp-permuter` is an automated tool that randomly alters C/C++ control flow, expression evaluation order, variable lifecycles, and Haifa instruction scheduler fences to resolve near-matching functions (1%–6% diffs) in Vexx.

Unlike Metrowerks CodeWarrior which uses strict tree-evaluation rules, SN Systems ProDG (GCC 2.95.3 `ngccc.exe`) uses the Haifa instruction scheduler and register allocator. Small changes in statement ordering or register constraints often shift basic block schedules into exact byte parity.

---

## Tooling Architecture

* **Permuter Root**: `tools/decomp-permuter/`
* **Driver Script**: `tools/permute.py`
* **Compiler Wrapper**: `tools/decomp-permuter/compile.sh` (wraps `wibo` + `ngccc.exe`)
* **Disassembler**: Native GNU PowerPC binutils (`build/binutils/powerpc-eabi-objdump`)
* **Hints Header**: `tools/decomp-permuter/permuter_hints.h`

---

## Quickstart

To run permutations on an in-flight non-matching function:

```bash
# Basic run (single thread, stops on exact 100% match)
python3 tools/permute.py game/x_string_reserve --stop-on-zero

# Multi-threaded parallel search (4 threads)
python3 tools/permute.py game/x_string_reserve --stop-on-zero -j4

# Show side-by-side assembly diff and base score without permuting
python3 tools/permute.py game/x_string_reserve --debug
```

When a score of `0` is achieved, the permuter outputs the matching C/C++ source code to the terminal and saves it in `tools/decomp-permuter/nonmatchings/<unit_name>/output_*.c`.

---

## Haifa Scheduler & Register Permutation Macros

`tools/decomp-permuter/permuter_hints.h` provides zero-cost scheduling barriers that alter GCC 2.95 register allocation and store ordering without emitting machine instructions:

```c
#include "permuter_hints.h"

// 1. Force a variable through an empty asm register constraint to prevent reordering
LAUNDER(x);  // __asm__ ("" : "+r"(x))

// 2. Schedule barrier to prevent code motion across basic block boundaries
FENCE();     // __asm__ ("")

// 3. Register pinning hint to steer register allocator ties
ALIGN_REG(r0, zero_val);  // register typeof(zero_val) r0_var __asm__("r0") = (zero_val)
```

> [!IMPORTANT]
> Always verify that candidate macros emit 0 instructions by running:
> ```bash
> python3 tools/asmcheck.py src/game/<unit>.cpp
> ```

---

## Settings & Weights Configuration

Weights for permutation passes are configured in `tools/decomp-permuter/settings.toml`:

```toml
compiler_type = "gcc"
architecture = "powerpc"
objdump_command = "build/binutils/powerpc-eabi-objdump -dr -EB -mpowerpc -M broadway"

[weight_overrides]
perm_temp_for_expr = 80
perm_stmt_order = 100
perm_variable_ordering = 80
perm_randomize_reg_alloc = 50
```

* `perm_stmt_order`: Swaps independent statements within basic blocks (resolves Haifa scheduling ties).
* `perm_temp_for_expr`: Introduces or eliminates intermediate compiler temporaries.
* `perm_variable_ordering`: Changes local variable declaration order to influence register allocation priorities.
