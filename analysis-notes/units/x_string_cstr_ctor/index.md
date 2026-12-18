---
unit: game/x_string_cstr_ctor
symbol: __ct__Q25x_std6stringFPCc
status: matched
score: 45/45
updated: 2026-12-18
levers: []
---

# __ct__Q25x_std6stringFPCc

## Summary

Matched (45/45) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Pin `r3` on `base`. Without it the allocation result is copied to `r11` (size 184/180); ternary merges give the same.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
