# Collision face loader: Astra review

Current retained candidate: 95.728% objdiff fuzzy match, NonMatching.
Target: fn_8011E4E4, 0x8011E4E4–0x8011E6D8, 500 bytes.

This pass tested 52 isolated variants: aggregate initialization arrays, split local objects, selective volatility, hint removal, and array new with explicit allocator declarations. None exceeded the retained candidate. All experiment objects were removed from the project comparison path after each batch.

Important limits:
- The current function uses synthetic initialization objects and empty inline-assembly constraints. These are matching hypotheses, not recovered class identities.
- Raw ProDG branch operands retain RELA addends. Interpret branches with relocations applied; apparent jumps to the epilogue in raw object disassembly are not proof of incorrect control flow.
- The original helper name contains colons; unquoted spelling prevents assembler output and quoted spelling produces an invalid object with this assembler. Current fn_80247728 alias must be resolved correctly before promotion to Matching.
- Native array-new experiments do not justify replacing the retained allocator call solely on fuzzy score. Check the relocation target separately.
- Permuter C translation loses constructor-driven code generation and C linkage unless explicitly preserved. The stock sanitizer does not handle these constructors.

Next: inspect compiler intermediate allocation/lifetime output for the first three stack stores and the swapped block-index/face-pointer registers, retaining the current baseline.
