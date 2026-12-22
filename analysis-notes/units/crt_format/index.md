---
unit: game/crt_format
symbol: crt_format
status: matched
score: 21/21
updated: 2026-12-22
levers: [literal-pool-order, shared-digit-variable, bsd-vfprintf-switch, va-arg-expansion]
---

# crt_format

## Summary

Number formatting (`x_sprintf`, `fn_8003A850`, `x_vsprintf`) and newlib's memory and string functions,
0x8003A638-0x8003C6E0. Split from `platform_game_main_loop_suite` because this part was built by the stock
compiler and the maths and 64-bit division after it were not
(see `sessions/2026-12-22-older-library-compiler.md`). It owns `.rodata` 0x80258DE0-0x80258EA0.

## Attempts

- 2026-12-22: `fn_8003A850` matched (288/288): float literals instead of `extern const` symbols, one function-scope
  `digit` shared by both loops, and the final digit stored after the loop.
- 2026-12-22: `x_vsprintf__FPcPCcPc` rewritten from the retail disassembly in the BSD `vfprintf` structure (1244/1244).
  Flags and conversions share one `switch`, with `rflag` and `reswitch` labels; `va_arg` is SN's macro written out.
  Two unused or oversized locals (`expstr[7]`, `ox[3]`) give the retail frame. `uquad % 10` and `uquad / 10` must be
  operators, not calls: only the compiler's own library call sets `crclr 4*cr1+eq`.
- 2026-12-22: Split and promoted. `verify_unit.py` -> 21/21, `asmcheck` 0, SHA-1 OK, tests 45 OK.

## Blockers

None.

## Sources

- `sessions/2026-12-22-older-library-compiler.md`
- RE4's build of the same SN library was compiled only for comparison; no source was copied from it.
