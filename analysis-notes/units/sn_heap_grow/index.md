---
unit: game/sn_heap_grow
symbol: fn_80004830 (0x80004830-0x800048A0)
status: matched
score: 1/1 functions
updated: 2026-12-22
levers: []
---

# sn_heap_grow

SN Systems library code (libsn). C, stock 3.9.3 with `-G8` (approved for this unit).

## Attempts

- 2026-12-22: **matched and promoted.** Split from `sn_runtime_helpers`, whose page has the evidence. The result must be set after the `OSSetArenaLo` call: setting it before changes the registers.
- 2026-12-22: recheck: 29 of 28 instructions without `-G8`. `__attribute__((section(".sbss")))` on `lbl_8031FF80` also matches without the flag; the flag stays, because it is how the library was built.
