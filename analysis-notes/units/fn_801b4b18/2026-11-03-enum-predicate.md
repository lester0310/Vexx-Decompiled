# `fn_801B4B18` integer predicate

- Retail range: `0x801B4B18`–`0x801B4B38` (`0x20` bytes).
- The function receives its object pointer in `r3` and the tested integer in `r4`. Its retail body returns true when the integer is `0x1D` or `0x1E`, or when it equals `0x17`. The first two cases are implemented by subtracting `0x1D` and checking whether the unsigned result is at most `1`.
- Source keeps the unused object argument in the signature and expresses the unsigned range check and equality. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
