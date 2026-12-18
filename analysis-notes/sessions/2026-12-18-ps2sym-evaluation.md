# ps2sym.py evaluation for Vexx: not usable yet

## Summary

`tools/ref/re4/tools/ps2sym.py` (re4, adonis-singh) aligns GameCube struct fields with the PS2 debug build's struct
layouts. It cannot run on Vexx. The Vexx PS2 ELF has no type information, and the script is wired to re4's own inputs.
We don't adopt it, and the idea waits for a Vexx-specific source of struct layouts.

## What the script needs

- `orig/ps2/ps2_types.h`: a struct dump (`stdump`) from the PS2 debug build, with every field, offset and type.
- `orig/ps2/ps2_functions.h`: PS2 prototypes, for parameter types.
- `config/G4BE08/sym_map.tsv` and the GC headers in `include/`, the re4 layout.

## What Vexx has

- `tools/ref/vexx_ps2/XXXX_123.45_PS2`: 10 ELF sections (`.symtab`, `.strtab`, `main`, `heap`,
  `.mwcats`, `.comment`, `.reginfo`). No `.debug_info`, no `.stab`. It gives names and addresses, not struct layouts.
- Our GC side has 69 `struct`/`class` definitions across `src/game/*.hpp`.

## Verdict

- Not runnable: the required `ps2_types.h` can't be produced from the Vexx ELF.
- Not portable: paths and the sym-map format are re4-specific, so it would need rewriting, not just configuring.
- The idea still has value. It matches fields by sequence, type and existing names, not by raw offset. A Vexx version
  would need a layout source first.

## Options if we want struct names later

1. Derive field offsets from the PS2 code's loads and stores. This is new work, and a guess per access until checked.
2. Look for engine struct layouts in other reference projects.
3. Treat the PS2 build as black-box: match functions with the existing matcher, then read each named function's field
   accesses to propose struct fields, marked as low confidence.

Option 3 fits the current tools best.

## Sources

- `tools/ref/re4/tools/ps2sym.py` (header docstring, `PS2_TYPES`, `PS2_FUNCS`)
- `tools/ref/vexx_ps2/XXXX_123.45_PS2` (section table, read with a short script)
