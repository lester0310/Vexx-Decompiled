---
unit: game/fn_801b2c84
symbol: fn_801B2C84
status: matched
score: 28/28
updated: 2026-12-18
levers: []
---

# fn_801B2C84

## Summary

Matched (28/28) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Pins `r9`, `r11` on `p`, `q`. Without them copy-propagated away (27/28). Also uses GNU statement expressions `({ ... })`, which are not ISO C++98; this needs a redesign, not a pin change.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
