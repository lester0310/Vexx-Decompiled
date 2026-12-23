# 0x800A12AC - 0x800A5B54: CParticleSystem, CParticleSystemMemory, CRenderParticleTable

Built with `-mps-float`. Not split out: the range is in the middle of the suite. The suite source is unchanged, so its `verify_unit` score is unchanged.
The work stopped early (usage limit), after about ten minutes.

| Source | Range | Exact | Const | Total |
|---|---|---|---|---|
| `particle_system_memory.cpp` | 0x800A35FC - 0x800A49EC | 17 | 1 | 18 |
| `render_particle_table.cpp` | 0x800A49EC - 0x800A57D0 | 7 | 1 | 16 |
| `CParticleSystem` (no new source) | 0x800A12AC - 0x800A35FC | | | 24 |
| `CRenderSwooshTable` to `CSwooshDefinition` (no new source) | 0x800A57D0 - 0x800A5B54 | | | 9 |

Exact is the word and relocation comparison of `rangecheck.py`. The suite source already had 17 exact functions in the whole range.
Const was measured with a changed copy of `rangecheck.py`, which also compared the constant's value with the retail image: `fn_800A35FC` 165/167 and
`fn_800A53B0` 76/86. The original script prints these two as FAIL: `compare_function` returns the relocation at the start of the word,
but `ADDR16` relocations are at +2, so its CONST test never succeeds for them.

## Open in render_particle_table.cpp

Measured result, cause, and an idea that is **not tested yet**:

- `fn_800A4DD8` 58/59, `fn_800A4EC4` 90/91: `srawi` for retail `srwi` in the count for the sort call. Idea: divide an unsigned byte difference by 8.
- `fn_800A5030` 118/124: the same, and the relink loop reads `place->entry` twice. Idea: keep it in a local.
- `fn_800A5310` 29/40: the compare has its operands swapped and the branches are reversed. Idea: `if (!(end != it))`.
- `fn_800A55E8` 28/32: only the place of `addi r3,r31,4`. Idea: a named blank entry instead of a temporary.
- `fn_800A5220` size 232/240: the iterator is not copied from the result slot. Idea: a plain one-word iterator without a destructor, helpers without `...`.
- `fn_800A49EC` size 292/324: retail holds the empty pair in r9/r10 (one 8-byte value) and reads the texture count again. Idea: a pair without
  constructors, `IndexEntry empty = {0, 0};`, and one `item`/`last` shared by both loops.
- `HashSort` size 328/324: retail loads `nearest` and `scale` before `x_sqrt` and does not store the difference. Idea: an inline `Distance(a, b)`.

## Next step

Test those ideas, then write `CParticleSystem`. `swoosh_particles_types.hpp` has its first 120 bytes; offsets read from the retail code: particle list heads
5 x 456 bytes each at 3272, 5552, 7832, 10112, 12472 and 14752; per-priority `int`/`float` tables at 12392, 12412, 12432, 12452; root list 17048;
culling 17148-17168; string 17176; own memory object 17180; memory pointer 17472; virtual table 17488.
For `fn_800A58DC` (`CSwooshDefinition`), the PS2 constructor gives the store order.

## New levers

- **Unsigned slot number.** Symptom: `srwi; mulhwu; srwi` where ours has `mullw; srawi`. Pointer subtraction is an exact signed division. Write
  `static_cast<unsigned int>(bytes) / sizeof(T)`. `fn_800A48FC` went from size 236/240 to 60/60.
- **One variable per section.** Symptom: a division copies its operand (`mr r9,r31; addi r9,r9,7`) where ours uses r0. A `count` reused by four sections
  stays live; four variables fix it (`fn_800A35FC`, size 676/668 to 163/167).
- **Result shared by two paths.** Symptom: `lwz r30; add r30,r30,r5` for retail `lwz r0; add r30,r0,r4`. Declare the result once at function scope and assign it
  before the counter update (`NewEmitterSimple`, 148/153 to 153/153).
- **Constructor stores in PS2 order** made `__ct__21CParticleSystemMemoryFv` exact (4/23 to 23/23).
