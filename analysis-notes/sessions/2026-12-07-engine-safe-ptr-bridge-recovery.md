# Safe-pointer bridge recovery — threshold met

`src/game/engine_safe_ptr_bridge.cpp` scores **87.24107% file-level objdiff similarity**, up from 62.44643% in the prior dashboard. The four routine names are historical; retail evidence identifies action lookup, state-vector erase, pair-vector clear, and action-state reset.

- Lookup now traverses 64-byte definitions using the retail early-exit loop.
- Erase now derives the index and vector size, skips an end/out-of-range position, retains the retail remove-count clamp, shifts state entries and adjusts the end pointer.
- Clear includes element destruction corresponding to the empty retail counted loop.
- Reset reloads the handler count on the loop edge rather than caching it before the loop.

Final individual fuzzy scores: lookup 93.79%, erase 83.14%, clear 77.00%, reset 91.86%. The requested threshold is per source file. None of the four functions is an exact match under `tools/verify_unit.py`; lookup matches 30/34 instruction positions, and the other three have different compiled sizes. The unit remains configured `NonMatching` and has not been promoted.

Validation: configured ProDG build passes; `tools/asmcheck.py game/engine_safe_ptr_bridge` reports zero assembly instructions. A host C++98 smoke check passes for found/missing/disabled actions, reset of three states, removal of a middle state, and a no-op erase at the vector end. The host check does not cover target ABI or GameCube execution. Final comparison is stored in `empty-stubs-recovery-current-2026-12-07-report.json`.
