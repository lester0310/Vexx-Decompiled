# Actor list traversal, 2026-12-16

Both units passed verify_unit --all, a linked retail DOL SHA-1 check and asmcheck with zero assembly instructions.

- `fn_80161c30` (5fcc58e, 80/80) tests flag 1, rejects flag 0x100 and requires all bits of 0x31 in the second word to be clear. A local for the first mask and an explicit false arm keep the two branches. The first loop shares one pointer between the indexed load and the size check. The second evaluates the list address separately for the inline accessor and size check.
- `player_swim_boost` (793feea, 124/124) uses the second traversal form. Comparing the unsigned index with the initial pointer difference preserved r27 for the index. Comparing the difference with zero instead moved the index to r24. Copying the position as three words avoided an extra saved pointer.
