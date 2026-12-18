# `fn_801B577C` field predicate

- Retail range: `0x801B577C`–`0x801B5790` (`0x14` bytes).
- The routine loads the word at object offset `0x5D0`, XORs it with `1`, and converts the zero result into an integer boolean. This is equivalent to returning whether the field equals `1`.
- Source returns that comparison result. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
