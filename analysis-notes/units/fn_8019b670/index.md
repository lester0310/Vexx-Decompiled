---
unit: game/fn_8019b670
symbol: fn_8019B670
status: matched
score: 29/29
updated: 2026-12-18
levers: []
---

# fn_8019B670

## Summary

Matched (29/29) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Pins `r29`, `r30`, `r28` on `obj`, `vector`, `f`. Without them 22/29; all 24 statement orders give 22/29.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
