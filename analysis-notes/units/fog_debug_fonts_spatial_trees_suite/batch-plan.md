---
unit: game/fog_debug_fonts_spatial_trees_suite
type: batch-plan
updated: 2026-12-19
target: ~315/350 (90%)
current: 43/350
---

# Batch plan — span 9 monolith → ~90%

Span 9: 0x801236B8 – 0x8013890C, 350 functions, 86,612 B.

## Where we are

- **43/350 byte-exact** (baseline was 3/350, only trivial 4 B `blr` stubs).
- Remaining: **294 stubs + 2 near-misses** (`fn_8012E77C` constant→register mapping
  inverted; `fn_8013046C` missing the `mr r11,r3` base copy). Both reconstructed,
  neither verifies yet.
- To reach 90% (315): need **~272 of the 296 candidates**; skip budget ≤ ~24.

## Remaining inventory by size tier

| Tier | Bytes   | Count | Character |
|------|---------|-------|-----------|
| A    | ≤32     | 5     | trivial accessors / ctors |
| B    | 33–64   | 52    | accessors, `__nw`/`__nwa`/`__builtin_delete`, `x_Init`/`x_Kill`, `x_log10`/`x_cos`/`x_acos`/`x_tan`/`x_sqrt`, tree `Find` |
| C    | 65–128  | 64    | `CNamedItemSearchTree`/`CActorTree`/`CEffect`/`x_bitmap`, `x_1oversqrt`/`x_sqrt` |
| D    | 129–256 | 82    | named member fns (`CFog`/`CTreeFile`/`CHotPoints`/`CCompiledTextPart`), `x_atan`/`x_ceil`/`x_floor`/`x_ModAngle`/`x_asin`/`x_ldexp` |
| E    | >256    | 91    | `x_` math library (`x_sin`/`x_pow`/`x_log`/`x_atan2`/`x_sincos`/`x_fmod`/`x_round`), memory mgr, large `fn_80xxxx` |

Full per-function lists are regenerable from the source headers + retail asm
(`auto_01_801236B8_text.s`); the tier tables above are the working index.

## Batches (easiest first; run `verify_unit.py --all` after each)

1. **Batch 1** — Tier A, 5 funcs. Trivial: `Zero__6sphereFv`,
   `AddActor__10CActorTreeFP6CActor`, `Next__17CCompiledTextPartCFv`,
   `fn_8012ECAC`, `__ct__8CPosTypeFUi`.
2. **Batches 2–4** — Tier B, 52 funcs, 3 rounds (~17 each). Do allocators + memory +
   tree accessors first; the `x_` math (`x_log10`/`x_cos`/`x_acos`/`x_tan`/`x_sqrt`)
   are FP-codegen watch-items.
3. **Batches 5–8** — Tier C, 64 funcs, 4 rounds (~16 each). Container/tree/effect/
   bitmap accessors and ctors; `x_1oversqrt`/`x_sqrt` watch.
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

- `volatile int*` word-indexed lvalues to lock retail store order.
- `unsigned int base` for indexed global reads (matches GCC register allocation).
- `extern "C"` wrappers + `tools/sym_fixups.json` for mangled/`::` symbols.
- Hoist `extern` declarations above first use.