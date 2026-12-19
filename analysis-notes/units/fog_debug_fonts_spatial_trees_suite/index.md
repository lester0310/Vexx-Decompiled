---
unit: game/fog_debug_fonts_spatial_trees_suite
symbol: fog_debug_fonts_spatial_trees_suite
status: in-progress
score: 103/350
updated: 2026-12-19
levers: [volatile-word-indexed-stores, unsigned-base-indexed-reads, extern-hoisting, symfix, unsigned-16bit-const-li-ori, volatile-store-order-pinning, self-return-base-copy, cross-unit-helper-symfix, stack-slot-self-return, two-call-callee-saved]
---

# fog_debug_fonts_spatial_trees_suite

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

## Blockers

- None for the accessor batch; larger functions will hit register-matrix /
  store-scheduling classes (see blocked-registry.json patterns).

## Sources

- build/GJXP51/asm/auto_01_801236B8_text.s (retail disassembly)
- analysis-notes/evidence/compiler-lever-playbook.md