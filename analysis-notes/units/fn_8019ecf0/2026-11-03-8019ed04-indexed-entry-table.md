# `fn_8019ECF0` and `fn_8019ED04` indexed entry table

The retail listings in `build/GJXP51/asm/game/` show both functions loading an index from `r4 + 0x5BC` and a table pointer from `r3 + 0x2B4`.

- `fn_8019ECF0` scales the index by four, loads `table[index]`, and returns that word in `r3`. At call site `0x8019D870`, the result is passed as a `%s` formatting argument, supporting a pointer-valued table.
- `fn_8019ED04` loads `table[index]`, adds the third argument from `r5`, and stores the updated word back to the same slot. Call site `0x8019CC68` passes `1` as that amount.

The two stubs now implement the indexed read and indexed addition in C++. Both objects remain `NonMatching`; no compiler comparison or dashboard update was performed.
