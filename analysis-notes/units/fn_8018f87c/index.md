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
