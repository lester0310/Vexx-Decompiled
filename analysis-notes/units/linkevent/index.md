---
unit: game/link_event
symbol: link_event
status: matched
score: 36/36
updated: 2026-12-24
levers: []
---

# link_event

## Summary

Events that a link sends.

## Attempts

- 2026-12-24: 22/36 to 35/36.
- 2026-12-24: the seconds-to-frames factor in `fn_800588B4` was wrong by one bit; it is `-1.0f / 60.0f` (0xBC888889).
## Attempts

- 2026-12-24: 36/36. `fn_800595BC` (`CLinkEvents::Start`) exact, from 88 of 389 different: in the parent loop of `CLinkEvent::Send` the first actor is `CActor* const start`.
  Without the `const`, the compiler keeps one register less and the whole allocation moves.
- 2026-12-24 (2): complete, 36/36. Owns `.rodata` 0x8025B9D4-0x8025BCBC. `Send` is defined after `fn_80059030` (order of the strings) as `static inline` functions: a method that is defined after `#pragma implementation` gets a separate copy, which retail does not have.
  Retail has one more 0.0f at 0x8025BCBC that nothing reads, between the constant of the late `fn_80059CCC` and the table of event names. It is probably from the separate copy of the constructor of `CLinkEventState`, which the linker removed. No named constant can come at that place in this file, so the constant and the table (0x8025BCBC-0x8025C3E4) are the unit `link_event_names`, which has only data. `verify_unit.py` has nothing to compare there ("no target text symbols"); the image SHA-1 proves it.

The source file was `link_event.cpp` until 2026-12-26; it is `LinkEvent.cpp` now.
