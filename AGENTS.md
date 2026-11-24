# Agent notes — Vexx-Decomp (GJXP51)

## What this project is

Phase 2 decompilation of Vexx (GJXP51 / EU): recover functions as pure
ISO C++98 source and promote a unit to `Object(Matching, ...)` only after
relocation-aware byte verification.

## Invariants

- New or edited game source is pure C++98: **no inline asm, no register pins
  (`register ... asm("rN")`), no empty asm constraints.**
- Compile with the stock SN ProDG 3.9.3 toolchain via `tools/ngccc.py`
  (`-O2 -G0 -lang=c++`). Do not change the build flags to force a match.
- A unit is matched only when all gates pass:
  - `python3 tools/verify_unit.py <unit> --all` → `OK <SYMBOL> N/N`
  - `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1`
    → `8b48e23a123a4a5509f5ee924bda11bfc780b76e`
  - `python3 tools/asmcheck.py <unit>` → 0 asm instructions
  - `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py`
- Do not modify the untracked `GC source code/` tree.
- **Never run `git checkout` / `git restore` / `git reset` / `git stash` on
  `configure.py` or `config/GJXP51/splits.txt` while work is uncommitted.**
  They hold the shared promotion set and split definitions; a whole-file revert
  silently demotes every uncommitted `Object(Matching, ...)` unit. Undo only the
  intended hunks, and **commit a verified promotion immediately** — see
  [`analysis-notes/evidence/matching-regression-configure-checkout-2026-11-20.md`](analysis-notes/evidence/matching-regression-configure-checkout-2026-11-20.md).

## Stuck on a near-match? Read these first

1. **[`analysis-notes/evidence/compiler-lever-playbook.md`](analysis-notes/evidence/compiler-lever-playbook.md)**
   — symptom → verified source-lever index (diamond collapse, prologue `mr`
   order, frame padding, `cror` guards, FPR allocation, `.rodata` ownership),
   with minimal templates and pass-order references. **Start here.**
2. [`analysis-notes/evidence/fn_80196f8c-match-2026-11-13.md`](analysis-notes/evidence/fn_80196f8c-match-2026-11-13.md)
   — the three high-value levers in full: shared function-scope `tmp`,
   separate `container3` + `return v3`, two-argument helper call.
3. [`analysis-notes/evidence/fn_801a7a48-rescue-2026-11-13.md`](analysis-notes/evidence/fn_801a7a48-rescue-2026-11-13.md)
   — rescue-brief format for an open unit (FPR `f30`/`f31` allocation), with
   the allocator priority math and ranked experiments.
4. [`analysis-notes/evidence/blocked-registry.md`](analysis-notes/evidence/blocked-registry.md)
   — live list of blocked units, classes, and current counts.
5. [`analysis-notes/evidence/near-match-triage-2026-11-12.md`](analysis-notes/evidence/near-match-triage-2026-11-12.md)
   — bool-idiom/`cror` class, store scheduling, and the permuter C-mode
   recipe.
6. [`docs/sn_gcc_matching_guide.md`](docs/sn_gcc_matching_guide.md) —
   historical matching guide. Its asm/register-pin examples are for research
   only and must not be copied into game source.

## Diagnostic commands & triage tools

```bash
# Prior art search (check ruled-out pad/frame/vector permutations first)
grep -l <unit> analysis-notes/candidates/next-five-2026-11-19/*.json

# 1. Fast unified diff of retail vs local build
python3 tools/objdiff_uni.py <unit>

# 2. Relocation-normalized side-by-side diff (survives branch/label/offset drift)
python3 tools/objdiff_side.py build/GJXP51/obj/game/<unit>.o <candidate>.o

# 3. Parallel candidate shape prober (writes to /tmp/opencode/cands/, scores via verify_unit)
python3 tools/probe_shapes.py <unit> <candidate.cpp>

# 4. RTL / allocator dumps (global, local, flow, sched1, combine, raw)
/tmp/opencode/dumpcc.sh <candidate.cpp> -dg -dl -df -dS -dc -dr
# 5. Export comprehensive stub bundles (symbols, rodata floats, disassembly, diffs)
python3 tools/dump_stub_bundle.py <output_bundle.md> <unit1> [unit2 ...]
```

Useful dump reads: `x.i.greg` (`;; N regs to allocate`, dispositions,
conflicts), `x.i.lreg` (`Register N used R times across L insns` =
`REG_N_REFS`/`REG_LIVE_LENGTH`, plus RTL birth/death), `x.i.flow` (pre-combine
RTL), `x.i.sched` (prologue/store-order swaps).

## When you find a new lever

Document it, don't just patch the unit:

1. Add a symptom row and a short mechanism section to
   `analysis-notes/evidence/compiler-lever-playbook.md`.
2. Write a dated evidence note in `analysis-notes/evidence/`.
3. Update `blocked-registry.md` / `blocked-registry.json`.
4. Keep changes incremental and commit with the verification result in the
   message.
