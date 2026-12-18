# Round 18A — large partially-matched units — 2026-11-11

8 units, 2 agents × 4 units, 2 experiments per unit. **0 promoted.**

## Result

| Unit | Matched | Real state |
| --- | ---: | --- |
| `platform_gc_dvd_subsystem_suite` | 775/909 | two body deltas (`ReadProxy` −4 B, `ProcessFilename` +4 B) cascade into layout/regalloc; frame + register + block-placement classes |
| `smem` | 225/354 | three core bodies are ~half retail size; reconstructed calls do not correspond |
| `platform_audio_hardware_driver_suite` | 2,459/4,804 | 101 differing functions, mostly 1-instruction stubs, largest 832 insns; ~19 KB outstanding |
| `level_fragments_suite` | 164/580 | 9 functions are empty 4-byte stubs (up to 292 insns) plus 8 wrong-size bodies |
| `x_string_ctors` | 194/753 | wholesale structural mismatch: retail inlines allocator/EH, source calls out-of-line `reserve` |
| `bosses_yabu_final_encounter` | 184/2,632 | matched bytes are only 4-byte `blr` stubs |
| `enemies_csliph_ctiktok_combat` | 85/1,689 | same, un-reversed empty stubs |
| `enemies_ccreature_core` | 84/1,591 | same, un-reversed empty stubs |

## Finding: low-percentage "partials" are stub-inflated

For everything below ~25%, the matched instruction count is almost entirely
4-byte `blr` functions. The remaining bodies are un-reversed, so the apparent
"large byte unlock" does not exist. `platform_audio_hardware_driver_suite` is
the same story at scale: 2,459 matched instructions include 101 mostly
single-instruction functions; the real work is ~19 KB across large bodies.

Only `platform_gc_dvd_subsystem_suite` has a genuinely near-complete body, and
its residual is a two-function size cascade that lands in closed classes.

## Symbol mappings discovered (not merged)

`platform_gc_dvd_subsystem_suite.o`:

- `GC_CheckForReset` → `fn_8000511C`
- `DVDGetDriveStatus` → `fn_80023B28`
- `x_printf` → `x_printf__FPCce`

Recorded here for a future attempt; the unit did not promote, so the table was
left unchanged.
