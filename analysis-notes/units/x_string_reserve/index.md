---
unit: game/x_string_reserve
symbol: reserve__Q25x_std6stringFUi
status: matched
score: 108/108
updated: 2026-12-18
levers: []
---

# reserve__Q25x_std6stringFUi

## Summary

Matched (108/108) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Empty asm constraints (`"+r"`, `"m"`) as scheduling barriers at lines 45-61.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
