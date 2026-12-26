---
unit: game/memory_hierarchy
symbol: memory_hierarchy
status: matched
score: 20/20
updated: 2026-12-26
levers: []
---

# memory_hierarchy

## Attempts

- 2026-12-26: The compiler writes the method tables of CMemoryManager, CMainHeapMemMgr and four classes with INFERRED names; the table unit owns the bytes and symfix compares them with retail. lbl_802AA7F0 covered two tables and is split (lbl_802AA848). The list constructor of the base runs in the constructor body, because the table pointer is stored first. `verify_unit.py --all`: 20 of 20 functions exact.
