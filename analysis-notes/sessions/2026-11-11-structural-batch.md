# Structural + multi-function batch — 2026-11-11

Two parallel worktree batches. One unit promoted: `accum_timer` (332 B,
5 functions). DOL SHA-1 green.

## Batch A — structural units (0 promoted)

| Unit | Matched | Blocker |
| --- | ---: | --- |
| `fn_80161d70` | 55/70 | frame 0x30 vs 0x38 (same saved set) + local `.rodata` bias instead of `lbl_80276530` |
| `fn_8019c2ac` | 55/71 | load/hoist scheduling: +4/+8 load order, `addi r6` placement |
| `player_portal_enter` | — | register matrix: extra `r29` save, `self`/`&forward` in `r30`/`r31` swapped |
| `fn_801bc018` | — | store order / stack scratch: `r27`/`r28` setup and post-call stores |

`fn_80161d70` improved from 0/70 to 55/70 with the real `dynamic_cast` source
shape, then landed on frame size and a constant-pool literal. `fn_8019c2ac`
also improved to 55/71 and is now scheduling-only. All four remain `NonMatching`;
their integrated blocked sources are unchanged.

## Batch B — multi-function fresh units (1 promoted)

| Unit | Result | Detail |
| --- | --- | --- |
| `accum_timer` | **MATCHED** | 332 B, 5/5 functions, 83 instructions |
| `collision_part_ctor` | blocked | ctor init/store order, 23/39 split, sizes 88/92 and 148/156 |
| `collision_subspace` | blocked | float scheduling around min calls, `SetActors` 12/15, `fn_80122884` 336/344 |
| `engine_safe_ptr_bridge` | blocked | loop lowering / frame, counted-loop guards and `erase min(1,n)` |

`accum_timer` needed four symbol renames that `verify_unit` could not catch:
the verifier pairs functions by address, so the object passed while its symbols
still had class names (`__11accum_timer`, `Clear__11accum_timer`, …). The retail
object defines `fn_8000D390`, `fn_8000D3C0`, `fn_8000D3E8`, `fn_8000D42C`,
`fn_8000D460`. Added to `tools/sym_fixups.json`; the link then resolved.

## Infrastructure incident

Batch B's worktree `build/tools` is a symlink to the main build directory.
During the batch, `build/tools/wibo` was replaced by the downloaded binary,
which disables the post-compile symbol-fixup stage. That produced the
"unrelated `handleportalcrossed` undefined `safe_interlevel_portal`" link
failure the batch reported, and it also clobbered the main tree's wrapper.

Recovery: restored the shell wrapper, rebuilt the nine fixup-bearing objects,
and re-linked. `grep " U safe_"` across `build/GJXP51/src/game/*.o` is now 0.

**Landmine:** `build.ninja` still has a `download_tool` rule whose output is
`build/tools/wibo`. A fresh configure/build will overwrite the wrapper and
silently disable all class-5 fixups. The wrapper should move to a tracked
path (`tools/wibo`) that execs `build/tools/wibo.bin`.

## Gates

- `verify_unit.py game/accum_timer --all`: 5/5 OK
- `asmcheck.py game/accum_timer`: 0
- full link after deleting `main.elf` / `main.dol`: SHA-1 OK
- dashboard: 1,224 complete units, 1,797 matched functions, 150,504 B matched
  (6.17%), 146,152 B byte-complete
