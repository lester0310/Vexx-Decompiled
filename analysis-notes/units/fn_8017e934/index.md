---
unit: game/fn_8017e934
symbol: fn_8017E934
status: matched
score: 277/277
updated: 2026-12-21
levers: [-mps-float, inline used twice, end iterator read out, own rodata]
---

# fn_8017E934

## Attempts

- 2026-12-21: rewritten around one inline, `Consider(actor)`, that is used in both loops: over the
  camera's target list and over all actors of the level. The begin and end calls need named locals to
  run in that order, and the end must be read into a plain pointer before the best target is reset,
  which keeps it in `r27`. The merged symbol at 0x8027A750 was split in `symbols.txt`.
  `verify_unit.py` → `277/277`.

## Blockers

- None (resolved 2026-12-21).
