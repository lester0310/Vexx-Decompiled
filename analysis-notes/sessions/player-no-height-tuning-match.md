# `CPlayerObject::NoHeightTuningOnJump`

- Target: `0x80196F7C`, 16 bytes
- Source: `src/game/player_jump_tuning.cpp`
- PS2 symbol evidence: `NoHeightTuningOnJump__13CPlayerObjectFv` in
  `analysis-notes/runs/root-data/vexx_ps2_funcs.tsv`
- Result: the existing standalone ProDG object has no relocations and its 16
  `.text` bytes match the retail DOL exactly.
- Verify: `python3 analysis-notes/runs/evidence-data/player-no-height-tuning-match.py`

The source now uses the ABI symbol name while preserving the verified body.
The object predates that identifier-only edit; a fresh ProDG compile is needed
to confirm the symbol spelling in the emitted object. `wibo` is currently
blocked in this container by `Bad system call`.
