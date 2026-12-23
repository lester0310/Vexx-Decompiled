# 0x8008CBE8 - 0x80095578: end of CEmit, CLoadParticle, CPartDef

Built with `-mps-float`. Nothing is split, `configure.py` is unchanged and no DOL build was made with these sources.
Measured with `tools/diff/range_check.py` after the last edit. CONST means equal except for the constant references.

| Source in `src/game/` | Range | EXACT | CONST | FAIL |
|---|---|---|---|---|
| `emit_shape_tri.cpp` | 0x8008CBE8 - 0x8008E0C0 (CEmit shapes, `CEmit::CEmit`) | 22 | 3 | 2 |
| `load_particle.cpp` | 0x8008E0C0 - 0x800946F4 (CLoadParticle) | 11 | 7 | 1 |
| `part_def.cpp` | 0x800946F4 - 0x80095578 (CPartDef) | 13 | 2 | 1 |

`load_particle_types.hpp` holds `CPartDef` (632 bytes), `Flags`, `Color`, `Matrix4`, `CStringHash` and the string class for the last two.
Members called `wordN`, `floatN` or `bytesN` have no known meaning. Other field names come from the warning texts of LoadPartDefData.

## Open functions

| Function | Score | Difference | Next idea |
|---|---|---|---|
| `fn_8008FCF4` LoadPartDefData | 2707/3158, size equal (12632) | Only r16-r19 of the four color numbers are permuted (30 instructions) | See below |
| `fn_800946F4` CPartDef ctor | 1136/1128 bytes | Our cse keeps the addresses of the members at 468 and 472 in registers, so the frame is 112 and not 104 | cse follows 10 string assignments in one path, retail only 8: find what ends the path earlier |
| `fn_8008CBE8` ShapeSphereEdge | 2108/2112 bytes | Retail has one more `mr r31,r26` (copy of the number of points) and 8 more bytes of locals | A second variable did not give it |
| `__ct__5CEmitFv` | 35/37 | `mr r3,r27` and `li r4,0` swapped around `stw r29,500` | Many statement orders tried |

`fn_8008FCF4`: the allocator gives the four address registers by `refs / live length`. Each has 8 uses; ours live 3832, 3810, 3788 and 3766 instructions
(`-dl`). Retail's order needs the second (green) at 3809 or less and the first (red) still at 3810 or more, so the original has 1 to 22 fewer RTL instructions between the first color
and color4, and they leave no trace in the code. Writing the absolute value of the kill time as an `if`/`else` with two stores gives the right registers, but is 4 bytes shorter.
About 60 forms were tried (vector, color and string setters, `Abs`, position, link loop, flag wrappers).

## File boundaries

- `.rodata` 0x80263328 - 0x802633B8 belongs to CEmit's file, 0x802633B8 - 0x80264D30 to CLoadParticle's, 0x80264D30 - 0x802650A8 to CPartDef's. Each starts with, or contains, the strings of the
  headers `x_debug.hpp` and "Blocking on an async load", which our sources do not make.
- `load_particle.cpp`: our 6344 bytes equal the retail image at 0x8026342C - 0x80264CF4. Missing: the header strings before them (0x74 bytes), and `" - Some (probably new fields) are missing, using
  defaults\n"` at 0x80264CF4, which no code refers to. It follows the string of LoadMesh, so it comes from a removed print in a later function; probably the text version of LoadPartDef, about `word220`,
  which LoadPartDefData clears.
- `part_def.cpp`: equal except for the header strings at 0x80264D30 and 0x80265074.
- `emit_shape_tri.cpp`: equal, except "Blocking on an async load" and 8 bytes after it at 0x80263374.
- A split of `part_def` also needs `.data` 0x802A4B50 - 0x802A6260 (name tables and frame corners), which is `extern` now.
- `fn_80095578` (the global destructor function, `fn_800950C8(0, 0xFFFF)`) belongs to CPartDef's file, so that file ends after it and not at 0x80095578.
- The string `_simpleadd` of LoadEmitDefData is `lbl_8026F708`, in the file of CEmitDef (0x8012AFD0): a shared constant, not a literal.
- Relocations that dtk missed in `fn_8008ED88`: `lis r29,-32726` at 0x8008F788, 0x8008F8BC and 0x8008FAAC is the high half of `m_EmptyData__Q25x_std6string`.

## Levers

| Symptom | Lever | Effect |
|---|---|---|
| Retail makes the address of a returned struct again (`addi r3,r1,16`) | Inline wrapper around the out-of-line member (`find()` calls `treeFind()`) | FindTexSet 20 to 40/40 |
| Retail keeps that address in a register and uses it for `make_pair` | Take the key through an inline accessor: `findNearest(KeyOf(entry), exists)` | LoadMesh 656 to 660 bytes, CONST |
| Retail uses `lwz 5476(r1)`; ours `addi r9` and `lwz 4(r9)` for a copied vector | Inline setter with a `const Vector3&` parameter | LoadEmitDefData, LoadPartDefData |
| Retail reads `scale.y` again for each product and stores zeros that are overwritten | Bind the vectors to `const Vector3&` locals, from getters, before the matrix is built | LoadEmitDefData 489 to 593/987 |
| `addi r3,r1,N` before each flag call; ours `mr r3` | Inline `SetFlag()` around the out-of-line one | LoadEmitDefData |
| A temporary string uses the next stack slot, one time only | Inline setter with a `const char*` parameter that makes the string itself; its frame is a separate slot | LoadPartDefData 2560 to 2700 |
| A temporary's destructor uses a register for its address | Bind it to a `const x_std::string&` first | LoadEmitDefData 829 to 871 |
| `li r0,-1` for four byte stores of 255 | Pass -1 as an `int` to an inline function | LoadPartDefData |
| `li rN,0` before a call, used in the compare after it | Named variable with value 0 that is compared with the result (`missing` in LoadSwooshTextures) | 300 to 415/429 CONST |
| Reading three numbers with one shared failure | Write the reads in one condition, not in an inline function that returns a flag | LoadEffectData 2568 to 2500 bytes |
| Retail copies a tree node twice | Implicit copy constructors, and a named temporary before the placement `new` | LoadMesh, insert |

The original was probably built with inlining of small functions: small functions follow the static-initializer function in these classes. The flag is not used; the inline copies are written as inline helpers.
