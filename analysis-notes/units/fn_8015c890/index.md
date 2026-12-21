---
unit: game/fn_8015c890
symbol: fn_8015C890
status: matched
score: 191/191
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, locals-not-reassigned-parameters]
---

# fn_8015C890

## Attempts

- 2026-12-21: matched 191/191. Draws a string right to left with a drop shadow, centred on the position. Twin of `fn_8015e98c`.
  - The scales are new locals (`sx`, `sy`), not the parameters reassigned; so are `startX` and `top`.
  - Text parameters are a class whose setters also set flag bits; `Color(r, g, b, a = 255)` stores `a` first.
  - The character is an `unsigned char` local, stored into the text buffer only when it is not a space.
  - `-mps-float`, literals, own `.rodata` `0x80275460..0x80275480`.

## Blockers

- None (resolved 2026-12-21).
