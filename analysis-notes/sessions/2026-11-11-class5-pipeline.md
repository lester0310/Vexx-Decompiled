# Class-5 pipeline — first promotions (2026-11-11)

The post-assembly symbol-rename path is now wired into the build and has
promoted the first class-5 units.

## Mechanism

- `build/tools/wibo` wraps the real `wibo.bin`; after an `ngccc` invocation it
  applies `tools/symfix.py` to the produced object when that object appears in
  `tools/sym_fixups.json`.
- `tools/symfix.py` runs `powerpc-eabi-objcopy --redefine-sym safe=retail` for
  each pair, so the ELF symbol table and relocations carry the exact retail
  spelling even though the assembler never saw it.
- Table is keyed by object basename and resolved from the working directory, so
  worktrees stay isolated.

Validated two ways: a synthetic comma-bearing symbol test, and a full 1,217-step
rebuild through the wrapper with the DOL SHA-1 unchanged.

## Promoted units

| Unit | Instructions | Bytes |
| --- | ---: | ---: |
| `player_invuln_timer` | 59/59 | 236 |
| `fn_801b7874` | 65/65 | 260 |

Both previously failed at the assembler with `CWallClimber::Position` and the
`CActorInfoList<...>` template family.

Fixups added:

| Object | Safe name | Retail name |
| --- | --- | --- |
| `player_invuln_timer.o` | `CWallClimber_Position_safe` | `CWallClimber::Position` |
| `fn_801b7874.o` | `begin_list_safe` | `begin__Q25x_std102list<...>` |
| `fn_801b7874.o` | `end_list_safe` | `end__Q25x_std102list<...>` |
| `fn_801b7874.o` | `Actor_safe` | `Actor__25CActorInfoList<...>` |
| `fn_801b7874.o` | `Info_safe` | `Info__25CActorInfoList<...>` |

## Still blocked

`fn_801ad038` (60/61) and `fn_801ad12c` (65/66) each now build and match all but
one instruction: a missing list-pointer `mr` after `begin()`. That is the
register-matrix class, not class 5 — the toolchain fix did its job and exposed a
different, already-closed blocker.
