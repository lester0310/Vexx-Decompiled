# Draft translator: sources for the enemy and scene suites

`tools/draft` (see its README) wrote the sources of 19 suites that held only empty stubs: 735 more functions equal in `report.json`, none lost.
All units stay `NonMatching`; functions that are not written yet are empty stubs.

- `draft.py UNIT --write` joins the matches into one file. It refuses a file with code by hand, and a rewrite that would lose a matched function.
- Names such as `field324` and `Slot76` are places, not recovered names. Known: `Slot76` of the enemies sets the state, `field324` points to the
  state (first int = its number), `field88` is the level.
- `-mps-float` was added to 13 of the units. Evidence, per unit: retail functions that save `f31` have the 8 extra frame bytes, and the drafts
  reproduce their frames only with the flag (playbook, "Frame is 8 bytes larger per saved FPR"). The tool compiles both ways and keeps the flag only if fewer
  frames are wrong.
- Retail symbols that are not C++ identifiers are written as `sym_...` and renamed in `tools/sym_fixups.json`.

## Forms that the drafts needed

- State test: inline members `HasNo324()` and `Get324_0()`, which asks the first one.
- Default for a missing object (`p ? p->x : 0.0f`): an inline member of the owner, not a plain conditional expression.
- A choice between two arguments: a local variable first, with the test that makes the *second* value the assigned one.

## Traps

- ngccc leaves an object without functions when the compiler crashes. The tool finds the function by halving (`fn_80044BD0`).
- Paths that never join again double the work at each branch, so each function has a budget of steps.

## What blocks the rest, in order of value

1. **Embedded objects: done** (`'emb'` forms). Retail computes the address of an inner object first (`addi r9,r3,12; lwz r11,4(r9); lwz r0,8(r9)`), because an
   inline member of that object does the work. The drafts now give such an object its own struct and print the work as inline members (`Do<struct><n>`).
   What stays open: conditions that mix the inner object with others, and members that call a function with `this`.
2. **Order of `mr r3,r31` and the load of a float argument** after a state test (12 functions, for example `fn_801D5DE0`). A local for the state does not solve it.
3. **Stack slots of 4 bytes** that retail packs without a gap (`LoadAudioObject__13CSoundManagerFi`): one struct for all small locals, or scalars.
4. Undefined registers at a call: the called function takes fewer arguments than the analysis thinks.

## Files with code by hand: `--merge`

`draft.py UNIT --merge` replaces only the empty stubs of a file and leaves the rest as it is. A declaration that the file already has wins, and the new code casts to it.
Merged on 2026-12-24: `enemies_cghost_cyabuguard_combat` 63 to 77, `enemies_csliph_ctiktok_combat` 58 to 72, `engine_audio_render_context_suite` 230 to 245.
Two changes by hand came first: `fn_801E3D08` takes a float as its second argument (its caller `fn_801E37F4` passes it on), and the old attempt at `fn_801E3A18`, which did
not match, was emptied. Run it once per file: a second run would add a second block of types.

After the merge, the 59 raw offsets that older code by hand still had in `enemies_cghost_cyabuguard_combat` (31) and `enemies_csliph_ctiktok_combat` (28) became fields and virtual calls
of the same `Enemy` struct. All functions stayed equal, and lint reports 0 blocking in both files. A virtual call through the table at entry N is `Slot<N / 8>` (entry 608 is `Slot76`).
