# `fn_80167510` candidate selection reconstruction

- Retail range: `0x80167510`–`0x80167614` (`0x104` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, function body at lines 15859–15930; confirmed against bytes extracted from `build/GJXP51/main.dol` at file offset `0x164510` and disassembled with `build/binutils/powerpc-eabi-objdump`.
- Caller: `fn_80166940` at `0x80166BC8` passes state at `r3`, reference actor at `r4`, current record at `r5`, and a stack candidate record at `r6`.
- Candidate record is six words (24 bytes): actor pointer at `+0x00`, angle value at `+0x04`, score/distance at `+0x08`, followed by three position words at `+0x0C`, `+0x10`, and `+0x14`.
- `fn_800D574C(referenceActor, candidateActor)` computes the actor-relative angular difference. Retail takes its absolute value and compares it with the float at `lbl_80277074`, whose DOL value is `0.6981316804885864` (40 degrees). `lbl_80277070` is `0.0`.
- For candidates in that angular window, retail searches the actor pointer array referenced by `state+0x18`. The array starts at list-object offset `+0x0C`; its count is at `+0x34`.
- If the candidate actor is already listed, retail copies the six-word candidate record into `state` only when its `+0x08` score is lower than `state+0x08`, then returns zero. If it is not listed, it returns one only when its score is lower than `currentRecord+0x08`. All other paths return zero.
- Source now expresses this behavior using plain C++ and raw offsets; it remains `NonMatching`. The handwritten scan and memory accesses have not been compiled with ProDG or byte-compared, so this is semantic recovery only.
