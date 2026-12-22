---
unit: game/fn_8019b070
symbol: fn_8019B070
status: matched
score: 320/320
updated: 2026-12-21
levers: [function-static squared distance with own .bss, constructor bound to asm label, HasTimers bool accessor, -mps-float, own rodata]
---

# fn_8019B070

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: `static const float arrivalDistance = Square(0.2f)`
  gives the guarded lazy initialiser and owns .bss (value, then guard); the static's names are mapped in
  `tools/sym_fixups.json`, and `lbl_8031E75C` is now 4 bytes. `CTimer(0, 0.25f)` is a constructor, which
  fixes the argument order. `Set(x, y, z)` in the flat direction helper computes both differences before
  storing. The first promotion attempt was rejected because three constants were still placeholders; the
  masked diff does not show float values, so compare `.rodata` too. `verify_unit.py` → `320/320`.

## Blockers

- None (resolved 2026-12-21).
