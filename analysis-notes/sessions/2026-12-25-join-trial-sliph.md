# Trial: `Sliph` is one source file again (2026-12-25)

Step 2 of the [source file plan](2026-12-25-source-file-names.md). Four units (`enemies_hider_update`, `enemies_hider_attack`, `enemies_hider_modes`, `enemies_csliph_modes`) are now `src/game/Sliph.cpp`.

## Result

- `main.dol` has the retail SHA-1. `verify_unit.py game/Sliph --all`: 93 of 93. `fn_801E0944` in `enemies_blower_push`: 49/49. No function in the report changed.
- About 9 minutes from the start to a complete, correct build, for 93 functions. No exception was needed.
- The order of the constants is right without help. The compiler writes them in the order of the source, and that order is the retail order.
- The file owns its whole constant range now, 0x80285CF8-0x802860F8, without a gap. 820 bytes of data are new in the source: the **mode table** of the enemy (12 modes with their enter, advance and exit
  functions), its mode hierarchy, its property table and the header strings. This is the first `CActorModeInfo` table in the sources.

## What the trial showed about the original

- **The border was wrong by one function.** The static initializer (`fn_801E0918`) is the last function of a file, so `Sliph` ends at 0x801E0944. `fn_801E0944` belongs to `Snuffle` and moved to `enemies_blower_push`.
- **The five floats at 0x80286084 are the constructor's.** The PS2 build has `__ct__6CSliphFPCcPCcPCc`. The original linker removed the separate copy but kept its constants.
- **Retail's function order looks like the work of `-finline-functions`.** A scratch copy (not in the repository) had the functions in the order of the PS2 build, a normal constructor and a normal static object, and
  nothing placed by hand. With `-finline-functions` added, the compiler wrote all 93 functions with the retail code in the retail order, and also the constructor that the linker removed. So the flag was probably used for
  more than `GC_Engine`. This is evidence from one file, not a decision: `AGENTS.md` allows the flag for `GC_Engine` only, and `Sliph.cpp` does not use it. The test on more files is in
  [`2026-12-25-inline-functions-flag.md`](2026-12-25-inline-functions-flag.md): probably yes for most of the game, but we do not need it.

## Method for the next join

1. Take the constants, `.data` and `.bss` between the first and the last piece from the retail image. A gap is a header string, a table, or a constant of a removed function.
2. Find the static initializer. It is the end of the file.
3. Give all pieces the same shared class header. This was most of the work: three pieces used the older structs of `enemies_stalkers.hpp`, the fourth used `creature_species.hpp`.
4. Compile the joined file alone with the unit's flags and compare it by function with the retail objects of the pieces, before you change `splits.txt`.
5. Change `splits.txt`, `configure.py` and `symbols.txt` (sizes of the strings and tables), run `python3 configure.py`, then `pair_methods.py <unit>`. It does not pair function statics (`NAME.453`): add these to `sym_fixups.json` by hand, and it keeps them.
6. Build and run the gates.

Traps: a group of fields used through a reference (`m_neck`) must stay a struct, or the registers change. If the link stops without a message (code 99), a symbol is not defined: compare the undefined symbols with `nm`.

## Is it worth it for the others?

A file whose pieces already share a class header is quick. A file with older private structs needs the rewrite first, which a port wants anyway. The large ones (`PlayerObject`, 555 units) are a different kind of work, and this trial says nothing about their time.
