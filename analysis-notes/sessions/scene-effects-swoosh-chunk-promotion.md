# CSounds promotion with partial linking

Neon, the CSounds split is configured Matching and passes the requested gates. The promotion and build-system changes remain uncommitted.

## Phase 1 audit

The baseline response held 2,002 objects: 499 `build/GJXP51/obj/` and 1,503 `build/GJXP51/src/`. The linker script contains generic section selectors (`*(.text)`, etc.) and no explicit `.o` filename selectors. Eight contiguous retail-object runs of at least eight objects contained 94 objects; replacing them with eight GNU `ld -r` chunks saved 86 input slots. Scratch linking all eight runs and converting with `dtk elf2dol` produced SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

The ProDG object `collision_octree_might_touch.o` has `.symtab sh_info=4` even though local `gcc2_compiled.` is at index 4. GNU ld rejects that object. A scratch GNU objcopy successfully normalized the table to `sh_info=5`; normalization is not used by the build rule.

## Checkpoint A

`tools/project.py` generates a deterministic `ld_r` Ninja rule and only replaces contiguous runs of eight or more original DOL objects on final links exceeding 1,900 inputs. It retains all source-built objects individually, in order. It conservatively disables chunking when the linker script contains `.o` or `.a(` object/archive selectors. Per-TU verification and progress inputs are unchanged. Baseline final link used 1,916 inputs and DOL SHA-1 passed.

This is validated for the current DOL and generated retail objects, not a proof that every future set of sections or linker script pattern is safe. Chunking creates headroom of 86 slots on the baseline; it does not eliminate the linker's observed scaling constraint indefinitely.

## Checkpoint B

- Split `sounds_tail`: text `0x80080610..0x80082434`, rodata `0x802620B0..0x802620B8`; remaining scene suite starts at `0x80082434`.
- Added per-object `-mps-float` and four symbol fixups.
- New source and remaining suite compiled.
- `verify_unit.py game/sounds_tail --all`: 55/55 OK; `FindSoundVirtualMicrophone` 123/123; `IsSoundWithinDistance` 110/110.
- Candidate and retail `.rodata` both `4330000080000000`.
- `asmcheck.py game/sounds_tail`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` and SHA-1 check: `build/GJXP51/main.dol: OK`; final response 1,918 inputs.
- ObjDiff report and dashboard regenerated; dashboard displays **1504 / 1942 configured Matching units**. This is one new configured unit encompassing 55 functions.
- A no-op Ninja check reported no work after the build. A subsequent comment-only correction to the remaining suite was compiled and did not require relinking because it is NonMatching.

Audit metadata, objcopy output, the 55 verifier results and full link log are in `analysis-notes/work/scene-effects-swoosh-batch1/link-phase1-audit/`. No commit was made.
