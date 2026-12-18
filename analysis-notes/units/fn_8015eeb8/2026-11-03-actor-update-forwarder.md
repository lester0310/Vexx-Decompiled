# `fn_8015EEB8` actor update forwarder

- Retail range: `0x8015EEB8`–`0x8015EED8` (`0x20` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, function body at `0x8015EEB8`.
- The function saves LR, calls `Update__6CActorFf` with its incoming `r3` actor pointer and `f1` delta unchanged, restores LR, and returns. The recovered symbol is at `0x800BD9C8` with signature suffix `Ff`.
- Source now declares the target with C linkage and forwards both incoming arguments. It remains `NonMatching`; compiled instruction equivalence has not been checked.
