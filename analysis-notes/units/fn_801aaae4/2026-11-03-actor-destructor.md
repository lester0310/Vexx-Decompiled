# `fn_801AAAE4` actor destructor

- Retail range: `0x801AAAE4`–`0x801AAB2C` (`0x48` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AAAE4`.
- The routine restores the actor vtable pointer at offset `0x260`, runs the same mode-one helper used by the constructor, then forwards the object and destructor flags to `fn_80208A4C`.
- Source remains `NonMatching`; ProDG compilation and byte comparison have not been performed.
