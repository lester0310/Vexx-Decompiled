# tools/lint_fakes.py: first run over the Matching units

## Summary

`tools/lint_fakes.py` scans the source of every `Object(Matching, ...)` unit for the
fakematch table (`docs/matching-method.md`, section 3) and for AGENTS.md invariants.
Adapted from the anti-cheat lint in lemiur/decomp-compat-kit (MIT). Not yet wired into
any gate.

The first run shows that the lint works, and it also shows that some matched units
break the AGENTS.md invariants at source level. `asmcheck.py` cannot see that, because
it counts instructions in the object, not source constructs.

## Results (1,764 Matching files)

| rule | blocking | hits | files |
|---|---|---|---|
| offset-cast (`*(int *)(self + 0x34)`) | yes | 5,353 | 871 |
| placeholder-name (`tmp`, `unk`, `arg0`, ...) | review | 1,946 | 367 |
| char-view (`(char *)&obj + n`) | yes | 1,329 | 314 |
| padding-member | yes | 182 | 106 |
| goto | review | 74 | 28 |
| volatile-local | yes | 30 | 22 |
| arith-identity (`x + 0`, `x * 1`) | yes | 28 | 9 |
| register-asm (`register T x asm("rN")`) | yes | 23 | 7 |
| inline-asm, empty constraints | yes | 16 | 4 |
| empty-block | yes | 10 | 5 |

Totals: 7,016 blocking and 2,020 review hits, in 1,125 files with at least one blocking hit.

## Invariant breaks in matched units (the important part)

Correction after a fix to the lint: `__asm__("rN")` register pins were being read as
symbol aliases and missed. The full list is 17 Matching files, not 10:

- Register pins: `GC_MemoryUnit`, `allocator_factory`, `bosses_csumo_801b4320`,
  `fn_80193748`, `fn_8019b670`, `fn_8019e804`, `fn_801a001c`, `fn_801b2c84`, `fn_801b4018`,
  `x_string_assign_count`, `x_string_assign_fill`, `x_string_copy_ctor`,
  `x_string_cstr_ctor`, `x_string_mutation`.
- Empty constraints: `collision_octree_load_faces`, `x_string_reserve`, `x_string_resize`.

These files contain source-level asm or register pins. AGENTS.md forbids both in game
source, and the object-level gate passes, because register pins and empty constraints
emit no instructions:

- `register T x asm("rN")` pins: `GC_MemoryUnit`, `bosses_csumo_801b4320`, `fn_80193748`,
  `fn_8019b670`, `fn_801a001c`, `fn_801b2c84`, `fn_801b4018`.
- Empty asm constraints (`__asm__("" : "+r"(x))`): `collision_octree_load_faces`,
  `x_string_reserve`, `x_string_resize`.

Symbol aliases (`__asm__("sym")`, allowed by AGENTS.md) are excluded by the rule. Some of
these units are recent work, including `collision_octree`, which was just fixed. Each one
needs its own fix: remove the pin or constraint and re-verify, and accept a score drop
only if the function is still exact. Not touched in this change.

## What the rules get wrong

- **offset-cast and char-view are mostly legacy style, not new fakes.** The count is high
  because the existing code uses raw offsets in many places. Making them blocking would fail
  871 files at once. Before wiring the lint into a gate, either move these to review, or
  rewrite the units that use them (which is a separate, large task).
- **placeholder-name is review-only** because original names can look like placeholders.
- **Empty constructors** (`inline vector2() {}`) are legitimate. The empty-block rule now
  matches only control blocks.
- **Comments are stripped before matching**, so prose such as "asm" in a comment does not
  count. Line numbers are kept.

## Fix attempts (2026-12-18)

- `x_string_resize` (baseline 31/31): removing the `"+r"(count)` barrier gives 29/31 at
  0x34. Retail computes `subf r5` before `mr r4,r28`; ours does the reverse. Two rewrites
  failed: an inline count in the call, and a two-step `count = new_length; count -= old_length`.
  Restored to HEAD, still 31/31.
- Lever to try next: playbook row "A pre-call `mr rN` jumps ahead" (`birthing_insn_p`). It
  says a hard register with one set gets boosted by the scheduler, and a second set changes
  the order. The barrier probably does the same job, so the fix needs a source-level second
  set at the right point.
- Probe batch for `x_string_resize` (all failed at 0x34, same residue): an int-returning
  symbol alias for `x_memset`, inline and local count forms, and eight statement and
  argument orders. None fixes it.

Results, pin-to-local test (replace `register T x asm("rN") = e;` with `T x = e;`):

- Fixed and committed, each with full verify, asmcheck and DOL gates:
  `fn_801b4018` (4f59b2c), and `GC_MemoryUnit`, `allocator_factory`,
  `bosses_csumo_801b4320`, `x_string_copy_ctor`, `x_string_mutation` (457751b).
- Fail without the pin (the pin is needed): `fn_80193748` 34/36, `fn_8019b670` 22/29,
  `fn_801b2c84` size 108/112, `fn_8019e804` 17/26, `x_string_assign_count` 52/54,
  `x_string_assign_fill` 51/53, `x_string_cstr_ctor` size 184/180.
- `fn_801a001c` (140/144): the pin keeps `start` in `r0`, and retail uses a record-form
  `addic. r0,r30,984`. Six local forms and three copy-then-test forms all give 140/144.
  The record form needs a different source shape that is not yet found.

Remaining invariant breaks: 11 files (`collision_octree_load_faces`, `fn_80193748`,
`fn_8019b670`, `fn_8019e804`, `fn_801a001c`, `fn_801b2c84`, `x_string_assign_count`,
`x_string_assign_fill`, `x_string_cstr_ctor`, `x_string_reserve`, `x_string_resize`).
Of the original 17, 6 are fixed.

## Next steps

1. Decide which rules block. Proposal: inline-asm, register-asm, empty-asm-constraint, and
   volatile-local block; offset-cast and char-view move to review until the units are
   rewritten.
2. Fix the 10 files with invariant breaks, one commit each, each checked with
   `verify_unit.py --all`, `asmcheck.py`, and the DOL SHA-1.
3. Wire the blocking rules into `tools/near_match/promote.sh` before the commit.

## Sources

- `tools/lint_fakes.py`
- lemiur/decomp-compat-kit `tools/match_kit.py` (anti-cheat lint, lines 939–1030)
- `docs/matching-method.md` section 3

## Round 2 (2026-12-18, later)

Fixed and committed (each with full verify, asmcheck, lint and DOL gates):

- `c3c4130` `x_string_assign_count` (54/54): the `base` pin (r3) is not needed. The
  `length_data` pin (r11) is replaced by a fresh read of `*object` for the length store,
  with the reused `data` variable dropped. Retail reloads the pointer there
  (`lwz r11,0(r31); stw r29,-8(r11)`). The first probe that passed used an object-object
  alias and was not the same as the final form; rebuild before verifying.
- `742a566` `x_string_assign_fill` (53/53): same change.

Still open (9 files): `collision_octree_load_faces`, `fn_80193748`, `fn_8019b670`,
`fn_8019e804`, `fn_801a001c`, `fn_801b2c84`, `x_string_cstr_ctor`, `x_string_reserve`,
`x_string_resize`.

Findings on the open ones:

- `x_string_cstr_ctor`: removing the `base` pin gives size 184/180. The extra four
  bytes are `mr r11,r3`: a copy of the allocation result, which retail keeps in `r3`.
  Two ternary merges of the two allocation calls give the same result.
- `fn_801b2c84`: the source uses GNU statement expressions (`({ ... })`), which are not
  ISO C++98. Its pins are what keep the `q = p` copy. An ISO rewrite probed at 72/112 and
  is not a valid candidate. This needs a redesign, not a pin removal.
- `x_string_resize`: see round 1. The schedule order of `subf` and `mr r4,r28` does not
  change with any argument or statement order tried.

## Round 3 (2026-12-18): remaining nine, classified

No change committed this round. The source forms below were probed and none gave a
pin-free exact match.

- `fn_80193748` (34/36): the only difference is `lwz r4` in retail against `lwz r0` in
  ours, with identical instructions otherwise. Three spellings of the test and load
  give the same result. This is pure register colour with no source entity behind
  it, which `docs/matching-method.md` section 4 says not to manufacture a local for.
- `fn_8019b670` (22/29): retail's schedule puts `li r0,0` before the vtable store, and
  the argument moves after `mr r28,r4`. Three declaration and store orders give 22/29.
- `fn_8019e804` (17/26): the pins hold `self`, `parser` and `res` in `r30`, `r29` and
  `r31`. A plain-parameter form gives 17/26 again.
- `fn_801a001c` (140/144): record-form `addic.` (see round 2).
- `fn_801b2c84` (108/112): GNU statement expressions and pins; needs a redesign.
- `x_string_cstr_ctor` (184/180): the copy of the allocation result (see round 2).
- `x_string_resize`, `x_string_reserve`, `collision_octree_load_faces`: empty
  constraints that control the schedule (see round 1 and round 2).

Options: demote these nine to NonMatching (changes `configure.py`, and that file has
someone else's uncommitted changes), or keep the pins and record them as an exception.
Decision pending.

- `fn_8019b670`, exhaustive check: all 24 orders of the four setup statements (vtable
  store, `alloc.alloc_byte = 0`, `vector` declaration, `f` declaration) give exactly 22/29
  at `0x1c`. Statement order is not the lever for this unit.

## Automated search (2026-12-18)

- `tools/search/permute.py game/fn_8019b670 --stop-on-zero -j4` (venv with pyelftools 0.33):
  refused, "extern C block requires a manually reviewed, pure-C++ compatible harness".
  Every open unit is an `extern "C"` block, so the permuter cannot run on any of them
  without a hand-written harness.
- `tools/search/near_match/hill.py` (statement-order hill-climb) would only reorder
  statements, which the exhaustive check above already showed is not the lever for
  `fn_8019b670`.
