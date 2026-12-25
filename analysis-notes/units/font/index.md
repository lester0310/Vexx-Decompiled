---
unit: font
status: near-match
score: 19/20
updated: 2026-12-24
---

# font

`CFont` (0x800B17F8-0x800B2C2C): Print calls store the text and an entry each, `Render` draws the entries of a level. Method names and argument types come from the PS2 release; field names are guesses.
Compiled with `-mps-float`. Types stand before `#pragma implementation`, or their inline functions are emitted too.

## Open

- `fn_800B1CA0` (`ActualPrint`): 293 of 294 instructions. Retail computes `x + width` into f13, copies it to f12 (`fmr`) and compares f13; ours computes it straight into f12.
- The constants (0x80266E78-0x80266FC8) include leftovers of functions that the original linker removed: "Blocking on an async load for CRC=%x." and "OS HALTED in DebugHalt()". The unit does not own the range yet.
  `verify_unit.py` therefore gives 9/20 (relocations to constants), although 19 functions have retail's instructions. Two leftover doubles (0x80266F58, 0x80266F60) stand between constants
  of functions that the compiler emits at the end of the file, so `extern const` definitions cannot reproduce them.
  Its view object (0x80309C20, 440 bytes of `.bss`) and method table (0x802AAA88) are also outside.

## Attempts

- 2026-12-24: 19/20 from nothing.
  - `ActualPrint`: the assignment `(nextX = x + width) < left` inside the condition fixed 58 instructions (register count and frame). Vertices are written field by field, not through a `Set` method.
  - `PrintString` with parameters: `all.flags |= noView ? parameters.flags & kView : 0`; the form with `if` places the store too early.
  - `PrintString` in a view needs a constructor that takes the color by value, the other two one that takes a reference. That there were two constructors is a guess.
  - Tried for the `fmr` without effect: a second variable for the sum, comma forms, casts to `float`; an inline helper, `double` and separate `if`s are worse (37 to 98).
- 2026-12-24 (match/leftovers): `fn_800B1CA0` still 293/294 (3 differ). New best idea: the source is most likely `if (x > right || x + width < left || ...) hidden = 1; float nextX = x + width;`. The compiler shares the sum
  itself, which gives retail's `fmr f12,f13` and `fcmpu f13` and 294 instructions, but then 62 others differ for ONE reason: the second loop pass counts 131 instructions in the letter loop and moves two addresses
  out (`uv`/`colors` + constant); retail moved three, which needs 130 or fewer (see `-dL`, "Loop from"). So this form needs one RTL instruction less in the loop body. `from[i]` in place of `*from` gives 130 but another
  loop (63). About 300 pairs of small changes tried (order of statements, `hidden` as bool or inverted, references to the tables, loop forms, `quads++` first).
- 2026-12-24 (PS2-first pass): `fn_800B1CA0` still 3 of 294. PS2 has no `nextX`: it tests `x + width`, computes it again in the drawing block and ends with `x += width`; the letter is an `unsigned char`. 13 of 36 combinations were
  measured before the search was stopped: 62 to 64, not used. Not measured: `x + width` written out at each vertex. Next idea: that form, with one RTL instruction less in the letter loop (see the attempt above).
