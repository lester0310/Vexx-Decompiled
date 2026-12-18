# Match Evidence: Batch 3 Results (10 Units Promoted)

## Summary
- **Promoted Units (10)**:
  1. `game/fn_801b01d0.cpp` (`fn_801B01D0`, 27 insns / 108 B)
  2. `game/fn_801995ac.cpp` (`fn_801995AC`, 28 insns / 112 B)
  3. `game/fn_801a4300.cpp` (`fn_801A4300`, 28 insns / 112 B)
  4. `game/fn_801a97e0.cpp` (`fn_801A97E0`, 28 insns / 112 B)
  5. `game/fn_801ab274.cpp` (`fn_801AB274`, 28 insns / 112 B)
  6. `game/fn_801ac20c.cpp` (`fn_801AC20C`, 28 insns / 112 B)
  7. `game/fn_80197574.cpp` (`fn_80197574`, 29 insns / 116 B)
  8. `game/fn_80198adc.cpp` (`fn_80198ADC`, 29 insns / 116 B)
  9. `game/fn_801a9394.cpp` (`fn_801A9394`, 29 insns / 116 B)
  10. `game/fn_801a9850.cpp` (`fn_801A9850`, 29 insns / 116 B)

## Key Technical Breakthroughs
- **`fn_801b01d0`**: Multi-stage boolean predicate materialization inside inline helper (`int r11 = 1; if ((actor->flags & 8) == 0) r11 = 0; if (r11) r0 = actor; else r0 = 0;`), zeroing target float with `lbl_802815E0` before forwarding call.
- **`fn_801995ac`**: State owner query with exact `fcmpu; cror un, eq, lt; bns` float compare sequence.
- **`fn_801ab274`**: Subsystem init with two 3D vectors zeroed with opposing register-death ordering (`v1` x, y, z; `v2` z, y, x).
- **`fn_801ac20c`**: Safe pointer unlinking & state reset; hoisted `int zero = 0` into `r29` across calls and inverted float store to match compiler's register death order.
- **`fn_80197574`**: List safe pointer insertion with `safe_ptr` temporary construct/destruct and `push_back`.
- **`fn_80198adc`**: Actor physics initialization with conditional `AddPhysics` call and vector zeroing.
- **`fn_801a4300` / `fn_801a97e0` / `fn_801a9394` / `fn_801a9850`**: Four particle formula handlers matching exact 0x20 frames via `char stack_pad[6];`.

## Blocked Units Cataloged
- `fn_801b2c84` (23/28): Closed class — retail `subfic/adde` bool idiom into CR7 (`subfic r10, r9, 0; adde r0, r10, r9; cmpwi cr7, r0, 0`).

## Verification Gates
- `tools/verify_unit.py` -> `OK` across all 10 units.
- `tools/asmcheck.py` -> `0 asm instructions` across all 10 units.
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `8b48e23a123a4a5509f5ee924bda11bfc780b76e` (Exact match).
- `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> Clean report update.
