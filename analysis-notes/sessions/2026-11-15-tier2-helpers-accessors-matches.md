# Match Evidence: Tier 2 (Short Helpers & Accessors, 132B - 160B) Results

## Summary
- **Promoted Units (26 New Matches)**:
  1. `game/fn_80197e70.cpp` (`fn_80197E70`, 33 insns / 132 B)
  2. `game/fn_801990a8.cpp` (`fn_801990A8`, 33 insns / 132 B)
  3. `game/fn_801a4510.cpp` (`fn_801A4510`, 34 insns / 136 B)
  4. `game/fn_801a45f0.cpp` (`fn_801A45F0`, 34 insns / 136 B)
  5. `game/fn_801a9660.cpp` (`fn_801A9660`, 34 insns / 136 B)
  6. `game/fn_8019945c.cpp` (`fn_8019945C`, 35 insns / 140 B)
  7. `game/fn_801a4058.cpp` (`fn_801A4058`, 35 insns / 140 B)
  8. `game/fn_801a49bc.cpp` (`fn_801A49BC`, 35 insns / 140 B)
  9. `game/fn_801a4a48.cpp` (`fn_801A4A48`, 35 insns / 140 B)
  10. `game/fn_801a64a4.cpp` (`fn_801A64A4`, 35 insns / 140 B)
  11. `game/fn_801a6530.cpp` (`fn_801A6530`, 35 insns / 140 B)
  12. `game/fn_801a8928.cpp` (`fn_801A8928`, 35 insns / 140 B)
  13. `game/fn_801a89b4.cpp` (`fn_801A89B4`, 35 insns / 140 B)
  14. `game/fn_801a9d58.cpp` (`fn_801A9D58`, 35 insns / 140 B)
  15. `game/fn_801a9de4.cpp` (`fn_801A9DE4`, 35 insns / 140 B)
  16. `game/fn_801ac0f8.cpp` (`fn_801AC0F8`, 35 insns / 140 B)
  17. `game/fn_801b58fc.cpp` (`fn_801B58FC`, 35 insns / 140 B)
  18. `game/fn_801bce1c.cpp` (`fn_801BCE1C`, 35 insns / 140 B)
  19. `game/fn_801992fc.cpp` (`fn_801992FC`, 36 insns / 144 B)
  20. `game/fn_801a4778.cpp` (`fn_801A4778`, 36 insns / 144 B)
  21. `game/fn_801a4814.cpp` (`fn_801A4814`, 36 insns / 144 B)
  22. `game/fn_801a6080.cpp` (`fn_801A6080`, 36 insns / 144 B)
  23. `game/fn_801a6110.cpp` (`fn_801A6110`, 36 insns / 144 B)
  24. `game/fn_801a6204.cpp` (`fn_801A6204`, 36 insns / 144 B)
  25. `game/fn_801a6294.cpp` (`fn_801A6294`, 36 insns / 144 B)
  26. `game/fn_801a0114.cpp` (`fn_801A0114`, 39 insns / 156 B)

## Key Technical Breakthroughs & Compiler Levers
- **`char stack_pad[6]; (void)stack_pad;` Frame Lever**: Successfully unblocked a wide family of particle formula handlers (`fn_801a4510`, `fn_801a45f0`, `fn_801a9660`, `fn_801a49bc`, `fn_801a4a48`, `fn_801a8928`, `fn_801a89b4`, `fn_801a9d58`, `fn_801a9de4`, `fn_801a4778`, `fn_801a4814`, `fn_801a6080`, `fn_801a6110`, `fn_801a6204`, `fn_801a6294`, `fn_801990a8`). The pad guarantees exact 0x20 stack frame allocation and callee-saved register save offsets (`stmw r30`, `stfd f31`).
- **`fn_801a0114`**: `CRegion` point containment. Emitted retail's `li 1 / andi. / bne / li 0` flag test into `cr0` via two-arm assignment with zero arm first, combined with early `pos` pointer access to match instruction scheduling.
- **`fn_80197e70`**: Safe pointer unlink helper maintaining `r4/r29` lifetime with early pointer address hoisting across the unlink.
- **`fn_801b58fc` / `fn_801ac0f8`**: Discovered vector/array zeroing store permutations `(2, 1, 0)` and `(0, 1, 2, 3, 4)` to reproduce retail store issue scheduling.

## Blocked Units Cataloged (18 Units)
- `store-scheduling`: `fn_80198ccc`, `fn_8019ec60`, `fn_801b0078`, `fn_80194ca0`, `fn_80197cd8`.
- `register-matrix`: `fn_801a6930`, `fn_801958e8`, `fn_80199df8`, `fn_801a77a8`, `fn_801b36a0`, `fn_801a87bc`, `fn_8019863c`.
- `bool-idiom`: `fn_80196a84`, `fn_8019ed20`, `fn_80195978`, `fn_801955c8`.
- `frame-size`: `fn_80196d60`.
- `codegen` (temp stack spills): `fn_801895c8`.

## Verification Gates
- `tools/verify_unit.py` -> `OK` across all 26 units.
- `tools/asmcheck.py` -> `0 asm instructions` across all 26 units.
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `8b48e23a123a4a5509f5ee924bda11bfc780b76e` (Exact match).
- `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> Clean report update.
