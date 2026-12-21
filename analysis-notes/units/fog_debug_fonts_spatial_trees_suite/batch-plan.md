---
unit: game/fog_debug_fonts_spatial_trees_suite
type: batch-plan
updated: 2026-12-21
target: ~315/350 (90%)
current: 200/350 (batch 19)
---

# Batch plan — span 9 monolith → ~90%

Span 9: 0x801236B8 – 0x8013890C, 350 functions, 86,612 B.

## Where we are

- **136/350 byte-exact** (103 committed at `8177fa3`; +30 batch 8 committed at
  `ab64702`; +2 batch 9 at `fde5641`; +1 batch 10 at `35646b8`). `verify_unit.py --all` =
  136 OK / 214 FAIL;
  `asmcheck.py` = 0 asm instructions. Baseline was 3/350 (trivial 4 B `blr`
  stubs); reconstruction started from 43/350 and this run advanced it to
  133/350 over eight rounds (see Progress log below).
- Round 7 done: Tier C accessors/ctors, 11 funcs → 103/350. Levers: *loaded
  compare value doubles as the first call arg* (fn_80130548, Render), *inverted
  condition flips the fall-through polarity* (PrintDumpInfo__FPCc,
  FirstActorByName), *result pseudo for li-before-branch / single exit*
  (CCompiledTextPart::Get, fn_80123FC0/fn_801272FC/fn_8012E640/fn_80129AC0),
  safe-name `extern "C"` wrappers + sym_fixups renames for retail `::` names
  (CFonts::__ct, CCompiledTextPart::Get); Next__17CCompiledTextPartCFv was
  round-6 code and verifies in this build.
- Round 7 near-misses left stubbed for re-probe: fn_8013429C 16/17 (lbzx
  operand order r9,r8 vs r8,r9), __ct__7CEffectFv 16/18 + fn_8013058C 14/18
  (addi r3/r4 interleave with the stores), fn_8012BD28 15/18 (addi hoist),
  Reset__8x_bitmapFv 76/72 (extra zero pseudo), fn_8012E2C8/E310 13/18
  (r9/r10/r11 allocation), SetupRenderTargetBitmap 2/19 (store-order + lhz
  schedule), fn_8013877C 56/68 (rotated walk-to-tail), fn_8013011C 16/19
  (float/int load order). Plus the 3 carried-over near-misses
  (`__ct__16CTumblingPhysicsFv` best 44/40; `fn_8012D97C` best 7/10;
  `LocateNode__20CNamedItemSearchTree…` 52/48 — r11+copy base-allocation
  wall). FP watch-items (fn_80126510/fn_8012B010/fn_80130224, x_log10/x_cos/
  x_acos/x_tan) and the virtual-call thunk fn_80124350 remain.
- Remaining: **214 stubs**. To reach 90% (315): need **~179 more** of the
  remaining 214; skip budget ≤ ~35. Batch 8 consumed most of the remaining
  Tier C fresh stubs; the software-sqrt trio (x_sqrt__Ff, fn_80136470,
  x_1oversqrt__Ff) is parked as FP watch-items.

## Remaining inventory by size tier

| Tier | Bytes   | Count | Character |
|------|---------|-------|-----------|
| A    | ≤32     | 5     | trivial accessors / ctors |
| B    | 33–64   | 52    | accessors, `__nw`/`__nwa`/`__builtin_delete`, `x_Init`/`x_Kill`, `x_log10`/`x_cos`/`x_acos`/`x_tan`/`x_sqrt`, tree `Find` |
| C    | 65–128  | 64    | `CNamedItemSearchTree`/`CActorTree`/`CEffect`/`x_bitmap`, `x_1oversqrt`/`x_sqrt` |
| D    | 129–256 | 82    | named member fns (`CFog`/`CTreeFile`/`CHotPoints`/`CCompiledTextPart`), `x_atan`/`x_ceil`/`x_floor`/`x_ModAngle`/`x_asin`/`x_ldexp` |
| E    | >256    | 91    | `x_` math library (`x_sin`/`x_pow`/`x_log`/`x_atan2`/`x_sincos`/`x_fmod`/`x_round`), memory mgr, large `fn_80xxxx` |

Full per-function lists are regenerable from the source headers + retail asm
(`auto_01_801236B8_text.s`); the tier tables above are the working index. Note:
the tier counts are from the 43/350 starting point and are now stale — Tier A
(5) and most of Tier B were consumed by rounds 1–6, and round 7 (`8177fa3`)
took 11 more from Tier C; regenerate before planning the next round.

## Progress log

| Commit | Round | Funcs | Score | Contents |
|--------|-------|-------|-------|----------|
| (baseline) | — | — | 3/350 | trivial 4 B `blr` stubs only |
| (pre-run) | earlier | +40 | 43/350 | reconstruction start point |
| `90e6fdf` | 1 — Tier A | 5 | 48/350 | trivial accessors / ctors |
| `5ef7c73` | 2 r1 — Tier B memory | 11 | 59/350 | allocators + memory cluster |
| `aac59a1` | 2 r2 — Tier B wrappers | 12 | 71/350 | wrappers + `.bss` accessors |
| `02715f9` | 2 r2b | 1 | 72/350 | `fn_80134420` (global-store reference-order lever) |
| `8555f4f` | 2 r3 — near-miss | 2 | 74/350 | `fn_8012E77C`, `fn_8013046C` carried-over fixes |
| `16345cb` | 2 r4 — cross-unit | 6 | 80/350 | `Initialize__23CCompiledTextFileParserFv`, `fn_8012AFD0`, `fn_80126744`, `fn_801272C8`, `fn_80127768`, `fn_8012BAF8` |
| b2f3284 | 5 — conditional-delete | 2 | 82/350 | `fn_80125990`, `fn_8012E6E4` + in-unit Render symfix rename |
| ed8d32b | 6 — Tier B remainder | 10 | 92/350 | fn_8012595C, fn_80126558, fn_8012A448, fn_8012A6B0, Find, CActorInstanceValues::__ct/ResetValues, CMaterialList::__ct, AddEffectItem, fn_8012757C (loop lever) |
| 8177fa3 | 7 — Tier C accessors/ctors | 11 | 103/350 | fn_80130548, PrintDumpInfo, Render, fn_80129AC0, CFonts::__ct, fn_80123FC0, fn_801272FC, fn_8012E640, FirstActorByName, Next__17CCompiledTextPartCFv, CCompiledTextPart::Get |
| ab64702 | 8 — Tier C + near-miss re-probes | 30 | 133/350 | fog setters, Clear__7CEffectFv, fn_8012BC1C, fn_8012E724, fn_8012F5F0, fn_80130488, fn_801304F0, fn_8013027C, __ct__17CBoxCollisionPartFv, FindEnumeration/FindProperty, fn_801306B4, fn_801313F8, fn_80134084, fn_801342E0, fn_80134448, fn_801387C8, fn_8013882C, fn_8012E2C8/E310, fn_8013058C, fn_8012BD28 |
| fde5641 | 9 — buffer-reset + byte-pack | 2 | 135/350 | fn_80124038 (nested-guard 7-buffer reset, 0xFFFF lever), fn_8013429C (base-pointer add-operand-order lever) |
| 35646b8 | 10 — fog preserve-setter | 1 | 136/350 | fn_801262E0 (volatile-load lever: pin preserve loads above the a-store) |
| (uncommitted) | 11 — Tier B/C/D sweep | 17 | 153/350 | fn_80124350, fn_801245C4, Apply__4CFogCFv, fn_80126510, fn_80126780, fn_801268A8, fn_80129A44, fn_8012A628, fn_8012B010, fn_8012E4C8, Add__20CNamedItemSearchTreeFPCcRb, fn_80130224, fn_8013624C, x_log10__Ff, x_cos__Ff, x_tan__Ff, x_acos__Ff |
| (uncommitted) | 12 — Tier D (148–168 B) | 8 | 161/350 | CActorInstanceValues::SetValue, fn_80126F20, fn_80129B0C, fn_8012BC80, fn_8012D84C, RemoveLargest__Q220CNamedItemSearchTree5CNodeFv, fn_8012F42C, fn_801363D8 |
| (uncommitted) | 13 — Tier D (168–180 B) | 7 | 168/350 | fn_8012A480, fn_8012A52C, fn_8012C220, fn_8012CE94, fn_80131448, fn_8012CA90, fn_8012D6A0 |
| (uncommitted) | 14 — Tier D (184–192 B) | 5 | 173/350 | __dt__8CPosTypeFv, AddActorNames__10CActorTreeFP6CActor, AddByParsing__10CHotPointsFR15CTextFileParser, FindIndex__Q220CNamedItemSearchTree5CNode..., x_ModAngle__Ff |
| (uncommitted) | 15 — Tier D/E mem twins | 5 | 178/350 | fn_8012BDEC, CDefraggingMemoryManager::FindBestFit, fn_8012CC34, fn_8012D754, fn_801385F0 |
| (uncommitted) | 16 — Tier D/E Get<T> + kill | 6 | 184/350 | x_SmallBlockKill, fn_8012DC1C, fn_8012DD28, fn_8012DE34, fn_8012DF2C, fn_8012E038 |
| (uncommitted) | 17 — CDefraggingMemoryManager twins | 4 | 188/350 | fn_8012C9C0, fn_8012D5D0, fn_8012C0B4, fn_8012CD28 |
| (uncommitted) | 18 — Tier D alloc/ctors/dtor | 4 | 192/350 | fn_8012D4FC, fn_8012D3F8, fn_80123B10, fn_80127E18 |
| (uncommitted) | 19 — Tier D/E sweep to 200 | 8 | 200/350 | fn_80124484, x_atan__Ff, fn_80129BD0, fn_8012AEDC, fn_801286BC, fn_801285B8, x_bitmap::SetupBitmap, fn_80124384 |

Tier B is now nearly consumed; Tier C started in round 7 (11 matched). Remaining
Tier B watch-items / likely skips:
FP-heavy `fn_80126510`, `fn_8012B010`, `fn_80130224`, the `x_` math
(`x_log10`/`x_cos`/`x_acos`/`x_tan`), `fn_80124350` (virtual-call thunk),
`fn_80127294` (52 B), and the near-misses (`__ct__16CTumblingPhysicsFv`,
`fn_8012D97C`, `LocateNode__20CNamedItemSearchTree…`, plus the 9 round-7
stubbed near-misses). Next move: continue **Tier C** (container/tree/effect/
bitmap accessors and ctors — the same two-call/self-return/safe-name patterns
proven in rounds 5–7, plus the result-pseudo and inverted-condition levers),
then Tier D.

## Batches (easiest first; run `verify_unit.py --all` after each)

1. **Batch 1** — Tier A, 5 funcs. Trivial: `Zero__6sphereFv`,
   `AddActor__10CActorTreeFP6CActor`, `Next__17CCompiledTextPartCFv`,
   `fn_8012ECAC`, `__ct__8CPosTypeFUi`.
2. **Batches 2–4** — Tier B, 52 funcs, 3 rounds (~17 each). Do allocators + memory +
   tree accessors first; the `x_` math (`x_log10`/`x_cos`/`x_acos`/`x_tan`/`x_sqrt`)
   are FP-codegen watch-items.
3. **Batches 5–8** — Tier C, 64 funcs, 4 rounds (~16 each). Container/tree/effect/
   bitmap accessors and ctors; `x_1oversqrt`/`x_sqrt` watch. **Started in round 7
   (`8177fa3`): 11 matched → ~53 Tier C funcs left**; the 9 round-7 stubbed
   near-misses are re-probe candidates for the next Tier C round.
4. **Batches 9–13** — Tier D, 82 funcs, 5 rounds (~16 each). Named member fns;
   `x_` math (`x_atan`/`x_ceil`/`x_floor`/`x_ModAngle`/`x_asin`/`x_ldexp`) watch.
5. **Batches 14–19** — Tier E, 91 funcs, grouped by family:
   - Memory mgr (`x_MemoryInit`, `x_SmallBlockKill`, `x_fn_hmalloc`,
     `FindAlignedMemory`) — tractable, same patterns as span9 memory fns.
   - Named tree/actor methods (`Insert`/`Remove`/`Locate`, `AddActorNames`, `Spawn`,
     `Open`) — medium.
   - `x_` math moderate (`x_sin`, `x_fmod`, `x_round`, `x_sincos`, `x_log`, `x_atan2`)
     — hard.
   - `x_` math giants (`x_pow` 2052 B, `fn_80133140` 3448 B, `fn_80136CD0` 2312 B) —
     very hard, primary skip candidates.
   - Remaining large `fn_80xxxx` — mixed.

## Skip policy

Skip (leave unmatched, document in this file's Blockers) a function after ~2
formulation attempts hit a register-matrix / FP-codegen / store-scheduling wall.
Spend the ~24-function skip budget on Tier E giants + FP math first. Never use
inline asm or register pins in promoted source.

## Expected outcome

- Phases 1–4 (Tiers A–D = 203 funcs): high confidence → **~246/350 (70%)**.
- Phase 5 (Tier E) decides the 90% bar: matching **~69/91 of E reaches 315**.
  If E yields fewer, report the honest ceiling rather than forcing walls.

## Next span after this unit → **span 7 (Containers and resources)**

- **578 funcs / 100 KB** — lowest `>256 B` proportion of any span (**17%**) →
  easiest path to 90%. Most small functions (174 ≤64 B).
- Dominated by `x_std` container methods (`pop_back`/`front`/`back`/`begin`/`end`/
  `empty`/`size`), `TResourceManager::GetResourceEntry`, container ctors, `UNREF`,
  `CMainHeapMemMgr` — exactly the container/memory/accessor patterns proven on
  span 9. Repetitive instantiations ⇒ high velocity.
- Configured source units already exist (`allocator_*.cpp`, `game_allocator.cpp`).
- Size split: ≤32 B:86 · 33–64:88 · 65–128:182 · 129–256:125 · >256:97.
- **Alternative:** span 8 (Audio hardware and save state, 361 funcs) — smaller and
  similar in size to span 9, but audio/save-state domain (less lever transfer) and
  a 25% hard tier. Span 6 (Camera/HUD/water) is the worst fit (32% hard tier).

## Levers carried forward

- `volatile int*` word-indexed lvalues to lock retail store order; likewise
  `volatile float*` *loads* to pin a preserve-value load above an a-store
  (fn_801262E0, batch 10).
- `unsigned int base` for indexed global reads (matches GCC register allocation).
- `extern "C"` wrappers + `tools/sym_fixups.json` for mangled/`::` symbols.
- Hoist `extern` declarations above first use.
- Cross-unit helper as a C-linkage `extern` stub under a safe name, renamed by
  `tools/sym_fixups.json` to the literal retail `::` symbol
  (`safe_remove_particle_references` → `CParticle::RemoveParticleReferences`).
- Stack-slot output param + `return self` reproduces retail's `mr` base copy.
- Two-call wrapper: ProDG preserves incoming args in callee-saved `r29`/`r30`
  across the calls (`stmw` frame) — no pins needed.
- Reference-order lever for global `.bss` stores; inline literals (drop named
  temps) to keep retail constant registers; `volatile` word-indexed stores to
  pin store order against the scheduler.
- **Round 7 levers** (playbook rows added in `8177fa3`):
  - *Loaded compare value doubles as the first call arg*: load once into a
    named local used for both the condition and the callee's first argument;
    ProDG keeps the load register as the argument instead of a scratch `r0`
    (fn_80130548 17/17, Render 19/19).
  - *Inverted condition flips the fall-through polarity*: write
    `if (x == 0) A else B` instead of `if (x != 0) B else A` so the arm
    retail falls through to is the source's then-arm (PrintDumpInfo 18/18,
    FirstActorByName 20/20).
  - *Result pseudo for li-before-branch / single exit*:
    `int result = 0; if (cond) { ...; result = 1; } return result;` yields
    retail's pre-branch `li` and single-exit `mr r3,rX`
    (CCompiledTextPart::Get 23/23).
  - *Argument register mapping via parameter order*: order int/float params so
    they land in the exact retail registers (fn_8013011C 16/19 — partial,
    residual float load-order schedule).
  - *Rotated walk-to-tail loop* (fn_8013877C 56/68) and *addi/store interleave*
    (__ct__7CEffectFv 16/18, fn_8013058C 14/18, fn_8012BD28 15/18) remain open
    near-miss classes for re-probe.
- **Batch 8 (this session, uncommitted) → 133/350.** 30 funcs: fog setters
  fn_80125ACC/fn_80126278, teardown wrappers fn_801266F0/fn_80127714,
  Clear__7CEffectFv, fn_8012BC1C, fn_8012E724, fn_8012F5F0, fn_80130488,
  fn_801304F0, fn_8013027C, __ct__17CBoxCollisionPartFv,
  FindEnumeration/FindProperty, fn_801306B4, fn_801313F8, fn_80134084,
  fn_801342E0/fn_80134448, fn_801387C8/fn_8013882C, fn_8012E2C8/E310,
  fn_8013058C, fn_8012BD28. **New levers:** *offset-plus-base address*
  (fn_8012E2C8/E310 18/18); *volatile field pointer* for ctor zeroing
  (fn_8013058C, fn_8012BD28 18/18); *single-exit guard* for Find* searches;
  *per-branch volatile table reload* + split mask/shift for nibble functions;
  *precomputed int* out* for r8 (fn_80134448). Near-misses parked with
  measured scores in index.md (fog preserve-setters 23/25, 21/23, 18/23;
  fn_8012B050 10/25; fn_8012FF64 frame 56 vs 48; fn_80130710/30790 124/128;
  fn_801314F4 112/120; fn_801343B4 104/108; fn_80134518 100/96;
  fn_8013468C 100/108; Reset 76/72; fn_8013877C 64/68; __ct__7CEffectFv 16/18;
  fn_8013011C 16/19; fn_8013429C 16/17).