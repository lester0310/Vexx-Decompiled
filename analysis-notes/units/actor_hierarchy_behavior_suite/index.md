---
unit: game/actor_hierarchy_behavior_suite
symbol: fn_800BA00C
status: pending
score: 23/25
updated: 2026-12-26
levers: []
---

# Actor hierarchy and base behavior

## Summary

After the parser split, actor code begins at 0x800BA00C. Unnamed leaf functions have provisional types. The register usage alone cannot distinguish pointers from integers or establish unused arguments.

## Attempts

- 2026-12-22: Recovered GetNext, saved position at +0x40, ForceRefresh, GroundInfoIsActive and other leaf functions. Stock build and verify_unit.py --all gave 33/355 exact (previously 14/355). All 19 edits matched. asmcheck found zero instructions. Next unresolved function is fn_800BA00C.
- 2026-12-22: Moved the five exact parser functions to compiled_text_parser_position. The remaining suite has 28/350 exact.
- 2026-12-22: Split at 0x800D221C, 0x800D24CC, 0x800D3868 and 0x800D3B0C. Component access 18/18 and world motion 17/17 promoted. Earlier range remains 0/134. History/orientation and collision/placement are separate pending units.
- 2026-12-24: fn_800BA160 (vector scale by 1/s, zeroes when s <= K) matched 25/25, asmcheck 0. Guard is `if (s <= K)` with the zero arm first; `if (s > K)` and `!(s <= K)` give a different branch layout. Zero-arm stores must be z, y, x (retail order); the other five orders fail. A temp-free `lbl_80267590` form with z, y, x also matches; the code uses the temp. Constants lbl_8026758C, lbl_80267590, lbl_80267594 are extern const (owned by other units); their values were not read. The `vector3` struct is defined locally, as in fn_8016e194.cpp. Unit score 1/134; the unit stays NonMatching.
- 2026-12-24 (range 0x800C23E4-0x800CAB80, 25 functions of CActor): 0 to 18 exact in `tools/match/check.py`, all bodies written, `asmcheck` 0, `lint_fakes` 0. `verify_unit.py` counts
  fewer, because the unit owns no `.rodata` yet. Compared separately: external call targets and globals of all 25 functions, and the bits of all float constants, agree with retail (fn_800C2B9C lacks one load). The parts and the parser are in
  `actor_hierarchy_behavior_suite_parts.hpp`. The unit uses `-mps-float` (frame 8 bytes larger for each saved float register).
  Open, with the number of different instructions:
  - `fn_800C2B9C` 5 of 49 (collision impulse). Retail loads the friction into f0, compares, then `fmr f1,f0`; and loads 0.0 again for the other actor's friction. Ours loads into f1 and copies f13.
    Tried: 24 forms (ternary, inline accessor on the collision with default -1.0f, separate locals, nested `if`). The accessor forms are worse (10 to 25). Best idea: `Friction()` of the other actor in another form, so that 0.0 is not shared.
  - `fn_800C812C` 3 of 321 (Render). Only the order of `lwz r0,28` against `lha`/`add` in the first `Render` call. Tried: about 12 forms of the call and of the matrix local. Best idea: another declaration of `CGeometry::Render`.
  - `Turn` 25 of 1663. All in `AddTurn` (retail instructions 125-172): the product at 8(r1) is read back through a pointer (`addi r8,r1,8`). Tried: about 45 forms. Best idea: a named operand gives the pointer, but the slots 8 and 24 then change places.
  - `Scale` 4 of 368, `Move` (with the response) 6 of 602, `MoveWithoutStepping` 121 of 439, `MoveWithStepping` 82 of 869: see the request below. With a stand-in, MoveWithoutStepping still has 5 (`lfs f31` of 0.01 two stores early, about
    25 forms) and MoveWithStepping 55 to 59 (saved registers r14-r19 rotated; `li r0,0` pair of the response constructor in the loop).
- 2026-12-24, **request for an exception, not decided and not in the source**: the four functions above start with a trace of code that left no instructions. It ends the first basic block, so the first loads are not shared with later ones.
  1. Levers, instructions different (Scale / Move / MoveWithoutStepping / MoveWithStepping): none 4/6/121/84. `do { } while (0);` 0/0/121/82. `for (int k = 0; k < 0; ++k) { }` 0/0/11/55. `const CActorPhysics* p = self->physics; if (p) p = p + 1;` 0/2/7/57.
     `CActor** it = space.actors.last; if (it) it = it + 1;` -/-/5/-. No effect: empty `if`, `goto`, `switch`, bool locals.
  2. Earlier approvals of the same kind: `GC_VRAM` (`do { } while (0)`, 2026-12-22), `skeleton_stream` (inferred loop) and `swoosh` (inferred block), both 2026-12-23. Alike: retail shows that something stood there, not what. Unlike: here it is four functions, and only two become exact.
  3. The functions move and scale an actor and resolve its collisions. The addition does nothing in the game; what stood there (perhaps a debug check) is a guess. A port can drop it.
- 2026-12-24: .rodata prepared, not promoted: 0x80267734-0x80267A70. Order and values equal retail for all exact functions. Left: `Move` (0.06 and 1e30, 0.01) and `Scale` (0.01), both open.
  The property table 0x80267910 is defined here now, and the shadow warning has retail's text.
- 2026-12-24 (second pass): 17 to 19 of 25 by `tools/match/check.py`.
  - Exact now: `CheckForSpecialRegionConsiderations` (the second test reads a copy, `int inWater = found;`) and `Turn` 1663/1663 (`Assign` takes a small object that holds a pointer to the quaternion).
  - `constants.py` reports one wrong string in `fn_800C8D08`, not from this pass: retail lbl_80267848 starts with "WARNING: Actor '%s' was told to render,".
  - `fn_800C2B9C` 5 of 49: 13 forms of the choice and 55 combinations of material getter and choice; best still 5. `fn_800C812C` 3 of 321: 45 forms (helpers, wrappers for each operand, 8 signatures of `Render`,
    117 flipped return types); all 3 or worse.
  - The four functions with a trace at the start. Measured again (Scale / Move / MoveWithoutStepping / MoveWithStepping): none 4/6/121/82; `while (0) Call();` 0/0/121/82; `for (;;) { break; }` 0/0/121/82; `if (0) Call();` 4/6/121/82;
    `for (int k = 0; k < 0; ++k) { }` and `for (CActor* a = 0; a; a = a->NextPassenger()) { }` 0/0/11/55; a loop that runs 1 or 3 times 3/5/83/58. `Scale` and `Move` need only the loop notes, which are a
    barrier for the scheduler; the other two need a loop with a start value and a test. An idea, not proven: a debug macro of the original that expands to a loop which never runs. Not added.
- 2026-12-24 (Fable pass): 19 to 20 of 25. `fn_800C2B9C` (BounceBack) 49/49 exact. Three causes: it returns the float of `fn_8007A82C`, or -1 (the callers in `fn_80175a7c` use it; that keeps the load of -1);
  the choice is `material && friction >= 0 ? ... : other.Friction()` with one `else` reached from two tests (so 0.0 is loaded again); and one variable `factor` holds the material's friction and then this actor's
  (lever of `fn_800C13C0`, see the playbook). About 50 forms measured before that.
  PS2 `Scale` and `Move` have a guarded first-time initialization of `_RecursionCount` where GameCube has its trace; initializer forms on GameCube (`= 0`, `= int()`, a `const int`) change nothing (4).
- 2026-12-24 (Fable pass, `fn_800C812C`, still 3 of 321): the difference comes from the second scheduling pass (`-dR -fsched-verbose=4`), not the first. In the block of the early return the ready list holds
  the load of the function pointer and the load of the `this` offset together; ours takes the offset first (`lha`, `lwz`, `add`, `mtlr`), retail the pointer (`lwz`, `lha`, `mtlr`, `add`). For `RenderMatrix` in the same
  block ours takes the pointer first, as retail does. Retail's second `Render(matrix, field464)` (0x364) has our order, so the two call sites differ in the original. Measured, all 3 or worse: call with the
  matrix as direct argument (66), `buffer` as argument (4), pointer instead of reference, the float as local or reference. Next: find what differs between the two sites (another overload, an inline wrapper, or a
  different `this` adjustment) and compare the priorities the scheduler prints.
- 2026-12-24 (Fable pass): `fn_800C812C` 321/321 exact, 21 of 25. The early part is two returns with the same tail (`if (!geometry) { children; return; } if (!camera) { render; children; return; }`).
  The tails are joined after the second scheduling pass, and the `lwz r0` of the tail decides the order before the call. Playbook: "tail joined after sched2". Open: only the four functions with the trace at the start.
- 2026-12-24 (Fable pass 2, the trace at the start of `Scale`, `Move`, `MoveWithoutStepping`, `MoveWithStepping`): source unchanged, still 21 of 25 (4 / 6 / 121 / 82). The mechanism is now
  known for both pairs, the original statement is not. About 25 forms measured on `MoveWithoutStepping`, dumps `-dj -ds -dG -dL` read for the base and for the `for (k = 0; k < 0; ++k)` form.
  - `MoveWithoutStepping` (and `MoveWithStepping`): retail's `addi r30,r31,284; addi r24,r31,72` before the first `cmplw` are placed by the PRE of **gcse** (`PRE/HOIST: end of bb 1 / bb 2, copying expression 5`
    in the `.gcse` dump), not by cse or loop. PRE here is block-based lazy code motion (`lcm.c`): a computation can only be placed at the *entry* of a block. In our build the first test is in block 0 together
    with the parameter copies, `self + 284` is not transparent there, so nothing is placed and each later block computes its own address. Retail therefore had a block boundary between the parameter copies and
    `if (space.Actors().empty())` that was still there at gcse time (after jump1 and cse1) and was removed later. A zero-trip loop does that; `do { } while (0)`, an empty `if`, `goto` and `switch` are gone before gcse.
  - Measured (different instructions of 439): base 121; the zero-trip `for` before the `if` 11, after the `if` 121, after `response` 128; whole body in `do { } while (0)` or `for (;;) { break; }` 134; in
    `for (k = 0; k < 1; ++k)` 172; reference locals at the top (`CActorArray& actors`, `vector3& delta`, `const vector3& position`, used everywhere) 103 to 162 in 8 combinations: they give the `addi` before the test,
    but then x is read as `0(r30)` where retail reads `284(r31)`, so retail's addresses are not source variables. Reference locals plus the `for`: 29 to 152.
  - With the zero-trip `for`, 6 of the 11 left are at the start: retail copies `space` before `self` (`mr r27,r4; mr r31,r3`) and loads `begin` before `end` (`lwz r11,24(r27); lwz r0,4(r9); cmplw r0,r11`). So the
    lost statement probably read `space` (its use count is one higher than ours). That fits the earlier measurement `CActor** it = space.actors.last; if (it) ...` (5 left).
  - `Scale` and `Move`: only the loop notes matter (barrier for sched1), as measured before. On PS2 the guarded initialization of `_RecursionCount` stands there. GameCube keeps the two counters in `.data`
    (0x802A62E8, 0x802A62EC), which this compiler does only for an explicit initializer (`= 0`), and the compiler source (`cp/decl.c`, `expand_static_init`) always emits a guard variable for a non-constant
    initializer. So no declaration of the static alone gives loop notes without a guard on GameCube; forms `= 0`, `= int()`, `= const int`, inline function were measured in the first Fable pass. The two builds
    differ in source at this place, or the trace is a separate statement (a debug or check macro that expands to a loop that never runs) that PS2 does not show. PS2 `MoveWithoutStepping` starts directly
    with the `empty()` test and shows nothing else.
  - Not added to the source: every form that works is a guess. The request for an exception above stands; new for it: the stand-in must be a zero-trip loop before the first statement, and for the two
    `MoveWith...` functions it probably has to read `space`.
- 2026-12-26 (work/open2): `check.py` 21 of 25, unchanged. `ResolveCollisionFromSpinningObject`, `BounceBack` and `HandleFailedStep` fail in `verify_unit.py` only by references to constants, because the unit owns no `.rodata` range yet; their code is exact.
  `MoveWithoutStepping`: 21 more forms, base 121. `self` with its address taken or by `const&` 144; `space` by `const&` 121; the test in an inline function with two returns, reversed, with a loop that returns at once, with iterators or by `const&` 121 to 122;
  `size() <= 0` 96 and a clamped size 97, but both with 443 or 444 instructions instead of 439, so they are not the original. Not kept. The unit needs the decision on the request of 2026-12-24 first (`Scale`, `Move` and both `MoveWith...` functions).

- 2026-12-26 (work/fable): 21 to 23 of 25. `Scale` 368/368 and `Move` 602/602 are exact with `do { } while (0);` as the first statement (one commit each, approved: an inferred block that runs once,
  the kind of `GC_VRAM` and `PlayerObject`). Without it 4 and 6 differ. `MoveWithStepping` 82 and `MoveWithoutStepping` 121 are unchanged in the source.
  - What the trace is, from the dumps (`-dG`, `-dj`, `-ds`): the retail RTL had a **label without uses** between the parameter copies and the first statement when gcse ran. It is what is left of a **loop that is dead
    when cse runs**: jump1 copies the test of the loop to its entry, cse folds it to a jump over the loop, and `delete_barrier_successors` stops at the label of the loop (a backward reference), so the dead loop
    stays until the block search of gcse removes it; the label of the exit stays with 0 uses and starts a block. A dead `if` without a loop leaves nothing (its labels are forward and go with the jumps).
    Measured (S/M/W/N): `for (int k = 0; k < 0; ++k) { }` 0/0/55/11; `if (0) { for (int k = 0; k < 3; ++k) { self->SetPosition(self->Position()); } }` 0/0/55/11 (a switched-off block with a loop, perhaps debug code);
    `do { } while (0)` 0/0/82/121 (only loop notes: enough for the scheduler in `Scale` and `Move`). No label is left by: `int d = 0; if (d) f();`, `if (Dbg()) f();`, `while (Dbg()) f();`, `do { } while (Dbg());` with
    an inline `Dbg` that returns false.
  - Second kind of trace: a **test whose body only computes a value that nothing reads**. flow deletes the body, the compare and the branch stay through the first scheduler and the allocator (they count as uses
    and end a block) and jump2 deletes them after reload with the loads that feed them. `CActor** it = space.actors.last; if (it) it = it + 1;` gives `MoveWithoutStepping` 5 (the start is exact: `space` is copied first
    because the dead load depends on it).
  - `MoveWithoutStepping`, the 5 left with that form: `lfs f31` (0.01, the argument of `SetLength`) comes before the last two stores of `away`; retail has it last before `bl x_sqrt`. From `-dS -fsched-verbose-6`: load and
    stores have priority 6 (all must precede the call). In ours the load wins for two reasons: it is "birthing" (`adjust_priority` raises it to 7: its register is set once and lives past the block), and its register
    weight is 0 (one register born, the `lis` register dies) against +1 of a store. With the variable set more than once (`lastFraction = 0.01f; SetLength(lastFraction)`) the priority stays 6 and the weight still
    decides. Retail needs weight(load) >= weight(store): the sums die at the stores, or the `lis` register lives on. Forms measured, all 5: a local `tiny`, the constructor with three sums, a free function, the
    argument by `const&`, `Rescale(away, away.LengthSquared(), 0.01f)`, squares computed before the stores with scalar locals; worse: `away` assigned after its declaration 65, length first 16 to 17, reuse plus squares first 15.
  - `MoveWithStepping`, with the loop form 55: `info` (pseudo 86) has 7 uses over 760 instructions (priority 184) and gets r14; retail gives it r19, before five others (priorities 219 to 343). It needs 9 to 12 uses,
    so retail had 2 to 5 more uses of `info` at flow time that left no instructions: dead tests of `info` or of its fields (second kind above).
    Measured with the loop form at the top and dead tests behind `if (!info) { ... return; }` (W of 869): `int a = info->words[0]; if (a) a = a + 1;` 26 (r18, one register short); the same for `words[0]` and
    `words[1]` **16, all registers right**; more such tests 16. A chain `if (a && b && c) dead = 1;` leaves the compare of its first test in the code (872 to 874 instructions); `if (x) dead = 1;` alone is
    turned into a flag and counts nothing. The 16 left are four scheduling places that the tests do not reach: `cmpwi r9,0` before `li r0,0` in the first `Geometry()` test (ours has `li` first), `li r27,0` seven
    instructions later than ours, `lfs f0,16(r19)` one later, and the two `li 0` of the response constructor (retail has one `li r0,0` for both stores). Which fields the lost tests read is a guess, so nothing
    of this is in the source. One more place: the two `li 0` of the response
    constructor in the loop (ours 870 instructions).
- 2026-12-26: the project owner approved the exceptions of `Scale` and `Move` (recorded in `AGENTS.md`). Rebuilt and measured again by the coordinating session: same results with and without.
- 2026-12-26 (work/fable, second run): 23 to 24 of 25. `MoveWithoutStepping` **exact (439/439)** with two inferred values (commit `176d85e2`); the constants of the unit in retail's order and
  the `.rodata` range owned (commits `b8d5786e`, `4901191b`): `main.dol` OK, 23 functions pass `verify_unit.py` (`MoveWithStepping` is not exact, and `MoveWithoutStepping` fails there only because that one is 8 bytes longer). `MoveWithStepping` is 82 in the source, best test form 16. Not promoted.
  - **`MoveWithoutStepping`, the last 5**: retail has the `lis` of the 0.01 outside the block of the sum at the first scheduling pass. Then the load has no instruction before it in the block, so it gets no raised priority
    (`adjust_priority` runs only for an instruction that becomes ready through another), its weight is +1 like a store (the `lis` register does not die), and it comes last by original order. In our build the `lis` is in the block, the load is
    "birthing" and comes early. Source form that gives it: the 0.01 goes into a variable, then a test changes the variable, then the literal is used: `float nudge = 0.01f; if (hits) nudge = 0.0f;` before `vector3 away = lastNormal + normal;`.
    cse reuses the `lis` of the first load for the second, and the test is a block boundary until jump2. Measured (N): with it 0; the test after the sum 5; an `int` test without the variable 5; `SetLength(nudge)` 5; a test on a pointer of `space` 28 to 31.
    The PS2 build calls `CContact::Normal()` as a real function exactly here (and `Fraction()`/`Normal()` in `Move` line 501 and three times in `Turn`), nowhere else in these functions: something at these places kept its compiler from expanding the accessor.
  - **The start of `MoveWithoutStepping`**: any pointer read from `space` and tested works (`first`, `last`, `limit`; body `= 0` or `+ 1`): 0. Through `space.Actors().begin()` 116, an `int` or `float` set by the test 116. In the source: `CActor** first = space.actors.first; if (first) first = 0;`.
  - **Order of the constants** (new evidence for `Scale` and `Move`): retail has 0.0 first among the constants of both (0x802677E0, 0x8026779C), but the code reads 0.01 and 0.06 first. So the lost code at the start made a float 0.0.
    `do { } while (0);` left 0.0 second. Forms with the code exact **and** the constants in order: `for (float t = 0.0f; t != 0.0f; t = 0.0f) { }` (in the source now), `float t = 0.0f; while (t != 0.0f) { t = 0.0f; }`, `float t = 0.0f; if (t != 0.0f) { do { } while (0); }`,
    `float t = 0.0f; if (t != 0.0f) { for (int k = 0; k < 3; ++k) { } }`. `for (float t = 0.0f; t < 0.0f; ) { }` gives `Move` 36; `float t = 0.0f; do { } while (t < 0.0f);` 4 and 6. `MoveWithStepping` and `MoveWithoutStepping` do not have 0.0 first, so their trace is another statement.
  - **Three unread constants at 0x802677AC** (0.0, 1e30, 0.01) between the constants of `Move` and `GetShoved`: the same three as `GetShoved`, in the same order. A named array (`lbl_802677AC`) at that place in the source gives the bytes; `symbols.txt` has the label now.
    The PS2 build has the separate copy of `Intersection::CContact::Fraction()` at this place. What function stood there on GameCube is not known.
  - **`.bss` (0x80309E20, 344 bytes) not owned**: it is five function statics of `ParseProperty` with their guards (`NoMotion$12675` ... `init$12780`), and their destructor `__tcf_0_Actor_cpp` is in `Actor.cpp` (0x800D3AE0). This unit is the first part of the original `Actor.cpp`
    (`__tcf_0_Actor_cpp`, and the late copies of `CActor::Mesh`, `Move(const vector3&, CCollisionSubspace*, int)` and `ClearShove` are in the range of `Actor.cpp`). The clean way is a join with `Actor.cpp`; then the statics become real ones.
  - **`MoveWithStepping`, the 16 left** (form: loop that never runs at the start, two dead tests of `info->words[]`, inside the loop or after `if (!info)`), all four are places where our first scheduling pass has an instruction ready earlier than retail:
    1. `cmpwi r9,0; li r0,0` in `Mesh()` (ours `li` first). Our RTL has compare, `li`, jump in that order (the jump pass puts `x = 0` between compare and jump) and the scheduler moves the `li` up, because it is ready at once. The late copy `Mesh__6CActorFv` (0x800D2ACC) has retail's order, the const copy the other. Forms of the accessor (5) do not change it.
    2. The response in the loop (`stw` to 240, 8, 24, 4 with one `li r0,0`; ours 240, 4, 8, 24 with two). In ours the loop pass moves the three constants 1, 0, 4 out of the loop (the 0 only in its second run: `threshold * 7 >= 427`, threshold 64 less 3 for each move before it), reload brings them back,
       and the stores keep the order of the source. Retail has the order of the first response (not in the loop), so its 0 was not moved: its loop had more instructions at that time, or two more moves came before it. 4 to 8 dead tests in the loop (to 445 instructions) do not reach it.
    3. `lfs f31` (0.0) before `lfs f0,16(r19)` in `Stride()`: `0.0f == stride`, `!(stride != 0.0f)` and a local for the 0 give no change.
    4. `li r27,0` seven instructions later than ours (`again = 0` before the loop).
    A pointer test at the start (the form of `MoveWithoutStepping`) in place of the loop: 18.
- 2026-12-26: the project owner approved the two values of `MoveWithoutStepping`, the loops of `Scale` and `Move` and the three unread constants (`AGENTS.md`). 24/25.
- 2026-12-26 (join of `Actor.cpp`, step 1): on the shared classes of `CActor`, the same result as before: 24 of 25 exact, `MoveWithStepping` 3484 of 3476 bytes. `_parts.hpp` is gone, `_types.hpp` went from 999 to 219 lines.
  - `CPrecisePathFollower` has two bases, `CPathFollower` and `CGameClassAllocator`: the copy in `ParseProperty` copies the empty base at 56 as one byte. The unused member at 56 is gone. Its destructor is inline (`ParseProperty` expands it; the separate copy is at 0x802471E0).
  - `CGroundInfo` has the base `CGameClassAllocator` (`UseGroundInfo` calls its `operator new`).
  - `CCollisionResponse` needs a constructor of its own without arguments. With the default argument `tries = 4`, the 4 gets a register of its own and the stores of `Move`, `Turn` and `Scale` change order.
  - The first statement of `MoveWithoutStepping` must read the member of `space` directly. Through the accessor, 143 of 439 agree.
  - `CActor` 544 and 548 were called `m_ignores` and `m_alsoIgnores`. `ParseProperty` gives them the properties "Touches" and "Ignores", so they are `m_onlyTouches` and `m_ignores` now, in all files.
- 2026-12-26: joined into `Actor.cpp`. New notes are in `analysis-notes/units/actor/index.md`, also the exact form of `MoveWithStepping` and its request.
