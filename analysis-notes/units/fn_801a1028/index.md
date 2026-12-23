---
unit: game/fn_801a1028
symbol: fn_801A1028
status: matched
score: 553/553
updated: 2026-12-23
levers: [mps-float, float-literals-own-rodata, event-struct-constructor, ps2-structure]
---

# fn_801A1028

## Summary

`CTextMessageHandler::Update(float)` (PS2 name, medium confidence; the structure agrees with the PS2 function). It takes the next text message from
the queue, takes and gives back the joystick, slides the message box in and out, and stores the box rectangle for the renderer.
Exact by `verify_unit.py`. The full DOL gate is still pending (night run 2026-12-23, the coordinator runs it).

## Attempts

- 2026-12-23: baseline source: `verify_unit.py` → `FAIL size 2076/2212`. Rewritten from the PS2 function
  (`ps2_disasm.py Update__19CTextMessageHandlerFf`) with typed classes and the inline helpers of `fn_801a18cc`: 553 instructions, 111/553.
- 2026-12-23: 111 → 553/553 in these steps:
  - `-mps-float`: the frame was 64 bytes too small, with eight saved FPRs (8 bytes each). It fixes the frame.
  - Literals instead of `lbl_` constants, and own `.rodata` `0x8027DE80..0x8027DEA0` in `splits.txt` (contents equal retail).
    Pi is `3.14159265f` (`40490fdb`), not `3.14159f`.
  - `m_message = front()` before `m_buttonReleased = 1`: with the other order the store stops cse, and the first pointer is loaded again
    (one instruction too many in both places). `last > first`, not `first < last`, gives `cmplw r0,r9; ble`.
  - In the skip loop, `if (empty()) m_message = 0; else m_message = front();` (the test is inverted compared with the first form).
  - States 0 and 3 store `m_slide` before `m_stateTime`, as in the PS2 build. With the other order,
    jump merges the store of state 0 into state 3 as well, one instruction less than retail.
  - Screen position: the two interpolated values, `x`, `y`, `bottom` and `right` are six separate locals. With `x *= width` and the sums inside the
    casts, the FPR allocation differs and two `fmr` before `fctiwz` are missing. This took the unit to 544/553; the call names were 6 of the last 9.
  - The event argument: see `## New levers`. 550 → 553/553.
- 2026-12-23: `asmcheck.py` → 0 asm instructions; `lint_fakes.py game/fn_801a1028.cpp` → 0 blocking, 0 review.
- `tools/sym_fixups.json`: the existing entry of this object now maps `ScreenWidth__C5CGame` and `ScreenHeight__C5CGame`, the names that the
  compiler gives to the `const` member functions (the PS2 names are `const`). The old entry named symbols that no source produced.

## New levers

- **Symptom:** the address of an event local comes first in the argument setup of a virtual call (`addi r6,r1,8` before `li r4,50; li r5,0`), while
  ours comes last.
  **Mechanism:** inferred, not read from a dump: with an inline constructor the address of the local is already in a pseudo (`this`), so the
  argument does not start as a new frame address. A named pointer to the local (`const void* p = &e;`) gives the same code.
  **Template:** `struct Event { int code; Event(int c) : code(c) {} }; Event event(0); target->OnEvent(50, 0, &event);`
  **Measured:** 550/553 with `int`, an array, an enum, an aggregate, or a struct with an assigned field; 553/553 with the constructor. The return type of the
  callee, its parameter type and the form of the object expression make no difference (4 object forms x 10 data forms x up to 4 prototypes).
  The matched `fn_801a18cc` sends the same event from a struct without a constructor, and retail has the other order there (`addi r6` last).
  Whether a constructor would break that unit was not tested.

## Blockers

- None. Open: DOL SHA-1 gate.

## Sources

- PS2 `Update__19CTextMessageHandlerFf`, `src/game/fn_801a18cc.cpp`.
