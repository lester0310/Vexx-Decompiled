# `fn_8019EDB4` entry value predicate

The retail listing in `build/GJXP51/asm/game/fn_8019edb4.s` reads a pointer from the second argument at offset `0x144`, returns false when that pointer is null, then compares its first word with `0x66`. The `xori` plus `subfic`/`adde` sequence materializes an equality result of `1` only when the word equals `0x66`. Its only observed caller, at `0x8019DB24`, passes the current entry in `r4` and tests the result in `r3` as a boolean.

The source now implements this null-safe equality predicate. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
