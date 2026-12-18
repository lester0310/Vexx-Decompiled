---
unit: game/fn_801a001c
symbol: fn_801A001C
status: matched
score: 36/36
updated: 2026-12-18
levers: []
---

# fn_801A001C

## Summary

Matched (36/36) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Pin `r0` on `start`. Retail uses record-form `addic. r0,r30,984`; no local form (six tried) reproduces it (140/144).

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
