---
unit: game/fn_XXXXXXXX
symbol: fn_XXXXXXXX
status: pending
score: 0/0
updated: YYYY-MM-DD
levers: []
---

# fn_XXXXXXXX

<!-- Copy to units/fn_xxxxxxxx/index.md (lowercase folder, matching src/). -->

## Summary

One or two lines: what the function does, and where it stands.

## Attempts

- YYYY-MM-DD: what changed. `verify_unit.py` → `N/N`. Result: ...

## Blockers

- Open problems, with the playbook anchor if one applies.

## Sources

- Links to `sessions/` notes and `tools/ref/...` paths used.
- 2026-12-23 (night/matching-progress): fn_801E29D4 6/8 (store order 548 vs 544; ruled out reordering and int* p). fn_801E2E8C 25/26 (andis. vs andi. on `& 4`; ruled out short/unsigned short casts, 24/26). Restored.
- 2026-12-23 (night/matching-progress): CYabuGuard::ExitRecoverMode (68 B): body recovered (float 1.0 to offsets 1296/900 around CCreature::ExitRecoverMode call), but C++ member definition mangles to ExitRecoverMode__10CYabuGuardP10CYabuGuard; retail symbol is unmangled CYabuGuard::ExitRecoverMode. extern "C" wrap of the class did not change mangling. Left as stub.
