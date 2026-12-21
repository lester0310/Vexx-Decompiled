---
unit: game/fn_80162088
symbol: fn_80162088
status: matched
score: 196/196
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, bool-accessor, ternary-single-init]
---

# fn_80162088

## Attempts

- 2026-12-21: matched 196/196. PS2 name (high): `CVexxCountdownLinkEvent::Apply`.
  - The signature was wrong: the third actor (`r6`) is the one used, and `actor+88` is
    passed to the timer calls. The first call narrates "Countdown" unconditionally.
  - `empty() ? 0 : c_str()` gives `mr r3,r9 / bne / li r3,0`; the `length() ? s : 0`
    form reloads or shares the register.
  - `seconds = m_seconds == 0 ? timer->m_duration : m_seconds` as one initialiser gives
    `fmr f31,f0`; the `if` form does not.
  - `timer->m_running > 0.0f` through a bool accessor (`mfcr`, gt bit), not `!= 0`.
  - `-mps-float`, literals, own `.rodata` `0x8027668C..0x8027673C`.

## Blockers

- None (resolved 2026-12-21).
