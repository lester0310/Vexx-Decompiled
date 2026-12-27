# The last pieces of data that belonged to no file (2026-12-26)

Asked for by the project owner. Before: 61 small pieces, the texts of the runtime library, the memory next to the video player, and a block of unknown purpose. After, with `ShimmerEffectPS2` of the other session: 738,880 of 739,456 bytes are in the source (99.9%), by the count that
leaves out the fonts and Nintendo's sound tables. `main.dol` is identical.

## What the pieces are

- **Used data (few).** The flag that ends the main loop (`g_isQuitting` in `Game.cpp`, 0x802A4A10); seven constants of `sdk_mtx`; the 0.5 of `GXSetViewportJitter`; the first word of the small static object in `JinxedLevel`, `JinxedCamera` and `PlayerParms`.
- **Leftovers of removed functions.** The original linker removed unused functions, but not their data. In the SDK: names of devices ("Modem", "Ether"), states of a controller port, constants of the graphics and matrix functions. In the runtime: SN's
  warnings for missing operators new and delete. Each has a comment that nothing reads it.
- **Unused variables.** `// INFERRED: nothing reads it; retail leaves room for it here`, the form that the SDK files had already. Names, types and the file that they belong to are guesses; a port can drop them.
- **Padding.** Where the next file starts at a multiple of 8, 16 or 32, the range of the file before it includes the gap. Those bytes come from the linker, not from the source (about 200 bytes).

"Nothing reads it" was tested over all of retail's code: address pairs inside one function, `r2` and `r13`, and pointers in the data.

## Levers

- GCC 2.95 puts `int x = 0;` into `.data`, and `int x;` into `.bss`. Eight zero bytes between two files are such a variable.
- The name of a file's initializer (`_GLOBAL_.I.<name>`) comes from its first public variable. A variable added in front must be `static`.
- CodeWarrior puts `extern const float` into `.sdata`. `__declspec(section ".sdata2")` (`SDK_CONSTANT` in `sdk_leftover_data.hpp`) puts it where the constants of the compiler are. `char x[] = "..."` goes to `.data`, `char x[5] = "..."` to `.sdata`.
- CodeWarrior writes its own copy of a constant whose value it knows. A constant that a file reads by its address must be defined in another file (`lbl_803209F8`), or behind its use (`sdk_mtx`).
- `analysis-notes/runs/joins-tools/pieces/shift.py` (git-ignored) shows where a data section begins to shift against retail.

## Left

| Address | Bytes | Why |
|---|---|---|
| 0x80256F40 | 448 | the lists of constructors and destructors; the linker makes them |
| 0x8028B1A0 | 64 | "Waiting for SN Debugger..." and the empty list that `exit` reads. They stand in front of all other data, next to the start code of SN, which stays original |
| 0x80257100 | 8 | zeros at the start of `.rodata` |
| 0x8028B4D8, 0x8029B4E0 | 8 + 32 | in front of and inside the debug font (padding, and probably its two colours); they stay out with it |
| 0x8029CC50 | 16 | padding in front of Nintendo's sound tables |
