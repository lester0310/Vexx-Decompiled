# actor_set_alpha & player_action_value — Byte-exact matches (2026-11-15)

## 1. Summary

Two units promoted from `NonMatching` to `Matching` with 100% byte verification:
- `game/actor_set_alpha.cpp` (`fn_800D6AB4` / `CActor::SetAlpha`): 132 bytes / 33 instructions (100% exact match).
- `game/player_action_value.cpp` (`fn_80251A60`): 112 bytes / 28 instructions (100% exact match).

Both units pass all four verification gates:
1. `tools/verify_unit.py <unit> --all` → `OK` on all functions.
2. `tools/asmcheck.py <unit>` → `0 asm instructions`.
3. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → exact DOL match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` → clean report update.

---

## 2. Lever Analysis

### A. `actor_set_alpha` (`fn_800D6AB4` / `CActor::SetAlpha`)
- **Residual:** Compiled frame was 24 bytes (`-0x18`) with 2 saved GPRs (`r30`, `r31`) and 1 saved FPR (`f31`). Retail allocated a 32-byte frame (`-0x20` / `-32(r1)`).
- **Mechanism:** Standard unused padding arrays (e.g. `float pad[2]`) did not expand the stack frame in this function because the compiler optimized unused non-address-taken locals away without reservation.
- **Solution:** Declaring an address-taken local `short pad; (void)&pad;` forces the local stack reservation and 8-byte alignment shift, expanding the frame from 24 to 32 bytes without emitting any code, matching retail's `stwu r1, -0x20(r1)` and stack save/restore offsets.

### B. `player_action_value` (`fn_80251A60`)
- **Residual:** Loop had an extra forward branch or mismatched loop termination logic, and the pointer indexing emitted base and index registers reversed (`lwz r0, 0x18(r3); slwi r9, r10, 4` vs retail `lwz r9, 0x18(r3); slwi r0, r10, 4`).
- **Mechanism:**
  1. The loop shape in retail is an iterative index scan:
     ```cpp
     int idx = -1;
     int i = 0;
     while (idx < 0 && i < handler->count) {
         if (handler->defs[i].action == action)
             idx = i;
         i++;
     }
     ```
  2. For the final lookup, writing `handler->states[idx].value` causes GCC to load the base pointer into `r0` and shift the index into `r9`. Taking the element reference `ActionState* s = &handler->states[idx]; return s->value;` forces `handler->states` to evaluate first into `r9` and index shift into `r0`, matching retail instruction-for-instruction.
