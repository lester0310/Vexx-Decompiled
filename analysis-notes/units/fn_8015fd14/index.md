---
unit: game/fn_8015fd14
symbol: fn_8015FD14
status: matched
score: 195/195
updated: 2026-12-21
levers: [mps-float, own-rodata-literals, per-tu-string-padding, bool-callee, typed-cast-template]
---

# fn_8015FD14

## Attempts

- 2026-12-21: **MATCHED 195/195**, DOL SHA-1 OK, 0 asm. Rewritten (was 696/780 bytes):
  1. `-mps-float`: the 48-byte frame has 8 extra bytes for the one saved FPR.
  2. `CLinkConditional::IsTrue` returns `bool`. Declared `int`, it adds an `li 1 / li 0` conversion.
  3. The `ActorCast<&type>` template from `fn_80160b68` gives both dynamic-cast blocks.
  4. The comparison switch assigns `result` in each case instead of returning.
  5. In the zone case, `value = 0.0f` comes before the `LogWarning` call.
  6. `.rodata` 0x80275DD0-0x80275E08: bias double, `0.0f`, the per-TU "Blocking on an async load"
     string, and `lbl_80275E04` (exported for `fn_80160020`). A split ending at 0x80275DDC links
     4 bytes too long, because the double makes the section size a multiple of 8.
     `symbols.txt`: `lbl_80275DD8` and `lbl_80275E04` were sized over the strings that follow them.

## Blockers

- None (resolved 2026-12-21).
