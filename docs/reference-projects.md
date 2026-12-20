# Reference projects

External decompilation projects kept for comparison. They live in
`tools/ref/`, which is **git-ignored** (`.gitignore`), so each clone must fetch
them separately. Agents must check here before guessing at SDK layouts,
compiler flags or matching conventions.

| Path | Upstream | Useful for | Read first |
|---|---|---|---|
| `tools/ref/re4/` | adonis-singh/re4 (G4BE08) | Working GC matching setup under ProDG 3.9.3; `ngccc.py` ports its flow. `docs/matching.md`, `docs/unit-notes.md`, `config/G4BE08/` | `docs/matching.md` |
| `tools/ref/sims2_decomp/` | natebag/Sims2DECOMP | Same compiler (SN ProDG 3.9.3 via wibo); scheduling flags, vtable ordering, SDA externs. Has its own `CLAUDE.md` with honesty rules for what counts as "matched" | `CLAUDE.md`, `CONTRIBUTING.md` |
| `tools/ref/dolsdk2001/` | doldecomp/dolsdk2001 | Clean SDK headers (`card`, `gx`, `dvd`, `pad`, `os`, `ai`) and struct layouts such as `DVDFileInfo` | `include/` |
| `tools/ref/turok_pc/` | thejunkman9000/TurokEvolutionPC | Turok: Evolution PC reconstruction; engine class layouts | `README.md`, `analysis/` |

## How to use them

- Cite the path and file in evidence notes, e.g.
  `tools/ref/sims2_decomp/CLAUDE.md#what-matched-means`.
- Code from the open decompilation projects (`re4`, `sims2_decomp`, `dolsdk2001`,
  `turok_pc`) may be reused only as their licenses allow, and only after a
  verified byte match on Vexx (see the honesty rules in `AGENTS.md`).
- Record useful findings as lever entries in
  `analysis-notes/evidence/compiler-lever-playbook.md`, not in a new note.
- Setup on a new clone: re-clone each upstream into `tools/ref/<name>/`:

  ```bash
  git clone https://github.com/adonis-singh/re4 tools/ref/re4
  git clone https://github.com/natebag/Sims2DECOMP tools/ref/sims2_decomp
  git clone https://github.com/doldecomp/dolsdk2001 tools/ref/dolsdk2001
  git clone https://github.com/thejunkman9000/TurokEvolutionPC tools/ref/turok_pc
  ```
