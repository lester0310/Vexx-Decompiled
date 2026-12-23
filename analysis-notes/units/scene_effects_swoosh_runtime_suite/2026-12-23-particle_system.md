# 0x8009FFDC - 0x800A57D0: CParticleFormulaHandler, CParticleSystem, CParticleSystemMemory, CRenderParticleTable

Built with `-mps-float`. Nothing is split and `configure.py` is unchanged, so the unit's `verify_unit` score is unchanged.
Measured with `tools/diff/range_check.py` after the last edit. CONST means equal except that constants are addressed through the new file's own `.rodata`.

| Source in `src/game/` | Range | EXACT | CONST | FAIL |
|---|---|---|---|---|
| `particle_formula.cpp` (new) | 0x8009FFDC - 0x800A12AC | 2 | 3 | 0 |
| `particle_system.cpp` (new) | 0x800A12AC - 0x800A35FC | 15 | 11 | 0 |
| `particle_system_memory.cpp` | 0x800A35FC - 0x800A49EC | 17 | 1 | 0 |
| `render_particle_table.cpp` | 0x800A49EC - 0x800A57D0 | 14 | 1 | 1 |

All four use `swoosh_particles_types.hpp`, which now holds the class layouts (`CParticle` 456 bytes, `CEmit` 536, `CEmitSimple` 560, `CSpawnParticle` 160, `CParticleSystem` with its virtual table
pointer at 17488). Members called `wordN` or `bytesN` have no known meaning. No DOL build was made with these sources.

## Open function

`fn_800A5220` (Render3DParticles), 25/60 by position, 54 of 60 instructions in common. Our compiler moves the argument setup of the `fn_800A5310` call above the branch before it, and part of it to the end of
the loop; retail does not. So retail's first scheduling pass did not treat the loop as one region. A region is limited to 10 blocks, so the original loop may have had more blocks that disappeared later (not proved).
Tried without success: more than 20 forms of the iterator compare, iterator constructor and destructor, index local, pointer entry, `continue`, `for (;;)`, combined condition, `...` on the iterator helpers,
and nine forms with the draw call written twice (52 of 60 in common at best). `-fno-gcse` and `-fno-exceptions` were diagnosis only.
Next idea: find which source form leaves two more blocks in the `-dS` dump, before trying more shapes.

## Before a split

- **Relocation that dtk missed.** 0x800A0E6C in `add_operator__Fc` is `lis r31,-32719`, the high half of `_current_val`, and has no relocation in the retail object. `range_check` counts it as
  CONST. It needs an `add_relocations` entry in `config.yml`; the entries there now are all `abs`, so check the name of the high-half type.
- **`.rodata` of the formula handler** is complete: our 312 bytes equal the retail image at 0x80265520 - 0x80265658.
- **`.rodata` of CParticleSystem** (from 0x8026570C) has bytes that our source does not make. All constants that the code uses agree.
  - 0x80265730: `"%8x"` and four zero bytes, between the constants of `Initialise` and the strings of `Spawn`. No code refers to them. Probably the strings of a small function that was never emitted.
  - 0x802658D8: `"Blocking on an async load for CRC=%x.\n"`, also without a reference here. It appears before several files of the suite, so it probably comes from a header.
- **0x80265658 - 0x8026570C** (the async string, the `x_debug.hpp` strings and seven numbers) also has no user in the range. The numbers at 0x802656F0 - 0x80265708 are not explained.
- **0x802659A0 - 0x80265A24** holds `"Particle memory map: "` and `"MemoryGraph     : %s"`: strings of a debug function of CParticleSystemMemory that is not in the game.
- `.bss` of the formula handler: our definition order gives the retail order (0x80308264 - 0x80309374). `_tablesSetup` is in `.data`. `_m_pParticle` and `_ActualTime` are in `.sbss` in retail, so they are only
  declared; their place is open.

## File boundaries

- The formula handler's constants are one run that ends at 0x80265658, and its variables are one run in `.bss`.
- `CParticleSystem`: the inline members (from `SpawnPrioritySetDeclineRange`, 0x800A3148 and later) come after all other functions, and `Spawn` contains `CheckPriorityBlockSpawning` three times. That is a file
  with `#pragma implementation` and its inline functions at the end. The next constants start again at 0x80265990 with CParticleSystemMemory.
- The two functions `CParticleSystem::RenderOneTable` and `SortParticleRenderTable` belong to CParticleSystem, not to the render table.

## New levers

| Symptom | Lever | Measured |
|---|---|---|
| Retail reads a list link into one register, copies it, and tests it again; ours keeps one `item` variable | No local: repeat an inline getter (`particle->PreviousPriority()`) in every condition. The compiler shares the loads | `fn_800A2130` 102/121 to 119/121 |
| `mulli; mr; add; addi; lwz` for one array element, ours makes a loop invariant pointer | Read the member through an inline getter: `renderHeads[i].NextRender()` | `Render` size 472/476 to 116/119 |
| Two array elements linked in a loop with one walking pointer per array | Inline `tail.LinkAfter(head)` that writes `head.next` first, instead of raw stores | `Initialise` 80/118 to 118/118 |
| Same, but three stores of a vector go through the stack | An inline `Set(x, y, z)` instead of assigning a temporary | `Initialise` size 524/472 to 80/118 (together with the first helper) |
| Extra `mr` in the loop that destroys an array member | Put the array in its own struct (`SpawnQueue`) | `fn_800A1430` 145 to 144/144 |
| Test of a flag that is always 0 stays in the code (`li r0,0; cmpwi r0,0`) | Declare the flag at the top of the function. The compiler then loses track of its value | `Spawn` 497/502 to 502/502 |
| `cmpw cr7; mfcr; rlwinm` for a compare in a condition | `limit != -1 ? count < limit : true` in an inline function, not `\|\|` | `Spawn`, part of the above |
| Inline member is a call in ours, inlined in retail, and its own copy comes last in the file | Source order of the original, `inline` definitions, `#pragma implementation` and `#pragma interface` | `Spawn` size 1740/2008 to 455/502 |
| Two array-index locals both start at 0 and the first access uses the wrong one | Use one `i` for both loops of the function. The variable that lives longer is the one the compiler uses | `fn_8009FFDC` size 67/66 to 62/66, and 66/66 with the plain `while` |
| `li r3,c; addi p,p,1; bl` for `f(c)` and `++p` | Write the increment **after** the call; the scheduler moves it up. The equal ends of the cases then merge | `Evaluate` size 2232/2080 to 397/520 |
| `frsp f1,f1` after a call | The function returns `double` (`x_atof`) | `Evaluate`, last difference |
| Switch tree has another root than ours | A case that does nothing (`case 'd': break;`) still counts for the balance of the tree | `add_operator__Fc`, tree equal |
| `lis; lfs @l(r9)` in each case, ours takes the address once | `if (c) x = a; else x = b;`. The form `x = c ? a : b` gives the address form | `add_operator__Fc` size 2000/2028 to 2020/2028 |
| Order of the array addresses before a loop | It is the order of first use in the loop body: read `precedence[op]` before the stack | `add_operator__Fc` 502/507 to 506/507; the last one is the missed relocation |
| `srawi` for retail `srwi` in an element count | Unsigned byte difference divided by `sizeof` | `fn_800A4DD8` 58/59 to 59/59, `fn_800A4EC4` 90/91 to 91/91 |
| Aggregate argument in two registers and a size read twice | A named plain struct, `IndexEntry empty = {0, 0};`, and `item`/`last` shared by both loops | `fn_800A49EC` size 292/324 to 81/81 |
| Address of a blank argument set too early | A named local instead of a temporary | `fn_800A55E8` 28/32 to 32/32 |

## Inferred, not proved

- `CSpawnParticle` has a 16-byte last member with an empty destructor (`SpawnParticleVars`). Without the destructor `fn_800A1430` is 135/144 in size; the real type is unknown.
- `rad(x)` in a formula does nothing: the operator has no code in retail.
- The operator characters in `add_operator` (`q`, `u`, `#`, ...) are retail values. The names of locals and helpers are ours.

## Added after the split (2026-12-23, lead)

The boundaries above were corrected. Each file starts its constants on 8 bytes with the `x_debug.hpp` strings and has the async-load string near its end:

| File | `.rodata` | State |
|---|---|---|
| `particle_formula` | 0x80265520 - 0x80265680 | owned, equal to retail, Matching |
| `particle_system` | 0x80265680 - 0x80265918 | one gap, below |
| `particle_system_memory` | 0x80265918 - 0x80265A28 | owned, equal to retail, Matching |

- Constants that no code reads are defined as plain `extern const` data with a comment, as in `anim_timer.cpp` and `audio_platform.cpp`. No stand-in code.
- **The gap:** the double 2^52 (integer-to-float bias) at 0x80265908, between the constants of `SpawnPrioritySetDeclineRange` (0x80265900) and `fn_800A3534` (0x80265910). The compiler emits these with the inline functions
  at the end of the file, so plain data cannot stand between them. Probably an inline member with an unsigned-to-float conversion that the linker removed. The PS2 build has a member that GC lacks,
  `SpawnPrioritySetDeclineRange(int, int, int)`, but it converts nothing. A stand-in would need the owner's approval; not requested yet.
- The link failed with code 99 because dtk named `lbl_803092B4`, a shifted base of a swoosh table, inside `value_stack`. Three such bases are corrected in `config.yml`.
