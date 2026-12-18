# fn_80195a54 & fn_80195cac — Byte-exact matches (2026-11-15)

## 1. Summary

Two companion units promoted from `NonMatching` to `Matching` with 100% byte verification:
- `game/fn_80195a54.cpp` (`fn_80195A54`): 112 bytes / 28 instructions (100% exact match).
- `game/fn_80195cac.cpp` (`fn_80195CAC`): 100 bytes / 25 instructions (100% exact match).

Both units pass all four verification gates:
1. `tools/verify_unit.py <unit> --all` → `OK` on all functions.
2. `tools/asmcheck.py <unit>` → `0 asm instructions`.
3. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → exact DOL match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` → clean report update.

---

## 2. Lever Analysis

### A. Vector store ordering in `fn_80195a54`
- Retail initializes the physics velocity vector at `phys + 0x1C` in the order:
  `stfs f0, 4(r9)` (y), `stfs f0, 8(r9)` (z), `stfs f0, 0x1c(r10)` (x).
- Writing the source structure assignments as `v->z = zero; v->y = zero; v->x = zero;` causes GCC's Haifa scheduler to interleave the `addi r9, r10, 0x1c` offset address calculation and schedule `v->y` (at `+4(r9)`), `mr r3, r31`, `v->z` (at `+8(r9)`), and `v->x` (at `+0x1c(r10)`), reproducing retail's instruction stream byte-for-byte.

### B. Safe list `empty()` check & virtual dispatch in `fn_80195cac`
- `fn_80195cac` evaluates `if (self->ae0 < self->520 || safe_list_empty(self + 0xAC4) == 1)`:
  - If true, calls virtual method `*(Func*)(vtbl + 0x264)` with `this + *(short*)(vtbl + 0x260)` and argument `1`.
- The retail relocation targets `empty__Q25x_std66list<17safe_ptr,Q25x_std30allocator<17safe_ptr>>CFv`. Using `safe_list_empty` and adding an entry in `tools/sym_fixups.json` for `fn_80195cac.o` links cleanly and matches 25/25 instructions.
