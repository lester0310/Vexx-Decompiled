---
unit: game/actor_grid_setup
symbol: fn_800D739C
status: partial
score: 7/15
updated: 2026-12-22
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
