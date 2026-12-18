# Actor selection and horizontal distance, 2026-12-12

- `fn_80167510` (1b58289, 65/65). The retail code calls the actor-pointer specialization of x_std::find with a reference to a local key. The assembler needs the safe name findActor, which tools/sym_fixups.json maps to the retail template symbol. The candidate record occupies 24 bytes. The list pointer follows that record, and the ten actor slots span offsets 12 through 51 of the list.
- `fn_8017ac60` (3e549f2, 56/56). Copy the argument position, subtract the three components through a local pointer, then clear Y through the original vector. Positive comparisons preserve the retail behavior for unordered values. Enclosing the argument-position setup and height load together in a single-pass loop kept height in f11 and matched the two address calculations.

Both objects passed relocation-aware verification and asmcheck with no inline assembly. The linked main.dol passed the retail SHA-1 check after each promotion.
