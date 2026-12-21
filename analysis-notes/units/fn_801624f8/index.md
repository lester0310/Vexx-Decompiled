---
unit: game/fn_801624f8
symbol: fn_801624F8
status: matched
score: 285/285
updated: 2026-12-21
levers: [out-parameter accessor, explicit if/else, own rodata]
---

# fn_801624F8

## Attempts

- 2026-12-21: rewritten with a real class layout and an inline cast. The type name is filled in through
  a `const char*&` accessor, which puts `cmpwi` before `li r31,0`, and both choices of type and
  spawned actor are plain if/else blocks. `dead` must be a `bool` compared with `!= 0` when it is added
  to the death count. `verify_unit.py` → `285/285`.

## Blockers

- None (resolved 2026-12-21).
