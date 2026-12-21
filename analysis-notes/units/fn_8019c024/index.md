---
unit: game/fn_8019c024
symbol: fn_8019C024
status: matched
score: 162/162
updated: 2026-12-21
levers: [mps-float, own-rodata-literal, inline-bool-accessors, if-else-iterator-loop]
---

# fn_8019C024

## Attempts

- 2026-12-21: **MATCHED 162/162**, DOL SHA-1 OK, 0 asm. Rewritten from the retail disassembly
  (was 588/648 bytes). What mattered:
  1. `-mps-float`: the 96-byte frame is 24 bytes larger than ours, with three saved FPRs.
  2. `0.0f` as a literal plus the split `.rodata 0x8027D650-0x8027D654`. An `extern const` is not
     reloaded inside the loop (159/162 instructions). `3.0f` (`lbl_8027D730`) stays extern.
  3. Inline `bool` accessors (`HasMore`, `IsDead`, `HasAI`) give the `li 1 / li 0 / cmpwi` shapes.
  4. The search loop is `while (it.HasMore()) { if (cmp != 0) ++it; else { ...; break; } }`. A `for`
     or `while` with `if (cmp == 0) break;` rotates the loop differently (161 instructions).
  5. The actor count is read once into a local before the main loop.

## Blockers

- None (resolved 2026-12-21).
