---
unit: game/pre_cache_manager
symbol: pre_cache_manager
status: open
score: 19/22
updated: 2026-12-24
levers: []
---

# pre_cache_manager

## Summary

Loads the files that a level needs before it starts.

## Attempts

- 2026-12-24: 5/22 to 19/22, rewritten with real classes. `LoadPreCacheFiles` became exact with an inline `FileExists(const char*)` around the function pointer; `ParseInputPCL` with the order of the flags and an `if/else` that sets 1 or 0; `fn_80055CD8` with `manager->Get(...)` that returns the handle.
- 2026-12-24 (constants): the unit owns `.rodata` 0x8025A918-0x8025B0DC in `splits.txt`; every word equals retail and `verify_unit.py` gives 19/22. Strings are literals now.
  The inline functions stand between `LoadParticlePak` and `GetResourceTypeFromFileName` (order of two strings). Only `fn_80054B40`, `fn_80054BF4` and `fn_80054CA8` (one form, `r29`/`r31`) block it.
- 2026-12-24: `fn_80054B40` and its two copies: about 40 more forms, no change (10 of 45). Allocator data: `this` has 6 uses over 33 instructions (priority 12/33), `file` 4 over 19 (8/19), so `file` gets r31 first. Retail needs 7 uses of `this`,
  or 3 of `file`, or a `file` that lives 3 instructions longer. `++loaded[...]` in both branches gives 8 uses and the right registers, but the count then stands before the branch of the destructor in another order (14).
  Also tried: `file` and `name` as objects through `...` (22), a warning in an inline function, an inline counter with a reference (15), references for `level` and `effects`, the name as a value parameter of an inline function (20), other order of `effects` (20).
  The PS2 function (`LoadParticleResource`) shows the same calls in the same order and nothing more. Best idea: a use of `this` that is removed after flow analysis.
- 2026-12-24 (PS2-first pass): the three open functions (19/22): PS2 has the same calls in the same order, so no hint. Next idea: one more use of `this`, or a shorter life.
- 2026-12-24 (match/update): a form that is exact for all three open functions (22/22, 0 branch targets and 0 of 81 constants differ), NOT in the source because it needs a decision. About 40 more forms were measured.
  - Form: `inline int MemoryNow() { return 0; }` and `memoryUsed[type] += MemoryNow();` before `++loaded[type];`. In all nine loaders everything is exact; in only the three open ones too. Without it, 10 of 45 differ in each.
  - Also exact: `int before = MemoryNow();` at the start and `memoryUsed[type] += before - MemoryNow();`. Not exact: a literal `+= 0` (10), an inline `Count(type, 0)` (5 to 7).
  - Evidence: `LoadPreCacheFiles` prints "Memory Used in PreCache" for each type, but nothing in the unit adds to `memoryUsed`. The statement leaves no instructions; it gives `this` one more use before register allocation. The function name and the exact expression are guesses.
  - Port: the statement adds 0, so a port can drop it.

## Blockers

- `fn_80054B40`, `fn_80054BF4`, `fn_80054CA8` (one form, three times): 10 of 45 instructions differ, only `r29` and `r31` (`this` and `file`) are swapped. About 36 forms were tried: accessors, `const char*` arguments, `if/else`, counting in both branches (14), an inline counter (15), return types. Saving and restoring `memoryUsed` around the call gives 6, so `this` needs one more use or a shorter life. Best idea: a statement with `this` that left no code.
