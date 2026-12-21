---
unit: game/fn_8019ef88
symbol: fn_8019EF88
status: matched
score: 131/131
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, constant-pool-order]
---

# fn_8019EF88

## Attempts

- 2026-12-21: matched 131/131. Actor constructor.
  - The four `FindHistoryItem` + sound calls are an inline helper called with ids 30..33,
    not a loop.
  - The value temporaries for the three fill calls are literal arguments bound to
    `const T&`, which gives the hoisted `addi r23..r25,r1,N`.
  - Store order follows from initialising the 0.0 members first; `m_3A4` and `m_3AC`
    come before `m_3A8`.
  - `-mps-float`, literals, own `.rodata` `0x8027D9D4..0x8027D9E8`.

## Blockers

- None (resolved 2026-12-21).
