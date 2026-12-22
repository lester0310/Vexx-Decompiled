---
unit: game/link_event_destructors
symbol: link_event_destructors
status: matched
score: 31/31
updated: 2026-12-21
levers: []
---

# link_event_destructors

## Summary

Destructors of link event classes.

## Attempts

- 2026-12-21: Split from nav_data_traversal on 2026-12-21, see its note. Result: matched, 31/31.
- 2026-12-21: Adds x_vector insert/resize and x_list push_back. Levers: insert keeps a separate fill count only when tail is not mentioned later in the source (the last branch uses length - index - count); link insertion as its own inline keeps the sentinel load after the value stores. Result: matched, 31/31.
