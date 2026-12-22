---
unit: game/fog_debug_fonts_spatial_trees_suite
symbol: fog_debug_fonts_spatial_trees_suite
status: split
score: 314/350
updated: 2026-12-21
levers: [volatile-word-indexed-stores, unsigned-base-indexed-reads, extern-hoisting, symfix, unsigned-16bit-const-li-ori, volatile-store-order-pinning, self-return-base-copy, cross-unit-helper-symfix, stack-slot-self-return, two-call-callee-saved, offset-plus-base-address, volatile-field-pointer-store-order, single-exit-guard-search, per-branch-volatile-table-reload, deferred-advance-walk, precomputed-output-address, blkmode-frame-padding, extern-const-float-rodata, inline-ctor-struct-copy, sret-pass-by-value-iter]
---

# fog_debug_fonts_spatial_trees_suite

**Split into 37 units on 2026-12-21.** This page is the history up to that point; new attempts go in the new
units' own pages. List and boundaries: [session note](../../sessions/2026-12-21-fog-suite-file-boundaries.md).

**All 37 units are matched since 2026-12-22 (350/350 functions).**

Span 9 monolith: 0x801236B8 – 0x8013890C (0x15254, 86,612 B), 350 functions.
Fog effects, debug fonts/render counters, buffered line segments, spatial
partition trees, and misc helpers. The 2026-11-02 commit (9b1a323) shipped
empty stub bodies for 347/350 functions; real reconstruction starts here.

## Strategy

- Function-level recovery, easiest first: 4 B (blr-only, already matching),
  then 8 B single-instruction accessors, then 12 B pairs, then mid-size.
- Verify each batch with `tools/verify_unit.py --all`; rebuild the unit .o
  with ninja after every edit round.
- extern "C" wrappers with literal retail symbol names for mangled/fn_
  symbols (matches existing file convention); no inline asm, no register pins.

## Attempts

- 2026-12-19: Reconstructed the ten 8-byte accessors (SetFlags__4CFogFUi,
  fn_80126250, fn_801270EC, fn_8012CA80, fn_8012CA88, fn_8012D690,
  fn_8012D698, fn_8012D844, fn_80130308, fn_801387C0) from retail asm:
  stw/stfs/lwz accessors, mr-return-second-arg, li-0 returns.
  `verify_unit.py --all` → 13/350 OK (was 3/350). All ten verify 2/2 or 1/1.
- 2026-12-19 (batch 2): The twelve 12-byte functions. Double-store functions
  needed `volatile` lvalues to keep retail store order (compiler reordered
  disjoint-offset stores); `CPortal::GetAttachedActor` needed offset-4 fix
  and a symfix rename (safe name platform_portal_get_attached_actor);
  `x_TotalAllocatedBlocks__Fv` reads extern `_NumAllocs`. → 25/350 OK.
- 2026-12-19 (batch 3): 16–20 B functions — fn_80126258/fn_801302F4 (4-store
  volatile), fn_80126BEC (lbl_8026EE14 + index*12 via extern char array),
  fn_801299D4 (pointer chain, reads -8), CRenderCounter::operatorplusequal
  (symfix rename platform_render_counter_plus_equal). All 5/5 or 4/4 → 30/350.
- 2026-12-19 (batch 4): 28–36 B tier, 15 attempted. Matched 13 (fn_80123F84,
  fn_80123FA0, fn_801270F4, fn_801273CC, fn_80134234/254/278 indexed trio via
  `unsigned int base`, fn_801344A4/C0/DC/F8, fn_80134578, fn_8013875C). Key levers:
  `volatile int*` word-indexed lvalues to lock store order; `unsigned int base`
  for indexed global reads. Near-misses (not yet verifying): fn_8012E77C
  (constant→register mapping inverted), fn_8013046C (missing `mr r11,r3`). → 43/350.
  See batch-plan.md for the full route to ~90%.
- 2026-12-19 (batch 5, plan batch 1): Tier A five functions. AddActor tail-
  calls `push_back__41CInlineList<...>` via safe reference
  `safe_inline_list_push_back_actor` (new sym_fixups.json entry; the template
  instantiation lives in engine_camera_mesh_transform_suite.o). Next uses the
  ternary shape (`cursor ? cursor + stride : 0`) — the if/else forms inverted
  the branch (bne, null block first) and mis-allocated cursor to r0; the
  ternary reproduces retail's beq-to-tail layout and r9/r0 allocation (probe
  v6 8/8, ten shapes probed). fn_8012ECAC zeroing five ints matches via the
  self-return initializer lever (`void*` + `return self`, ascending stores —
  no volatile needed; restores retail's `mr r9,r3`). Zero__6sphereFv loads
  the zero float once from `extern float lbl_8027018C` and stores descending
  through a volatile pointer (7/7). __ct__8CPosTypeFUi is a pass-through tail
  call to `x_fn_hmalloc__FiPCci` referenced via `__asm__` label alias (the
  unit's own stub declaration conflicts with a direct extern). All 5/5 →
  48/350 OK.
- 2026-12-19 (batch 6, plan batch 2 round 1): Tier B memory-manager cluster,
  11 functions, all OK → 59/350. x_Init/x_Kill are three-call wrappers
  (x_MemoryInit/x_InitSTDIO/x_InitTime; x_KillSTDIO/x_MemoryKill__Fv/
  fn_8013ACB4). DefaultAllocateFunction/fn_8013838C/fn_801386E4/fn_80138710
  insert the constant 5 into r4 around shuffled pass-through args and call
  x_fn_hmalloc/__ct__8CPosTypeFUi/fn_8013875C (aliases for unit-local stubs
  with conflicting signatures; the x_fn_hmalloc alias was hoisted above its
  first use). x_DumpHeapInfo2 → fn_80136CD0("HeapDump.txt", 0) (stub
  signature updated). x_TotalMemoryFree walks _GlobalHead summing type-1
  block sizes (leaf loop, beqlr exit). __builtin_delete tail-calls
  PTR_x_free_00384f48. **New lever:** a variadic function-pointer
  declaration (`void* (*)(unsigned int, ...)`) makes ProDG emit a retail-
  absent `crclr 4*cr1+eq` before `blrl`; a non-variadic declaration (cast at
  the 3-arg call site for __nwa__) matches 11/11. asmcheck 0.
- 2026-12-19 (batch 2 round 2): Tier B wrappers + .bss accessors, 13
  functions, all OK → 72/350. Six 44-byte wrappers (fn_80123AB8/fn_80123AE4/
  fn_8012400C/fn_801240C0/fn_80129BA4/fn_801368C0) pass (1|0, 0xFFFF) to
  unit-local init stubs whose signatures were widened to (int, int).
  **New lever:** the unsigned 16-bit constant 0xFFFF materializes as
  `li rD,0; ori rD,rD,0xffff` (matches retail), whereas -1 gives a single
  `li rD,-1` — pass `0xFFFF`, not `-1`, for these wrappers. fn_80126214 =
  conditional delete (andi. r4,1; beq; bl __builtin_delete). fn_801273EC =
  CHotPoints::Add: stack-slot the point, pass &slot to fn_80248E84. fn_
  8012A600 = CFloatingPhysics ctor zeroing six floats from lbl_8026F68C —
  **lever:** a `volatile float*` base pins retail's store order (0x18,4,0xc,
  8,0x10,0x14) against ProDG's store scheduler; self-return keeps the mr
  r11,r3 base copy. fn_8013433C/36C/390 = byte/halfword/word array accesses
  over the lbl_8030ACxx .bss globals (int base+index convention shared with
  fn_80134234). fn_80134420 = byte load replicated to two .bss words —
  **lever:** referencing lbl_8030AC54 before lbl_8030AC34 in source makes GCC
  materialize AC54→r7 / AC34→r11 (retail's assignment); the store scheduler
  then emits retail's AC34-first order (the reverse of source order), so the
  global retail stores *second* must be referenced *first*. Two near-misses
  remain stubbed (documented for re-probe): __ct__16CTumblingPhysicsFv (best
  44/40 — f0 reload + r9/r11 base swap; explicit zero/one vars mis-allocate
  to 2/10), fn_8012D97C (7/10 non-volatile — store scheduler moves [0x10]
  last; volatile pins order but interleaves the prologue addi/srawi/li).
  asmcheck 0.
- 2026-12-19 (batch 2 round 3): carried-over near-misses fixed, 2 functions
  → 74/350. fn_8013046C: self-return (void* + return self) reproduces retail's
  mr r11,r3 base copy and preserves the [4]-then-[0] order through a char*
  base. fn_8012E77C: field-order non-volatile int stores (f[6..f9]) — ProDG's
  store scheduler emits retail's 0x24,0x20,0x18,0x1c sequence and inlining -1
  (dropping the named negone temp) keeps retail's constant registers
  (0->r0, -1->r9); the earlier volatile form pinned store order but swapped
  the constant registers (1/7). asmcheck 0.
- 2026-12-19 (batch 2 round 4): cross-unit helper wrappers, 6 functions
  → 80/350. Initialize__23CCompiledTextFileParserFv: self-return zeroes ten
  words (ascending stores; ProDG emits retail's 0x24-first order). fn_8012AFD0:
  volatile-pinned zero stores + unit-local fn_8012AEDC call + return self.
  fn_80126744 / fn_80127768: two-call wrappers — helper(self, arg) then
  helper(self+0x10, arg); ProDG keeps the args in callee-saved r29/r30 across
  the calls (stmw frame), matching retail without pins. fn_801272C8:
  uninitialized stack slot passed to fn_80248E4C, self returned. fn_8012BAF8:
  CParticle::RemoveParticleReferences + fn_800A48FC — the unsafe :: name is
  reached via safe_remove_particle_references and renamed by symfix; the
  [0x48]->[+0x4440] double dereference matches retail's lwz r9/lwz r3 pair.
  asmcheck 0.
- 2026-12-19 (batch 2 round 5): conditional-delete wrappers, 2 functions
  → 82/350. fn_80125990 / fn_8012E6E4: `helper(self)` then
  `if (flags & 1) __builtin_delete(self)`; ProDG preserves self/flags in
  callee-saved r31/r30 across the call (stmw/lmw frame), matching retail's
  bl/andi./beq/bl shape without pins (both 16/16). fn_80125990 needed a
  **new lever**: retail's call reloc names the in-unit member
  `Rendering::CBufferedLineSegmentVertexes::Render`, while ProDG emits the
  mangled `Render__Q29Rendering28CBufferedLineSegmentVertexes` and a
  section-relative reloc `.text+0x174`; verify's named-reloc fallback
  (verify_unit.py csym_off offset match) only fires when our symbol table
  carries the retail name. Fix: `tools/sym_fixups.json` entry renaming the
  defined symbol (objcopy --redefine-sym) to the literal `::` retail name —
  the intra-unit counterpart of the cross-unit safe-stub lever (playbook row
  "wrapper calls a member function defined in another unit"). asmcheck 0.
- 2026-12-19 (batch 2 round 6): Tier B remainder, 10 functions → 92/350.
  fn_8012595C: ProDG **keeps** two empty 50-iteration counter loops
  (`li 50; mtctr; bdnz`) from `for (i = 0; i < 50; i++) {}` — no dead-loop
  elimination, so the trivial loop shape matches directly. fn_80126558:
  stores a .data singleton address (`extern int lbl_802B1528[]`) at self[0x44]
  then conditional `__builtin_delete`. fn_8012A448 / fn_8012A6B0:
  `return fn_800B8098(self, lbl) != 0;` — the cmpwi/li r3,1/bne/li r3,0 bool
  idiom falls out of a plain `!= 0`. Find: stack-slot output params (slot 1
  zeroed via `void* result = 0`, slot 2 left uninitialized), returns slot 1.
  CActorInstanceValues::__ct / CMaterialList::__ct / ResetValues: two-call
  container helpers (fn_80248448+fn_802484DC, fn_0x80223C28+fn_802490F0,
  fn_80247CE8+fn_80248504); the ctors **return self** (`mr r3,r30`) because
  the caller chains on r3 after __nw — adjacent `char a; char b;` stack slots
  serve as the (ignored) allocator refs at r1+8/r1+9; retail `::` names via
  safe-name extern "C" wrappers + sym_fixups renames. AddEffectItem:
  **unblocked** — the plan had it stuck on an `x_std::list<CEffectItem>::
  push_back` instantiation, but the instantiation is a named symbol
  (`fn_80249264`, defined in engine_audio_render_context_suite) reachable by
  a direct extern reference; call fn_80249264(self+8, item) then increment
  the count at self[1]. **New lever (fn_8012757C, CMaterialChanges::Find):**
  retail's rotated while loop (`b` into the condition, tail pointer reloaded
  from self[8] every iteration) is reproduced by an explicit
  `if (p != tail) do { ...; if (found) break; } while (p != tail);` with the
  tail read **inline** in both conditions — hoisting the tail into a local
  let ProDG hoist the load and emit a top-exit beq instead. LocateNode is a
  near-miss (52/48): ProDG allocates the load base to r11 and copies it to r9
  for the seventh arg (mr r11,r3; mr r9,r11); retail saves self straight into
  r9 (mr r9,r3) and loads from it. Seven formulations (direct deref, ctx
  local, reordered locals, void** param) all reproduce the r11+copy form —
  register-allocation wall, left for re-probe. asmcheck 0.
- 2026-12-19 (batch 2 round 7): Tier C accessors/ctors, 10 functions →
  103/350 (Next__17CCompiledTextPartCFv, probed earlier, also verifies 8/8
  in this build). **New levers:** (1) *loaded compare value doubles as the
  call argument* — fn_80130548 and CBufferedLineSegmentVertexes::Render load
  self[0] once into a named local used for both the condition and the callee's
  first argument, so ProDG emits `lwz r3,0(r31); cmpwi r3,0` and keeps r3 as
  the argument instead of a scratch r0 (17/17, 19/19). (2) *inverted
  condition flips the fall-through path* — PrintDumpInfo__FPCc and
  FirstActorByName matched only after writing `if (x == 0) A else B` instead
  of `if (x != 0) B else A`, which makes ProDG lay A out as the fall-through
  and match retail's branch polarity (18/18, 20/20). (3) *result pseudo for
  li-before-branch / single exit* — fn_8012E2C8/fn_8012E310 and
  CCompiledTextPart::Get use `int result = 0; ... result = 1; ... return
  result;` to get retail's `li r8,0` before the compare and the single-exit
  `mr r3,r8` (CCompiledTextPart::Get 23/23). (4) *argument register mapping
  via parameter order* — fn_8013011C needs the int params ordered so they land
  in r4/r5 and the five float params in f1-f5 exactly as retail loads them
  (16/19, residual float/int load-order schedule). CFonts::__ct and
  CCompiledTextPart::Get carry retail `::` names via safe-name extern "C"
  wrappers + sym_fixups renames; the ctor helpers (fn_80247CB0/fn_80247C40,
  fn_80249198, fn_8024B72C) take an ignored stack-slot allocator ref, so an
  adjacent `char a;` slot supplies r1+8. Near-misses left stubbed: fn_8013429C
  16/17 (lbzx operand order r9,r8 vs r8,r9), __ct__7CEffectFv 16/18 and
  fn_8013058C 14/18 (addi r3/r4 interleave with the stores), fn_8012BD28 15/18
  (addi hoist), Reset__8x_bitmapFv 76/72 (extra zero pseudo), fn_8012E2C8/E310
  13/18 (r9/r10/r11 allocation), SetupRenderTargetBitmap 2/19 (store-order +
  lhz register schedule), fn_8013877C 56/68 (rotated walk-to-tail loop),
  fn_8013011C 16/19. asmcheck 0.
- 2026-12-19 (batch 8, this session, uncommitted): 30 funcs → 133/350
  (verify_unit.py --all: 133 OK / 217 FAIL). **Matched:** fn_80125ACC (fall-off-end
  reuses incoming r3), fn_80126278 (base-pointer fog setter + volatile tail
  stores +48/+16), fn_801266F0/fn_80127714 (teardown wrappers), Clear__7CEffectFv
  (stack-temp m_EmptyData via __as__11CStringHash, conditional Delete, volatile
  float store from lbl_8026F740), fn_8012BC1C (68-byte records, fn_800A5874/4184),
  fn_8012E724 (unlink from lbl_802A6608 list), fn_8012F5F0 (child teardown),
  fn_80130488/fn_801304F0 (install lbl_802B1730 / lazy 28-byte construct),
  fn_8013027C (six-param Fn1, dummy floats shift f3/f4; address-taken buf[16]
  forces 48-byte frame), __ct__17CBoxCollisionPartFv (volatile +56 base pins
  +60 before +64), FindEnumeration/FindProperty (single-exit null guard +
  entry += 2/4 strides), fn_801306B4 (end-minus-start, tail base at +12),
  fn_801313F8 (+56 base pointer), fn_80134084 (flag & 1/& 2 dtors + Reset),
  fn_801342E0/fn_80134448 (nibble-select; split mask/shift into two statements
  to keep shared slwi tail; precomputed int* out for r8), fn_801387C8/fn_8013882C
  (walk +28==0, outputs node+32/node[5]/-1, zero on failure). **New levers:**
  *offset-plus-base address* — writing `(int)index*4 + (int)base` flips lbzx to
  retail's base=index, index=base form (fn_8012E2C8/E310 18/18); *volatile field
  pointer* — `volatile int* p` on the ctor zeroing keeps retail's addi/store
  interleave (fn_8013058C 18/18, fn_8012BD28 18/18); *single-exit guard* for
  Find* searches; *per-branch volatile table reload* for nibble functions.
  **Near-misses left:** fog preserve-setters fn_801262E0 23/25, fn_80126344
  21/23, fn_801263A0 18/23 (all-volatile tweak regressed 263A0); fn_8012B050
  10/25 (lbl_802A6534 HA hoist); __ct__11CEmitSimpleFv 18/21; Clear__14CSpawnParticleFf
  27/31 (li/lfs swap); fn_8012E68C 17/22; fn_8012F590 88/96; fn_8012FF64 104/116
  (frame 56 vs 48); fn_801300AC 104/108; fn_80130710/fn_80130790 124/128 (one mr
  short; mask forms all fold to clrrwi, not rlwinm); fn_801314F4 112/120
  (GCC sorts locals by size, aligned() ignored); fn_801343B4 104/108;
  fn_80134518 100/96 (mask fold (a&F)|(g&F) -> (a|g)&F); fn_8013468C 100/108
  (r30/r31 swap + flag-clear rlwinm); Reset__8x_bitmapFv 76/72; fn_8013877C 64/68
  (deferred-advance walk, one mr short); __ct__7CEffectFv 16/18 (addi r4/r3
  order, volatile no help); fn_8013011C 16/19 (float load order); fn_8013429C
  16/17 (add operand order). **Stubs:** x_sqrt__Ff, fn_80136470, x_1oversqrt__Ff
  (software sqrt, parked as FP watch-items); SetupRenderTargetBitmap 2/19;
  Tier B (13) untouched. asmcheck 0.

- 2026-12-19 (batch 9, this session): 2 funcs -> 135/350 (verify_unit.py --all:
  135 OK / 215 FAIL; asmcheck 0). **Matched:** fn_80124038 (34/34) — reset seven
  20-byte fog buffers (lbl_8030AABC..AB34) via seven fn_8012ECAC calls, gated by
  a2 == 0xFFFF then a1 != 0; the nested-guard shape (cmpw/bne + cmpwi/beq, both
  to the shared exit) plus the unsigned-16-bit 0xFFFF lever (li+ori) reproduced
  retail exactly on the first formulation. fn_8013429C (17/17) — pack three bytes
  at lbl_8030AC38 + 3*lbl_8030AC34 into lbl_8030AC3C; the near-miss was a single
  add operand order (retail `add r10,r9,r8` off+base vs ours `add r10,r8,r9`
  base+off). **New lever:** writing the byte loads as a single base pointer
  `p = (unsigned char*)((int)off + (int)base)` then p[0]/p[1]/p[2] (instead of
  three separate `(int)(off+k) + (int)base` expressions) flips the shared add to
  retail's off+base operand order and keeps the lbzx/lbz schedule (extends the
  batch-8 offset-plus-base lever to the add-operand-order case).
  **Near-misses / reverts:** fn_80126488 (ctor zeroing eight floats + seven ints
  + six bytes, -1 flag bytes at 0x1f/0x43, self[0x44]=lbl_802B1528) best 140/136
  — the volatile field-pointer base pins store order but ProDG defers the
  self[0x44] extern-address store past the float stores and splits the zero
  constant into two registers (r11 + r0) where retail keeps one (r0); left for
  re-probe. fn_8012DE34 (variable-width record decode switch on self[4], tags
  5/8/6/9/7) first formulation 176/248 — the per-tag stack staging offsets are
  irregular (r1+8/10-11/12/14-15/16-19), reverted to stub.
- 2026-12-19 (batch 10, this session): 1 func -> 136/350 (verify_unit.py --all:
  136 OK / 214 FAIL; asmcheck 0). **Matched:** fn_801262E0 (25/25) — fog
  preserve-setter storing self[20] while preserving self[24]/self[28]. **New
  lever (refines the volatile-store lever):** the two preserve-value *loads*
  were sinking below the volatile a-store; making the loads volatile
  (`*(volatile float*)(s+24)`, `*(volatile float*)(s+28)`) pins them above the
  stores and reproduces retail's lfs/addi/lfs/mr/stfs/stfs schedule. Sibling
  setters fn_80126344/fn_801263A0 remain FPR-blocked: retail gives the single
  preserved float f13 while local-alloc gives the lone float qty f0 (first free
  in REG_ALLOC_ORDER), so retail's f13 needs a priority flip (playbook
  §2.8/2.9 machinery). __ct__11CEmitSimpleFv (18/21) volatile-stores attempt
  regressed to 15/21 (disturbed the flags-load schedule) and was reverted;
  Clear__14CSpawnParticleFf (27/31) li/lfs order left as-is.
- 2026-12-20 (batch 11): 17 funcs -> 153/350 (verify_unit.py --all: 153 OK /
  197 FAIL; asmcheck 0). **Matched:** fn_80124350 (13/13, vtable thunk +0x260),
  fn_801245C4 (36/36, CFonts dtor loop; `*(void** volatile*)` prevents CSE from
  reusing the loop-condition end pointer), Apply__4CFogCFv (35/35, ascending
  non-volatile fm[8..10] bit-unpack + virtual color call), fn_80126510 (14/14,
  volatile store at p[3] prevents tail-duplication of stfs/blr), fn_80126780
  (36/36), fn_801268A8 (33/33), fn_80129A44 (31/31, variadic `__asm__` alias
  for FirstActorByName emits retail `crclr 4*cr1+eq`), fn_8012A628 (34/34,
  hoisted `float sentinel = lbl_8026F690` keeps f13 across both comparisons),
  fn_8012B010 (16/16), fn_8012E4C8 (35/35, `unsigned char* p = data + off`
  after `data[off]` flips add operand order to `add r9,r9,r10`),
  Add__20CNamedItemSearchTreeFPCcRb (33/33, `*existed = (slot != 0); if (slot
  == 0)` reuses cr0), fn_80130224 (16/16, **new lever:** interleaving int/float
  params in `fn_8012F884(void*, int, float, float, float, int, float, float,
  int)` preserves PPC ABI while matching retail's float/int load schedule; also
  improved fn_8013011C to 17/19), fn_8013624C (15/15), x_log10__Ff (11/11),
  x_cos__Ff (11/11), x_tan__Ff (13/13), x_acos__Ff (11/11). **Near-misses:**
  fn_80127294 (7/13), fn_80127348 (128/132), fn_8012D2A4 (35/37), fn_8012D8E8
  (34/37), fn_8013011C (17/19), x_MemoryKill__Fv (32/36, single r28/r29 swap).
- 2026-12-20 (batch 12): 8 funcs -> 161/350 (verify_unit.py --all: 161 OK /
  189 FAIL; asmcheck 0). **Matched:** CActorInstanceValues::SetValue (38/38,
  safe-name wrapper `safe_actor_instance_values_set_value` + sym_fixups),
  fn_80126F20 (40/40, CActorTree dtor), fn_80129B0C (38/38, GetProperty +
  virtual fallback + string::reserve), fn_8012BC80 (42/42, variadic
  `safe_list_effect_item_begin` + sym_fixups for list::begin + 68B chunk loop),
  fn_8012D84C (39/39, aligned SMEM write),
  RemoveLargest__Q220CNamedItemSearchTree5CNodeFv (41/41), fn_8012F42C (41/41,
  RemoveSmallest mirror), fn_801363D8 (38/38, double floor). **Near-misses:**
  __pp__Q210CActorTree18CConstDeepIteratorFv (37/38, `cmpwi r9,0` vs `mr. r9,r9`),
  fn_801308C0 (148/152), fn_801277A4 (156/164, `safe_delete_material` added to
  sym_fixups), fn_80130620 (132/148), fn_80124208 (22/39, frame 24 vs 32),
  fn_8013156C (29/41, f11/f12 swap), FindIndex__10CHotPointsCFPCc (140/168).
- 2026-12-20 (batches 13–16): +23 functions → **184/350 OK**.
  - Batch 13 (+7 → 168): `fn_8012A480` (43/43), `fn_8012A52C` (43/43),
    `fn_8012C220` (42/42), `fn_8012CE94` (42/42), `fn_80131448` (43/43),
    `fn_8012CA90` (45/45), `fn_8012D6A0` (45/45).
  - Batch 14 (+5 → 173): `__dt__8CPosTypeFv` (48/48),
    `AddActorNames__10CActorTreeFP6CActor` (47/47),
    `AddByParsing__10CHotPointsFR15CTextFileParser` (48/48),
    `FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv` (48/48),
    `x_ModAngle__Ff` (46/46 — **new lever:** `char pad[5]` BLKmode 8-byte frame
    padding).
  - Batch 15 (+5 → 178): `fn_8012BDEC` (61/61),
    `CDefraggingMemoryManager::FindBestFit` (57/57, `safe_find_best_fit`),
    `fn_8012CC34` (61/61), `fn_8012D754` (57/57), `fn_801385F0` (61/61).
  - Batch 16 (+6 → 184): `x_SmallBlockKill` (65/65), `fn_8012DC1C` (67/67),
    `fn_8012DD28` (67/67), `fn_8012DE34` (62/62, resolved earlier blocker via
    offset-plus-base address lever), `fn_8012DF2C` (67/67), `fn_8012E038` (62/62).
- 2026-12-21 (batches 17–19): +16 functions → **200/350 OK** (0 asm instructions).
  - Batch 17 (+4 → 188, `CDefraggingMemoryManager` twins): `fn_8012C9C0` (48/48),
    `fn_8012D5D0` (48/48), `fn_8012C0B4` (91/91), `fn_8012CD28` (91/91).
    **New levers:** inline C++ ctor on `DefragBlockInfo` + `operator new` calling
    `__nw__FUi` reproduces 24-byte temp-struct copy & zero-overhead `new`;
    sret `DefragIter` return reproduces hoisted sret address allocation.
  - Batch 18 (+4 → 192): `fn_8012D4FC` (53/53), `fn_8012D3F8` (65/65,
    pass-by-value `DefragIter` + `volatile` reload after retry loop),
    `fn_80123B10` (64/64, **new lever:** `extern const float lbl_8026xxxx`
    matches retail float-constant register/scheduling priority),
    `fn_80127E18` (69/69, inline `XStrMember::~XStrMember` dtor).
  - Batch 19 (+8 → 200): `fn_80124484` (62/62), `x_atan__Ff` (44/44),
    `fn_80129BD0` (48/48), `fn_8012AEDC` (61/61, BLKmode frame padding),
    `fn_801286BC` (76/76), `fn_801285B8` (65/65), `x_bitmap::SetupBitmap`
    (59/59, `safe_x_bitmap_setup_bitmap`), `fn_80124384` (64/64,
    `safe_cfont_ctor` + `int str[2]` 8-byte slot alignment).
  - `verify_unit.py --all` = **200 OK / 150 FAIL**; `asmcheck.py` = **0 asm instructions**.

- 2026-12-21 — Verified **226 → 260/350** against the retail object with
  `tools/verify_unit.py --all`. All 226 prior exact functions remain exact.
  The 34 additions cover 6,516 bytes, bringing exact functions to 33,140
  bytes. The unit still has 90 failures and `tools/asmcheck.py` reports 0
  assembly instructions.
  - `x_sin__Ff` (68/68) matched after placing both additive constants
    first in the polynomial. The register pair used for the coefficient
    addresses now matches. `x_sincos__FfRfRf` still differs in FPR choice.
  - `PointerEntries::At` returning a reference gives the indexed load order
    in FindFont and CHotPoints::FindIndex. Inline Begin/End accessors on
    the embedded edge vector matched all five graph functions from
    fn_80130620 through fn_801308C0. The material vector at +16 also
    benefits from inline Count/Begin in fn_801277A4.
  - Both tree Remove functions and CNode::Locate matched. Locate uses
    the incoming callback and context directly. For fn_8012B050, advancing
    the entry on mismatch and returning in the else arm kept the fallback
    address load after the loop.
  - CEmitSimple's active test uses an explicit integer flag. Its destructor
    frees the result of fn_8008D96C. Reset and fn_801345E0 share an inline
    bitmap reset with fields written in ascending offset order.
  - The local dashboard previously counted 227 functions. The baseline
    above uses the relocation-aware verifier for both measurements.

- 2026-12-21 — Verified **260 → 284/350** with `tools/verify_unit.py --all` on a
  fresh compile (38,924 exact bytes, 66 failures, 0 asm instructions). All 226
  functions exact at commit 422936aa remain exact. This entry was written by a
  later session from the source diff; the individual experiments were not logged.
  Shapes visible in the matched source:
  - Fog color: `FogRGBA fn_80125B3C` returns a 4-byte class whose constructor
    assigns r, a, g, b; callers read it back as one int. fn_80126344 and
    fn_801263A0 load all three floats into locals x, y, z before storing them,
    which resolves the earlier f0/f13 blocker.
  - fn_8012FF64 passes an unused allocator local and fills from a
    `SpriteMaterial`; fn_801314F4 keeps color, origin and size in one struct.
    Both earlier frame-layout blockers are resolved.
  - CTreeFile (constructor, FindFileByName) uses a 16-byte `TreeFileEntry`
    filled through a pointer.
  - CEmitSimple::Render indexes through `At` accessors that return references.
  - 23 failing functions are still 4-byte stubs; 43 have a body.

- 2026-12-21 — Verified **284 → 291/350** with `tools/verify_unit.py --all` (59
  failures, 0 asm instructions, DOL SHA-1 OK, no exact function lost).
  **Matched:** Open__17CCompiledTextPartFPCv (158/158), fn_80126488 (34/34),
  fn_801275B8 (71/71), fn_8012BEE0 (117/117), fn_801346F8 (46/46),
  x_fmod__Fff (67/67), x_ldexp__Ffi (53/53).
  - Open: empty case groups 0-3 and 11-12 give the retail compare tree.
  - fn_80126488: int-parameter color setter called on a volatile member keeps
    one zero register; `float zero` declared before the object pointer orders
    the `mr`.
  - fn_8012BEE0: `for (;;)` loops with `s + 24` written at each use, and the
    loop test's `used` value stored to the stack local.
  - fn_801346F8: allocation assigned inside the read call's argument list.
  - x_fmod: inline floor helper that reuses `exp` as the bit counter, with 20
    bytes of union padding.
- 2026-12-21 — **Six more functions have exact code but are not counted**:
  ApplyDistanceFogSettings, fn_8012C2C8, fn_8012CF3C, fn_801312A4, fn_8013156C
  and fn_80135674. They use compiler-pooled float literals (or the int-to-float
  bias), so `verify_unit.py` fails them until this unit owns a byte-identical
  `.rodata`. `python3 tools/diff/check_literal_pool.py game/fog_debug_fonts_spatial_trees_suite`
  confirms that only the literal relocations differ and that every literal's
  bytes equal the retail constant. objdiff already counts some of these, which is
  why the dashboard total is higher than the verifier's.
  - For ApplyDistanceFogSettings, fn_801312A4 and fn_8013156C, no
    named-constant form tried so far matches. The original used literals.
  - fn_8012C2C8 / fn_8012CF3C: declare printf as returning `int`.

- 2026-12-21 — Verified **291 → 292/350** (`verify_unit.py --all`, 58 failures, 0 asm
  instructions, DOL SHA-1 OK, no exact function lost).
  - **Matched:** fn_80126960 (75/75). Division goes through an inlined
    fread-style helper (`read(size * count) / size`), which gives `srawi/addze`;
    a plain `/ 4` gives a branch. The open function pointer is read before the
    +20 store.
  - fn_80135428 (71/71 instructions) joins the literal-only group, now seven
    functions: write `znum -= 0.5` as its own statement and compute the
    numerator, denominator and `z2 * num / den` separately.
  - **Leads, not applied:** fn_801380B8 differs only by an 8-byte stack gap at
    r1+20 when the block pointer is tested through a volatile read and the
    second counter is loaded before the block pointer is stored. fn_8013031C
    needs `(unsigned int)(int)` for the random index, inline vector accessors
    and literals; only f12/f13 and nearby temporaries then differ.
    fn_801280FC drops from 25 to 8 differing lines when one safe_ptr
    pointer is taken before the guard and used throughout.
    fn_8012D338: `sret(self, begin_sret(list))` gives retail's stack
    slots; the store of the new node to the stack is still scheduled too late.
  - **No gain from the shapes tried:** x_log (f0/f9 zero), x_sincos (f0/f11),
    fn_80135544 (f13/f10), CConstDeepIterator `++` (`mr.` at loop entry).

- 2026-12-21 — Verified **292 → 294/350** (`verify_unit.py --all`, 56 failures, 0 asm
  instructions, DOL SHA-1 OK, no exact function lost). The literal-only group
  grows from 7 to 11 (`check_literal_pool.py`: strict 294, literal-only 11, other 45).
  - **Matched:** fn_80132CCC (106/106) needs `& 0xff` on the top channel, an
    `(unsigned char)` cast on the low one, and the stride read through an inline
    helper. fn_801358E8 (82/82) edits the parameter's own bits through a
    bitfield pointer, with the denormal and infinity cases placed last.
  - **Literal-only, new bodies for empty stubs:** fn_80125C18, fn_80130958,
    fn_80131610, fn_80132E74.
  - **New bodies, not exact:** fn_801319D8 (202/202 instructions; one `or` has its
    operands swapped at +0x314), fn_80125598 (241/241; r9 and r11 swapped in the
    last inlined Add), fn_80125E54 (199/199; the r8/r10 copy order at +0x134
    and the first absolute value in f11 instead of f0).

- 2026-12-21 — **This unit is built with `-mps-float`** (`extra_cflags` in
  `configure.py`). Score unchanged: **294/350** strict, 11 literal-only, 0 asm,
  DOL SHA-1 OK, no exact function lost.
  - **Evidence:** retail frames are 8 bytes larger per saved FPR. Earlier batches
    imitated that with fake `pad` locals (`fn_80125A1C`: 3 FPRs, 24 bytes;
    `fn_80125598`: 13 FPRs, 104 bytes). With the flag on, every one of those pads
    could be deleted and each function that matched still matches, including
    x_sin, x_round, x_fmod and the x_ModAngle family.
  - fn_801282E4, fn_801288DC and fn_80130C54 now have the retail frame size. Do
    not add pads for saved-FPR space in this unit; older notes that suggest
    them are superseded.
  - `__builtin_ps_rsqrte`, `__builtin_ps_res` and similar exist with the flag, but
    x_sqrt and x_1oversqrt written with them do not match: float to `__ps_t`
    conversion goes through the stack, and retail uses f0-f3 in a fixed pattern,
    which suggests hand-written asm.

- 2026-12-21 — Verified **294 → 295/350** strict, 12 literal-only (was 11), 0 asm,
  DOL SHA-1 OK, no exact function lost. 14 functions are still empty stubs.
  - **fn_80128CF4** (1,056 bytes) matches strictly. It takes `(self, float dt)`;
    `fn_80129AC0` now passes `dt` through instead of calling it with one argument.
  - **fn_80127848** (1,216 bytes) is literal-only exact.
  - **fn_801282E4** 62 → 11: `case 0` comes last, and the +0x1C pointer is a local only
    in the tail. Left: retail keeps a copy of that pointer in r29 and reuses r30.
  - **fn_8012C6D0 / fn_8012D0B0** 105 → 6 each: the free block is passed by value to an
    inline setter, and its pointer member has its own constructor. Left: retail has 4
    more bytes in the frame at r1+36, before `begin`. Unused 3-byte locals, real
    iterator classes and by-value iterator helpers did not reproduce it.

- 2026-12-21 — Verified **295 → 296/350** strict, 13 literal-only (was 12), 0 asm,
  DOL SHA-1 OK, no exact function lost. 14 functions are still empty stubs.
  - **fn_80136078** (117 instructions) matches strictly. The two sign tests are stored
    in ints and compared, and one constant is read through a `volatile` pointer because
    retail loads it inside the loop.
  - **fn_801240EC** 21 → literal-only exact: the loop condition calls `size()` each time,
    the limit is a local float, and the constants are literals.
  - **fn_801378C4** 61 → 31, **fn_8013031C** 36 → 12 (register names only),
    **`__pp__…CConstDeepIterator`** 6 → 1 (`mr.` in retail, `cmpwi` in ours).
  - Tried, not installed: **fn_8012C6D0 / fn_8012D0B0** reach 4 with an iterator class that
    has an empty destructor, but the last argument then sits at r1+36, not r1+32. Forcing
    the slot adds three dead stores (score 3).
  - Tried, not installed: **fn_8012D338** 14 → 12. The nested call
    `f(self, begin(list))`, with `begin` returning a 4-byte iterator by value, gives
    retail's stack slots. The order of the node field stores is left.

- 2026-12-21 — Wrote the empty stub **fn_80131D00** (353 instructions): exact code on all
  353, literal-only because the unit does not own its `.rodata` yet. Strict stays
  **296/350**, literal-only 13 → 14, 0 asm, DOL SHA-1 OK. 13 empty stubs are left.
  - It decodes one pixel of an S3TC block with interpolated 8-bit alpha (DXT5 layout).
  - Levers (60 → 0): one `const unsigned short*` for the alpha block, advanced with `++`
    (a second `codes` pointer gives a new register); the colour index `k` is reused for
    the 3-bit alpha code and is `unsigned int`.
  - **fn_801319D8** stays at 1 (`or r10,r7,r10` in retail, `or r10,r10,r7` in ours). About
    70 spellings of the final OR (operand order, types, an inline helper, storing the
    global twice) did not swap it.
- 2026-12-21: wrote 12 of the 13 remaining empty stubs (only `Spawn__7CEffect…` is
  still empty). Strict 296 → **298/350**, literal-only 14 → 16, nothing lost.
  `python3 tools/verify_unit.py game/fog_debug_fonts_spatial_trees_suite --all`,
  asmcheck 0, lint 0 findings for this file, `main.dol` SHA-1 OK (the unit is
  NonMatching, so the DOL check does not cover it).
  - Strict: `fn_80132284` (x_bitmap copy setup, 415), `fn_80136CD0` (heap dump, 578).
  - Literal-only (code exact, constants pooled): `x_pow__Fff` (513), `fn_80124E74`
    (wire ellipsoid, 457).
  - Near: `fn_80129C90` 9 of 448 (one load register per axis), `fn_80124704` 18 of 476
    (centre reload scheduled earlier than retail at 0x28c and 0x4b8), `x_MemoryInit`
    26 of 101 (retail has a raw `.long 1` trap, so it cannot be exact in pure C++),
    `fn_8012F884` 43 of 440 (retail keeps `&saved` in a register and rebuilds
    `&screen`; ours does the opposite), `fn_80133140` 249 of 862 raw but 3 when
    register names and stack offsets are ignored (our frame is 8 bytes larger: retail
    shares one colour slot between the pixel loops).
  - Functional only: `x_sqrt__Ff`, `x_1oversqrt__Ff`, `x_asin__Ff`. Retail is
    hand-written paired-single assembly with fixed registers; ours uses the
    `__builtin_ps_*` builtins and spills at each float/PS conversion.
- 2026-12-21: wrote the last empty stub, `Spawn__7CEffect…` (CEffect::Spawn): 447
  instructions against 446, 130 raw differences, 18 when register names and stack offsets are
  ignored. Our frame is 16 bytes larger: retail copies the `begin()` iterator from a
  temporary (0x98) and computes the item address before constructing the spawn record.
  Strict stays **298/350**, literal-only 16. No stubs are left in the unit: the 3
  remaining placeholder bodies are 4-byte `blr` functions in retail.
- 2026-12-21: strict 298 → **300/350**, literal-only 16 → 19. The performance
  controller group is rebuilt on real classes (`PerfActorPtr`, `PerfActor`, `PerfVec`,
  …) with small inline methods instead of `char*` arithmetic:
  - `fn_801280FC` 25 → 0 and `fn_80129114` 133 → 0 (both strict).
  - `fn_801288DC` 167 → 0 (literal-only: named constants give 14).
  - `x_log__Ff` 4 → 0: one variable holds the zero and later `(float)e`.
  - `fn_80135544` 17 → 0: found by a random source-shape search.
  - Open in the same group: `fn_801282E4` 11 (the fourth `safe_ptr` call recomputes
    `self + 0x1C`); `fn_80129590` reaches 15 with an entry class whose constructor
    passes the clear size by `const int&` (not installed).
- 2026-12-21: `x_sqrt__Ff`, `x_1oversqrt__Ff` and `x_asin__Ff` cannot match in C++.
  Tested: `__builtin_ps_*` code gets f0/f13/f12…, is scheduled, and loads constants
  with `psq_l`; retail uses f0-f3 in a fixed block with `lfs` constants. This compiler
  also has no `__builtin_trap`, so the `.long 1` in `x_MemoryInit` has no C++ source.
- 2026-12-21: 300 -> 305 strict (45 fail), 19 literal-only (the previous bullet said 19 for that run; the tool reported 18).
  - Defragmenting memory managers rebuilt on one list-iterator class returned and passed by value:
    `fn_8012C43C` 109 -> 0, `fn_8012C6D0` and `fn_8012D0B0` 6 -> 0 (merge step as one inline helper taking both
    iterators by value, which explains the extra stack slot), `fn_8012D338` 14 -> 0,
    `__ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb` 17 -> 0 (empty tag objects in inline helpers).
    The last two also needed the `__builtin_new` -> `__nw__FUi` entry that other units already have in `sym_fixups.json`.
  - `fn_80130C54` 122 -> 0, literal-only: real vector class, the point written back through an inline setter only.
- 2026-12-21: 305 -> 307 strict (43 fail).
  - `fn_801378C4` 31 -> 0: the search loop writes the global directly and the compiler keeps it in a register. The combined
    word test is `isFree == 0 && isHigh == 1`; reading it through `*(int*)&walk->isFree` blocks that promotion by aliasing.
  - `fn_801375D8` 46 -> 0: `s_mem_block_hdr` methods (`Unlink`, `Push`, `ResetLinked`), size argument before start, and
    the tail pointer computed before the block pointer.
  - `fn_80124704` 18 -> 8: `z = center[2]; z += radius;` at the start of circles 2 and 3 (not yet exact).
- 2026-12-21: 307 -> 308 strict (42 fail), 22 literal-only. Code differences left in 14 matchable functions and the 4 assembly ones.
  - `fn_80133EB8` 92 -> 0 (strict): one set of `a, b, g, r` variables holds the texel and then the average; sums declared in
    b, g, r order; `srcY` named in the outer loop.
  - `fn_80133140` 249 -> 1: a function-scope pixel with an empty destructor, loop counters declared in each `for`,
    `tableSize` rounded in a second statement. The one left is `lbl_80270428` against `lbl_80270420+8`, the same address.
  - `fn_80125598` 12 -> 0 and `fn_80124704` 8 -> 0 (literal-only): `LineBuffer::Add` writes `verts[count].Set(x, y, z)` and
    `colors[count] = LineColor(color)`; coordinates scoped per circle.
  - `fn_801357B8` 31 -> 0 (literal-only): `t = x + C; t -= C;` and real literals instead of named externs.
  - `fn_801380B8` 25 -> 11: typed block pointer. Retail has 8 more bytes of stack and reloads the block after its null
    check. An `if (0)` block with two address-taken locals explains both, but that is a fakematch and was not used.
- 2026-12-21: `fn_80129590` 237 -> 15 differences: an entry class whose constructor clears it, one entry object per row.
  `fn_801288DC` had identical code and differed only in the call name; mapped `SpeedUsedToDetermineWalkingMode` in
  `sym_fixups.json`. `fn_80133140` still names `lbl_80270420+8` where retail names `lbl_80270428` (same address).
  Ruled out: `fn_801319D8` 60+ ways to combine alpha and colour (1 left, operand order of one `or`);
  `fn_8013031C` 140+ forms of the random index (register names only); `fn_8012F884` view declared as struct, array or
  wrapper (43 -> 40 at best, not installed). File boundaries:
  [note](../../sessions/2026-12-21-fog-suite-file-boundaries.md).

## Blockers

- x_sqrt__Ff / x_1oversqrt__Ff: square root and reciprocal square root
  routines using ps_rsqrte; parked as FP watch-items.
- `.rodata` ownership: literal-based functions cannot pass `verify_unit.py`
  until the unit's float constants are all literals in retail order and the
  range is added to `splits.txt`. Prefer a named `extern const` when it matches.

## Sources

- build/GJXP51/asm/auto_01_801236B8_text.s (retail disassembly)
- analysis-notes/evidence/compiler-lever-playbook.md
- 2026-12-21: split into 37 units: 314/350 strict (none lost), 25 units promoted. Six more functions pass because four units
  now own their constants (`vertex_format_setup`, `debug_line_segments` and the two memory managers).
  **Correction:** the "lint 0 blocking" results reported here and in this day's commit messages were wrong. The path was
  passed as `src/game/...`, so `lint_fakes.py` printed `MISSING` and checked nothing. The old file had 1,112 blocking
  findings, nearly all byte-offset casts. Pass `game/<unit>.cpp`.
