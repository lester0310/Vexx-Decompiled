---
unit: font
status: exact, not promoted (coordinator runs the full gates)
score: 20/20
updated: 2026-12-24
---

# font

`CFont` (0x800B17F8-0x800B2C2C): Print calls store the text and an entry each, `Render` draws the entries of a level. Method names and argument types come from the PS2 release; field names are guesses.
Compiled with `-mps-float`. Types stand before `#pragma implementation`, or their inline functions are emitted too.

## Open

- None. `fn_800B1CA0` (`ActualPrint`) is exact since the Fable pass of 2026-12-24.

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
- 2026-12-24 (constants): the unit owns `.rodata` 0x80266E70-0x80266F58 and `.bss` 0x80309C20-0x80309DD8 in `splits.txt`; every word equals retail and `verify_unit.py` gives 19/20.
  Constants that nothing reads are named constants. The last three (0x80266F68, 0x80266F6C, 0x80266F78) come after two doubles that the compiler cannot place, so they are read by their labels.
  The method table is no longer written: `#pragma interface` stands before the class. Only `fn_800B1CA0` (ActualPrint, one `fmr`) blocks `Object(Matching, ...)`.
- 2026-12-24 (PS2-first pass): `fn_800B1CA0` still 3 of 294. PS2 has no `nextX`: it tests `x + width`, computes it again in the drawing block and ends with `x += width`; the letter is an `unsigned char`. 13 of 36 combinations were
  measured before the search was stopped: 62 to 64, not used. Not measured: `x + width` written out at each vertex. Next idea: that form, with one RTL instruction less in the letter loop (see the attempt above).
- 2026-12-24 (Fable pass): 19/20 to 20/20, `fn_800B1CA0` 3 of 294 to 0 (`verify_unit.py` 20/20, lint 0). Two changes, both as the PS2 build shows them: the clip test is plain
  (`if (x > right || x + width < left || ...) hidden = 1; float nextX = x + width;`), and the vertex index is its own counter (`int vertex = 0;` beside `quads`, `vertex += 6;` before
  `quads++`; PS2 has `addiu s0,s0,6` and `addiu s1,s1,1`). Cause of the old 62: `int vertex = quads * 6` leaves the increments of six reduced givs (`vertex + k`) of the first loop pass
  in the loop, so the second pass counts 131 instructions and moves two addresses out (`threshold * life >= count`: 142, 136, 130). With the counter it is 130 or less and three move out.
  Measured before that, all 62 to 63 with the plain test: `letter` as `unsigned char`, `unsigned`, `short`; `from` as `const char*`; `from[i]`. Pointers to `positions` and `uv` gave 34,
  pointers to all three arrays 93. The counter with the old test (`(nextX = x + width) < left`) stays at 3.
- 2026-12-24 (Fable pass, linked): `Object(Matching, ...)`, 20 of 20, DOL SHA-1 OK, `verify_unit.py --all` 0 FAIL. The local `view` type is `long long[55]` (440 bytes, aligned to 8): retail puts `s_view` at 0x80309C20
  and leaves 4 bytes free after `debug_channels` (ends at 0x80309C1C). With `char[440]` the object was linked at 0x80309C1C and 11 addresses differed.
