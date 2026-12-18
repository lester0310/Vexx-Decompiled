---
unit: game/fn_80193748
symbol: fn_80193748
status: matched
score: 36/36
updated: 2026-12-18
levers: []
---

# fn_80193748

## Summary

Matched (36/36) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Register pin `r4` on `resource`. Without it, `lwz` lands in `r0` (34/36, register colour only).

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
