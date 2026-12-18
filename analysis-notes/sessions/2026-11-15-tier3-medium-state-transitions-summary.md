# Match Evidence: Tier 3 (Medium / State Transitions, 164B - 240B) Results

## Summary
- **Total Units Investigated**: 66 units
- **Units Matched & Promoted (11 Units)**:
  1. `game/fn_80197b68.cpp` (`fn_80197B68`, 44 insns / 176 B)
  2. `game/bosses_csumo_801b3f54.cpp` (`Bosses::CSumo::EnterTauntMode`, 45 insns / 180 B)
  3. `game/fn_801a3cb8.cpp` (`fn_801A3CB8`, 47 insns / 188 B)
  4. `game/fn_801a3d74.cpp` (`fn_801A3D74`, 47 insns / 188 B)
  5. `game/fn_80171bec.cpp` (`fn_80171BEC`, 49 insns / 196 B)
  6. `game/fn_8015ecd8.cpp` (`fn_8015ECD8`, 54 insns / 216 B)
  7. `game/fn_801a34c4.cpp` (`fn_801A34C4`, 54 insns / 216 B)
  8. `game/fn_801a359c.cpp` (`fn_801A359C`, 54 insns / 216 B)
  9. `game/fn_801b05a0.cpp` (`fn_801B05A0`, 54 insns / 216 B)
  10. `game/fn_801afc98.cpp` (`fn_801AFC98`, 59 insns / 236 B)
  11. `game/fn_80172ca8.cpp` (`fn_80172CA8`, 60 insns / 240 B)

## Key Technical Breakthroughs & Compiler Levers
- **`fn_80171bec`**: Unblocked from historical Wave 13 blocker. 0x30 stack frame forced via `struct Pad { char bytes[3]; } p;`. Eager store scheduling of `stfs f31` after `AddPhysics` broken by routing field assignment through inline `vec.Set(...)`, creating register dependence on `this` (`r11 = r1 + 8`) that restores retail instruction order.
- **`bosses_csumo_801b3f54`**: Unmangled retail symbol fixup mapped in `tools/sym_fixups.json` for `Bosses::CSumo::EnterTauntMode`.
- **`fn_80197b68`**: `vector3::operator+=` inlined with explicit fallback reproducing register allocation (`r6/r5/r7`, `f11/f12/f13`).
- **`fn_801a3cb8` & `fn_801a3d74`**: Particle formula handler evaluations matching exact 0x38 frames with `float stack_pad[4];`.
- **`fn_8015ecd8`**: Buffer management routine matching 0x30 frame with `char stack_pad[16];`.
- **`fn_801a34c4` & `fn_801a359c`**: Particle formula handlers matching 0x30 frames with `char stack_pad[20];`.
- **`fn_801b05a0`**: Double vtable dispatch with pointer local `const float* threshold = &lbl_802815F8`.
- **`fn_80172ca8` & `fn_801afc98`**: Unused stack locals (`char pad[3];`) preserving 32-byte and 48-byte frames.

## Verification Gates
- `tools/verify_unit.py` -> `OK` across all 11 units.
- `tools/asmcheck.py` -> `0 asm instructions` across all 11 units.
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `8b48e23a123a4a5509f5ee924bda11bfc780b76e` (Exact match).
- `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> Clean report update.
