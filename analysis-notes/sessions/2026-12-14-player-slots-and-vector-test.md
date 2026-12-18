# Player slots and vector test, December 14, 2026

## fn_8019d5dc · 134/134 · fdd07a2

Member arrays restore the indexed loads and stores. The spawn path uses a 752-byte trivial type and the same per-object allocator spelling fix as fn_8019ec60. The saved byte occupies the first slot of a padded 36-byte buffer. The initializer performs a single volatile write. Reading the buffer back would add an extra load.

Three nested single-pass loops around the conditional time update raise the compiler’s use count for dt. With zero or one level it used f29, with two it used f30, and with three it used the retail f31. The update still executes once when enabled. A separate null pointer local before the previous actor’s virtual call keeps zero in r24.

The last two differences were the operands of lbz and stb. Reusing the player count temporary after the count was stored moved the byte from r0 to r9. No pointer conversion was needed.

## fn_801b1a48 · 116/116 · ae48c18

A pointer to the local difference vector keeps its address in r31 across calls. Reordering the two squared lengths and the dot product restores the order of the floating-point operations. The volatile epsilon read places the load after the zero address setup. An empty single-pass loop keeps the two rejection paths separate.

## Verification

Each promotion passed relocation-aware verification and asmcheck with zero assembly instructions. Both linked DOLs matched retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The report and dashboard were regenerated after each promotion.
