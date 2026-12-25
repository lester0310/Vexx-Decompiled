---
unit: game/link_event_parameters
symbol: link_event_parameters
status: matched
score: 112/112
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
- 2026-12-24 (match/linkup): **complete**, 112/112, main.dol SHA-1 OK, without a .rodata range: its strings and floats lie between the property tables (0x8025C918-0x8025CEF0), which are still data of the image, so it reads them by label. A port needs those tables written out, as in `predefined_link_conditionals`; they share the literals "N", "C" and "Types" with `predefined_link_causes`, so the two units were one original file (INFERRED).

## Blockers

| Function | Different / total | What differs | Tried | Best idea |
|---|---|---|---|---|
| `fn_8005E694` | 8 / 19 (7 with `second`, `first`, `vtable` through a `char*&` helper) | Retail loads the empty string and only then builds the vtable address in the same r9; the stores are 0x18, 0x10, 0x14. Ours builds both addresses first. | About 100 forms: all statement orders, inline helpers by reference and by pointer, chained assignment, reading `second` again, a string class, a null test | Something kept the first scheduler pass from mixing the string load with the vtable address. Look for the original constructor form, for example a base class that holds the string at 0x18. |
| `fn_80061228` | 2 / 57 | Retail keeps a second register for `self->modes` (`mr r8,r10` after the load), used only by the `HasAny` test of case 0. Ours uses r10 there. | About 50 forms: own variables, test functions with parameters, other forms of the mode default, return types | The first CSE pass removes the copy (seen in the `.cse` dump), probably because no label with two uses stands between the load and case 0. Find a form of the mode default or of the switch that leaves such a label. |
| `fn_80062240` | 6 / 456 | Three times the same swap: retail has `addi r9,r10,24` (camera position) before `addi r11,r1,8` (own position) in the subtraction | About 18 forms: subtraction by operator, by function in both directions, own references, components in place | Only the order of two address instructions. `fn_80061730` is exact with the same subtraction in the source: compare the RTL dumps of both. |

- 2026-12-24: split. This unit is now only the link causes (0x8005BD80-0x8005F2A0, 111 of 112, only `fn_8005E694` open). `predefined_link_conditionals` and `link_events_front` are complete units of their own. The shared types are in `link_event_parameters_types.hpp`.
