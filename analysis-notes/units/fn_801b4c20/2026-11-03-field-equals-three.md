# `fn_801B4C20` field predicate

- Retail range: `0x801B4C20`–`0x801B4C34` (`0x14` bytes).
- The routine loads the word at object offset `0x5D0`, XORs it with `3`, and converts the zero result into an integer boolean. This is equivalent to returning whether the field equals `3`.
- Source returns that comparison result. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
