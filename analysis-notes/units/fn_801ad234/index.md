---
unit: game/fn_801ad234
symbol: fn_801AD234
status: matched
score: 207/207
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, live-zero-variable]
---

# fn_801AD234

## Attempts

- 2026-12-21: matched 207/207. PS2 name (high): `CMiniGameCameraBehavior::UpdateVelocity`.
  - Retail loads a 0.0 into `f28` before the last `if` and reuses it inside `SetLength`.
    Only a variable that is 0.0 there and is assigned again later gives this, so the
    source has a `blend` variable that nothing reads. The real variable is unknown.
  - `fn_801AD12C` takes only the actor (no velocity argument).
  - `SetVelocity` contains the lazy `AddPhysics` itself.
  - `-mps-float`, literals, own `.rodata` `0x802810BC..0x802810D8`.

## Blockers

- None (resolved 2026-12-21).
