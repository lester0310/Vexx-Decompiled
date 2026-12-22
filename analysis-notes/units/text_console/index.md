---
unit: game/text_console
symbol: text_console
status: matched
score: 4/4
updated: 2026-12-21
levers: []
---

# text_console

## Summary

Debug text screen with small and large text buffers and a scrolling area.

## Attempts

- 2026-12-21: Lever: compute the scroll buffer size into a local before the inline allocate call, which stops the (w + 1) * 8 being distributed. .rodata 0x80258930-0x80258934 is the empty string. Result: matched, 4/4.
