---
unit: game/portal
symbol: CPortal, CPortalManager, CPortalManagerHelper
status: matched
score: 71/71, .rodata 1280/1280
updated: 2026-12-26
levers: [pragma-implementation-inlines, real-constructors, front-back-accessors]
---

# portal

## Summary

Portal.cpp (0x800E25E4 - 0x800E80A4, 71 functions). 65 functions are equal by `range_check.py` (46 EXACT, 19 CONST),
3 are near, 3 are not written. (State of 2026-12-23; all 71 are exact since 2026-12-26.) The unit is NonMatching.

## Attempts

- 2026-12-23: first source. `range_check.py portal` → 42 EXACT, 14 CONST, 6 FAIL. `verify_unit.py game/portal --all` stops
  at "symbol count target=71 compiled=62", so it gives no score yet. No DOL check was run.
  - Functions from `fn_800E718C` on are `inline` after `#pragma implementation` and `#pragma interface`. This lets
    `fn_800E7198` (constructor) be inlined in `fn_800E7FCC` and also be emitted in retail order.
  - Real C++ constructors and destructors gave the store order; assignments in an inline helper did not (23/40 to 38/40 + CONST).
  - An empty `Allocator` needs `Allocator() {}`: without it the compiler stores a zero byte.
  - A base list needs a derived class with its own `~CNearbyActors() {}`.
- 2026-12-23, later: `fn_800E6308`, `InFrontOfPortal` and `UpdateNearbyActors` equal → 43 EXACT, 16 CONST, 7 FAIL.
  `begin()`, `end()` and `erase()` as real members with an `iterator` that has no constructor give retail's `crclr`.
- 2026-12-23, last: five more equal → 46 EXACT, 17 CONST, 4 FAIL.
  - `fn_800E25E4`: the list has its own `operator delete`; then the call of its destructor gets 0 (97/98 to 98/98).
  - `fn_800E6FFC`: `i` and `bucket` are declared once for the function (396 bytes to 100/100). A new `i` in each loop gives `bdnz`.
  - `fn_800E3290`: the last use of a register is moved up, so the order of the last assignments decides (45/59 to 53/59 + CONST).
  - `TriggerCausesDueToActorCrossing`: first form.
  - `MoveActorThroughPortal` 283/285 + CONST: the cast needs `if (!is) portal = 0; else portal = actor;`. `?:` and
    the reverse `if` load 0 first (276/285); `portal = actor` before the test moves the copy over the compare (279/285).
  - `fn_800E29F4` (automatic portal) 398/414 + CONST: `mfcr; rlwinm r0,r0,29,31,31` after `fcmpu cr7` is a test for less than
    zero, not for zero. A negative distance means "always near".

- 2026-12-23: `fn_800E2870` 97/97. The limit 0.5 is a constant inside the inline test (`IsNearPortalPlane`), not an argument; as an argument it is loaded too early (18 lines differ, or 8 with the right order).
  Bounds in the order x, y, left, bottom, right, top.
  - `fn_800E276C`, 14 forms, not solved: a helper `Choose(const String&, const char* other)` gives retail's size and branches (65/65, 10 lines differ), but loads `name` before the test. With
    `other` by reference, `?:`, one or two temporaries, or a reference to the string: 64 instructions.
  - `fn_800E3998`, about 45 forms, not solved: `normal` filled field by field gives 30 different lines (34 with the constructor), a sum built in steps 28. Retail loads y of the eye first and
    subtracts the distance before it stores the copy of the eye. No effect: `plane` assigned twice, vectors by value, order of the factors.

- 2026-12-23: `fn_800E276C` 65/65. One function-scope `text` holds the level name, then the default actor name (`text = self->name; name = text;`). This is the playbook row for "`b` plus an else-arm
  move": the temporary must also be set in another place. Without that second use: 64 instructions (13 more forms). `range_check.py`: 46 EXACT, 21 CONST, 1 FAIL (`fn_800E3998`).

- 2026-12-23: `fn_800E3998` 82/82. An inline distance function fills the normal field by field, reads the distance, and only then copies the point. Any other order of the three steps: 28 to 38 lines
  differ; the normal through its constructor: 28.

- 2026-12-23: `fn_800E6AD8` (`CPortalManagerHelper::Render`) written, 329/329. It sorts the portals by depth and draws them. The matrix product is `__builtin_ps_*`, as in `fn_8018afb4`; no assembly.
  What was needed: `matrix` and `position` declared together and assigned later (declared at the assignment: 300 to 321 instructions); one counter `i` for both loops (two counters: 52 lines differ);
  the index of the sort object stored before its key (after it: 20 lines differ). `Render` and `fn_800E56F4` can use the same `Product` and `Transform`.

- 2026-12-23: `fn_800E56F4` (PS2 name `BuildThroughMatrices`) written, 680/680. `Invert` comes from `fn_8018d5ec`, `RotateY` from `emit_shape_box_sphere`; both fitted at once.
  The products are `operator*=` (written out as `a = a * b`: 218 lines differ). `target->Inverse()` is read into a reference before `through *= ...`; inside the expression 112 lines differ, because the
  address of `through` is then taken before the branch. A reference to `through` at the top: 16.
  The matrix at 328 works as local to world here and the one at 392 as world to local, so the inferred name `inverse` for 328 is probably wrong. Not renamed.

- 2026-12-23: `Render` written as a draft. From 1821 instructions and 968 lines to 1797 and 126 (10 with register names hidden). What helped, in this order: view functions as members, not free functions
  with `&view` (556 to 372); `position` by value at its declaration; all matrices declared before the first call; `CopyPosition(camera, position)` instead of `=` (88 to 30); the restore of `position`
  before `newPosition` is computed (30 to 10).
- 2026-12-24: `Render`, about 100 more forms of the first two position reads (value, reference, pointer and out-parameter accessors, initialized or assigned, for camera and portal, with each form of the late reads). None is
  better than the committed one. The late `addi r20,r27,72` stands before the first copy loop with the addresses of `savedView` and `matrix`; gcse must not see the first read as the same expression.

- 2026-12-24 (2): `Render` 72 to 40 different, branch targets all right. The first read goes through an inline function that takes the **pointer by reference** (`PositionOf(const CActor* const& actor)`):
  the pointer is still a separate register when gcse builds its table, so the second address of `camera.position` is computed again, as in retail.
  Left, two places, and in both the **destination** address of a struct copy gets its register before the source in retail:
  - 0x15C, `portalPosition = self->position`: `&portalPosition` is r9 in retail (first choice), r5 in ours. By the numbers of local-alloc it has 3 uses over 15 instructions; a fourth use would give retail's order.
  - 0xC64, `matrix = Product(mirror, matrix)`: source r6 and destination r7; ours has them the other way round.
  About 35 forms without effect: assignment through reference, pointer, inline function (either order), returned reference, by value, `const vector3&` first, order of the declarations, place of `plane = 0`;
  for the product also a `PsMatrix` or reference for the result, `operator*`, `PreMultiply`. Worse: `mirrored` initialised at its declaration (207), `Translate` first (137).
  Best idea: something that adds a use of the destination address and is combined away later, the same in both places (perhaps a member `operator=` with its own body).
- 2026-12-24 (PS2-first pass): `Render` still 40 of 1797, no form compiled. The PS2 version has no mirror branch, and its first position copies are in our order, so it gives no hint. Next idea unchanged (see 2026-12-24 (2)).

- 2026-12-24 (match/draw): `Render` not worked on in this pass; 40 of 1797 remain.

- 2026-12-24 (Fable pass): `Render` 40 to 26 of 1797. The first place (0x15C, `portalPosition = self->position`) is exact; the matrix copy at 0xC64 is left.
  - What the dumps showed for 0x15C: before allocation the scheduler prefers the instruction in which more registers die (`rank_for_schedule`, register weight). In ours the address of
    `portalPosition` (pseudo 151) died in the store of word 2, so that store came before the store of word 1, and 151 had 3 uses (priority 3/14, r5). Retail needs one more use **after** the stores.
    That use is the copy that gcse adds (`new = 151`, `REG_EQUIV fp+8`) when a later block computes the same address into a pseudo. The copy gets no register, reload deletes it and writes `fp+8` at the use,
    so it leaves no instruction. With it 151 has 4 uses (8/15, first choice r9) and both stores have the same weight (source order).
  - Source form: `PreTranslate(through, Difference(savedPosition, portalPosition))`, an inline function with reference parameters, instead of the three subtractions written out. The existing
    `operator-` (copy, then `-=`) gives 116. A reference or wrapper at the `fn_800E3870` call gives 31: the copy then gets r24 and a `mr` appears. A reference declared right after the copy: 106 to 176 (cse and gcse make it the same register).
  - 0xC64 (`matrix = Product(mirror, matrix)`): source pointer 901 has 14 uses over 240, destination 900 has 13 over 226 (global priority 0.1750 against 0.1726; retail needs 900 first). The live length
    follows the first scheduling pass: `901 = 707` is placed at cycle 11 and `900 = 1754` at cycle 15, in free slots between the float operations of `Transform`. Two cycles more between them, or one more
    use of 900, gives retail's order. 17 forms without effect (26): `Transform` as free function, with locals, not const; `Translate` through a pointer; the product through a reference.
    Worse: product in a named temporary (86), `Translate` by value (104), `SetPortalPosition` by reference (188), `mirrored` declared before `mirror` (44), `Translate` first (123).
  - Best next idea: look in the mirror branch for another expression that retail wrote through an inline function with reference parameters (a later address of `matrix` or of the product temporary in a pseudo
    changes the gcse copies and the free slots), then compare `-dS -fsched-verbose=4` of block 89.

  - Second pass on 0xC64, same day, about 45 forms, still 26. Facts from the dumps (`-dg`, `-dS -fsched-verbose=4`):
    - Global allocation order has 901 (source) directly before 900 (destination). The first scheduling pass sets the live lengths to 120 and 113 (the `lreg` dump prints them doubled);
      42/120 against 39/113. One scheduler cycle is enough: `901 = 707` one cycle earlier (length 122) or `900 = 1754` one cycle later (111).
    - Block 89 has one free second slot per cycle. Order now: `707 = fp+1160` (7), `706 = fp+1144` (8), gcse copy `1765 = 706` of `&mirrored` (9), first `fmuls` (10), `901 = 707` (11), three float operations, `900 = 1754` (15).
      The copy `1765 = 706` is ranked before `901 = 707`; without that `901` gets cycle 9.
    - With `mirrored` declared before `mirror` the site is exact: `&mirrored` is then `fp+1080`, the same expression as a vector of the other branch, gcse uses one register with two sets for both, and that copy is
      ranked after `901 = 707`. But the two stack slots are exchanged (44 different), so this is not the source. It shows what retail needs: the copy of `&mirrored` later than `901 = 707`.
    - No effect (26): the assignment through `PreMultiply` (reference or pointer), `Assign`/`CopyMatrix` helpers, `MulInto`, `operator*`, `view.SetMatrix(matrix = ...)`, `Translate` written out, `mirror` declared
      after `normal`, `GetRotations` through a reference wrapper for `angles` or `cameraAngles` (`cameraAngles` is also at `fp+1144`). Worse: `mirrored` or `mirror` declared at the top of the branch (44 to 79),
      `mirrored` at function scope (476), product returned as `matrix4` (59), wrapper for the target's rotations (146).
    - Best next idea: `fp+1144` is `mirrored` in the mirror branch and `cameraAngles` in the other. If the other branch reads `cameraAngles` through a pseudo address that survives (an inline function with a reference
      parameter that reads more than the first field, or a struct copy), gcse would make the register of `&mirrored` one with two sets, as in the exact case above. Measure with `build/tmp/portal/metric.py`
      (prints position and live length of the two pointers) before the full score.

  - Third pass (idea: a second pseudo for `fp+1144` or `fp+1080`), 7 forms, still 26. `cameraAngles` read through `PitchOf(const radian3&)`, `RotateXBy(matrix, const radian3&)` or a pointer: 26, the
    address is folded to `fp+1144` and no pseudo is left (metric unchanged: 901 at position 10, 900 at 18). A real copy `radian3 cam = cameraAngles` does give the shared register and moves `901 = 707`
    to position 6 (length 248, the order retail needs), but it adds 10 instructions (371 different). `newPosition` (`fp+1080`) written through `AddTo(vector3&, ...)`: 72. `cameraAngles` declared first: 34.
    The operator form of `turn`: 230.
    - Retail rules the idea out as the cause: `fp+1144` appears there only as `addi r8,r1,1144` (mirror branch) and as the call argument `addi r4,r1,1144` (`cameraAngles`); in the snapshot branch 1144 is inside
      `targetMatrix`. A register with two sets would show a second `addi rN,r1,1144` into a saved register. So retail has the same single copy `mr r21,r8` as ours, and it is ranked after `901 = 707` for another reason.
    - Open question for the next pass: why `rank_for_schedule` puts `1765 = 706` before `901 = 707` in ours. Both have priority and register weight equal by the dumps; the next rules are the relation to the
      last scheduled instruction and the number of dependent instructions (`INSN_DEPEND`, which also counts users in other blocks of the same region). The SN source is in `GC source code/NGC_GNU_SRC/NGC/gcc/haifa-sched.c`
      (`rank_for_schedule`, `priority`); `debug_dependencies` is not printed by this compiler. A form that changes the users of `&mirrored` (the copy inside `SetPortalPosition(mirrored)`) or of the temporary at
      `fp+1160` after the loop is the place to look.
- 2026-12-26: CPortal and CPortalManagerHelper are real classes (portal.hpp); the compiler writes both method tables (0x802AC650, 928 bytes, unit Portal_table), which are linked although this unit is not. Render__7CPortalFR7CCamera stays at 26 of 1797 different. Slot 99 is PreProcess, not slot 98; the names of the slots 98, 100 and 103 are not known.
- 2026-12-26 (work/open2): **`Render` 1797/1797; 71 of 71 functions exact.** `matrix = Product(mirror, matrix);` is `AssignTo(&matrix, Product(mirror, matrix));`, an inline function that takes the **pointer by reference**
  (`matrix4* const& to`), as `PositionOf` of the first place does. 27 single changes of the six statements around it were measured: only the two forms with `matrix4* const&` for the target give 0 (the source by reference or by pointer to const
  pointer: both 0). The same with a plain reference or pointer 26, both operands by pointer reference 72, `Transform` by pointer reference 98, `Id(position)` 66, `Translate` by pointer reference 86 to 89. A pointer variable shared by both branches: 42 to 99.
  The scheduler dump explains the 26: the copy of `&mirrored` is a "birthing" instruction (`adjust_priority`: set once and live at the end of the block), so it takes the slot of the source pointer.
- 2026-12-26: the data is in retail's order now: the property table before `BuildThroughMatrices`, the message of the manager before `CPortalManagerHelper::Render`, the string of `x_debug.hpp` and four constants that nothing reads after it,
  no line end after "Retrying level load ... %s", and `const float limit = 0.5f` in `IsNearPortalPlane` (0.5 before 0; `0.5f >= x` and a separate `d` do not do it). The other FAIL lines of `verify_unit.py` (24 functions) have the right code; they all come
  from one missing word: the `.rodata` is 1,276 of 1,280 bytes. Retail has a 0 at 0x8026924C, between the constant of `Update` and those of `PreRenderEnd`, that no code reads.
- 2026-12-26 (work/fable): **unit exact, `Matching`; `main.dol: OK`, 1,296 bytes more of complete data.** The unread 0 at 0x8026924C is the constant of the separate copy of `ActorIsNear`,
  the function that is expanded in `UpdateAutomaticPortal` (its only constant is the 0 of `automaticDistance < 0`). No invented function is needed. What shows it:
  - The late functions of retail are exactly the small ones (all up to 0xD0 bytes are late, all from 0xEC bytes on are in place), in the order of the PS2 file: the original file was compiled with
    `-finline-functions`, which writes small functions at the end of the file in source order, also when all their calls were expanded. The linker then removed the copies that nothing calls.
  - In source order `ActorIsNear` stands behind `Update` and before `UpdateAutomaticPortal`, so its constant comes behind the 0 of `Update` and before the 0.1 of `PreRenderEnd`: the place of the unread word.
    `OpenAutomaticPortal` and `CloseAutomaticPortal` (PS2 names, same place) have no float constant and left no trace.
  - Source: `dynamic_cast_info`, the constructor and `Update` moved up to their place of the PS2 file, before `ActorIsNear`; `ActorIsNear` is written out (`#pragma interface`) with `STRIPPED_BY_LINKER`;
    `[".stripped", "", "stripped"]` for `Portal.o`; `-DMATCHING_BUILD`. Without the attribute the copy is in `.text` (72 functions against 71); without the copy: `.rodata` 1,276 of 1,280.
  - This replaces the request of `HasAutomaticDistance` below (same kind, but a function that the game does not have). Kind: unused separate copy in `.stripped`, as `ComputeLineEndPoints` of `PlayerLineMonitor`
    (the game runs the expanded copy; only the name `ActorIsNear` is a guess). A port keeps the function as it is.
  - The label form, compiled as asked (constants behind the gap read as `extern const float`, no copy in `.stripped`): the three 0.1 of `PreRenderEnd`, `PostRender` and `PostPostRender` work as labels, but
    the pi of `CalculateRotationThroughPortal` and the 90 of `CreatePortalActor` come from inline functions that are expanded twice (the member `CalculateRotationThroughPortal`, the constructor). As literals they
    land at 0x8026924C and 0x80269250 instead of 0x8026925C and 0x80269260 (`.rodata` ends `90, 0, pi, 90`); as labels the constructor reads 0x80269260 where retail reads 0x80269244, and every expansion of
    the member reads one address. It would need a second copy of both functions with the constant as a parameter. Not used.
- 2026-12-26, **request for an exception, not decided, not in the source; replaced by the entry above** (kind: the unused separate copy of an inline function in `.stripped`).
  1. *Levers.* The constants there belong to inline functions, which the compiler writes at the end of the file in the order of their definition; a constant of the file itself always comes before all of them, so an `extern const float` cannot stand
     there. Names for all constants from `Update` on do not work either: the constructor is expanded in `CreatePortalActor`, which reads its own 90 (0x80269260), and a named constant gives 0x80269244 there. None of the functions between
     `Update` and `PreRenderEnd` (`fn_800E72B8`, `TurnOff`, `HandleFingeredActor`, five empty ones) has a float, here or on PS2. Without the exception: 1,276 of 1,280 bytes. With `inline bool CPortal::HasAutomaticDistance() const
     { return automaticDistance != 0.0f; }` after `Update`, its copy in `.stripped`: `.rodata` 1,280/1,280, `verify_unit.py` 71/71, `main.dol: OK`, 1,296 bytes more of complete data (tested, then taken out).
  2. *Earlier approvals.* `Particle`, `Creature`, `PlayerLineMonitor`, `TikTok` and the creature files. Alike: a constant that nothing reads shows the removed copy. Weaker than most: the PS2 build has no function of this name; `HasAutomaticDistance`
     and its body are guesses (the test stands in `Setup`, `Update` and `MoveActorThroughPortal`). It is like `ValueNow` and `RangeNow` of `Yabu`.
  3. *Effect.* The function would say whether the portal opens by distance. Nothing calls it and it does not run. A port can keep or drop it.
  To apply: `STRIPPED_BY_LINKER` as in `PlayerLineMonitor.cpp`, the declaration in `portal.hpp`, the definition after `CPortal::Update`, `[".stripped", "", "stripped"]` for `Portal.o` in `tools/sym_fixups.json`, and `Matching` with
  `-DMATCHING_BUILD` in `configure.py`.
- 2026-12-26: the project owner approved the exception: the `.stripped` copy of `ActorIsNear` (recorded in `AGENTS.md`). Rebuilt and measured again by the coordinating session: same results with and without.

## Blockers

- None in the code. The `.stripped` copy of `ActorIsNear` is approved (`AGENTS.md`).

## Sources

- `prop`, `level_tail` (layouts and idioms), `swoosh` (`#pragma implementation`).
- 2026-12-23 (night/matching-progress): fn_800E7874 26/28 — code-identical except .rodata address. .rodata dump diff: first divergence 0x120 (float 0.5/0.0 order swapped), 0x170 (source has %s\n, retail %s\0), 0x330 onward ours 3 lines (12 bytes) shorter than retail. Per-function constant emission order; not fixed here.
