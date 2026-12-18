# `CGameHUD::Initialize`

- Target: `0x8015A5D0`, 4 bytes
- Source: `src/game/cgamehud_initialize.cpp`
- PS2 symbol evidence: `Initialize__8CGameHUDFv` in
  `analysis-notes/runs/root-data/vexx_ps2_funcs.tsv`
- Result: the existing standalone ProDG object is a relocation-free `blr`
  matching the retail DOL exactly.
- Verify: `python3 analysis-notes/runs/evidence-data/cgamehud-initialize-match.py`

The source now uses the PS2 ABI symbol spelling. Its object predates that
identifier edit, so a fresh ProDG compile is still needed to confirm the
emitted symbol. `wibo` is blocked in this container by `Bad system call`.
