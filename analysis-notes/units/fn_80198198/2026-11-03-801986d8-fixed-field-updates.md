# `fn_80198198`, `fn_80198EDC`, and `fn_801986D8` field updates

The retail listings in `build/GJXP51/asm/game/` show these direct object updates:

- `fn_80198198` writes zero to the word at `this + 0x26C`.
- `fn_80198EDC` writes zero to the word at `this + 0xFBC`.
- `fn_801986D8` loads the float at `this + 0x4C`, adds `lbl_8027CF68`, and stores the result at `this + 0x884`.

The source stubs now express these stores and arithmetic. All three objects remain `NonMatching`; no byte comparison or dashboard update was performed.
