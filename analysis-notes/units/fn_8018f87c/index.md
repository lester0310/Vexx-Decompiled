# fn_8018f87c

- status: function matched, unit open
- score: 1/1 (`fn_8018F87C`, 3,653 instructions; 652 references and 1,796 bytes of constants agree with retail)

The function is `__static_initialization_and_destruction_0` of the player's source file. The compiler makes it for the table `lbl_8031D470`: 194 entries with
what the player does in each mode (mode, speed, two values, a list). Other units search this table by mode.

## Attempts

- 2026-12-24: exact, no exception. The table was read from the retail code with a small interpreter. What it needed:
  - The speed `lbl_802A7A40` is a plain `extern float`. As `const` the entries are built in place and not in a temporary.
  - Destructor of `lbl_8031D148` declared without an assembler name; with one, the compiler leaves out the call.
  - `-mps-float`: 24 more bytes of stack (three saved float registers).
  - Entry 62 has the speed `WalkSpeed * 0.0f`.
- Five references that dtk did not find are in `add_relocations` of `config.yml`. The addresses come from our object, and the image is unchanged.

## Why the unit is open

The object also holds the two small start-up functions (`_GLOBAL_.I` and `.D`) and the `.ctors`/`.dtors` entries. In retail they stand at 0x8019961C and
0x80199648, after all functions of the original file, and are the units `fn_8019961c` and `fn_80199648`. To link this unit, all units between
0x8018F87C and 0x80199674 must become one, or the two functions must be moved.

- 2026-12-24, second look: a normal function `fn_8018F87C(int, int)` that fills an `extern` table does not match (retail 3,653 instructions; ours 4,455 to 5,438).
  Tested: `*entry++ = info`, `*entry = info`, placement `new` from a local and from a compound literal, and an inline setter with a reference. Each adds a second copy on
  the stack. So the table must stay a static initializer, and the object always has its own `_GLOBAL_.I`, `_GLOBAL_.D`, `.ctors` and `.dtors`.

## Plan for a joined file (2026-12-24, measured, no source change)

**The original file is larger than 0x8018F87C-0x80199674.** That range (312 units, 324 functions) is only its tail:

- The compiler writes the static initializer after all functions, except with `-finline-functions`: then functions small enough to inline are held back and written after it, and `_GLOBAL_.I`
  and `_GLOBAL_.D` come last. This is the pattern of `GC_Engine`. Tested with a small file: with the flag the order is initializer, small functions, `.I`, `.D`; without it, small functions come first.
- Retail fits: all 321 functions between the initializer and `_GLOBAL_.I` have at most 248 bytes. Of the 187 functions from 0x80170000 to 0x8018F87C, only 15 have 200 bytes or less.
- The names agree (suggestions of the PS2 matcher, high confidence): `CPlayerObject` methods on both sides, 71 before the initializer (0x801710F0 `MoveActiveHandPoleClimbing` to 0x8018F658
  `SetupPlayerShadowLightPosition`) and most of 60 after it. The PS2 order rises again from the start after the initializer.
- So the file is the player object, from 0x801710F0 or a little earlier to 0x80199674. The exact start is not determined.

Flags: 301 units use the default, 11 (this unit included) add `-mps-float`. Compiled all with and without it: 20 objects change. Those are the 11, and 9 that save a float register and match without the flag
(`fn_801956ec`, `80195978`, `80196b8c`, `80196f8c`, `801975e8`, `801976a0`, `80197cd8`, `801990a8`, `801991e4`). A joined file needs `-mps-float`, so these 9 must be matched again. (`fn_8019531c` did not compile in this
test without the flag, so it was not compared.)

`.rodata`: the order fits one file. The other units use 144 different constants, nearly all in 0x8027CD38-0x8027CFB4, and they rise with the code address. There are 6 steps back: five of 4 or 8 bytes (order inside one
function) and one to 0x8027B5E0 (`fn_8019787c`), a constant of an earlier place in the file. Only one of these units owns `.rodata` (`fn_80194550`'s neighbour at 0x8027CDA4, 12 bytes); 144 sources use `extern const`.

What a script that joins them must solve:

1. Types: 6,068 lines, nearly no shared header. 19 struct names, 9 of them defined in more than one file (`Vec3` in 27, `CPlayerObject` in 12, `Vector3` in 10). One class layout must replace them, and each function must be compiled again.
2. Conflicting `extern "C"` declarations of the same function (parameter and return types).
3. Constants: `extern const` back to literals, in the retail order. This can change code (`lis` and `lfs` order).
4. `-finline-functions` for the file, which needs the project owner's approval. The compiler then inlines every small function into its callers in the same file; where retail has a call, find out why.
   Without the flag, the small functions cannot come after the initializer, so a join of the tail alone does not work.
5. The large functions before the initializer must be in the same file, so all of them must be exact first.

Conclusion: do this last, by hand and in parts, after the units before 0x8018F87C are exact.
