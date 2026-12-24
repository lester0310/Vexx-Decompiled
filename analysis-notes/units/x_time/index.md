---
unit: x_time
status: matched
score: 4/4
updated: 2026-12-24
---

# x_time

Timer: ticks per second and `x_GetTime`. 0x8013AC50-0x8013AD14.

## Attempts

- 2026-12-24: 4/4, promoted. The bus clock is read through a struct at 0x80000000 (`lwz r0,248(r11)`); a plain address gives another form.
