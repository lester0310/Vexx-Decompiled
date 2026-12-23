---
unit: game/x_string_resize
symbol: resize__Q25x_std6stringFUic
status: matched
score: 31/31
updated: 2026-12-22
levers: []
---

# resize__Q25x_std6stringFUic

## Summary

Matched (31/31) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: recheck: about 300 more forms with the real class, all 1 pair off at best (`subf r5` and `mr r4`, 31 instructions). Signedness and return type of `x_memset`, helpers, named and reassigned counts do not change it. The pin stays.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Empty constraint `"+r"(count)` and pin `r30` on `old_length`. Without the constraint: 29/31 at 0x34 (`subf` vs `mr r4,r28` order); eight statement and argument orders and an int alias all fail.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
