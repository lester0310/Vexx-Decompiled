# GooBeast

- **Source:** `src/game/GooBeast.cpp`. INFERRED: the file name, from the classes.
- **Range:** 0x801D35AC-0x801D4A14, 25 functions; `.rodata` 0x80284B28-0x80284D28
- **Status:** Matching, 25/25

## Attempts

- 2026-12-25: joined from `enemies_goobeast_head` (its last function), `enemies_goobeast_attacked`, `enemies_goobeast_update`, `enemies_goobeast_create` and `enemies_minigoobeast` on the shared class of `creature_species.hpp`. No exception.
  - One file for `CBaseGooBeast`, `CGooBeast` and `CMiniGooBeast`. The list had it as `MiniGooBeast.cpp`, without the first two large functions.
  - Corrected name: 0x801D454C is `CGooBeast::Update` (INFERRED, slot 2 of its method table). `CBaseGooBeast::Update` is 0x801D42D4.
  - `aligned(8)` on the first pointer, as in `Whisper`: retail aligns `.data` to 8.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method tables, the destructors and the inline functions; the spare copies of the constructors go to `.stripped`. `ModeTable` and `ModeHierarchy` of `CBaseGooBeast` are ordinary functions: they stand directly behind the ordinary ones in retail, and without one of those the compiler puts the class into shared sections. All functions, `.text` and `.rodata` exact; the tables are compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.
