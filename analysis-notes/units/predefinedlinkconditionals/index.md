---
unit: game/predefined_link_conditionals
symbol: predefined_link_conditionals
status: matched
score: 49/49
updated: 2026-12-24
levers: []
---

# predefined_link_conditionals

## Summary

The link conditionals, 0x8005F2A0-0x800614B8. Owns .rodata 0x8025CEF0-0x8025D470.

## Attempts

- 2026-12-24: 49/49, complete. Split from `link_event_parameters`. Evidence for a file of its own: the constants begin with the strings of the shared headers, and the link events begin with the same strings at 0x8025D470. File name INFERRED (after `predefined_link_causes`).
- 2026-12-26: **on real classes, 49/49, no exception.** 12 classes in `predefined_link_conditionals.hpp`; the compiler writes their method tables (`PredefinedLinkConditionals_table`, 0x802A8CD8-0x802A8EB8).
  `CLinkConditional` has a header of its own (`link_conditional.hpp`), and its `IsTrue` takes the target as a reference, as in the PS2 build. Four more property tables have their PS2 names.
  Correction: the word at 216 of `CGame` is the language, not a video mode or stream. `CLanguageLinkConditional` tests it (property "L") and the video signal (property "V").

## Blockers

- None.

The source file was `predefined_link_conditionals.cpp` until 2026-12-26; it is `PredefinedLinkConditionals.cpp` now.
