# bosses_yabu_final_encounter

## Attempts

- 2026-12-24: all 184 functions have a body (154 were exact before). The unit is built with `-mps-float`: each function that saves a float register has a frame 8 bytes larger than without it.
  Close, not exact: the list walks (`StartSpawnApproachTimers`, `fn_801BDF34`, `fn_801BEDA8`; only two `crclr` before `begin` and `end`), `fn_801BE168`, `fn_801BEB98`, `fn_801BFD4C` and `fn_801BFE6C`
  (scheduling, 2 to 10 instructions), `fn_801BEA80` (33; the twin `fn_801BDBAC` is exact, here retail copies the position field by field).
- 2026-12-24 (second pass): 178 to 182 of 184 with retail's instructions; 0 of 44 constants differ.
  - `fn_801BE014`: `const float spread = 0.5f` before the store of `field1544`. `fn_801BFD4C`, `fn_801BFE6C`: inline methods `Swing::Random` and `Restart`. `fn_801BEB98`: inline `AnglesOf` that returns a reference.
  - Open `fn_801BE168` (2): the byte store at 943 comes before the store at 1428 in ours. About 16 orders of the four stores. Idea: real constructors of the class and its members.
  - Open `fn_801BEA80` (15): order of the copied words and of the load of the constant 3. `PlaceOf(self)` (returns the vector by value) gave 33 to 15. Tried reference, by-value helpers, field copies, a `Lift` helper, four forms of the time test.
- 2026-12-24 (match/sounds2): **184 of 184**, 0 of 47 constants differ, 0 wrong calls. `fn_801BE168`: the byte at 943 is set through an inline function with an `int` parameter. `fn_801BEA80`: the whole body is an inline function
  (`SinkAway`, INFERRED name); its constants are then loaded after the stores before them.
- 2026-12-24 (match/linkup): **complete**, 184/184, .rodata 0x80282D2C-0x80282DD4, main.dol SHA-1 OK. Two pairs of constants were in the wrong order: `fn_801BDE3C` names its limit first (`const float limit = 1.25f`), `fn_801BF99C` is `== 7 ? 3.5f : 5.5f` (an `if` with two returns gives the other branch or the other order).
