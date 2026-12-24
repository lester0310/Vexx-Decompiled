---
unit: game/enemies_cghost_cyabuguard_combat
symbol: enemies_cghost_cyabuguard_combat
status: pending
score: 58/96
updated: 2026-12-24
levers: []
---

# enemies_cghost_cyabuguard_combat

## Summary

Enemy code in the area of CGhost and CYabuGuard. 58 of 96 functions are equal (`verify_unit.py`). The code still uses raw offsets, which `lint_fakes.py` blocks (32 findings): it needs classes before a promotion.

## Attempts

- 2026-12-23 (night/matching-progress): fn_801E29D4 6/8 (store order 548 vs 544; ruled out reordering and int* p). fn_801E2E8C 25/26 (andis. vs andi. on `& 4`; ruled out short/unsigned short casts, 24/26). Restored.
- 2026-12-23 (night/matching-progress): CYabuGuard::ExitRecoverMode (68 B): body recovered (float 1.0 to offsets 1296/900 around CCreature::ExitRecoverMode call), but C++ member definition mangles to ExitRecoverMode__10CYabuGuardP10CYabuGuard; retail symbol is unmangled CYabuGuard::ExitRecoverMode. extern "C" wrap of the class did not change mangling. Left as stub.
