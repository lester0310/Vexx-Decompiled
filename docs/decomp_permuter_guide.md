# Local matching and symbol research

Use the local permuter for bounded compiler scheduling experiments after the
candidate's behavior and layout have been recovered. ObjDiff's fuzzy score is a
triage aid, not proof of equivalent behavior or a reliable automatic threshold.
The permuter runs on the local CPU; `-j` controls the number of local workers.
Do not use its network mode unless separately authorized.

## Requirements and policy

- Build the target object from the retail slice, e.g.
  `build/GJXP51/obj/game/<unit>.o`. Never substitute the source object from
  `build/GJXP51/src/` as the target. The permuter scores the target object's
  entire `.text`; use the unit object directly only when it contains exactly
  one complete function. Isolate a suite function and preserve its relocation
  information before using it as a target. `function.txt` selects the source
  function; it does not filter a multi-function target object.
- Use SN ProDG 3.9.3 and the project's `-O2 -G0` C++98 flags. The wrapper at
  `tools/decomp-permuter/compile.sh` uses the project compiler and includes.
- The permuter parses C with pycparser. It does not understand arbitrary C++
  classes, templates, headers or casts. For those cases, prepare and review an
  isolated, C-compatible function harness with the correct types and target;
  do not rely on automatic textual conversion to preserve semantics.
- `PERM_IGNORE(extern "C")` is a permuter directive that preserves C linkage
  in the compiled output while keeping its parser input C-compatible.
- Do not introduce inline assembly, register pins, or empty asm constraints in
  the candidate. Older examples using `LAUNDER`, `FENCE`, or `ALIGN_REG` do
  not satisfy this project's pure C++ rule even if they emit no instructions.

## Running an isolated session

Create a **new** session directory with `base.c`, `target.o`, `compile.sh`,
`settings.toml`, and optionally `function.txt`. `base.c` should contain one
reviewed function and the required C-compatible declarations. Symlink
`tools/decomp-permuter/compile.sh` into the session, and set the objdump path
in its settings. The session settings can start from
`tools/decomp-permuter/settings.toml`; use an absolute objdump path or ensure
`build/binutils` is on `PATH`.

Run from inside the session, since `--debug` writes debug files to its current
working directory:

```bash
python3 /absolute/path/to/Vexx-Decomp/tools/decomp-permuter/permuter.py \
  /absolute/path/to/session --debug --stack-diffs --no-ignore-branch-targets
python3 /absolute/path/to/Vexx-Decomp/tools/decomp-permuter/permuter.py \
  /absolute/path/to/session -j4 --stop-on-zero --stack-diffs --no-ignore-branch-targets
```

A local ProDG smoke run using the real `x_string_data` retail object produced
a baseline score of zero with this method. That verifies the setup for this
simple case; it does not establish that arbitrary C++ suites can be permuted
without a manual harness. Results are saved in session `output-*` directories.
Inspect candidates before applying them: random transformations can change
behavior. A score of zero is not a substitute for comparing linked bytes and
relocations. Keep the unit `NonMatching` until the entire configured unit is
verified, rebuild the DOL, and check its SHA-1.

`tools/search/permute.py` is a convenience wrapper for simple, self-contained
C-compatible units. It refuses an existing session, a missing retail target,
multi-function targets, includes, C++ casts/blocks, and assembly syntax instead of silently changing
meaning or overwriting results. More complex units need the manual workflow
above. A local wrapper smoke run against the retail `VRAM_GetRenderTargetSuggestedHeight`
object produced a baseline score of zero. For scoped instruction counts use `python3 tools/asmcheck.py <unit>`;
that checker ignores empty asm constraints, aliases and register pins, so a
separate source review is required for the pure C++ policy.

## PS2 symbol candidates

Generate a review-only cross-reference without modifying `symbols.txt`:

```bash
python3 archived/tools/map_ps2_gc_symbols.py --output /path/to/new-candidates.tsv
```

The tool never overwrites an existing output. `unique_exact_name` rows require
the same unique name in both inventories; they are anchors, not proof of an
identical implementation or signature. `ordered_interval_only` rows identify
PS2 symbols between neighboring increasing anchors. They do **not** assign a
PS2 name to a GameCube address. Reversed intervals, duplicate names, missing
anchors, changed platform code and ambiguous candidates need independent
analysis. The adjacent-anchor statistic printed by the tool is not a global
ordering guarantee. Review each proposed name against call sites, types and
retail disassembly before changing project symbols.
