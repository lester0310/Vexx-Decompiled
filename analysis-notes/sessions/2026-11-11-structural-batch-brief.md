# Structural + multi-function batch — 2026-11-11

Two worktrees run in parallel. All units are currently `NonMatching` stubs or
integrated blocked sources. Work only in the assigned worktree.

## Gates

A unit may be reported MATCHED only if all three pass:

1. `python3 tools/verify_unit.py game/<unit> --all` prints `OK` for every
   function.
2. `python3 tools/asmcheck.py game/<unit> | tail -1` reports
   `TOTAL asm instructions: 0`.
3. It links: `ninja build/GJXP51/main.dol` then
   `sha1sum -c config/GJXP51/build.sha1` reports `OK`.

## Token containment

- Hard cap: **14 shell calls per worktree**. Filter every command:
  `| tail -3`, `grep -m3`, ranges only. Never dump full `nm`, `objdump` or
  linker output.
- Hard cap: **2 codegen experiments per unit**. An experiment is one build +
  compare cycle. Stop a unit the moment it is out of experiments.
- Do not read whole files; use `sed -n` ranges around the reported offsets.
- Keep `RESULTS.md` short; your chat reply must be only the fixed tables.

## Stop-on-sight classes (do not spend experiments on these)

- redundant `mr`
- frame size: retail frame differs, same saved set, same body
- register matrix / store order / block placement
- named constant pool (only after a build shows a local `.rodata` literal)
- ProDG assembler label failures
- bool idiom (retail `subfic`/`adde`/`cror` materialisation)

If the first build lands in one of these classes, classify and stop.

## Class 5 is not a blocker

Symbols with commas, `::` or `<` must go through `tools/sym_fixups.json`:

1. Use a safe identifier in source.
2. Read the exact retail name from
   `build/binutils/powerpc-eabi-objdump -r build/GJXP51/src/game/<unit>.o | grep -m3 REL24`.
3. Add `{ "<unit>.o": [["safe_name", "<retail name>"]] }` to the worktree's
   `tools/sym_fixups.json`.
4. Delete `build/GJXP51/src/game/<unit>.o` before rebuilding so it recompiles.

## Do not edit shared headers

Inline members in a common header emit symbols in every TU. Declare helpers
locally in the unit's own `.cpp`.

## Reply format

```
MATCHED
unit | insns | bytes

BLOCKED
unit | insns | blocker (one line)

SYMBOL CHANGES
object | safe -> retail
```
