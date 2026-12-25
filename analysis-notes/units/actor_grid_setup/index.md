---
unit: game/actor_grid_setup
symbol: fn_800D739C
status: matched-instructions
score: 15/15
updated: 2026-12-23
levers: []
---

# Actor grid queries and setup

- 2026-12-22: Separated the grid queries, insertion and lifetime routines from the verified traversal code. The constructor and destructor matched in scratch instruction comparisons. GridForRadius and clear still differ. The source retains placeholders pending reconstruction.
- 2026-12-22: Built with -mps-float: retail reserves 8 extra bytes per saved FPR in fn_800D8B98 (75/78 against 60/78, before relocations). All three AddActor functions, the constructor, destructor, Clear and GridForRadius recovered from the PS2 shapes; verify_unit gives 6/15 (first recorded as 7/15 by mistake). AddActor__17CActorRenderGrids (114/116) and Setup (74/78) differ at their constants, because the unit owns no .rodata yet. The first version also used 0.0f where retail has 1e28f for option 0x2000; fixed.
- 2026-12-22: `locate` must clamp both indexes inside one inline function with reference parameters. That keeps the row on the stack and the column in a register, and gives retail's stray `mr r9,r11`.
- 2026-12-22: Clear: `while (end() > begin())` with accessors that return references makes retail's second load of `last`; plain members do not.
- 2026-12-22: fn_800D7084 and fn_800D739C: retail loads `flags` (+0x34) again for the 0x80 test, ours reuses it. As a diagnostic only, a volatile read there left nothing but the r7/r8/r11 choice, since explained by the end row using the left column. So the reload is the only known difference. Not solved by helper, reference or iterator forms.
- 2026-12-22: Not written: fn_800D7B8C, fn_800D7F0C, fn_800D828C.
- 2026-12-22: fn_800D7630 written: 210/220 in verify_unit; every difference is in how a constant is addressed (retail's own `.rodata`). The lever was `bool test(mask) { return (bits & mask) != 0; }` on the flags words; `if (!(x & m)) return 0; return 1;` gave 211. fn_800D79A0 written: 42/123, 119 of 123 aligned.
- 2026-12-22: Why fn_800D7084 and fn_800D739C load `flags` twice (read from gcse.c and lcm.c in SN's source): PRE shares the two loads unless the actor pointer is set in the same basic block as the first load, before it. Walking link pointers (`while (*l) { actor = *l; ... }`) does give the reload and retail's registers, 159/165 aligned, but adds one more `lwz` of `*l`, which PRE then keeps as "isolated". A dead `p = 0` after `actor = p` aligns 160/165 with one extra `mr`; it is a diagnosis, not usable source. Still needed: a natural form in which `actor` is copied at the top of the body and the copy later disappears.
- 2026-12-23: 6/15 -> 13/15 in verify_unit. The unit now owns `.rodata` 0x80267D28-0x80267F18 (byte-identical), including the string of `fn_800D9040`, which retail stores before the constants of Setup. Two high halves that dtk misses in fn_800D7630 were added to `config.yml` (0x800D783C, 0x800D784C).
  - fn_800D79A0: compare with `(*it)->order()` directly instead of a local, write the depth test inside the loop's `if` (not as an inline function returning bool), and loop on `!done && it != results->last`.
  - fn_800D7B8C and fn_800D7F0C (they differ only in the state bit, 0x800000 or 0x1000000): `bool near = options.test(0x2000)`. An `int has()` helper was not inlined there.
  - fn_800D828C: same shape as the constructor of `render_grids`, exact on the first try.
- 2026-12-23: Open: fn_800D7084 (796 bytes against 792) and fn_800D739C (109/165), only because of the second load of `flags`. Clue: fn_800D7B8C does load `state` twice, since `++checks` stores to memory in the block of the first load, before it, and PRE then does not share the loads. So look for a store, or a set of `actor`, at the top of the loop body that a later pass deletes. Not measured: a table of `is()` definitions crossed with loop forms (for, while, nested if, reference, link pointer).
- 2026-12-24: fn_800D739C (32 of 165 different) and fn_800D7084 (35 of 198) tried again with 7 loop forms: a second pointer for the walk copied at the top of the body (`next`, then `actor = next`), copied as a reference or
  through an object reference, advanced early, assigned in the condition, and an inline iterator class with `*` as pointer or reference. The copies are removed before PRE, so the second load of `flags` is still shared (same count);
  early advance gives 63, a `const&` to the pointer 55, the iterator class 45 (it does not get smaller). Unchanged: 13/15. Best idea: a store to memory at the top of the body, like `++checks` in fn_800D7B8C.
- INFERRED: the meaning of `isVisible`, the statistics field names, and the functions behind the unused constants.
- 2026-12-23 (night/matching-progress): fn_800D739C re-tried. Playbook checked (CSE/PRE sharing; `mr r7,r0` row at playbook line 1974 — label/compiled-away code between reads). Ruled out this run: nested-if form (still `mr r7,r0`, 109/165), `bool solid/trig` locals (size 680/660), `actor->flags.test(0x80)` (109/165), direct `actor->nextCollision` walk (644/660). Restored original; still 109/165 — the `mr r7,r0` flags save instead of retail's second `lwz 52(r10)`.
- 2026-12-24 (match/navigation): not changed, no new form tried. The loaded value that is loaded again in retail (`flags`) may have the same cause as the friction in `fn_800C13C0` (actor_collision_response).
- 2026-12-24 (PS2-first pass): 15/15. `fn_800D7084` and `fn_800D739C` exact. The kinds are read directly in one place and through a member object (`actor->traits.has(0x80)`) in the other, so gcse sees two addresses
  and does not share the load. A `volatile` field also gives an exact match, but it is a fake (`docs/matching-method.md`), so it is not used. The struct `ActorTraits` is INFERRED.
