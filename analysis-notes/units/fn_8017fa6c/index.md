---
unit: game/fn_8017fa6c
symbol: fn_8017FA6C
status: matched
score: 192/192
updated: 2026-12-21
levers: [switch, char flags, chained store, rodata split]
---

# fn_8017FA6C

## Attempts

- 2026-12-21: 192/192. One `switch` on the mode. Cases that touch several channels at once fetch
  all channel pointers into locals first; cases 61, 102, 103 and 189 fetch and set one at a time.
- The setter is `m_active = m_visible = on;` with `char` fields. `bool` adds a normalisation of
  the `HasAnyModeFlags` result; two separate stores swap the store order.

## Blockers

- None (resolved 2026-12-21).
