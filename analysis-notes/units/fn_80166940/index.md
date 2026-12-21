---
unit: game/fn_80166940
symbol: fn_80166940
status: open
score: 377/374 instructions, not matched
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata]
---

# fn_80166940 (`CVexxFireBallMode::LaunchFireBall`, PS2 name, high)

## Attempts

- 2026-12-21: logic recovered in a draft; **repo source not changed**. The draft
  ([source](2026-12-21-draft.md)) compiles to 377 instructions against 374 and has a
  4248-byte frame against 4232 with `-mps-float`. Still open:
  - The actor array (`begin/end/limit` + 1000 pointers) needs its own object pointer
    (retail keeps `r30 = &array` and reloads `begin` to compute `limit`).
  - `end` is read before the target resets, `begin` between them.
  - Target choice: retail is an `if/else` (`mr r29,r4` / `li r29,0; mr r29,r0`).
  - `right * scale` must not go through a temporary (retail writes it to the stack
    after the sum). Adding constructors to `vector3` fixes that but changes the
    addressing of the 12-byte copies elsewhere (`4(rN)` instead of `N(r1)`).
  - Moving the search loop into a `CTargeter` method makes it too large to inline.
  - Expected `.rodata` split: `0x80276FF4..0x80277028`.
