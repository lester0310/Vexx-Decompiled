# scene_level_management_suite: back part (0x80050268 - 0x80052340)

The whole range is Level.cpp. `fn_80050530` is its static initializer. The small functions after it (0x80050620 on) follow the initializer in retail,
as in `GC_Engine`, which suggests `-finline-functions` for the original file. That flag was not used or tested here.

| Source | Range | Exact | Const | Fail | Not written |
|---|---|---|---|---|---|
| `src/game/level_tail.cpp` | 0x80050620 - 0x80052340 | 80 | 0 | 4 | 0 |
| (none yet) | 0x80050268 - 0x80050620 | 0 | 0 | 0 | 4 |

Measured with `rangecheck.py scene_level_management_suite src/game/level_tail.cpp -mps-float`. The file is not split, not in `configure.py`, and
`verify_unit.py`, `asmcheck.py` and the DOL gate were not run on it. Types are in `src/game/level_tail_types.hpp`; renames are under `level_tail.o` in
`tools/sym_fixups.json`.

## Open functions

- `fn_8005191C` (DamageActors) 69/74: retail compares `except` with the actor in the other operand order, and loads `&damage` after two other arguments.
  Next: `except != actor`, and a real `CDamageInfo(float, int, CActor*, CParticle*)` constructor in place of the declared C function. Not tried yet.
- `fn_80051430` 22/27: order of `lha`, `lwz`, `add`, `mtlr` in the first virtual call. No change (22/27) from an inline helper, an `int` inline helper, or
  a local for the manager. The same call is exact in `fn_8005149C` and `fn_8005163C`.
- `AddActorInstancesFromType__6CLevelFPCcPC6CActor`, 168 of 172 bytes: retail keeps `type + 28` in a second register (`mr r31,r9`) for the loop.
  `return` in place of `break` gave the duplicated loop test (148 to 168 bytes). Next: use `type->files` directly, without the local reference.
- `fn_800520CC` (SetCurrentFragmentNumber) 11/17: retail puts the `return 0` block after the index block. Next: test `number <= Size()` first.
- `fn_80050268`, `fn_80050388`, `fn_80050484`, `fn_80050530` (the static initializer): not written. Put them in a second source, since the initializer
  comes before `fn_80050620`. The iterator in `level_tail_types.hpp` fits the first three.

## New levers

- **`this` pointer of a member stays in a register** (retail `addi r9,r3,212` and then `4(r9)`; ours `216(r3)`). Reach the member's fields through inline
  methods (`IsEmpty()`, `operator[]`), not `level->list.first[i]`. Exact after this: `fn_800508B0`, `fn_800511E8`, `fn_80051134`, `fn_80051F54`, `Player__6CLevelCFi`.
- **Getter with a bounds check, base register r3**: `return ok ? list[i] : 0;` or one result variable set in both branches is 14/14; `if (ok) return list[i]; return 0;` is 11/14
  (`Camera__6CLevelCFi`; the ternary also fixed `Microphone__6CLevelCFi`).
- **Loop over a reference iterator that loads `*it` again in the body**: `while (a) { if (!b) break; ... }` or `if (a && b) do { } while (a && b);` is 38/38;
  `while (a && b)` is 4 bytes short (`fn_80051290`).
- **Loop conditions hoisted into cr3/cr4 where retail tests them in the loop**: read the actor through an inline `operator*` of the iterator, not the field. `fn_8005191C` went
  from 300/296 bytes to 69/74 words. Probably the extra copies raise the loop's instruction count over the limit of loop.c; not confirmed in a dump.
- **Argument order `r4, r5, r3` before a call in an inlined helper**: declare the callee `int`, not `void` (`AddActor`; `fn_80051A44`, `fn_80051B6C`).
