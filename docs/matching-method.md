# Matching method: triage, helper recovery and fakematches

Method notes for a function that will not reach 100%. They are adapted from
the *Game Decompilation Skill For Claude* by lemiur
(<https://github.com/lemiur/Game-Decompilation-Skill-For-Claude>, CC BY 4.0).
Only the parts that apply to this project are kept, and they are rewritten for
SN ProDG 3.9.3 (GCC 2.95.3), pure C++98 and our gates.

[`AGENTS.md`](../AGENTS.md) governs. Where this file and AGENTS.md disagree,
AGENTS.md wins. The symptom-to-lever index is
[`compiler-lever-playbook.md`](../analysis-notes/evidence/compiler-lever-playbook.md);
this file adds the triage order and the list of fake patterns.

## 1. Triage: name the wall before fighting it

A pinned compiler is deterministic, so the bytes depend only on the source and
the flags. A stuck function therefore has a difference in its *input*. Work out
which class of decision diverged, then use the lever for that class. Do not
move to the next class while the current one still differs.

Read the first divergence with the project tools:

- `python3 tools/diff/objdiff_uni.py <unit>`: the first differing
  instruction, plus branch and call counts.
- `python3 tools/diff/objdiff_side.py <retail.o> <candidate.o>`: the
  relocation-normalised side-by-side.
- `python3 tools/verify_unit.py <unit> --all`: the score per function.

| Class | Deciding signal | Lever |
|---|---|---|
| **Inline / call set** | The out-of-line `bl` targets differ as a multiset | Complete the caller's body first (the inline budget follows statement count). Check whether a duplicated call tail, not an inline choice, explains the extra call. Find the differing sites before changing anything. |
| **Control flow** | Block, branch or return counts differ | Change the source construct: `goto fail` to one exit, `||`/`&&` collapse, `while` versus `do/while`. Playbook: diamond collapse, `cror` guards. |
| **Register / schedule** | Counts and branch order agree; operand order, spills or FPR colouring differ | Source-shape checklist first (declaration order, read order, local lifetimes, helper boundaries). Then the permuter (`tools/search/permute.py`, once `pyelftools` is installed). |
| **Masked / referent** | Masked diff identical, but the score is below 100 | Relocation identity, not codegen. Check the referenced symbol and its addend. Do not permute. |

Two warnings from the source notes, which apply here:

- A call-count delta can come from a merged exit tail that carries a call, not
  from a missing inline. Look at the sites before choosing a lever.
- A probe sweep shows the probe, not the function. Record the result, then
  delete the probe.

Record the class in the unit's `index.md` as a dated attempt, with the signal
that decided it.

## 2. Helper recovery: restore the helper the original called

The original developers wrote accessors and small inline helpers, and the
compiler expanded them. A transcribed body can match the bytes and still miss
the helper's statement boundaries, local scopes and evaluation order. That is
often what a stubborn wall is.

Look for statements that drop below the level of their neighbours:

- Indexing another class's member array, walking its list nodes, or testing
  its flag bits. The owner probably had an accessor or predicate.
- The same field path written twice instead of held in a local. An original
  call per use looks like this.
- A `{ ... }` block with its own locals in the middle of a function. That is
  the footprint of an inlined helper or macro.
- A typed conversion at a call site, which shows the helper's parameter type.

Evidence needed before adding a helper:

- The same raw pattern at several sites (search `src/` and `src/game/`).
- An existing helper in the owning class or its headers, unused or used for a
  sibling field.
- The engine's surviving names: SDK headers, `tools/ref/` and symbol files.
- Retail shape: a reload after a call, or stack homes shaped like a scope.

Then:

1. Put the helper in the owning class's shared header, with the signature the
   call sites imply. Name it for its meaning in the owner's domain.
2. Replace every site of the pattern, not just the one that prompted it.
3. Rebuild every affected unit and re-check each function that was exact.
   An exact function that drops means the helper's shape is wrong: by value or
   by reference, `const`, parameter type, statement split, or member versus
   free function. Fix the shape. Do not abandon the helper silently.
4. Commit one helper and all its sites together.

A helper that keeps every exact function exact is kept, even if no score
moves. Never add a helper that has no repetition or retail evidence, and never
add one only to move a score.

## 3. Fakematches: source that matches but fails the reader test

A fakematch gives the right bytes by a trick that hides the original's meaning.
Treat it as a clue to the real source, and keep the unit open until that source
is found. A matched function may not contain fake code. Matching, not style, is
the bar for a *match*, and fake code is not a match.

The test: would a programmer on the original team, writing in this codebase's
style, have typed this, and can a reader see what the code does without the
disassembly?

| Fakematch | What it usually hides | Human form |
|---|---|---|
| `volatile` on a local, or on ordinary data, to force a load or store | wrong type, aliasing pointer, missing call | the real type or pointer, or the original helper |
| dummy local, assigned and never read | a value kept for later, or a missing helper | the meaningful variable, or the helper |
| empty `{ }` block, bare `;`, `if (0)`, `x = x;`, `x + 0`, `!!x` | a scope, a macro expansion, a removed debug call | the real expression or macro |
| `do { ... } while (0)` in a function body | a macro the original called | the macro |
| one variable reused for unrelated values | separate variables sharing a slot | one local per meaning |
| `(char *)p + N` arithmetic | a struct member | a typed member |
| a cast to the same type, or a cast chain | a wrong declared type | the right declared type |
| comma-operator chain, or assignment hidden in an argument | a different statement order | statements in the original's order |
| `tmp` / `t1` with no meaning, used to split an expression | an intermediate with a meaning, or an inlined accessor | a named intermediate, or the accessor |
| `register` on a few locals to steer allocation | a different declaration order or type | the original's declaration order |
| padding members, padding virtuals or arrays sized to steer layout | unknown members, or a wrong base class | members named by offset, or the real hierarchy |
| `goto` into a loop, or a label used only to reorder blocks | a `continue`, a `do/while` shape | the structured loop |

Idioms that look dense but are human, and should stay:

- `*dst++ = *src++`, `while (--n)`, `for (; *s; s++)`;
- `if (!(p = Find()))` in a search;
- `goto fail` with one cleanup label;
- a long function with a long `switch`;
- a duplicated check that the original shipped with a bug.

Code that the binary contains stays, even when odd. Record it as an intentional
quirk in the unit notes.

When a style idea conflicts with the bytes, keep the bytes and record the reason
in the unit's `index.md`. Never accept a fake to save a style rule.

## 4. Before you permute: stop signals and negative controls

Use these to decide whether a residue is worth a permuter run at all.

- **Pure register colour, identical IL.** If the only difference is the
  destination register and no source entity explains it, it may be cursor
  phase. Do not invent a local to request a register.
- **Known-flat controls.** Commutative term order, local names under
  optimisation and some declaration orders have been flat in specific
  signatures. Treat them as controls to verify on this compiler, not as laws.
  The compiler may, for example, assign stack slots by name.
- **Inline library expansions** (`strcmp` and similar) can pick a longer form
  because of register pressure alone. Fix the pressure source elsewhere.
- **Downstream counts.** Call, branch or return totals can be a consequence of
  tail merging or allocation. Confirm the earlier divergence before changing
  counts or control flow.
- **Dips.** A current score below the banked best is no reason to distort
  correct source. A change that loses a previously exact function needs a
  history check first (`git log -S`, unit notes).

An exact closure does not need a new playbook entry. Add one only for a
distinct, reusable mechanism, with an A/B measurement.

## 5. Permuter discipline

`tools/search/permute.py` (blocked until `pyelftools` is installed) and the
permuter in `tools/decomp-permuter/` are evidence generators, not source
writers.

- Run only on a complete function below 100% whose first divergence is
  register or schedule. Walls of other classes go back to section 1.
- Search from several starting points and keep a few *distinct* states,
  ranked by score, then by size and relocation distance. Two states are the
  same only if their normalised instructions and ordered relocations match.
- For the best few states, find the first divergence from retail and name the
  source-level hypothesis: lifetime, declaration order, first use after a
  call, control-flow shape or inline boundary. Read the callers and types first.
- Apply one source change at a time, backed by that hypothesis, then re-run
  `verify_unit.py --all`, the asm check and the DOL gate before the next one.
- A permuter result is a clue to the original source. Never copy its
  machinery into the source, and never keep declarations, fake locals or
  `volatile` carriers it suggests.

## 6. Working on a unit

All units match since 2026-12-26, so this is the workflow for a change to a unit: a real class, a better form, or ordinary C++ in place of an
exception. The naming of functions is described in the [README](../README.md#contributing).

1. **Pick a unit** and read its history in `analysis-notes/units/<unit>/index.md`. The exceptions that are worth another try are in
   [`AGENTS.md`](../AGENTS.md). [`PENDING-UNITS.md`](../PENDING-UNITS.md) lists a unit only when a change has broken it.
2. **Write pure C++98** in `src/game/<unit>.cpp`. No inline asm, no register pins
   (`register ... asm("rN")`), no empty asm constraints, and no changes to the build flags
   (`-O2 -G0 -lang=c++`) to force a match.
3. **Pass all four gates.** The unit must stay `Object(Matching, ...)` in `configure.py`:

   | Gate | Command | Must show |
   |---|---|---|
   | Function bytes | `python3 tools/verify_unit.py <unit> --all` | `OK <SYMBOL> N/N` |
   | Whole DOL | `ninja build/GJXP51/main.dol && shasum -a 1 -c config/GJXP51/build.sha1` | `OK` |
   | No asm | `python3 tools/asmcheck.py <unit>` | 0 asm instructions |
   | Report | `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` | no regressions |

4. **Record what you learned**: a dated bullet with the measured score under `## Attempts`
   in the unit's `index.md`, and any reusable trick in the
   [compiler lever playbook](../analysis-notes/evidence/compiler-lever-playbook.md).
5. **Commit a verified change immediately**, with the gate results in the message.

### Commands for one unit

```bash
# Rebuild one unit and print its exact compile line
ninja build/GJXP51/src/game/<name>.o
ninja -t commands build/GJXP51/src/game/<name>.o | tail -1

# Diff a unit against retail
python3 tools/diff/objdiff_uni.py <unit>
```

You can also open the repository in [objdiff](https://github.com/encounter/objdiff)
(desktop or web) for an interactive side-by-side diff; `objdiff.json` is generated by the build.
