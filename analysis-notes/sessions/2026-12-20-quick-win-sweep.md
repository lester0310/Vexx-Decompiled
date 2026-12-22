# Session 2026-12-20 — quick-win / small-unit sweep (no promotions)

Targets (from the request): the five smallest fresh single-function units and the four
small multi-function units. **Outcome: 0 promotions.** Every target is a real residual, not
a mis-score: each needs substantial reconstruction and/or a build-infrastructure change.
Detailed per-unit state below so the next session can execute without re-discovery.

## fn_80175754 — CPlayerObject::GrabCliff (closest, but blocked)

- Reconstructed from a 4/544 stub to a faithful structural recovery: **552/544, fuzzy
  58.9% → 90.9%**. Control flow, branch topology, call set and constants now match retail
  instruction-for-instruction except three items. Source + full write-up in
  `units/fn_80175754/index.md`.
- Residual = **+2 instructions**:
  - `stfd f30` / `lfd f30`: retail reloads its `0.0` Move argument into volatile `f2` after
    the first `CWallClimber::Move`; ours keeps `0.0` live in callee-saved `f30` because the
    argument is the `extern const float lbl_8027A4A8` pool symbol. Switching to a `0.0f`
    literal drops it to **540/544** and removes f30 (confirms the mechanism — playbook row
    "Retail reloads a constant after a call … ours reuses a callee-saved FPR"), **but** the
    literal lands in this unit's anonymous `.rodata`, not `lbl_8027A4A8`, so the data relocs
    no longer match.
  - Why the literal can't own `lbl_8027A4A8`: that slot sits mid-pool in the shared
    `auto_03_8027A33C_rodata` block (`0x8027A33C..0x8027A4D8`, 82 labels), which **is linked**
    (see `build.ninja` auto_*.o inputs). Carving the slot out for this unit would fracture the
    pool and risk the `build.sha1` gate. Only `fn_80175754.o` references these constants, so an
    ownership transfer is semantically safe but still needs pool/split surgery — left undone.
  - Plus one extra `li r3,0` (0x84C early-return doesn't tail-merge with the climber-fail
    return) and a missing retail `addi r11,r31,72` position base (ours uses direct offsets);
    these trade against the f30 pair.
- **Blocker class:** rodata-pool-shared-constant. Needs pool reorganisation or an unknown
  lever that forces a reload of an `extern const` across calls without a literal.

## The other single-function units — all need real reconstruction

| unit | verify | nature | note |
| --- | --- | --- | --- |
| `fn_801733d8` | 508/576 (70.7%) | FP-heavy turn-direction check (1oversqrt/acos/normalize); returns mode codes 1/230/231/232 | source already fairly complete; residual is FPR allocation — hard |
| `fn_80165618` | 556/620 (69.6%) | integer-heavy damage-apply (CDamageInfo/TakeDmg/OnHit); PS2 suggestion `CGenerator::Generate` conflicts with the 4-arg signature | diverges structurally — retail opens with float field test `self[4]==lbl_80276F8C`, frame `-232` (ours `-304`, different opening); needs faithful rebuild — best integer-side candidate |
| `fn_8016e2c8` | same 596 B size, only 46/149 insns | creature position update: two `Refresh` + a 4x4 matrix-transform + `SetPosition`/`RemovePublicSetting` | size matches but the transform formulation differs from retail's fmuls/fmadds order; FP archaeology |
| `fn_8019ef88` | 404/524 (49.3%) | `-mps-float` unit | furthest from match |

## The multi-function units — promotion needs every function

- `collision_subspace` (1.4%): `SetActors` **fixed this session** — corrected callee to
  `fn_8004FE84` = `CLevel::ListCollidingActors(CQuickVector<CActor>&, const Intersection::CBox&,
  int)` and added the vector clear (`m_pEnd = m_pBegin`). Now **12/15 insns**; residual is pure
  scheduler: retail stores the clear as `stw r0,4(r4)` reusing the `&m_pBegin` base register and
  orders `addi r4,r9,24` before `mr r5,r9` (ours swapped), and retail's symbol carries an `F`
  (`SetActors__18CCollisionSubspaceFRC6CLeveli`) marking `CLevel` forward-declared — ours lacks
  the `F`. Both are hard-matching / mangling items, not source-logic gaps. `fn_80122884` (344 B
  FP distance/region routine, calls `fn_0x8022DBB4`, `x_sqrt`) is still a `return true` stub — the
  hard half. Fixing `SetActors` alone does **not** promote the unit.
- `smem` (31.6%, 7 fn): **our reconstruction is an oversimplified naive-stack guess and does not
  reflect retail.** Retail's functions are far larger (`InitializeSection` 328 B vs our 144 B;
  `SMEM_StackAlloc` 320 B vs our 140 B) and integrate `__dt__8CPosTypeFv`, `ENG_BeginRenderMode`,
  `fn_801386E4`, elaborate `StatSMemAvailable`/`StatSMemStackUsed` float clamping, twelve
  `lbl_802588A0..D4` rodata float constants, and **external** globals `_s_ActiveSection`,
  `_s_StackTop`, `_s_TopMarker`, `s_Marker`, `s_BufferPoint` (our source instead defines different
  local `s_SMEM*` globals and calls `ENG_WaitForGraphicsSynch`). Faithful rebuild = deep RE of
  those globals/constants. PS2 names: `fn_8000DB34`=`SMEM_KillModule__Fv` (high),
  `fn_8000DFA0`≈`TEXT_InitModule` (low). All 7 must match.
- `text_console` (20.2%, 4 fn): `TEXT_PrintStringAt` is **97.7%** (closest single function in
  the whole list) but the other 3 (`fn_8000DC6C/DEDC/DFA0`) are 0%. All 4 must match.
- `x_string_ctors` (0.0%, 8 fn): all `x_std::string` ctors + `x_format`; implemented but
  **undersized** (e.g. `fn_80015058` substring-ctor 144 B vs retail 572 B). Hardest.

## Recommended next actions (ranked)

1. `text_console` / `TEXT_PrintStringAt` (97.7%): pull its objdiff; the residual is likely one
   or two instructions — the cheapest path to a matched *function* (still not a unit promotion
   until the other 3 land).
2. `fn_80165618`: faithful integer-side reconstruction (best odds of a full single-function
   promotion).
3. `fn_80175754` rodata-pool surgery only if the DOL-SHA risk is accepted and the auto-pool
   generator is understood.
4. ~~`collision_subspace::SetActors` callee fix~~ — **done this session** (12/15; residual is
   scheduler store-addressing + the `F` mangling marker, i.e. hard-matching items).

## Tooling notes discovered this session

- PS2 reference `tools/ref/vexx_ps2/XXXX_123.45_PS2` is an **unstripped MIPS ELF**; its symbol
  table gives real names (used for GrabCliff and the helper identities). macOS `objdump` cannot
  disassemble it (no MIPS target); a capstone venv works but section→file-offset mapping is
  unreliable, so prefer the GC retail disassembly as ground truth.
- `report.json` `units[].functions[]` carries per-function fuzzy % — useful for spotting the
  closest individual function (e.g. `TEXT_PrintStringAt` 97.7%).