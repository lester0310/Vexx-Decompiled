# `fn_8019BFF8` and `fn_8019B648` global reset

Retail listing shows `fn_8019BFF8` calls `fn_8019B648(1, 0xFFFF)`. The helper compares its second argument with `0xFFFF`, checks the first argument for nonzero, and clears the first word at `lbl_8031E764` only when both conditions hold. `config/GJXP51/symbols.txt` identifies that BSS object as 8 bytes with 4-byte data. Recovered both bodies; both units remain `NonMatching`, with no compile or byte comparison performed.
