---
unit: game/engine_camera_mesh_transform_suite
symbol: engine_camera_mesh_transform_suite
status: matched instructions; not linked by this pass
score: 198/198
status: split (197 of 198 complete)
score: 4 exact of 198 retail symbols (session batch; unit not promoted)
updated: 2026-12-23
levers: []
---

# engine_camera_mesh_transform_suite

198 retail symbols, 0x8023EED8-0x80246270. Session work on the smallest
stubs first; 4 functions verified exact, the rest near-matches pending.

## Attempts

- 2026-12-23: `fn_802428C4` (32 B): int copy loop, single increment. `verify_unit.py` → `OK 8/8`.
- 2026-12-23: `fn_80244F94` (12 B): `*self = (char*)arg + 8`. `OK 3/3`.
- 2026-12-23: `fn_802454E8` (12 B): dereference field at offset 4, then offset 4 of that. `OK 3/3`.
- 2026-12-23: `fn_802454F4` (12 B): float pair store. `OK 3/3`.
- 2026-12-23: `fn_802458B4`/`fn_80245974` (20 B): zero two ints; compiler emits stores 0-then-4 via `r3`, retail has `mr r9,r3` then 4-then-0. `FAIL size 16/20`.
- 2026-12-23: `fn_80244F5C` (40 B): linked-list push_front. `FAIL 7/10 first@6094` (li scheduling).
- 2026-12-23: `fn_802442F8` (44 B): tail decrement; compiler drops the redundant `prev->f4 = tail->f4` store. `FAIL size 40/44`.
- 2026-12-23: `fn_80242934` (56 B) / `fn_8023FCF0` (56 B): vector clear, element sizes 4/16. `do { } while (--n)` form still drops the `bdnz` loop. `FAIL size 44/56`.
- 2026-12-23: `fn_802461C4` (60 B): `fn_800ACD94` wrapper. `FAIL size 48/60`.
- 2026-12-23: `fn_80246228` (56 B): `fn_0x80227458` count call. `FAIL 12/14 first@7364`.
- 2026-12-23: `fn_802418D8` (108 B): vector destructor wrapper. `FAIL 26/27 first@2a20` (deallocator load form).
- 2026-12-23: `fn_8023F044` (52 B): LinkNode insert. `FAIL 11/13 first@0174` (store order).
- 2026-12-23: `fn_8023EF0C` (112 B): vector push_back for ints. `FAIL size 124/112` (reserve form).

- 2026-12-24: 93 to 168 of 198 (instructions compared one by one). One cause blocked 27 functions: `clear()` must call the general
  `erase(index, count)` body of `x_vector.hpp`, and `insert` needs the body from there too. The blockers below about cleared vectors and two-field
  structs are solved. Item types are only known by size.
- 2026-12-24: near: `fn_80245D54`, `fn_80245EBC`, `fn_80245FC0` (one shape, 13 of 65 instructions differ: retail keeps `handle` and the new list node in
  different saved registers), `fn_8024335C` (removal of a value from a list; the comparison of iterators in retail goes through a 0/1 value in `cr7`), and
  `Reduce`, which has the same comparison. Not written: resizing with an element that holds strings (`fn_8023F1C8`, `fn_80241CFC`), `fn_80243278`,
  `fn_8024342C`, `fn_802438DC`, `fn_802458C8`, `fn_80245BF4` (bit reader) and the longer ones.
- 2026-12-24 (constants): the unit cannot own `.rodata`: its functions are shared copies, and their constants stand with earlier files in four places. The double and 255.0f of `fn_8023F274` go to 0x80267CD0
  with a `"rodata"` entry in `tools/sym_fixups.json`; the others are read by their labels (0x80269234, 0x8026A9C4-0x8026A9D0, 0x8026A9E0). `lbl_80269234` must be declared as an array, or its load moves up in `fn_80243AEC`.
  The two sections `.gnu.linkonce.t` are gone (declared specialization of `~vector<int>`, another assembler name for `safe_ptr<CActor>::operator CActor*`). Still 197 of 198.
  **What blocks it:** `fn_80245BF4`, and the *order of the functions*, which `check.py` does not show because it compares by name. Our object has the functions in the order in which the compiler makes the
  templates, retail in the order of the linker, and ours has 8 functions more (`Next`/`Prev` of the inline lists and others): `verify_unit.py` stops with "symbol count target=198 compiled=206".
  The unit must be split into small units, or its functions put in the order of retail, before it can be linked.
- 2026-12-24 (match/sounds2): **198 of 198**, 0 of 12 constants differ, 0 wrong calls. `fn_80245BF4`: the masked result is one `int` expression before the updates, and the updates are in the order data, left, bit.

## Blockers

- Store-order/`mr` allocation on trivial two-field structs (458B4/45974).
- `bdnz` loop dropped for vector-clear `do { } while (--n)` (42934/3FCF0); playbook lever line 52 form used, still short.
- Symbol count: 198 target vs 204 compiled (`--all` verification blocked).

## Sources

- `build/GJXP51/obj/game/engine_camera_mesh_transform_suite.o` disassembly.
- `analysis-notes/evidence/compiler-lever-playbook.md` (bdnz lever, line 52).

- 2026-12-24: 188 of 198 exact (168 before). The container functions call the templates of `x_list.hpp` and `x_vector.hpp`, included here under other names
  because the file has its own `x_std::vector`. `String`, `StringPair`, `StringRecord` and `MeshRecord` are INFERRED names.
  Open: `fn_80243AEC` (11, order of two loads in the list links), `fn_80242AE8` (15, registers), `fn_80243278` (40, a copy constructor), `fn_80242C60` (153, `insertRange` of 48-byte
  items), `Reduce` and `erase` of the nearby actor list (inline list calls in retail), the vector of `CPartInfo` (not written), `fn_802438DC` and `fn_80245BF4` (no body yet).
- 2026-12-24 (later): 197 of 198 exact (188 before). Written: the vector of `CPartInfo`, `Reduce` and `erase` of the nearby actor list, `fn_802438DC` (find_if over connections),
  `fn_80242AE8`, `fn_80242C60`, `fn_80243278`, `fn_80243AEC`. The six byte views and offset casts that `lint_fakes.py` reported are struct members now.
  - `fn_80242AE8`: two saved registers were swapped because their priorities are nearly equal (14/44 against 27/85). A separate `newSpace` variable adds one instruction
    before register allocation and turns the order.
  - `fn_80242C60`: `self->last - 1` instead of the local `oldLast - 1` in the backward copies.
  - `fn_80243278` returns `self` (a constructor); the register order depended on it.
  Open: `fn_80245BF4` (bit reader, 4 of 50 different). Only the place of `stw left` differs: retail stores it last, after `extsh`. Tried without effect: all orders of the three
  field updates, `int` or `short` results, unsigned fields, an inline `Skip`, `left` in a local. Best idea: something makes the store of `left` later in source order than the
  conversion to `short`, but every such form also changes the mask registers.

- 2026-12-24: **split into 17 units**, 16 complete (197 functions), main.dol SHA-1 OK. The region holds the separate copies of inline and template functions. The linker kept each
  copy with the first object file that had it, so the address of the first caller gives the original file: these addresses rise in groups. The units, with their first address:
  `actor_inlines` 0x8023EED8, `actor_grid_inlines` 0x8023F57C, `actor_type_inlines` 0x8023F9D4, `actor_type_list_inlines` 0x80241EE4, `light_inlines` 0x8024227C, `lightning_inlines` 0x80242AA4,
  `portal_inlines` 0x802439AC, `prop_inlines` 0x80244798, `region_inlines` 0x80244840, `render_grid_inlines` 0x80244CB4, `spring_manager_inlines` 0x80244F84, `text_message_inlines` 0x802451C4,
  `widget_inlines` 0x80245328, `skeleton_inlines` 0x802455A8, `mesh_vector_inlines` 0x80245A34, `bit_stream_read` 0x80245BF4 (`fn_80245BF4`, open: 4 of 50), `mesh_inlines` 0x80245CBC to 0x80246270.
  INFERRED: copies without a caller (0x802421E0, 0x8024397C) and the exact cuts next to them.
  Shared types: `src/game/shared_inlines.hpp`. No unit owns `.rodata`; `actor_inlines` keeps the `"rodata"` entry for 0x80267CD0.
- Lever for the order: the compiler writes explicit template instantiations last and in its own order, but a full specialization of a member (`template <> void vector<X>::reserve(...) { reserveItems(n); }`)
  at its place in the file. The body stays in an inline member. Members that are defined inside the class must only be declared there, or the specialization is not written.
