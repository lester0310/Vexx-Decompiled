---
unit: game/fn_8017f34c
symbol: fn_8017F34C
status: matched
score: 272/272
updated: 2026-12-21
levers: [function-local statics with own bss, block scopes for temporaries, own rodata]
---

# fn_8017F34C

## Attempts

- 2026-12-21: rewritten with a real class layout. The six offsets are function-local `static const
  vector3` objects, so the unit owns `.bss` 0x8031D0D8-0x8031D138 with the compiler's guard words in
  between. `sym_fixups.json` gives the statics and guards their retail names, because `verify_unit.py`
  compares relocation names. The first two moves live in their own blocks and share the slot at
  `128(r1)`. `verify_unit.py` → `272/272`.

## Blockers

- None (resolved 2026-12-21).
