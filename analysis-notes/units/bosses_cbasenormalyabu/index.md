---
unit: game/bosses_cbasenormalyabu
symbol: Bosses::CBaseNormalYabu::Update
status: blocked-split
score: 249/253
updated: 2026-12-18
levers: []
---

# bosses_cbasenormalyabu

## Summary

`Bosses::CBaseNormalYabu::Update` (0x801B6978..0x801B6D6C, 1012 B). Currently at **249/253** (exact 1012/1012 B, 0 asm instructions). All 253/253 instructions match retail codegen verbatim; only the 4 `floatsidf2` relocation instructions (`0x34e`, `0x356`, `0x35e`, `0x372`) differ because `config/GJXP51/splits.txt` does not yet assign the 8-byte-aligned `.rodata` range `0x802822E0..0x802822F0` to this unit.

## Attempts

- 2026-12-18 (codegen 100% solved, 249/253): Resolved all 4 codegen blockers in pure ISO C++98 (0 asm):
  1. **`r28`/`r29` swap (`self` vs `list`)**: Passing `self + 0x5D4` directly to `begin_list_safe`, `end_list_safe`, and `fn_80254D28` (no `void* list` local) creates a block-8 `local-alloc` pseudo (`r110`) assigned `r29` immediately after `&it` (`r109` → `r30`), forcing `self` (`r82`) to `r28` and giving hoisted `list` (`r295`) preference `r29` (`190/253` → `mis=45`).
  2. **`dx` before `dz`**: Swapping `dx`/`dz` source order matched insns 163–164 (`mis=45` → `mis=43`).
  3. **Guarded-read `cr7` + `mr r11,r0` in both blocks**: Using `extern const float lbl_802822CC..lbl_802822F0` (`mis=43` → `mis=38`) and sharing `char* tmp = self;` across `obj1`/`missing1`/`first1` + `ReadModeS(self)`, `obj2`/`missing2`/`first2` + `ReadModeS(self)`, and `tmp = self + 0x5D4;` inside the size check matched both guarded-read blocks 100% (`mr r11,r0` × 2, `cr7`, short-circuit) (`mis=38` → `mis=33`, `238/253`).
  4. **8-byte stack gap at `24..31(r1)`**: Splitting the `bosses_cnormalyabu1_801b7fc0` spacer idiom — declaring `long long spacer; int _a = 0, _b = 0;` at function top and using `_a = _b + ((char*)&spacer)[4]; _b = _a;` before `fn_801C4A18` — lets `purge_addressof` place the 8-byte slot at `24..31(r1)`, yielding exact `erg=8`, `it=12`, `end=16`, `eret=20`, `dbl=32`, `stmw=r28@40`, `stfd=f31@56`, `frame=-64` (`238/253` → **`249/253`**, `first@034c`).
  - Also tested authentic `x_std::list`/`CActorInfoList` template wrapper (`253 insns`, `mis=68`), placement-new `IteratorFrame`, iterator ctors/dtors, `do{}while(0)` wrappers, and manual `union`-based `extern const double lbl_802822E0/E8` conversions (`252–254 insns`, `mis=48–73`, different scheduling from `floatsidf2`).
  - Verification: `ninja build/GJXP51/src/game/bosses_cbasenormalyabu.o` succeeds; `tools/verify_unit.py game/bosses_cbasenormalyabu --all` reports `FAIL Bosses::CBaseNormalYabu::Update 249/253 first@034c reloc=None/None`; `tools/asmcheck.py game/bosses_cbasenormalyabu` reports `0 asm instructions`.
- 2026-12-18 (paused): baseline confirmed at 190/253 (exact 1012/1012 B). Tested `.rodata` ownership split, `ReadMode` short-circuiting, stack-slot layout, and `r28`/`r29` (`self` vs `list`) register-swap shapes in `$TMPDIR` with `-dl -dg` dumps (`cc1plus-dump.sh`). No net improvement; `.rodata` split reverted cleanly and `src/game/bosses_cbasenormalyabu.cpp` left at 190/253.

## Blockers

- **Remaining blocker (requires `config/GJXP51/splits.txt` edit, outside worker ownership)**: Our compiled `.rodata` section is **exactly 16 bytes, 8-byte aligned** (`43300000 00000000 43300000 80000000`), matching retail `lbl_802822E0` (`0x802822E0`, size `0x8`, align `8`) and `lbl_802822E8` (`0x802822E8`, size `0x8`, align `8`). Unlike the earlier misaligned `0x802822CC..0x802822F4` split, adding only:
  ```text
  .rodata     start:0x802822E0 end:0x802822F0
  ```
  under `game/bosses_cbasenormalyabu.cpp:` in `config/GJXP51/splits.txt` is 8-byte aligned (`0x802822E0 % 8 == 0`) and maps the 4 remaining relocation sites (`0x34e`, `0x356`, `0x35e`, `0x372`) to `.rodata` / `.rodata+0x8` so `tools/verify_unit.py game/bosses_cbasenormalyabu --all --allow-section-symbols` should pass `OK Bosses::CBaseNormalYabu::Update 253/253`.

## Resolved Blockers

- **`r28`/`r29` swap (`self` vs `list`)**: Resolved by passing `self + 0x5D4` directly (creating block-8 `local-alloc` `r29` for `list` before `global-alloc` assigns `r28` to `self`).
- **8-byte stack gap at `24..31(r1)`**: Resolved via split `long long spacer; int _a = 0, _b = 0;` (declared at function top, `_a = _b + ((char*)&spacer)[4]; _b = _a;` before `fn_801C4A18`).
- **Guarded-read `cr7` + `mr r11,r0` pattern**: Resolved via shared `char* tmp = self;` across `obj1`/`obj2` and `tmp = self + 0x5D4;` in the size check, plus `ReadModeS(self)`.
- **`.rodata` float constants `lbl_802822CC..D8`, `lbl_802822F0`**: Kept as `extern const float` symbols so only the two 8-byte-aligned `floatsidf2` doubles occupy `.rodata`.
- **`dx`/`dz` order**: Swapped to `dx` before `dz`.

## Sources

- retail `build/GJXP51/obj/game/bosses_cbasenormalyabu.o`
- source `src/game/bosses_cbasenormalyabu.cpp`
