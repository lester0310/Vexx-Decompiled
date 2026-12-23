---
unit: game/collision_octree_load_faces
symbol: fn_8011E4E4
status: matched
score: 125/125
updated: 2026-12-22
levers: []
---

# fn_8011E4E4

## Summary

Matched (125/125) with a documented asm-pin exception.

## Attempts

- 2026-12-18: pin-removal probes (see Exception). Kept the pins by decision.
- 2026-12-22: recheck: first forms with real classes, 49 of 125 instructions differ at best. Retail clears three words of a 32-byte local at the start and calls `fn_80247728` twice per face, on a second 16-byte local. The constraints stay.

## Exception: asm pins kept (2026-12-18)

Decision: keep the source-level asm pins; no source change. AGENTS.md's no-pin rule
covers new and edited source, so this unit stays as it is until it is edited.

Empty asm constraints (`__asm__("" : ...)`) as scheduling barriers at lines 8-71. Removing one moves the schedule; the empty-constraint forms tried did not reproduce retail.

Tracked in `tools/lint_fakes.py` (`LEGACY_PIN_EXCEPTIONS`). Session note:
`analysis-notes/sessions/2026-12-18-lint-fakes-first-run.md`.
