---
unit: game/snapshot_effect
symbol: snapshot_effect
status: matched
score: 15/15 functions byte-exact
updated: 2026-12-21
levers: [static-init-objects, local-array-initializer, set-returns-previous, pragma-implementation-inline, split]
---

# snapshot_effect

`game/snapshot_effect.cpp`: ten-entry render-state stacks, their setters and their static
initializer. Matched, 15/15, `.text` 0x800144D8-0x80014AC8, `.rodata` 0x80258CA8-0x80258D64,
`.bss` 0x802E7B90-0x802E7E8C. The last three functions moved to
[fn_80014ad0](../fn_80014ad0/index.md).

## Attempts

- 2026-12-21: Rewrote the unit from retail disassembly. Switch dispatchers
  `fn_800144DC` → `fn_8002E9CC`, `fn_80014570` → `fn_8002AED4`; guarded
  Param setters with change detection calling `fn_80013E98()`. First build:
  10/18 matching.
- 2026-12-21: Changed `Param::Get()` to return by value (was `const int&`),
  which fixed the `lwzx` operand order in `fn_80014668`; added a `FloatParam`
  variant for `fn_80014744` / `fn_80014794`. 12/18.
- 2026-12-21: `fn_80014604` change detection as ternary
  `if (old ? !value : value)` — single shared call site, matches retail.
  13/18.
- 2026-12-21: Recovered `fn_800148DC` (424 bytes) from disassembly: guard
  `mask == 0xFFFF && arg`, reset 13 Params (`index = 0`, `value[0] = -1`),
  `lbl_802E7C6C.byte = 255` / `.field = 0`, float params `E60/E08/E34`
  from `lbl_80258D60`, `lbl_802E7DDC` from a stack byte array. Score
  428/424 (4 bytes over). Guard order (mask first) and the stack local
  both fixed the prologue/frame (`-88`, `stmw r14,16(r1)`); the remaining
  divergence is the compiler hoisting the `lfs` float load to the top
  (spilling via `mtctr`/`mfctr`) where retail loads it late, plus
  register-allocation order in the reset block.
- 2026-12-21: `fn_800147E4`/`fn_80014860` loop-shape attempts (all fail,
  currently 9/31, first diff at `li r0,3`/`mtctr`): `for (bytes < 72)`,
  pointer-bound `while (dst < tmp + 18)`, do-while with pre-decrement
  `n -= 24` (int pointers, then byte pointers). The compiler folds the
  provably-3-trip loop to `mtctr`/`bdnz` in every form; retail uses
  `li r8,72` + `addic. r8,r8,-24` at loop top with `bne+` on the
  decrement result. Need a source form whose trip count the compiler
  cannot prove constant.

- 2026-12-21: **promoted**, 15/15, DOL SHA-1 OK. The five open functions were compiler-generated code
  that had been written out by hand:
  - `fn_800148DC(1, 0xFFFF)` is `__static_initialization_and_destruction_0` and `fn_80014A9C` is its
    `_GLOBAL_.I.*` stub (listed in `.ctorsdtors`). Defining the globals as `StateStack<T>` objects with a
    constructor gives all 106 instructions. The empty `bdnz` loop is the default constructor of `RGBA value[10]`;
    `lbl_802E7C6C` is a stack of `unsigned char`.
  - `fn_800147E4` / `fn_80014860`: the `addic.` loop is GCC's block move for `int modes[18] = {...}`.
  - `fn_800146B8`: `RGBA` passed by value, plain `r`/`g`/`b` compare.
  - Operand order: `Get()` returns `const T&`, and `Set()` returns the previous value.
  - `ENG_GetBackfaceWinding` sits between the initializer and the stub, so it is a deferred inline.
    `#pragma implementation` + `#pragma interface` keeps it a strong symbol in `.text`.

## Notes

- `fn_80013E6C` is also a `_GLOBAL_.I` style stub, so the original file probably starts at `fn_80013E98`,
  now in `engine_states`. That unit matches and was left as it is.
- `lbl_80258CF0` is not referenced by any known code; it is kept for its bytes.

## Sources

- `src/game/engine_states.cpp` — `Param` model and `fn_80013E98` caller.
- `config/GJXP51/symbols.txt` — function sizes.
