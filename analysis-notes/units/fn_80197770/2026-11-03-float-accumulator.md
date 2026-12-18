# `fn_80197770` float accumulator

- Retail range: `0x80197770`–`0x80197780` (`0x10` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801975E8_text.s`, instructions at `0x80197770`–`0x8019777C`.
- The function loads the float at `object + 0x844`, adds incoming `f1`, stores the sum back at `object + 0x844`, and returns. The caller is in the ledge-grab routine at `0x80169714`.
- Source now expresses the same single-precision field accumulation in C++ and remains `NonMatching`; compiled output has not been compared with ProDG.
