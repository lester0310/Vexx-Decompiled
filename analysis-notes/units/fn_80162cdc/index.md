---
unit: game/fn_80162cdc
symbol: fn_80162CDC
status: open
score: 150/153
updated: 2026-12-21
levers: []
---

# fn_80162cdc

## Summary

PS2 name `CCommandLinkEvent::Apply`. Sends a creature or the player to a linked actor or a fixed
position. The draft has the exact size.

## Attempts

- 2026-12-21: 150/153 in a scratch build, saved in [`2026-12-21-draft.md`](2026-12-21-draft.md).
  The type test needs `const TypeInfo* wanted = Type;` declared after the `GetType()` call to get
  `cmpw r9,r3`.

## Blockers

- In case 0 the player cast result goes through `r6` and is copied with `mr. r3,r6`; ours is built
  directly in `r3`. About 80 cast and call forms gave the same result.
