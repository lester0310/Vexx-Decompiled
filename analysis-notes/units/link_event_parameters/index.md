---
unit: game/link_event_parameters
symbol: link_event_parameters
status: pending
score: 168/171
updated: 2026-12-24
levers: [own-variable-copy, flag-type, inline-range-form]
---

# link_event_parameters

## Summary

Link causes, conditionals and events (0x8005BD80-0x80063790, 171 functions). 168 have the retail instructions by `tools/match/check.py`. The unit does not own its constants and strings yet,
so `verify_unit.py` still reports their relocations. Float constants were compared with the retail values: 34 compared, 0 wrong.

## Attempts

- 2026-12-24: from 126 to 168 of 171. Last ones: `CControllerLinkCause::ConditionIsTrue` (own variables for the bits that are tested later), `fn_8005F674` (`unsigned char found`),
  `fn_800601D8` (two forms of the range past midnight).

- 2026-12-24 (second pass): 168 to 171 of 171 by `tools/match/check.py`, branch targets and 78 constants also right.
  `fn_80062240`: the camera position goes through an inline getter that returns a reference. `fn_80061228`: getter of the video mode with an early return, the modes in a local, but case 0
  reads the member again. `fn_8005E694`: its class derives from the class of `fn_8005E550`; the expanded base constructor writes the base virtual table first, and that dead store changes the schedule.
