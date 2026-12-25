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

## Blockers

- `fn_80054B40`, `fn_80054BF4`, `fn_80054CA8` (one form, three times): 10 of 45 instructions differ, only `r29` and `r31` (`this` and `file`) are swapped. About 36 forms were tried: accessors, `const char*` arguments, `if/else`, counting in both branches (14), an inline counter (15), return types. Saving and restoring `memoryUsed` around the call gives 6, so `this` needs one more use or a shorter life. Best idea: a statement with `this` that left no code.
