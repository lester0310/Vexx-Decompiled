# 2026-12-18: six promotions from the 81% shortlist

Promoted (all gates: verify_unit OK, asmcheck 0, DOL SHA OK, dashboard):
fn_80170d80 220/220, fn_80175bfc 394/394, fn_8015d670 134/134, fn_8019f818 146/146,
WallInFrontOfPlayer 88/88, fn_80160b68 314/314. Each unit's `index.md` has the details.

Near-matches left as NonMatching (best source committed, `-mps-float` recorded in configure.py):
fn_8016b6c0 371/375, fn_8019f37c 212/234, fn_80167640 122/128 (also needs a sym_fixups entry
`Initialize__10CGeneratorFv -> CGenerator::Initialize`), fn_8015c108 size 640/636 (needs split
`.rodata 0x80275368-0x80275388`), fn_8019c594 94/120 (needs split `.rodata 0x8027D660-0x8027D670`),
fn_8019dff0 120/131, and fn_8015abe8 (diagnosis only).

## Cross-unit findings

- **Rodata ownership was the last blocker on four of the six.** Once the code matched, the only
  differences were `lfs`/`lfd` relocations to our `.rodata+N` instead of retail `lbl_…`. The fix
  is a `.rodata` split line plus float literals in source order. Check first that no other
  function references the labels.
- **Literal vs `extern const float` changes codegen.** A literal constant is rematerialised after a
  call/join (retail reloads it); an `extern const` pseudo is kept in a callee-saved FPR. The
  choice also changes loop hoisting and FPR assignment. An address in 0x8031xxxx (data/bss) must
  be a *non-const* `extern float`: const marks the load unchanging and lets sched move it.
- **ngcld input limit.** Promoting a unit can split a 4–5-object retail run in the link chunker
  and push ngcld over ~2000 inputs, which shows up as a `Bus error: 10` at LINK.
  `tools/project.py` now also merges 3-object runs with no auto bss/data/rodata objects.
  Merging all 3-runs breaks the DOL hash.
- **Shared `$TMPDIR`.** Parallel agents overwrote each other's helper scripts there (one silently
  dropped `-mps-float`). Give each agent its own `mktemp -d`.
