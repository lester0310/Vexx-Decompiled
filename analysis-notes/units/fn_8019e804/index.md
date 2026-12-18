---
unit: game/fn_8019e804
symbol: fn_8019E804
status: matched
score: 26/26
updated: 2026-12-18
levers: []
---

# fn_8019E804

## Summary

Matched (26/26) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Pins `r30`, `r29`, `r31` on `s`, `p`, `res`. Without them 17/26; plain-parameter form also 17/26.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
