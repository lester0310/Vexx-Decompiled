# `fn_8015FB5C` word-equality predicate

- Retail range: `0x8015FB5C`–`0x8015FB74` (`0x18` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_8015F238_text.s`, instructions at `0x8015FB5C`–`0x8015FB70`.
- Retail loads the first word from `r6`, loads a word from `r3 + 0x14`, XORs the values, and converts zero/nonzero to a 1/0 result in `r3`. Arguments in `r4` and `r5` are unused.
- The function is referenced as a virtual entry in the data table at `0x802B3A78`; the source keeps the four-argument predicate ABI and compares the two observed words.
- Source remains `NonMatching`; this source reconstruction has not been compiled with ProDG or byte-compared.
