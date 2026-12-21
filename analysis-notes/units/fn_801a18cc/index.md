---
unit: game/fn_801a18cc
symbol: fn_801A18CC
status: matched
score: 509/509
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, struct-local-alias, inline-method-schedule]
---

# fn_801A18CC

## Attempts

- 2026-12-21: matched 509/509. PS2 name (high): `CVexxTextMessage::Update`.
  - The event code sent to every actor is a one-field struct, not an `int`: that keeps the
    code store ahead of the `m_level` load.
  - Resuming after a wait character is an inline method; the same three statements in
    place schedule differently in every order tried.
  - Locals `step`, `t` and `shown` give the retail load order in three places.
  - Actor iteration uses a `CConstDeepIterator` with a bool `IsValid()`.
  - `-mps-float`, literals, own `.rodata` `0x8027DEA0..0x8027DEC0`.

## Blockers

- None (resolved 2026-12-21).
