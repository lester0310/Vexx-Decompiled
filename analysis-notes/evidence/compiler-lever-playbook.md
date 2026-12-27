# Compiler-lever playbook — GCC 2.95.3 / ProDG 3.9.3 (GJXP51)

**Status:** the game this was made for matches completely (2026-12-26). The levers come from functions that match now, and each entry names where it was measured.

**From another project?** The levers are for GCC 2.95.3 as SN Systems shipped it in ProDG 3.9.3 for the GameCube. A close GCC 2.95 for PowerPC should
behave alike, but we did not test one. CodeWarrior needs other levers. Names such as `fn_80196f8c` and `tools/verify_unit.py` belong to this repository; the
symptoms and source forms do not depend on them. Many entries use the older name of a unit or function; `tools/names/names.tsv` has the new one by address.

**Read this first when a unit is within a few instructions and you do
not know which source lever to pull.** It maps recurring *symptoms* to
*verified* source-level mechanisms, and links the full evidence note for each.
It is a living document: when you match a unit with a new mechanism, add a row
and a short section here.

Scope and rules: pure ISO C++98 source, no inline asm, no register pins, no
empty asm constraints. The historical `docs/sn_gcc_matching_guide.md` contains
asm/pin examples for *research* only; do not copy them into game source.

---

## 0. How to use this document

1. Run the diff and classify the residual: size/frame, register assignment,
   branch shape, store/load order, or relocation target.
2. Find the matching symptom in the table below.
3. Open the linked evidence note and copy the **source shape**, not just the
   prose. The exact declaration order and reuse pattern usually matter.
4. Reproduce with the candidate harness, inspect the compiler dumps, and only
   then try variations.
5. If the lever works, document it here and in a dated evidence note.

Authoritative success is always `tools/verify_unit.py <unit> --all`
(`OK <SYMBOL> N/N`), followed by the DOL SHA check and `asmcheck`.

---

## 1. Symptom → lever index

| Symptom in the diff | Mechanism / pass | Verified source lever | Evidence |
| --- | --- | --- | --- |
| A destructor calls the one of an `x_std::list` member with `li r4,0`, ours with `li r4,2` | A class with its own `operator delete` passes 0 to its base class | The base list has `void operator delete(void*)`, and the derived class an explicit `~X() {}` | `CActorsToFollow` in `free_follow_camera.hpp`; [flag](../sessions/2026-12-26-inline-functions-flag.md) |
| With `-finline-functions` one function stands with the small ones behind the initializer, retail has it with the large ones (or the reverse); its code is equal | The compiler counts instructions before optimization: small is at most 8 * (8 + arguments), with `this` | Another wording with the same result: `Position()` for `m_position`, `Player(this)` for the plain call, `ModeAge(this)` for `ModeTime()`, a named `const float` for a literal. The flag needs approval (AGENTS.md) | [flag](../sessions/2026-12-26-inline-functions-flag.md) |
| A constant that only a data table refers to stands behind the constants of all functions, and an `extern const` at the end of the file no longer reaches that place | GCC writes `static const` variables out last, behind the inline functions | `static const float kFromPercent = 0.01f;`, or a constant in an unnamed namespace, declared before the table | [Snuffle](../units/snuffle/index.md), [YabuGuard](../units/yabuguard/index.md) |
| The functions of a class with a method table land in `.gnu.linkonce.t.*` sections | All its virtual functions are inline, so no file owns the class | Make the first ones ordinary functions when retail has them directly behind the ordinary ones, in front of the inline ones (`CBaseGooBeast::ModeTable`). No help when all of them stand behind the initializer (`CBaseMummy`) | [GooBeast](../units/goobeast/index.md) |
| All `.data` behind one file is 4 bytes too low, or a static member lands behind all `.bss` | Our `.data` sections align to 4, retail's to 8; a static member without a constructor becomes a common symbol | `__attribute__((aligned(8)))` on the file's first variable, with the split ending after the padding; for the member, its real constructor where retail has the start-up code for it (`CRegion`); without that code, a plain variable with the linker name of the member (`CProp`; a constructor there adds three functions) | [data ownership](../sessions/2026-12-26-data-ownership.md) |
| `x < k` selects between `x * y` and `x * 0 * y` (two arms with nearly the same product), and the 1.0 is missing | `fold` moves a product into both arms of a comparison that is a direct operand | Write the comparison as a factor, `(x < k) * x * y`; not through an inline function, `?:` in a helper or an `if` | [particle_formula_table](../units/particle_formula_table/index.md) |
| A constant is almost, but not exactly, 1/n (`0x3D638EB0` for 1/18) | A generated source printed the reciprocal with six decimals | Write the short literal, `0.055556f` | [particle_formula_table](../units/particle_formula_table/index.md) |
| `lis` for a constant stands before a call, in a saved register, and the `lfs` after it: `f() < -5.0f` | A named `const float` sets the address where it is declared; a literal sets it at its use | `const float margin = -5.0f;` at the start of the block (before the calls, but after code of an earlier block). It also fixes the constant order when a ternary has its own constant: `const float delay = 0.4f; if (ModeTime() > delay)` | [Mummy](../units/mummy/index.md) |
| A text stands in `.rodata` long before the function that uses it | A text in an inline function is written where that function is defined | Put the use into an inline function at that place, not into a named array: the compiler folds a named `const char[]` into a second copy | [Mummy](../units/mummy/index.md) |
| Moving a file to shared classes: a small `static inline` helper is suddenly called instead of expanded, or gives a new function in the object | GCC 2.95 expands only what it has already seen | Put helpers before their first use, callees first | [CPlayerObject](../sessions/2026-12-25-cplayerobject.md) |
| After a file moves to a shared class, a flag test gives `andi.` or uses `r0`, retail has `li r9,1; andi.; bne; li r9,0; cmpwi` | Each inline level that returns a truth value keeps its own 0/1 until late; `int` with `return 0; return 1;`, `bool` with a result variable, and a nested call are three different forms | Do not change the shared accessor. Give the unit its own `static inline` test: `bool r = true; if (!(a->m_kinds & k)) r = false; return r;`, or a nested `Has(actor->m_kinds, k)` with `const u32&` | [CActor trial](../sessions/2026-12-25-cactor-trial.md) |
| Loading a part: retail tests the pointer twice or keeps `pointer == 0` in a register | `IsNull()` of the owning pointer is a value of its own | `int isMissing = m_part.IsNull(); T* x = isMissing ? 0 : m_part->X();`; use `Get()` where retail has one plain test | [CActor trial](../sessions/2026-12-25-cactor-trial.md) |
| A unit with a method of a derived class suddenly has a method table, copies of inline functions and many new symbols | GCC 2.95 puts the method table into the unit that defines the first virtual function that is not inline | Declare the real first override in the class (slot 1, `fn_800D221C`). In the unit that defines slot 1, keep that one function as `extern "C"` until its data is split | [CActor trial](../sessions/2026-12-25-cactor-trial.md) |
| After fields become class members, the load of a constant moves before the stores of other fields; retail keeps source order | The scheduler may reorder a direct member store; a store through a plain reference keeps its place | `template <class T> inline void Assign(T& field, const T& value) { field = value; }` for those stores only (constructors of `CDialogBackground`, `CSpawnedSet`) | [Creature classes](../sessions/2026-12-25-creature-classes.md) |
| Several branches end in the same virtual call that returns an `int`; retail shares the end, ours is shorter (160 against 168 bytes) | The result has a variable and a test of its own, so the ends are equal and are merged | `int entered = creature->SetMode(mode); if (!entered) return 0; return entered;` in an inline helper, instead of `return SetMode(n)` (`CYabuGuard::EnterRecoverOrNextBestMode`) | [Creature classes](../sessions/2026-12-25-creature-classes.md) |
| A compile "succeeds", but the object is missing or old | `ngcas` stops without a message, for example when a method with an `__asm__` name is **defined** (`.L_f*name`). `tools/wibo` now reports it | No `__asm__` name on a method that a unit defines; `tools/names/pair_methods.py` writes the pair | [CActor trial](../sessions/2026-12-25-cactor-trial.md) |
| Matrix-multiply (`matrix4::Transform`) has exact size and arithmetic, but FPR allocation and `sched1`/`sched2` order differ from retail | Extra inline accessor (`WorldMatrix()` returning `const matrix4&`) introduces an intermediate reference pseudo that shifts `sched1` LUIDs and `local-alloc` FPR assignment | Perform the `m_flags` dirty check inline inside `CActor::LocalToWorld` and call `m_transform.Transform(point)` directly on the member instead of through `WorldMatrix()` (`fn_801746a0` 160/160) | [fn_801746a0](../units/fn_801746a0/index.md) |
| Tail call through a function pointer is one instruction long: retail `mtlr r0; blrl`, ours adds `crclr 4*cr1+eq` between them (12 vs 11 insns) | ProDG variadic-call expansion inserts a CR clear before the link-register branch | Declare the handler pointer **non-variadic** (`void* (*)(unsigned int)`); at wider call sites cast the pointer (`((void* (*)(unsigned int, const char*, int))MemoryHandlers)(size, file, line)`) instead of declaring `(unsigned int, ...)`. `__nw__FUi`/`__nwa__FUiPCci` match 11/11. | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| A wrapper's sentinel argument materializes as retail's `li rD,0; ori rD,rD,S16` pair, but ours emits a single `li rD,-1` | Constant materialization: an unsigned 16-bit value above the sign-extended S16 range (e.g. 0xFFFF) needs a li+ori pair; signed -1 fits one `ori` | Pass the unsigned constant (`0xFFFF` / `(unsigned short)-1`) instead of `-1`; ProDG then emits the retail `li rD,0; ori rD,rD,0xffff` pair. Six 44-byte init wrappers (fn_80123AB8 et al.) match 11/11. | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Two stores to distinct .bss globals match retail's bytes, but relocations swap which global each base register holds | GCC materializes global-address labels in source reference order (first referenced → lowest base register); the store scheduler then emits the two stores in the reverse order | Reference the global retail stores *second* first in source; materialization follows source order and the scheduler reverses, reproducing retail's register↔global assignment (`fn_80134420` 10/10) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| A constant stored through a named local temp gets a different base register than retail, and volatile store-order pinning swaps the constant registers | Register allocation: a named temp is a separate pseudo competing for registers; volatile stores constrain scheduling but change constant allocation | Inline the literal (drop the named temp) and use field-order non-volatile stores; ProDG's store scheduler then emits retail's store order and the inlined constant keeps retail's register (observed on `fn_8012E77C` 7/7) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| `lwz` word copy loads from a parameter beat tied `fsubs`/`fmuls` in same-cycle `(lsu, fpu)` vs `(fpu, lsu)` pairs | `sched2` (`haifa-sched.c`) `depend_count` / `alias.c` `RTX_UNCHANGING_P` (`/u`) | Pass the 12-byte parameter as a `const` by-value aggregate (`struct vec3i { int x, y, z; };`, same PPC EABI `r4` pointer ABI) and read its fields directly (`*(int*)&proj.x = target_v.x;`) instead of `emit_block_move` (`proj = *target`) or pointer casts, which strip `/u` (`fn_80179a58` 148/148). | [fn_80179a58](../units/fn_80179a58/index.md) |
| Collision query loses the saved hit address | Register allocation and scheduling | Scope the temporaries inside the successful branch and take both destination and hit addresses before the first position read. | [fn_801ab574](../units/fn_801ab574/index.md) |
| Backward step uses a stale movement value | Register allocation and scheduling | Use the forward call output directly for the dot product and initialize the backward vector by value. This removes the extra vector copies. | [fn_8016c64c](../units/fn_8016c64c/index.md) |
| Repeated sphere radii keep the wrong registers live | Register allocation and scheduling | Use the actual radius symbols for each virtual call and reuse one temporary when rotating the centers. | [fn_80167990](../units/fn_80167990/index.md) |
| Float multiplication lacks a move into f1 | Register allocation and scheduling | Pass the scaled float to a double parameter. Declare the four vectors before the double output storage and add the table offset after scaling the index. | [fn_8017f180](../units/fn_8017f180/index.md) |
| Launch calculation loses its saved vertical component | Register allocation and scheduling | Save the Y word before the second call, then restore it conditionally. Negate gravity in its own assignment before multiplying. | [fn_801af708](../units/fn_801af708/index.md) |
| Curve copy uses a scalar loop | Register allocation and scheduling | Assign a structure containing all samples, then index its array directly and keep the wrapped index expression inside the second access. | [fn_801aa780](../units/fn_801aa780/index.md) |
| Cosine interpolation swaps two literal bases | Register allocation and scheduling | Pass both heights directly to the interpolation helper. Naming the first height before the call reversed the bases for zero and 0.21f. | [fn_8015d264](../units/fn_8015d264/index.md) |
| Cosine interpolation loses position copies | Register allocation and scheduling | Copy both coordinates after the setup calls and initialize alpha before the test. Reuse alpha for both default scales. | [fn_8015cb8c](../units/fn_8015cb8c/index.md) |
| Index increment and shift swap registers | Scheduling around a call | Scale the original index before incrementing the count, add the base offset after the count store and form the pointer after the draw. | [fn_8015be34](../units/fn_8015be34/index.md) |
| Initial f1 load precedes the last argument save | Conditional float result | Assign the first call to the default result and return it after the conditional | [Bounce response](../units/fn_80175a7c/index.md) |
| `verify_unit` FAIL with identical bytes; message shows `reloc=(…, A)/(…, B)` | Not a codegen issue: the relocation targets differ only in name | Vtable `lbl_XXXXXXXX` vs our `_vt.<len><Class>`: rename the retail symbol in `config/GJXP51/symbols.txt` to the real `_vt.` name. `__builtin_new` vs `__nw__FUi` (or other compiler-internal names): add a per-object entry to `tools/sym_fixups.json` (`collision_octree` 14/14) | [collision_octree](../units/collision_octree/index.md) |
| Retail loops use `mtctr`/`bdnz` (even with a pointer parked in CTR); ours compare and branch | SN GCC only forms branch-on-count loops for `do { } while (--n)` with an unsigned counter | Write `if (n) do { ... } while (--n);` with `unsigned int n`, and reuse one counter variable across loops; a value assigned to it before the loops (the source address) also lands in CTR (`x_memcpy` 88/88) | [x_memcpy](../units/x_memcpy/index.md) |
| Retail has one shared copy of an inlined helper tail; ours has two copies (function too long) | cross-jumping only merges identical insns, so both inlined copies need the same hard registers | Give each branch its own local (`if (T *p = ...) ... else if (T *p = ...)`) so a call-result branch does not bias the shared pseudo to `r3`; reuse the exact member expression (`bucket->empty`) the check used so CSE keeps one address register (`bucket_core` 134/134, 97/97) | [bucket_core](../units/bucket_core/index.md) |
| Retail null test is `mr. r3,r3` after an if/else that sets the result; ours emits `cmpwi r3,0` | combine only folds the move into a record-form `or.` when the test reads a pseudo that is a copy of the merged value | Copy the merged result into a fresh local (`void *result = block; if (!result) ...`) and use that local afterwards. Five allocator callbacks match without asm | [asm removal](../sessions/2026-12-17-asm-removal-allocators.md) |
| Ours folds a header load and pointer decrement into `lwzu`; retail keeps `lwz -4(rX)` and a separate `addi` | the load and the decrement share one pseudo, so combine forms the update form | Read the header through a second typed view of the original pointer (`unsigned int *header = (unsigned int *)pointer; ... header[-1]`) and decrement the `char *` separately (`fn_801599E0` 23/23) | [asm removal](../sessions/2026-12-17-asm-removal-allocators.md) |
| Retail copies one byte of an empty class to the stack with `lbz` and `stb` | A standalone copy can disappear, while a by-value constructor argument used in a member initializer produces the copy | Pass the allocator to the nested root constructor by value and initialize the allocator member from it. Explicitly instantiate only the outer constructor to avoid an extra symbol. | [actor_list_init, 14/14](../units/actor_list_init/index.md) |
| Vector snapshot uses r11 instead of r6 for X | Register allocation around a redundant copy | Copy all three components back after the dot product, even when the optimized code stores only Y and Z | [Direction copy](../sessions/2026-12-17-direction-copy.md) |
| Repeated mode tests lose guarded loads or use the wrong pointer copy | Common subexpression elimination and temporary lifetime | Inline one guarded read per comparison. For a middle run of copied pointers, reuse the temporary for the later virtual table | [Guarded reads](../sessions/2026-12-17-guarded-mode-reads.md) |
| Vector copy loads a constant into r7 too early | Pointer lifetime during inlining | Pass the stack vector by pointer to a single inline copy and normalization helper | [Cliff swing](../sessions/2026-12-17-player-cliff-swing.md) |
| Timer arithmetic swaps f10 and f11 | Register priority across disjoint lifetimes | Share the earlier absolute-angle temporary with the scale and wrap only the negation in a single-pass loop | [fn_8018a40c](../units/fn_8018A40C/2026-12-17-match.md) |
| Square-root return copied to f13 before clamping | FPR allocation | Initialize the distance variable from the lower bound before assigning the call result | [Distance](../sessions/2026-12-16-player-recovery-and-distance.md) |
| `lbzx` byte copy uses retail's base/index reversed (`lbzx r10,r11,r9` vs retail `lbzx r9,r11,r10`) | GCC's indexed-address expansion picks the pointer-typed operand as the base | Write the address as integer arithmetic with the offset first: `*(unsigned char*)(char*)((int)index * 4 + (int)base)` — the offset becomes the base register and the loaded base the index (`fn_8012E2C8`/`fn_8012E310` 18/18) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Byte-pack reads share a base address but the shared `add` flips operand order vs retail (ours `add r10,r8,r9` base+off, retail `add r10,r9,r8` off+base) | CSE of repeated `(off+k)+base` address expressions picks the base-first order | Hoist one base pointer `unsigned char* p = (unsigned char*)((int)off + (int)base);` and read `p[0]/p[1]/p[2]` instead of three separate `(off+k)+base` expressions; the single computation keeps retail's off+base `add` and the `lbzx`/`lbz` schedule (`fn_8013429C` 17/17) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Ctor zeroing stores all hoist above the `addi r3`/`addi r4` argument setup, breaking retail's store/addi interleave (14/18) | The callee returns a pointer (a constructor returns `this`; `memset` returns its argument), which changes how the call is scheduled | Declare the callee as returning `void*` and write plain stores in field order. **Do not zero through `volatile int*`**: that older advice was a fake and has been removed from `fn_8013058C` and `fn_8012BD28` (2026-12-22) | [random_pick_anim_link](../units/random_pick_anim_link/index.md) |
| Member-initialiser stores come out in an odd fixed order (for example 0x18, 4, 0xC, 8) | sched2 rotates plain stores; the last one often moves first | Try every order of plain stores before anything else; put all orders in one file as separate functions, one compile. `x = y = z = 0` stores right to left | [floating_physics](../units/floatingphysics/index.md) |
| Retail uses stack addresses directly (`addi r3,r1,N` before each constructor or destructor call, `lwz rX,N(r1)` after an `operator=`); ours keeps the address in a register | An inline wrapper that forwards to an external member adds a `this` pseudo, and GCSE then keeps it alive | Declare the real member: `T() __asm__("symbol");`, `T& operator=(const T&) __asm__("symbol");`. A destructor cannot take an alias, so declare `~T();` and map `_._<len>T` in `tools/sym_fixups.json` | [effect](../units/effect/index.md), [screen_sprite](../units/screensprite/index.md) |
| Retail does its integer stores before it loads float constants; ours loads the constants first | The loads can only move up when the stores cannot alias them | Read the constant as a non-`const` `extern float` and store the integers through plain `int` lvalues, not struct members (`fn_801300AC`) | [screen_sprite](../units/screensprite/index.md) |
| A 4-byte class local gets the first stack slot in retail and the last in ours, or the reverse | Without a user copy constructor it starts in a register and gets a slot last; with one it is in memory from the start | Add or remove the copy constructor (`effect` iterator: remove; `box_collision_part` color: add) | [effect](../units/effect/index.md) |
| Two equal field loads in separate branches collapse to one | Late cross-jumping | Write the result inside each branch before a common exit | [Cliff orientation](../sessions/2026-12-16-player-mode-and-cliff.md) |
| Indexed actor load and loop size use different base registers | Loop invariant motion | Recompute the list address independently for inline access and size, then derive the byte offset from the incremented index | [Actor lists](../sessions/2026-12-16-actor-list-loops.md) |
| Initializer argument move precedes the mask load | Return register lifetime | Check whether the initializer returns its input pointer | [fn_80179684](../sessions/2026-12-16-vector-and-iterator.md) |
| Code matches but `lfs`/`lfd` relocate to our `.rodata+N` instead of retail `lbl_…` | Constant-pool ownership | Use float literals in first-use order and add a `.rodata start:/end:` split for the unit (check that no other function uses the labels) | [six promotions](../sessions/2026-12-18-six-promotions.md) |
| Retail reloads a constant after a call or join; ours reuses a callee-saved FPR | `extern const` pseudo vs literal rematerialisation | Write the constant as a literal (unit owns its `.rodata`); a `float zero` local also keeps it live | [WallInFrontOfPlayer](../units/wallinfrontofplayer_13cplayerobjectcfrc10ccollision/index.md) |
| Load of a 0x8031xxxx global schedules differently | Const marks the load unchanging | Declare data/bss globals as non-const `extern float` | [WallInFrontOfPlayer](../units/wallinfrontofplayer_13cplayerobjectcfrc10ccollision/index.md) |
| `abs` compare's 0.0 load lands after an unrelated copy | RTL order of the constant reference | Use an inline `AbsF(x) { return x < 0 ? -x : x; }` instead of if/negate in place | [WallInFrontOfPlayer](../units/wallinfrontofplayer_13cplayerobjectcfrc10ccollision/index.md) |
| Switch comparison tree has the wrong root/subtree split | Case balancing counts every case value | Add the missing no-op case (`case 6: break;`); its compare is deleted later | [fn_80160b68](../units/fn_80160b68/index.md) |
| 4-byte hole after an `x_std::string` local | Declared copy ctor makes the class BLKmode, so its slot rounds to 8 | Declare `string(const string&)` when retail has the hole | [fn_80160b68](../units/fn_80160b68/index.md) |
| `ngcld` dies with `Bus error: 10` at LINK after a promotion | Link input count over ~2000 | See `tools/project.py` chunker: 3-object runs without auto data objects are merged | [six promotions](../sessions/2026-12-18-six-promotions.md) |
| Unit's last rodata symbol is "sized" 0x2C (float + garbage floats) and the split cannot end inside it | The tail is a per-TU copy of a header string, `"Blocking on an async load for CRC=%x.\n"` (223 copies in retail) | Read the DOL bytes; define `extern const char lbl_X[] = "...";` at the end of the source (a `static` array is dropped) and extend the split over it | [fn_8019c594](../units/fn_8019c594/index.md) |
| Abs-value `fmr`/`fcmpu` order vs register choice trade off (if/else = right regs, wrong order; copy-first = right order, zero constant takes f0) | global.c priority: zero pseudo 4 refs/11 insns beats `a` 3 refs/5 insns | Open; see unit notes | [fn_8016b6c0](../units/fn_8016b6c0/index.md) |
| Extra `mr rX,rY` just before an int→float conversion | The conversion's `floatsidf2_loadaddr` scratch is born right after the previous conversion's `floatsidf2_load` (`local-alloc.c` `fake_birth` refuses the register) because `xoris` tied `loadaddr` on `INSN_REG_WEIGHT` when its source integer was still live at a later loop-hoisted use | Compute the other use of the integer (`const char* end = str + len;`) *before* the `(float)len` conversion so `REG_DEAD(len)` sits on `xoris` before `sched1`; `INSN_REG_WEIGHT` drops to 0, `xoris` beats `loadaddr`, separates `load2` from `loadaddr3`, and eliminates the `mr` (`fn_8015c108` 159/159) | [fn_8015c108](../units/fn_8015c108/index.md) |
| Output pointer move appears between vector stores | Pointer lifetime across scale selection | Reuse a pointer temporary and repeat the output assignment on the zero-length path | [player_spin_cutoff](../sessions/2026-12-16-timers-collision.md) |
| Scale registers match but the random upper bound loads early | Constant address lifetime | Take the address before normalization and pass the symbol directly at the call | [fn_801b6630](../sessions/2026-12-16-vector-scale.md) |
| Timer and zero loads reversed before a comparison | Load scheduling | Read both operands through volatile-qualified lvalues in order | [fn_801b9e0c](../sessions/2026-12-16-xz-normalization.md) |
| Two disjoint constant-offset stores emit in the opposite order to retail | Store scheduling across provably disjoint offsets | Store through volatile-qualified lvalues in retail order; instruction words are unchanged (2026-12-19, `fn_80126244`/`fn_8012626C`/`fn_80130264`/`fn_80130270` all 3/3; six-float ctor `fn_8012A600` 10/10 via `volatile float*`) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Float load swaps with velocity address calculation | Load scheduling | Check the external float declaration | [fn_8016c970](../sessions/2026-12-16-velocity-and-rotation.md) |
| Missing cmplw branches and a repeated call in a sparse switch | Switch lowering | Use an unsigned selector and separate the final case | [fn_80188da8](../sessions/2026-12-14-turns-vectors-and-switch.md) |
| A float parameter loses f31 to loop constants | Loop weighting in register allocation | Test single-pass loops around an existing use outside the main loop and verify the register order at each depth | [fn_8019d5dc](../sessions/2026-12-14-player-slots-and-vector-test.md) |
| Three reference arguments are eight bytes too high but removing padding shrinks the frame | Local array layout | Expand the calls in the caller and use the low elements of one padded float array for the arguments | [fn_801b0d64](../sessions/2026-12-14-timers-and-candidates.md) |
| Several branches target the wrong copy of a virtual call | Tail merging | Load the table and mode in each arm and jump to the shared call. Give the fallback its own call and share the return. | [fn_8017a3e4](../units/fn_8017A3E4/2026-12-13-notes.md) |
| Turn step and positive limit share an FPR across a call | Inlined parameter lifetime | Copy the by-value step inside the turn helper and apply the sign only to the parameter | [fn_8016bfb4](../units/fn_8016BFB4/2026-12-13-notes.md) |
| Two adjacent float and pointer argument moves are reversed | Mixed argument order | Check the interleaving of float and pointer parameters in the prototype and call | [StartTimer](../sessions/2026-12-13-starttimer.md) |
| Particle time threshold and remaining time swap f28/f29 | Loop weighting in global allocation | Wrap only the final sum return in `do { ... } while (0)` | [Particle formulas](../sessions/2026-12-12-particle-formulas.md) |
| Allocator result moves straight to the second argument register; retail keeps a separate copy before the global manager load | The manager read and object store give the result different live ranges through scheduling | Load the global manager into a local before storing the allocator result. Pass both locals to the registration call. `fn_80053BAC` matches 31/31 | [scene particle recovery](../sessions/2026-12-11-scene-particles-link-events-recovery.md) |
| A floating-point word load swaps with a mask or an extra return move appears necessary | fdlibm word access and result assignment | Preserve the scoped unions and write the result back to the input variable. See [fdlibm word access](#fdlibm-word-access). |
| A string address moves to a saved register instead of staying in the argument register | GCSE followed by two loop motion passes | Check the high address in both dumps. Compare a guarded countdown and a separately computed field address. See [Loop motion threshold](#loop-motion-threshold). |
| Second global address moves out of a loop and costs an extra saved register | ProDG loop motion cost threshold | Compare both loop dumps and test a named method pointer and explicit state checks. See [Loop motion threshold](#loop-motion-threshold). |
| Y rotation hoists one before its sine/cosine call; X matrix-one store schedules late | Inline argument lifetime and matrix store source order | Load the one literal inside Y after sincos, reverse repeated cosine stores, and put X[0][0] after X[3][3]. Preserve configured -mps-float; HorizLookAt matches 199/199 | [horizontal look evidence](../sessions/2026-12-09-view-horizontal-look-promotion.md) |
| Expression feeding a call after an inner wait loop is computed before the loop; retail computes it after | GCSE PRE hoists an expression whose pseudo operands the inner loop does not change (`-dG`: `PRE/HOIST ... copying expression`) | Recompute one operand in the use block, for example `((uintptr_t)buf & ~0x1F) \| lead` instead of a `bounce` local. Loop invariant motion still shares the address register. `ReadProxy` reaches 136/136 | [DVD suite](../sessions/2026-12-12-platform-gc-dvd-subsystem-suite.md) |
| Loop-carried parameter takes a lower callee-saved register than retail (r27 vs r29) | Global allocation priority: the parameter's live range spans the whole function | Advance a local copy (`u32 pos = fileOffset;`) in the loop instead of the parameter | [DVD suite](../sessions/2026-12-12-platform-gc-dvd-subsystem-suite.md) |
| Retail copies an incoming argument to a volatile register (`mr r11,r5`) and reuses the argument register; no flat form reproduces it | Inline integration gives the parameter a fresh pseudo; in flat code regmove folds the copy into the incoming value | Write the function as a wrapper over an inline member or helper with the same parameters. `GAMECUBE_Read` → `pFile->Read(pDest, n)` matches 36/36 | [DVD suite](../sessions/2026-12-12-platform-gc-dvd-subsystem-suite.md) |
| Stores sharing one constant register come out in a different order than the source | sched1 prefers the insn that kills a register (REG_DEAD), so the last store using `li r0,0` is issued first | Order the source so the store retail emits first is written last. `fn_801b0d64` flags go to ascending order ending at the one retail emits first | [fn_801b0d64](../units/fn_801B0D64/2026-12-12-near-match.md) |
| A literal-pool float load is hoisted above an earlier float store (or retail hoists one ours keeps) | `extern const` loads are unchanging memory, so they never depend on stores | Toggle `const` per `lbl_` extern: const lets the load float up, non-const pins it after float stores | [fn_801b0d64](../units/fn_801B0D64/2026-12-12-near-match.md) |
| Request-pump loop is rotated and two stack temporaries swap (+24/+28) | Loop shape | `if (!empty()) { while (!empty()) { if (f() == 1) return; erase(begin()); } }`; do-while and `break` forms both miss | [DVD suite](../sessions/2026-12-12-platform-gc-dvd-subsystem-suite.md) |
| Fog mode loads before two float arguments; switch tree roots at7 instead of8 | Table alias dependency and explicit no-op enum case | Declare the lookup table const and retain the no-op case16. Own the verified literal/debug-string pool. engine_states matches all eleven routines at 492/492 | [engine evidence](../sessions/2026-12-09-engine-states-promotion.md) |
| Equality input shares a register with a later zero and initializer stores schedule incorrectly | Address-taken shared scalar and store-use death notes | Take the initialized zero temporary address, use it for one later store, and put the initial state assignment last in source. fn_8000ADB0 matches 14/14; typed reset records close the whole DVD bridge at 401/401 | [DVD bridge evidence](../sessions/2026-12-09-platform-dvd-memory-bridge-promotion.md) |
| String replacement prologue stores its incoming removal argument too early; shrinking guard disappears | Address-taken frame setup order and separate shrink pseudo | Read the current length before filling the shared frame, and compute a local shrink count before its guard. x_string_assign matches 114/114 + 53/53 + 73/73 | [recovery evidence](../sessions/2026-12-09-x-string-assign-promotion.md) |
| Retail reloads `p->y`/`p->z` after unrelated stack stores; ours reuses or hoists them | alias.c gives no known base to a pseudo set twice; cse drops the memory entries | Reassign the pointer twice (`p = (T*)self; p = (T*)(self+off);`) and compute components into locals before storing; route pointer initialisers through a trivial `static inline` to change register numbering (`fn_801895c8`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail stores a stack vector straight to `8/12/16(r1)`; ours goes through `addi rX,r1,8` and `0/4/8(rX)` | `emit_block_move` of a struct copy uses one register base address | Copy the vector as three `int` elements, `((int*)&v)[i] = s_[i]` (`float` element copies become `lfs`/`stfs`). For copy-out, load all three words first, then store them (`fn_80170358`, `fn_801aef60`, `cspawnonlevelreloadlinkevent_apply`, `fn_8016062c`) | [batch 3](../sessions/2026-12-09-near-match-batch3-promotions.md) |
| Extra callee-saved GPR and a frame 8 bytes larger: `&local`, passed to two calls, stays live across the first one | The call-argument pseudo is reused by cse for the second `&local` | Call the *first* function through a `static inline` wrapper, so `&local` goes straight into hard r3 and the second use rematerialises `addi` (`fn_80196c74`) | [batch 3](../sessions/2026-12-09-near-match-batch3-promotions.md) |
| Retail does `bne` to a fallback call at the end of the function; ours places it right after the compare | Block order follows the source then/else layout | Invert the early-out: `if (c == 0) { body; return; } else { return fallback(); }` (`fn_801aed2c`) | [batch 3](../sessions/2026-12-09-near-match-batch3-promotions.md) |
| Constant `lis` hoisted out of a loop into callee-saved regs (bigger frame); retail recomputes it inside the loop | loop.c invariant motion | `goto test; for(;;){ body; test: if(!c) break; }` — loop entered mid-body is not optimised. **First try a normal `for` that reads the element through a member `operator*()` of the iterator**, not its field: it gives the same code (`CSumo1::Begin` in `Sumo.cpp`, the former `fn_801b2574`, 50/50; with the field 22 differ) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| A `lis`/address pseudo beats a pointer for a callee-saved reg; `.lreg` shows inflated `REG_N_REFS` | uses inside `do{}while(0)` count at loop depth | Turn the `do{}while(0)` macro into a `static inline` function (`fn_80189790`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail materialises a bool (`li r9,1; andi.; bne; li r9,0; cmpwi`); ours branches on `andi.` | jump.c folds a plain bool local | Test through an inline `bool` **member** function, `((Flags*)p)->Has(m)` (`fn_8017dfc0`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail `mr` + `subfic/adde` for `== 0` after a loop; ours `mcrf`/`mfcr/rlwinm` | gcse PRE copies the CC of an identical earlier compare | Re-read the same variable from memory after the store-free loop (`fn_8017f8d8`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Ours emits `li r3,0; b` on the return path; retail returns the shared `mr r3,r31` | cse1 knows `r == 0` on an early-return fall-through | Nested `if (r != 0) {…}` instead of `if (r == 0) return r;` (`conditionistrue_19chitbycreature…`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| `lfs` of an extern constant hoisted above member stores through `this` | alias.c `fixed_scalar_and_varying_struct_p` | Read it through a hoisted `const float* p = &lbl;`. For the reverse (a load that should NOT wait on stores), write the fields through a struct so the stores are MEM_IN_STRUCT_P (`csun_setup`, `text_iterator_format`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail keeps a compare in `cr4` across calls (`mfcr`/`mtcrf` save) | cse folds the second test unless a copy hides it | `int ok=1; if(f()==0) ok=0; if(ok){calls} int ok2=ok; if(ok2) return;` (`player_heart_absorb`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail passes a fresh `addi r3,r1,8` return slot; ours `mr r3,rN` | hidden struct-return slot address is not CSE'd | Declare the callee as returning the struct by value: `Vec3 v = f(self);` (`player_heart_absorb`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail stores to a member before it loads a constant; ours loads first | A store to a structure member at a changing address does not block the load of a fixed constant, so the scheduler moves the load up | Store through a reference: `float& step = self->m_yawStep; step = angle;` (`fn_8016bfb4`, `player_swim_input`, `player_jump_transitions`) | [CPlayerObject notes](../sessions/2026-12-25-cplayerobject.md) |
| Retail copies a returned vector with direct offsets (`lwz 8(r1)`, `12(r1)`, `16(r1)`); ours goes through an address register | The copy of a by-value parameter of an inline function is expanded from the stack slot itself | `static inline void Place(CPlayerObject* p, vector3 position) { p->SetPosition(position); }` called with the returned vector (`fn_80189190`, `fn_801715cc`) | [CPlayerObject notes](../sessions/2026-12-25-cplayerobject.md) |
| Retail `rlwinm` byte extract; ours `srwi` | narrowing to a byte field | Widen each component to `int` first: `int g = (raw >> 8) & 0xFF;` (`fn_801609dc`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| Retail plain `ble` on a float compare; ours `cror so,eq,lt; bso` | `<=` must handle NaN | Write `!(a > b)` (`player_attack_recovery`) | [batch 4](../sessions/2026-12-09-near-match-batch4-promotions.md) |
| A safe-divide's zero constant gets `f13` (and sched2 swaps a later `lfs` above an `fmuls`) where retail has `f0`; an identical sibling branch already matches | global.c `expand_preferences` ties `scale = mag / len` to the dying `mag`, so `mag`'s first-operand preference (`f13`) flows through the `scale = 0` copy to the constant | Reuse the length variable as the result with an explicit `if/else`: `float s = Length(v); if (s > 0.0f) { s = mag / s; } else { s = 0.0f; }`. The merged pseudo is live while `mag` is, so the tie is gone. Swapping `mag`'s multiply operands also fixes it but flips the `fmuls` operands (`fn_8016ef28`) | [fn_8016ef28](../units/fn_8016EF28/2026-12-16-match.md) |
| Retail clamp loads both bounds before the first compare and uses `cror` for both tests, keeping the result in its own register | Inline arguments are evaluated before the body | `static inline float Clamp(float v, float lo, float hi) { return (v <= lo) ? lo : ((v >= hi) ? hi : v); }` called as `Clamp(t, 0.0f, 1.0f)` (`fn_8016ef28`) | [fn_8016ef28](../units/fn_8016EF28/2026-12-16-match.md) |
| Retail `lfs fX,832(r31); fmr fY,fX` before a compare, and our null-pointer path jumps into the compare block | gcse turns a second load of the same field into a copy | Drop the cached local: read the field in the compare and again in the other branch (`fn_8016ef28`) | [fn_8016ef28](../units/fn_8016EF28/2026-12-16-match.md) |
| Callee gets `r3` = stack slot and `this`/args in `r4+`, and our temp layout and size are off | The function returns an aggregate through a hidden slot | Declare it returning `vector3` with `const vector3&` args. Name a variable to fix its slot order, or pass the call result directly to make it a temp (`fn_80171cb0`) | [fn_80171cb0](../units/fn_80171CB0/2026-12-16-match.md) |
| Retail frame has 16 unused bytes after a large local and `volatile float pad[4]` does not grow the frame | The pad reuses a freed 16-byte temp slot from an earlier block | Put the pad inside the large local: `struct { matrix4 hot; float pad[4]; } fr;` (`fn_80171cb0`) | [fn_80171cb0](../units/fn_80171CB0/2026-12-16-match.md) |
| A struct copy followed by zeroing a sibling vector gets the right instructions but permuted GPRs (`lis` early) | Pointer-local and reference-param zeroing produce different pseudo lifetimes | Zero through an inline that takes a reference: `inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }` (`fn_80171cb0`) | [fn_80171cb0](../units/fn_80171CB0/2026-12-16-match.md) |
| A loader fills a stack handle by pointer; retail recomputes `addi rX,r1,8` for each use, while we keep it in a saved register (one more `stmw` register, 4 bytes larger) | CSE shares the frame address across calls | Give the handle struct an inline destructor that does the release call: `struct H { void* r; void* o; ~H() { release(o, r); } };`. The cleanup region keeps the address from being cached (`fn_80055C78`) | [scene suite](../sessions/2026-12-17-scene-particles-link-events-recovery.md) |
| Retail loads zero twice (`li r10,0`, `li r0,0`) for one group of byte stores; we reuse one register and are 4 bytes short | Constants are CSE'd within the block | Move one group into `static inline void Clear(char* p, char v)` and call it with `0`. The parameter gets its own pseudo. Then permute the store order (`fn_8005AC08`) | [scene suite](../sessions/2026-12-17-scene-particles-link-events-recovery.md) |
| Retail `addi r9,rN,-1; slwi; lwzx r3,base,r9`; we fold to `-4(r9)` or emit `lwzx r3,r9,base` | Signed index folds the `-1`; a by-value unsigned accessor swaps the operands | Use an accessor that returns `T* const&` and takes `unsigned int`, called from an inline `GetByNumber` (`fn_80052D48`) | [scene suite](../sessions/2026-12-17-scene-particles-link-events-recovery.md) |
| A two-branch parse wrapper (`GetProperty` else the base parser) has the wrong branch shape | The result variable shape decides it | `int result = 0; if (GetProperty(...) != 0) result = 1; else result = base(self, parser); return result;` (`fn_8006BAB4`) | [scene suite](../sessions/2026-12-17-scene-particles-link-events-recovery.md) |
| A materialized `(x & m) != 0` or a mask with swapped operand order | `unsigned char` mask and inline expression shapes | Use `int mask = (unsigned char)p[0xE]` for operand order. For the materialized bool, use a `static inline bool Has(const char*, int)` helper (`fn_8005DB80`, `fn_80057668`) | [scene suite](../sessions/2026-12-17-scene-particles-link-events-recovery.md) |
| Fixing the last store-order tie breaks register allocation (or the reverse) | Load order sets live ranges and allocation; store order sets the sched1 luid tie-break in sched2 | Read each constant into its own non-`const` local first, then do the stores in a separate order; hill-climb both lists (`text_iterator_advance`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Epsilon loads before the forward-vector fields and shifts a `cror` guard and vector stores | Address and value scheduling for two nearby float constants | Take both `const float*` addresses before either dereference; keep the retail squared-length and dot-product operand order (`fn_801af1e0`) | [promotion evidence](../sessions/2026-12-10-near-match-promotions.md) |
| FPRs for several component loads permuted (f10/f9/f13 vs f13/f10/f9) | Read order sets live ranges and local-alloc priority | Sweep the component *read* order, e.g. `px,py,pz,ly,lz,lx` (`fn_80170598`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Retail has `crclr 4*cr1+eq` before a call | Variadic call ABI | Declare the callee `(T* out, ...)` (`bosses_cnormalyabu1_801b7fc0`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Retail byte stores go through `addi r9,r1,N; stb k(r9)`; ours stores direct | Byte stores to a local array fold to `N+k(r1)` | `volatile char* rp = arr;` and store through `rp[k]` (`fn_801607fc`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Retail has a lone `cmpwi` with no branch | Post-sched2 cross-jump merges identical tails and deletes the branch | `if (c) { body } else { identical body }`; per-arm result stores also pin a store before a later load (`fn_801ab980`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Retail jumps to the `bl` of a later identical call (`b` to a `bl`), ours keeps two calls; or the reverse | `find_basic_blocks` (gcse, flow) puts `(use (const_int 0))` after a call that is directly followed by a label. jump2 merges `bl; b L` with the `bl` before `L` only when both calls have this `use` or neither. The label must still be used when gcse runs: something that is not trivially dead stands between it and the next jump | Look for a statement after the call that sets a variable which is read elsewhere and is dead here; flow deletes it. A trivially dead statement or an unreachable loop does not do it. Measured on `fn_8004AEA4`, form not known | [scene_level_management_suite](../units/scene_level_management_suite/index.md) |
| sched1 moves a stack store above a field store that retail keeps first | alias.c knows the field pointer's base | Route the pointer through a trivial `static inline T* As(char* p) { return (T*)p; }` (`fn_801ba744`). The two-set form can be deleted as dead | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Retail has an `fmr` copy of a constant before a loop; ours reuses a local | loop.c hoists an invariant load out of the loop and cse turns it into a copy of the earlier load | Read the `const` extern directly inside the loop instead of through the local (`fn_8019cdcc`) | [batch 5](../sessions/2026-12-09-near-match-batch5-promotions.md) |
| Frame too small, and a pad you add lands at 8(r1) below the address-taken temps | `purge_addressof` gives address-taken (ADDRESSOF) scalars their stack slots last, in the order their address first escapes | Put the temps and the pad in one leading locals struct. If retail has space *after* the temps, build them in a struct inside a `static inline` helper called from the initializer of the object that comes first. For an 8-aligned spacer, read `((char*)&spacer)[4]` of a `long long` in a dead two-variable cycle (`fn_801b13b0`, `fn_801ba86c`, `fn_8017e384`, `player_cliff_climb_up`, `fn_8019c3c8`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail has an extra callee-saved `mr rA,rB` copy that ours folds away | gcse copy propagation and cse `make_regs_eqv`; gcse PRE | `T* b = a;` plus dead stores `a = 0;` inside the conditional block and at the end of the outer block (`fn_80189be4`, `fn_8019c3c8`). Or write the address expression again so PRE inserts the copy, or re-read the member behind `do{}while(0)` (`fn_801b0edc`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail loads a global's address (`lis`) a second time, but ours reuses one register | cse extended-block path | Put an empty `do{}while(0)` between the uses (`fn_801a3a8c`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail has `b` plus an else-arm `fmr`; ours moved `x = b` above the branch | jump.c turns `if/else` with a one-instruction then-arm into `x = b; if (c) x = a;` | Write the then-arm as `tmp = mem; x = tmp;` with a function-scope `tmp` assigned again after the join (`fn_801b3dd4`, `fn_801af0f4`), or before the test (`fn_800E276C`); one use only has no effect. Or use a literal constant, whose REG_EQUAL note blocks the rewrite, and add a `.rodata` ownership split (`fn_801ba86c`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail `stfs fA; ...; fmr fB,fA`; ours keeps the value in a register | cse forwards `(mem (reg p))` but not `(mem (plus p k))`; reload_cse then turns the load into `fmr` | Read the stored value through a single-use pointer at a nonzero offset (`(&s.y)[-1]`, `p->y`) (`fn_80179810`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Argument-setup moves before a call are in the opposite order (r3 vs r4 or f1) | sched2 tie-break | Declare the callee whose result is ignored as returning `int` or a pointer (`fn_801b0edc`, `fn_8017e384`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Two constant `lis` instructions take different temps in ours; retail reuses r9 | sched1 moves one `high` above the consumer of the other | Hoist both constant addresses (`player_death_trigger`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| `lfsx`/`lwzx` operands are in index-first order | how the address is built from the array access | Index through a struct member array (`struct Arr { float v[3]; }`) or an inline `at()` member (`fn_801af0f4`, `fn_8019c3c8`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Retail computes the address of a local array again before each use (`addi r9,r1,56`); ours keeps it in a saved register | All saved registers are taken in retail, so reload makes the address again from its known value | Look for one more hoisted pointer elsewhere. A copy of the frame pointer (`addi r24,r1,8`, then `lfs f0,160(r9)`) comes from an inline accessor on an array element: `contacts[i].Fraction()` for `contacts[i].m_fraction` (`fn_801213C0`) | [collision_octree_sphere_collision](../units/collision_octree_sphere_collision/index.md) |
| A second saved register holds the address of a matrix that is both source and result of a call | cse keeps the address of an inline function's reference parameter apart | An inline `operator*=` (`bone *= bind`), not `bone = Multiply(bone, bind)` (`fn_8011C8E4`) | [collision_geometry](../units/collision_geometry/index.md) |
| The compiler ends without a message and without an object | An `__asm__` label on a member function that the file also defines | Remove the label. Rename the symbol in `tools/sym_fixups.json` | [collision_geometry](../units/collision_geometry/index.md) |
| `v -= other->m_position` loads each operand component after the store before it; retail loads `x` and `z` first | A member read directly may alias the local; through a `const T&` accessor it does not | `v -= other->Position()` with `const vector3& Position() const` and the plain `-=`. No component locals needed (`fn_80117864`, `fn_80117B8C`, `fn_80117D7C`) | [camera_behavior_circle](../units/cameracirclebehavior/index.md) |
| A pointer behind a null test sits in `r9`; retail has it in `r3`, and `li rX,0` comes after the compare | jump1 turns `p ? p->m : 0` into a preset zero, so the pointer and the result conflict in global allocation | Read the member through a nested inline accessor: `m_a ? m_a->Get() : 0` (`fn_80118C7C`). With `subfic`/`adde`: `HasNoA() ? 0 : m_a->Get()` (`fn_80118D24`) | [camera_behavior_path](../units/camerapathbehavior/index.md) |
| Retail puts the `lis` of a float constant before the first compare of an `if` chain, but loads it only in a later branch | cse keeps the address when the constant is named before the chain | `const float fastest = 10.0f;` before the chain (`CCameraPathBehavior::UpdateFOLLOW_ACTOR`) | [camera_behavior_path](../units/camerapathbehavior/index.md) |
| `.rodata` has the same constants twice in a row (0, 1, 0, 1), and the load of one of them comes before a store that ours cannot pass | A function-local `static const float` gets its own pool entry; its load is `mem/u`, so it does not depend on the store | Declare the limits as `static const float` at the very top of the function, before the first test. After the test the extra address insns change the block schedule (`fn_80117300`: 2 lines, then exact) | [vector_interpolation](../units/vector_interpolation/index.md) |
| A flag that no call seems to cross sits in a saved register (r28, r29), ours in a volatile one | The flag was initialized before the first call of the function | Move `int flag = 0;` above the statement with the call | [iff](../units/iff/index.md) (`seekForm`) |
| The load of a constant comes too early (before a store or before other loads); in retail it waits | A literal in the function itself is `mem/u` and depends on nothing. A literal in the body of an inline function is a normal `mem` and waits for the stores before it | Move the literal into a small inline function (`Zero()`, `ResetMotion()`). One of several literals can be enough: test each one alone (`SuggestedPosition`, `fn_801135CC`) | [camera_behavior](../units/camerabehavior/index.md), [blended_camera](../units/blendedcamera/index.md) |
| Retail has `mr rA,rB` of a loop limit just before the loop, after the first test | The limit is computed again in the loop test; loop optimization moves it out and `cse2` makes a copy of it | Call `size()` in the loop test, do not use a variable (`fn_80113C80`) | [blended_camera](../units/blendedcamera/index.md) |
| Retail reads y and z of a local vector as `28(r1)`, ours as `4(rN)` through a saved address | A vector that an inline function returns by value is addressed directly | Return it from an inline function: `vector3 r = LookAtPosition();`, or a helper with `vector3 v; v = f(); return v;` | [blended_camera](../units/blendedcamera/index.md) |
| `fcmpu fVAR,fCONST` + `cror so,eq,gt`; retail `fcmpu fCONST,fVAR` + `cror so,eq,lt` in a clamp that writes its variable directly | The front end swaps a literal to the right of a comparison | `float most = 5.0f; float x = m_x; if (most <= x) v = most; else v = x;` (`fn_80117A20`) | [camera_behavior_circle](../units/cameracirclebehavior/index.md) |
| Operand loads come after stores to `this` in an inline compound operator | possible alias between the operand and `*this` | Copy the operand's components into locals before storing (`fn_801b2cf4`) | [batch 2](../sessions/2026-12-09-near-match-batch2-promotions.md) |
| Two global pointers swap callee-saved regs (e.g. r30/r31) after an unrelated source change; the dump shows a live length moved by 1 | `global.c` `allocno_compare` (refs × log2 / live length, then allocno number) | Add a deleted-at-reload insn inside the losing register's live range. A cached `int` read that feeds a call argument (`int i = *(int*)(p + off); call(..., i)`) leaves a `mr rN` copy that counts toward live length and then disappears. `player_shadow_energy` matches 89/89 | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| Two FPR quantities swap (e.g. y/z) and their load order cannot change, because sched2 ties on LUID and keeps sched1's order | `local-alloc.c` span priority on sched1 order; `update_equiv_regs` re-inserts a multi-block `REG_EQUIV` `lis` after sched1 | Take the constant's address in an earlier block (`const float* pk = &lbl;`) and read `*pk` in the hot block. sched1 then sees no `lis` there and issues the constant load first, which shortens the first quantity's span. Local-alloc puts the `lis` back, so sched2 output is unchanged. `fn_801ae710` matches 150/150 (permuter find). With a literal, plain code does the same: declare `const float limit = -0.0001f;` before the `if` and use it inside (`fn_801231F8`). It must be `const`: a non-const local or a by-value parameter moves the load itself. If the branch after the compare then turns into `mfcr`/`rlwinm`, put the compared value in a named variable | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| sched1 has retail's store order but sched2 swaps two tied stores; the loser's register use is superseded before a later call | `rank_for_schedule` breaks the tie on `depend_count`: a CALL_INSN anti-depends on the last uses of every call-used register, so the store whose register is still live-last gets one more dependent | Change priority instead of the count: write the store that must go second through a struct field, keep the first one a plain scalar, and read the next fixed-address constant directly (not through a pointer). `fixed_scalar_and_varying_struct_p` then drops the struct store's dependence on that load, so only the first store is on the critical path. `fn_801ade40` matches 28/28 | [near-match-queue-promotions-2026-12-08.md](../sessions/2026-12-08-near-match-queue-promotions.md) |
| A pre-call `mr rN` jumps ahead of an earlier `li` argument despite source order | `haifa-sched.c` `adjust_priority` boosts a ready insn that births a live reg with `REG_N_SETS == 1` (`birthing_insn_p`) | Give that hard register a second set: pass the full argument list to the call (e.g. `return fn_800D3F30(self, arg2, arg3);`). Reload deletes the extra set as a no-op; without the boost the tie falls back to source order. `fn_801b49c8` matches 58/58 | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| Normalize stores and threshold load interleave differently from retail | Scheduler alias dependences differ for typed member stores, plain float stores and array-element loads | Compute deltas into locals first; store one component through a plain `*(float*)` lvalue and the rest as members; read the threshold as `extern float lbl[1]; lbl[0]` so it cannot move above the stores. `fn_8019aa64` matches 129/129 | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| `fmr f1` is scheduled after the pointer argument moves (or vice versa) | Argument-move ties break on parameter order | Reorder the parameter list (locally declared prototype) so the float sits where retail sets it up; register classes keep the ABI unchanged. `fn_801abc10` (`void*, float, void*`) 85/85 and `fn_80117474` (floats first) 38/38 | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| Frame padding fixes the size but shifts a local from 8(r1) to 16(r1) | Separate locals are packed independently | Wrap the local and its padding in one anonymous struct (`struct { Pair pair; int pad[2]; } fr;`). `fn_801abc10` | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| Retail reloads two fields into `fmr` copies; ours reuses the earlier values | CSE folds the reloads into the live pseudos | Pass the fields directly at the second call and add a dead `a = b = 0;` so CSE keeps the reloads; post-reload CSE then emits retail's `fmr`s. `fn_8015ce34`, `fn_8015cf2c`, `fn_8015d024` match 32/32 | [queue promotions](../sessions/2026-12-08-near-match-queue-promotions.md) |
| GCSE hoists `&local` into a saved GPR for `BuildAngles` and `else` block-copy, while retail uses `sp+N` there and the saved GPR only at the final call | `gcse.c` PRE expression hoisting (`(plus fp N)`) and scalar vs block-move lowering | Scalarize the `else` 3-word copy via `int` component loads/stores and pass `&local` to `BuildAngles` through a `static inline` wrapper; `fn_801abaa0` matches 92/92 | [promotion evidence](../units/fn_801934FC/2026-12-08-fn-801abaa0-fn-8017d990-promotions.md) |
| Inlined rotation uses wrong stack slot and f0/f13 are swapped | Temporary scope and shared arithmetic pseudo | Declare caller output tmp after the inline rotation call, reserve helper stack padding, and reuse absDelta for the later subtraction; fn_80171858 matches 98/98 | [promotion evidence](../units/fn_80171858/2026-12-07-promotion.md) |
| Float conditional load collapses and later pointer/zero reloads disappear | Shared temporary survives CSE until combine | Reuse a function-scope float tmp for the guarded load and later constant argument; a volatile scalar restores the retail frame. fn_801b5050 matches 43/43 with a defined pointer guard | [promotion evidence](../units/fn_801B5050/2026-12-07-promotion.md) |
| Range-result intermediate uses f1 instead of f13 | Shared result pseudo across branches | Assign one result in both the low-range and normal-range branches, then return it; fn_8016b604 matches 47/47 | [top two promotions](../sessions/2026-12-07-top-two-promotions.md) |
| Zero constant and current value swap f12/f13 in the opening compare | Named-extern constant load gets a longer live range and wins allocation | Use a literal `0.0f` for the zero value and split its 4-byte `.rodata` constant into the unit so the section symbol maps to the named retail symbol. fn_801667e0 matches 88/88 | [timer promotion](../units/fn_801667E0/2026-12-07-promotion.md) |
| `pos.x` lands in f11 instead of retail f13; z pair takes f13 | Local-alloc quantity priority and tie-break | Materialize the field in a named float before the sibling expressions and use it as the first operand of its sum, so the sum ties to it and raises its quantity priority above the z quantity. fn_8017f78c matches 83/83 | [position-add promotion](../units/fn_8017F78C/2026-12-07-promotion.md) |
| Separate virtual-call offset fixes registers but shrinks function by tail merging | Call return signature affects tail sharing | Use a separate offset and the ignored scalar-return dispatch signature; fn_801b1ed8 matches 90/90 | [top two promotions](../sessions/2026-12-07-top-two-promotions.md) |
| Two guarded loads need a copied pointer but a third needs the original; a later reload chooses r9 instead of retail r3 | Pointer copy lifetime and separate post-call pseudo | Keep the copy through the first two reads, invalidate before the third and touch afterward; declare the post-call mode reload separately. fn_80176224 matches 92/92. | [2026-11-29 promotions](../sessions/2026-11-29-additional-near-match-promotions.md) |
| Named constant relocations match but heading store and constant loads interleave differently | Mutable declaration alias dependencies | For fn_8016cd20, use named constant symbols and declare the zero symbol mutable in this TU. The retail linked bytes then match 174/174. | [2026-11-29 promotions](../sessions/2026-11-29-additional-near-match-promotions.md) |
| Two vector temporaries reuse a stack slot and shrink the frame; subtract FPRs also differ | Shared aggregate frame and inline member lowering | Put both vectors in a shared padded frame, placement construct them, and subtract in XZY order. fn_80176ff4 matches 68/68. | [2026-11-29 promotions](../sessions/2026-11-29-additional-near-match-promotions.md) |
| Normalization fallback has four wrong FPR operands despite matching frame and arithmetic | Observed allocation sensitivity to the inline helper's shared return variable | Use one inverse variable across both normalization paths and return it from the helper, even when the caller ignores the result. Initialize it to zero for a defined degenerate fallback. Stock LookAt matches 150/150 and ScreenRay 107/107. | View math recovery |
| In the rescaled normalization arm, Y issues before Z and the last product overwrites `f1` | A shared inverse pseudo and ordinary member-store dependencies preserve the retail FPR allocation and scheduling | Assign one inverse variable in both paths and write Y and Z through ordinary members in XYZ source order. Use one owned scale literal for the fallback calculation and the final scale call (`fn_8015f0bc`) | [promotion evidence](../units/fn_8015F0BC/2026-12-10-promotion.md) |
| Epsilon loads before the X subtraction, and Y/Z difference stores miss their positions around a materialized comparison | Load order and volatile memory dependencies change the scheduling of the first normalization | Separate the component loads, selectively qualify the reference reads and target writes, and take both constant addresses before dereferencing them (`fn_801bac3c`) | [promotion evidence](../units/fn_801BAC3C/2026-12-10-promotion.md) |
| Native ray-subtraction candidate matches but stock stores move across normalization | Typed destination-field alias information | Write the destination components through byte-offset float lvalues, keeping source components typed and XYZ order. This restores stock ScreenRay 107/107. | View math recovery |
| Vector norm uses cached zero in an FPR; retail reloads Y through its temporary pointer | Pointer aliasing and backing-object store | Copy the vector through a pointer, then write the backing object's Y field directly before the early guard. `player_carry_pickup` matches 47/47 | [carry-pickup evidence](../sessions/2026-11-23-new-nine-promotions.md) |
| Padding arrays disappear or shift the vector, or round the frame too far | Scalar versus aggregate local layout | Reserve two unused volatile scalar floats after the vector rather than an array. `player_glide_landing` gets the retail 48-byte frame while retaining its vector at +8 and matches 105/105 | [landing layout](../sessions/2026-11-23-new-nine-promotions.md) |
| Constant zero persists in f31 across collision call; retail preserves its address in a GPR | Constant address lifetime and result flag materialization | Keep a pointer to the zero constant across the call; explicitly initialize an integer blocking flag to 0 and set it to 1 under the float comparison. `fn_80197160` matches 46/46 | [collision flag evidence](../sessions/2026-11-23-other-five-promotions.md) |
| Normalization accumulator stays in f1 instead of retail f0, and threshold loads too early | Arithmetic expression tree plus threshold pointer lifetime | Use one grouped squared-length expression and place the threshold pointer between the Y and Z stores. Materialize the >= bool before its guard. Retail adds the zero Y component directly; `fn_8019ba54` matches 44/44 | [normalization evidence](../sessions/2026-11-23-other-five-promotions.md) |
| Native probe matches but stock compilation reorders int state stores and float accesses | Typed member alias information changes scheduler dependencies | Access state and float fields through byte-offset pointers when reconstructing opaque storage. On `player_water_current`, this restores 103/103 under stock ProDG; explicit constant addresses and reset ordering also matter | [stock field-alias evidence](../sessions/2026-11-23-big-five-promotions.md) |
| Bounds vector pointer and node use swapped saved registers | Pointer lifetime and allocator reference count | Address the last low-vector component directly through its backing array; combine with explicit scalar component temporaries and a top-tested do/while. `fn_80166104` matches 83/83 | [bounds evidence](../sessions/2026-11-23-big-five-promotions.md) |
| History switches appear in reversed block order and high-state float stores rotate | Control-flow nesting and store scheduling | Keep both state switches within the <=2 arm; place the high-state integer assignment after the three float writes. `fn_801b30c4` matches 80/80 | [history branch evidence](../sessions/2026-11-23-big-five-promotions.md) |
| Two adjacent zero stores share one register, but retail materializes a register pair plus a third independent zero | Aggregate copy lowering into a two-word register pair | Initialize a two-int aggregate with `{0,0}` and copy it into the adjacent fields as a unit, then initialize the separate third field. `collision_octree_load_face_lists` matches 129/129 with no volatile accesses | [paired zero initialization](../sessions/2026-11-23-five-selected-promotions.md) |
| Default-value `li` is scheduled before the preceding `cmpwi` for a loaded unsigned short | Conditional value normalization and late simplification | Normalize the loaded variable inside the zero arm, then assign it to the result in both arms: `if (!loaded) { loaded=1; start=loaded; } else start=loaded;`. `text_iterator_step` matches 74/74 | [iterator normalization](../sessions/2026-11-23-five-selected-promotions.md) |
| Address-taken float spills before a virtual call; retail preserves `f31` and stores a temporary afterward with an early argument address | Address escape and stack layout | Keep the original scalar unaliased across the call, then initialize the reference argument through a pointer into an explicit three-word frame. This preserves `f31`, early `addi`, and argument offsets +8/+12 in a 48-byte frame; `fn_801b60e4` matches 84/84 | [float temporary layout](../sessions/2026-11-23-five-selected-promotions.md) |
| A float constant address stays live across calls in an extra saved GPR, while retail retains the object value in `f1` | Incorrect reconstructed call argument | Follow the retail argument register: capture the object value used for the comparison and pass that same value. On `astani_decode_char`, passing current instead of zero removes `r28` and matches 63/63 | [argument correction](../sessions/2026-11-23-five-selected-promotions.md) |
| Correct getter argument introduces an extra `mr r3,r31`; pointer invalidation removes it but changes field bases to `r3` | Final `jump2` register-equivalence cleanup is sensitive to return-path layout | Check the real call signatures, then group the work under a positive guard with one final return. Verified on `fn_801981dc`: `.sched2` still has the argument copy, `.jump2` removes it, and the final object matches 36/36 | [shared-exit promotion](../units/fn_801981DC/2026-11-19-matching.md) |
| Constant-field initializer is exactly one instruction short; retail uses `mr r9,r3`, writes through `r9`, and preserves `r3` until return | Reconstructed return type omitted a live pointer result | Model the initializer as returning its input pointer and use ordinary ascending field assignments. Verified on `fn_80199df8`, `fn_80199e7c`, `fn_80199f04`, and `fn_80199fbc`; all strict checks and the combined retail hash pass | [initializer return matches](../sessions/2026-11-19-register-initializer-return-matches.md) |
| Iterator return buffers need fixed relative offsets, while a list backup copy is hoisted across construction or receives the wrong saved register | Return-buffer placement and pointer lifetime scopes | Put both iterators and the required trailing reservation in one frame object, placement-construct return values in its members, and access nodes directly through the frame. Separate `do { ... } while (0)` scopes for construction and backup assignment restored the retail copy order and r30/r29 allocation on `fn_801ad12c` | [66/66 promotion](../units/fn_801AD12C/2026-11-19-matching.md) |
| Fresh-object field stores and a call-argument copy form a scheduling cycle despite matching allocation | Native C++ allocation emits a `REG_NOALIAS` note that an ordinary allocator helper call lacks | Use `new` on an appropriately sized trivial storage type. Preserve the stock flags and map the compiler allocator spelling through the per-object symbol fixup table. Verified on `fn_8019ec60`, where `new ActorStorage` restores `mr r4,r30` followed by the vtable and owner stores | [focused promotion evidence](../units/fn_8019EC60/2026-11-18-focused-promotion.md) |
| Retail keeps a **branchy** `if (c) x = load; else x = 0` diamond; ours collapses to `li 0` / branchless, and/or the load destination is renamed | `cse.c` qty canonicalisation (`insert_regs`, ~line 1005) + the `(set REG0 REG1)` dest-rename (~line 7960); `jump.c` hoist guard | Reuse **one function-scope `tmp`** across *all* diamonds (`tmp = load; vN = tmp;`). Keeping `tmp`'s `REGNO_LAST_UID` late stops cse from making `vN` canonical, so both instructions survive the jump passes and only `combine` merges them | [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) §1 |
| The **last** diamond will not coalesce into the return register (extra `mr`, value stuck in `r9`) | Register web / coalescing | Give the last diamond its **own container** (`container3`) and **return the loaded value** (`return v3`). This breaks the web tying diamonds 1–2 to `r9` and pulls `container3`/`tmp`/`v3` into `r3` with no extra instruction | [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) §1 |
| Prologue copies are **swapped**: retail `mr r30,r4` before `mr r31,r3`; ours the other way | `sched1` priority / call-dependency edges | Call the helper with **both** arguments (`fn(self, enabled)`), even if the second is logically a flag. `cse1` then folds both `(set r3, self_pseudo)` and `(set r4, enabled_pseudo)` to the incoming hard regs, so neither `mr` depends on the call; `sched1` ranks `mr r30,r4` first because it feeds the same-block `cmpwi r30,0` | [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) §2 |
| Retail frame is **larger** than ours by `0x8`/`0x10` with the same saved set | Frame layout / unused locals | Add an **unused local array** (`float stack_pad[N]`) sized to force the retail frame. It emits no instructions; it only prevents the frame from shrinking | [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) §3, [`fn_801a7a48-rescue-2026-11-13.md`](../units/fn_801A7A48/2026-11-13-rescue.md), [`fn_80172058-match-2026-11-15.md`](../units/fn_80172058/2026-11-15-match.md) |
| A negated guard emits `cror` + `bso` (or `mfcr`/`clrlwi`) where retail has `fcmpu` + `bge` | `jump`/`combine` canonicalisation | Write `if (a < b)`, **not** `if (!(a >= b))` | [`fn_801a7a48-rescue-2026-11-13.md`](../units/fn_801A7A48/2026-11-13-rescue.md), [`near-match-triage-2026-11-12.md`](../sessions/2026-11-12-near-match-triage.md) |
| Two simultaneously-live float temps get **`f30`/`f31` swapped** | `global.c` `allocno_compare` priority + `REG_ALLOC_ORDER` | Open class. See the rescue note for the priority math (`floor_log2(refs)*refs/live_length`) and ranked source experiments | [`fn_801a7a48-rescue-2026-11-13.md`](../units/fn_801A7A48/2026-11-13-rescue.md) |
| A local `.rodata` bias/magic constant is used where retail references a **named label** | Object/section ownership | Add the constant's address range to the unit's split `.rodata`/`.sdata2`, then verify with `--allow-section-symbols`. Works for shared bias constants; reconfigure so auto-rodata blobs shrink around the owned range | [`compiler-blockers-2026-11-11.md`](../sessions/2026-11-11-compiler-blockers.md) §1, [`fn_801a5484-match-2026-11-14.md`](../units/fn_801A5484/2026-11-14-match.md) |
| `subfic`/`adde`/`mr rX,rP` null test on a member pointer; ours has no `mr` and loads through `rP`. **Try this before the scaffolding in the next row** | The null test and the dereference each read the member, so cse leaves a second pointer pseudo | `bool HasNoX() const { return m_x == 0; }` plus `X* Get() const { return HasNoX() ? 0 : m_x->field; }`. Both must read the member; passing the pointer as a helper argument loses the `mr`. `fn_801bb0e4` 236 → 237/237 (also in `player_air_scale`) | [fn_801bb0e4](../units/fn_801bb0e4/index.md) |
| One extra pointer `mr` after a booleanized null test (`subfic`/`adde`/`mr`) | `cse.c` `insert_regs` / `make_regs_eqv` plus `delete_reg_equiv` before `local-alloc` | Birth a function-scope pointer pseudo immediately after the relevant call and before the branch, assign it to the loaded pointer for the first guarded load, invalidate it between guarded loads, and touch it after the second load. The first definition supplies the pre-block UID condition, the late touch makes the pseudo the canonical representative, and invalidation restores the original pointer for the later load. Verified on `fn_80196B10`; validate each unit with ProDG and relocations | [`fn-80196b10-match-2026-11-14.md`](../units/fn_80196B10/2026-11-14-match.md), [`mr-class-reopening-2026-11-14.md`](../sessions/2026-11-14-mr-class-reopening.md) |
| In a pre-call sequence, `mr r29, r5` and `addi r3, r30, offset` are swapped (`001c` vs `0020`), despite tying on priority | `haifa-sched.c` (sched2 post-reload) `depend_count2 - depend_count1` | If the subsequent call (`link(safe_ptr*, actor*)`) is declared returning `void`, `reg_last_sets[3]` is NOT cleared across the call. Later instructions that define `r3` (e.g. vtable offset calculation) add an artificial `REG_DEP_OUTPUT` onto the earlier `r3` setup, boosting its forward dependence count above `mr r29, r5`. Declare the helper returning a scalar (`short link(...)`), which tells the dataflow analysis that `r3` is overwritten by the call return value, severing the spurious output dependence and allowing `mr r29, r5` to schedule first. | [`fn_80195d9c-match-2026-11-14.md`](../units/fn_80195D9C/2026-11-14-match.md), [`fn_80189190-match-2026-11-15.md`](../units/fn_80189190/2026-11-15-match.md) |
| Before a `printf`-style call, retail moves the second argument first (`mr r4,rN`, then `addi r3,...`), ours the other way, but only in one of two similar blocks | `haifa-sched.c` dependent count: after a `void` call, a later write to `r3` still depends on the earlier `r3` setup | Declare the print function with its real return type (`int x_printf(const char*, ...)`). Check that the other units that call it stay exact (`fn_80006DD4`) | [gc_input](../units/gc_input/index.md) |
| Conditional pointer selection emits `mr r3, r31` before `cmpwi r30, 0` (`00c4` vs `00c8`), whereas retail emits `cmpwi r30, 0` then `mr r3, r31` | `jump.c` conditional branch inversion | Do NOT use ternary `isType ? actor : 0` (which expands to extra branchy code) or `valid = actor; if (!isType) valid = 0;` (which places `mr r3, r31` into the block head before the `cmpwi`). Write `if (!isType) valid = 0; else valid = actor;`. In `jump.c`, the zero-branch is inverted into a fallthrough `mr r3, r31; bne join; li r3, 0`, placing `cmpwi r30, 0` first at the block boundary. | [`fn_801ab47c-match-2026-11-14.md`](../units/fn_801AB47C/2026-11-14-match.md) |
| Fallback vector copy is missing an intermediate source-base `addi` | Pointer expression and member copy lowering | Use a `const Vec3*` at `self + 0x108`, retain a direct integer load for X, and read Y and Z through the pointer; verified for `fn_8019479c` | [cluster sweep](../sessions/2026-11-16-cluster-sweep.md) |
| Multi-word vector stores are emitted out of order (`+4` then `+8` instead of `+8` then `+4`) | Haifa scheduler store sorting | Do NOT manually unroll array/word assignments (`dst[0]=s0; dst[2]=s2; dst[1]=s1;`). Use a standard 3-word struct copy (`*(Vec3*)(dst) = src_vec3;`). GCC's aggregate copy expansion natively preserves retail's `+0, +8, +4` store order. | [`fn_80189668-match-2026-11-14.md`](../units/fn_80189668/2026-11-14-match.md) |
| Virtual dispatch argument copy `li r4, 4` is scheduled after `lwz r9, 0x260(r31)` instead of before it | C++ argument evaluation order | Do NOT use block-scoped temporary statements (`int a = arg; char* table = *(self+0x260); ... fn(self+off, a);`). Write as a single direct call expression `(*reinterpret_cast<void(**)(char*, int)>(...))(self + offset, arg);`. In C++, arguments are evaluated before the callee expression, causing `li r4, 4` to precede the vtable load. | [`fn_801b21e0-match-2026-11-14.md`](../units/fn_801B21E0/2026-11-14-match.md) |
| Conditional helper call float comparison has loads swapped (`lfs f1, 0xc(r3)` vs `lfs f0, lbl_802819C0@l(r9)`) | `haifa-sched.c` `INSN_REG_WEIGHT` on tied critical paths | When writing `float t = v[3]; if (t < 0.0f) t = helper(v, t);`, `t` spans into the next block so `v[3]` does not die, while `lbl` dies and gains higher weight. Write as an explicit if-else: `if (v[3] < 0.0f) t = helper(v, v[3]); else t = v[3];`. This emits `v[3]` directly in the branch condition and restores the retail FIFO load order. | [`fn_801b128c-match-2026-11-14.md`](../units/fn_801B128C/2026-11-14-match.md) |
| 2D distance calculation has coordinate component loads swapped (`0x48(r3)` before `0x48(r31)` instead of vice-versa) | `haifa-sched.c` register death heuristic vs RTL emission order | In Cartesian coordinates, compute `dx` before `dz`: `float dx = self->x - other->x; float dz = self->z - other->z;`. The natural `dx` then `dz` declaration order causes GCC to load `0x48(r31)` before `0x48(r3)`. | [`fn_801ba230-match-2026-11-14.md`](../units/fn_801BA230/2026-11-14-match.md) |
| Target slice lacks an `R_PPC_ADDR16_HA` relocation because `dtk`'s linear scan missed an across-block `lis` -> `lfs` pair | `dtk` slice relocation recovery gap | When `main.dol` SHA-1 matches exactly, `verify_unit.py` checks that the un-relocated target word matches the resolved symbol value from `symbols.txt` (`(addr + 0x8000) >> 16`). Use `safe_list_empty` in pure C++98 with `sym_fixups.json` for template mangling mismatches. | [`fn_8018f564-match-2026-11-15.md`](../units/fn_8018F564/2026-11-15-match.md) |
| Two consecutive byte stores to an object (`+0x30`, `+0x31`) emit in reversed order (`+0x31` before `+0x30`) | `haifa-sched.c` register death (`INSN_REG_WEIGHT`) prioritizing final pointer use | Whichever store is evaluated second carries the `REG_DEAD` note for the pointer register, giving it negative weight in `sched1` and promoting it earlier. Invert the source declaration order (`obj[49] = 0; obj[48] = 0;`) so the death note lands on `+0x30`, restoring retail's `+0x30` then `+0x31` output order. | [`player_vtable_dispatch-match-2026-11-15.md`](../sessions/2026-11-15-player-vtable-dispatch-match.md) |
| Last `or` of a packed word has its operands swapped (`or r10,r10,r7` vs `or r10,r7,r10`) | A local accumulator is reused as the first operand | Store the first part to the global, then `global \|= rest`; the store and reload are combined away | [x_bitmap](../units/x_bitmap/index.md) |
| Retail names `lbl_A` where ours names `lbl_B+8`, same address | The symbol was auto-detected in the middle of an array | Check the data; if one table spans both, merge the symbols in `config/GJXP51/symbols.txt` | [x_bitmap](../units/x_bitmap/index.md) |
| A unit's `.rodata` cannot be owned because its last symbol runs past the unit's constants | Auto-detected symbol sizes are too large | Cut the symbol in `config/GJXP51/symbols.txt` and own only this file's part of `.rodata` | [box_collision_part](../units/boxcollisionpart/index.md) |
| All code matches but the pool has extra constants that no instruction reads | The original linker removed an unused function but kept its constants. An unused `static` function reproduces them but keeps its code; unused `inline` functions leave nothing | `extern const float lbl_X = value;` between the two functions whose constants surround it | [box_collision_part](../units/boxcollisionpart/index.md) |
| A constant compared with `x` and then used in `x = K - x` sits in `f0` where retail has a higher register | global.c copies the register preference of the result only if the result is a different variable from `x` | Give the result its own variable and assign it before the other results of the branch | [x_math](../units/x_math/index.md) |
| Pool constants of a polynomial come out in evaluation order, retail has them in degree order | Literals enter the pool when first expanded | Declare them first as `const float a = ..., b = ...;` locals | [x_math](../units/x_math/index.md) |
| Paired-single code on fixed `f0`-`f3`, or a raw data word in the code | Hand-written assembly in the original | Not a C++ match; see [asm exceptions](../../docs/asm-exceptions.md) | [x_math](../units/x_math/index.md) |
| Two branches jump into one shared final call plus everything after it, and a load sits one slot early in ours | Each branch held the full tail; cross-jumping merged them after scheduling | Put the tail in an inline helper and call it in both branches (do not share it by hand or with `goto`) | [tumbling_physics](../units/angularphysics/index.md) |
| Only FPR numbers differ around `(float)rand() * K`, and retail has `K` before the `0x43300000` conversion constants in `.rodata` | The pool order records when each constant was first expanded | Name it first: `const float scale = 1.0f / 32767.0f; return (float)x_rand() * scale;`. Check the pool order whenever a mismatch is registers only | [random_pick_anim_link](../units/random_pick_anim_link/index.md) |
| Retail has `mr. rX,rX` where ours has `cmpwi rX,0` after an "a, or else b" choice | The value passed through the returned copy of an inline function | Put the choice in an inline accessor and call it | [actor_tree](../units/actor_tree/index.md) |
| A format string lands after the strings chosen for its arguments | String literals are emitted in expansion order | Put the `cond ? "a" : "b"` directly in the call's argument list | [file boundaries](../sessions/2026-12-21-fog-suite-file-boundaries.md) |
| One source file is suspiciously large and its constants repeat | Several originals were joined | Each original file starts its `.rodata` with one `x_debug.hpp` path and "OS HALTED" pair, and `.ctors` entries end files; split there | [file boundaries](../sessions/2026-12-21-fog-suite-file-boundaries.md) |
| Compound guard `if ((flags & mask) && flagB)` emits direct branch chain instead of retail's materialized `li r11, 0; li r9, 1; andi.; bne; li r9, 0; cmpwi r9, 0; ... li r11, 1; cmpwi r11, 0` | Front-end boolean short-circuit expansion | Model as two materialized flags: `int b2 = 0; int b1 = 1; if ((flags & mask) == 0) b1 = 0; if (b1) { if (flagB) b2 = 1; } if (b2 != 0)`. Matches both register allocation (`b2` in `r11`, `b1` in `r9`) and branch structure. | [`actor_draw_dist_and_max-matches-2026-11-15.md`](../sessions/2026-11-15-actor-draw-dist-and-max-matches.md) |
| In a null-guarded field extraction block, `thisOffset` and `isNull` swap registers (`r0`/`r11`), and `subfic` scratch uses `r9` instead of `r7` | `local-alloc.c` `qty_compare_1` tie-breaker and `REG_ALLOC_ORDER` | Explicitly re-read the object pointer local (`obj2 = *((char**)(p + 0x144));`) between computing `adjThis` and the guarded loads, with intermediate scratch reassignment (`obj = (char*)b; ... obj = (char*)a;`). This adjusts the lifetime length and quantity creation order of `obj2` and `isNull`, allocating `thisOffset` into `r11`, `isNull` into `r0`, and scratch into `r7`. | [`fn-8019a1c0-match-2026-11-19.md`](../units/fn_8019A1C0/2026-11-19-match.md) |
| Local vector delta computation is 1 instruction short (34 vs 35 insns); CSE keeps `f0` live into argument register `f1` without reloading `8(r1)`, and Haifa hoists component loads across stores | `cse.c` memory equivalence tracking and Haifa scheduler true-dependence alias checks (`canon_true_dependence`) on frame-relative vs pointer accesses | Bind the stack local `delta` to a pointer local (`vector3* d = &delta; *d = *(vector3*)(other + 0x48);`) and perform in-place component updates through `d->...`. Storing through pointer `r9` prevents GCC from folding stack offsets into `virtual_stack_vars_rtx`, flushing `delta.x` from CSE's memory equivalence table upon storing `delta.z` and forcing retail's reload `lfs f1, 8(r1)`. It also creates an alias dependency that prevents Haifa from hoisting `lfs` above preceding stores. | [`fn_80196dec-match-2026-11-20.md`](../units/fn_80196DEC/2026-11-20-match.md) |
| Stack-slot order inverted between byte and word variables (e.g. 4-byte `initialValue` placed at `r1+12` and 1-byte `allocator` placed at `r1+8` instead of retail's `8` and `12`), plus pre-call argument copy scheduling swap | GCC frame allocation packing 1-byte locals first, and false output dependency on `r3` when a callee is declared returning `void` | Bundle stack locals in an explicit `struct FrameStorage { unsigned int initialValue; char allocatorStorage; char secondAllocatorStorage; };` to freeze stack layout order, and declare the callee returning a scalar/pointer (`void* fn_8023F044(...)`) to break the spurious `r3` dependency. Verified 47/47 on `fn_8019bb04`. | [`fn_8019bb04-match-2026-11-21.md`](../units/fn_8019BB04/2026-11-21-match.md) |
| Owned split `.rodata` symbol spans more bytes than the literal pool the function uses, and unused tail arrays are eliminated | Constant-pool ownership / unused static data | Keep the literal (`0.0f`) for the retail branch shape, then declare the remaining floats as an `extern const` array **after** the function. External linkage forces emission; source order puts the pool at offset 0 and the tail after it. Verified on `fn_801955c8` (12-byte `lbl_8027CDA4` = `{0,0,1.0f}`); DOL SHA passes | [fn_801955c8 rodata ownership](../units/fn_801955C8/2026-11-27-rodata-ownership.md) |
| Jump-hoisted `li rN, 0` schedules ahead of `cmpwi` (`li r31, 0; cmpwi r11, 0` vs retail `cmpwi r11, 0; li r31, 0`) | `haifa-sched.c` hoisting dependency-free `li` above load-delayed `cmpwi` when `jump1` simplifies `if (...) x = mem; else x = 0;` | Defer the hoist until `jump2` (post-`sched2`): write `if (c) { tmp = mem; x = tmp; } else { x = 0; }` with a shared function-scope `tmp` reused later (e.g., at the trailing vtable load). Because `tmp`'s last UID is late, `cse` keeps the copy and pre-`combine` `jump` passes leave the `li 0` in its `else` block through `sched1` and `sched2`; `combine` merges the load and `jump2` inserts `li 0` right between `cmpwi` and `beq` (when `dest != base`). `CorrectWorldAndHeartCounters` matches 123/123 | [`correctworldandheartcounters-match-2026-12-09.md`](../sessions/2026-12-09-correctworldandheartcounters-match.md) |
| Retail `cmplw cap,last` + `bgt` for a capacity test; ours `cmplw last,cap` + `blt` | Operand order of a `>=` compare on two struct members | Write the test with the operands swapped, `if (self->capacity <= self->last)`. Same semantics, and the compare and branch sense match retail. `push_back` (`fn_0x8023EDD8`) goes 28/30 → 30/30 in `engine_actor_list_clear_bridge` | [engine actor-list near-match](../sessions/2026-12-12-engine-actor-list-clear-near-match.md) |
| Retail reloads a member (`lwz r0,8(r3)`) after computing a count from it; ours reuses the first load | CSE kept the first load: the original had an intervening store loop (e.g. `x_std` tail-move) that later folded away | Recreate the library routine. `vector::clear` as `erase(first, last)` with its `for (moves = tail - count; moves; --moves) *dst++ = *src++;` loop. `fn_8023EDA0` 52/56 B → 14/14, no volatile | [engine actor-list near-match](../sessions/2026-12-12-engine-actor-list-clear-near-match.md) |
| Outer ctor inlines a member's ctor (same stores as the member's out-of-line ctor, but a **different** `.rodata` float label); vtable store (`lbl_...` at the class's last word) is scheduled first; a deleting-dtor `fn_` takes `(self, flags)` and ends in `__dl` | Retail used a real `virtual` class (gcc 2.95 appends the vptr after the members and stores it before member init), inline ctors with literal `0.0f` (one constant pool per function), and the in-charge dtor | Declare the class `virtual` with an inline virtual dtor and a non-defined later virtual (no vtable emitted here), map `_vt.<N><Class>` → retail vtable label in `tools/sym_fixups.json`, emit the ctors through `extern "C"` wrappers with `::new (self) T` (**`::` is required**: a class-scope `operator new` hides placement new and cc1plus then writes an *empty* object with no error), call `self->T::~T()` in the dtor wrapper, and split the per-function `0.0f` constants into the unit's `.rodata`. `collision_part_ctor` 4/4 | [collision_part_ctor](../units/collision_part_ctor/index.md) |
| A vector-math near-match held at N-2 by a one-insn sched1 tie, with a source full of `volatile` component reads/stores and pointer aliases | The `volatile` scaffolding was compensating for the wrong **stack-slot order**, not a real scheduler tie: locals get frame offsets in declaration order | Drop the scaffolding and write the plain inline operators (`offset = b; offset -= a; offset *= k; point = a; point += offset; ...`), declaring the locals in retail's slot order (`vector3 point;` before `vector3 offset`). Always check `addi rX,r1,N` slots before tuning schedules. `player_shore_reach` 93 → 95/95 | [player_shore_reach](../units/player_shore_reach/index.md) |
| Inlined engine math (matrix invert, abs compare) is the right size but most FP ops are scheduled or allocated differently; a guard compiles to `cror/bns` where retail has `blt` | Hand-reconstructed inline bodies differ from the engine's inlines in statement shape | Rebuild the inline (`InvertSRT`, `ClearTranslation`, `x_abs`) with the statement shape the retail code implies (operation order, temporaries, return form). Adjust only where Vexx differs (here: determinant cofactors as `M`-based locals reused by `M[0][0]`/`M[1][0]`/`M[2][0]`). Retail leaving the destination in r3 means the function returns `&(dst = value)`. `player_damage_flinch` 90 → 273/273 | [player_damage_flinch](../units/player_damage_flinch/index.md) |
| Instructions identical, but hoisted address pointers (e.g. `d+0xEC0..0xEF0` for `psq_l` bases) take a shifted set of callee-saved registers and a different one is spilled to the stack | The pointers tie at global-alloc priority, so the highest pseudo number loses. GCSE PRE creates them in expression-hash bucket order: `(PLUS + mode + (REG<<7) + regno + (CONST_INT<<7) + offset) mod S`, with `S = (real insns at gcse / 2) | 1` | Read the bucket count with `-dG` ("Expression hash table (N buckets"), work out which S gives retail's numbering, then add or remove RTL insns that later vanish to reach it. Example: keep an ignored bool result in a local, `bool inverted = OUT.InvertSRT();` (+2 insns). `fn_8018ca1c` 733 → 756/756 | [fn_8018ca1c](../units/fn_8018ca1c/index.md) |
| Exact size; a callee-saved register is shared between a hoisted address and a long-lived pointer argument, and an out-of-line callee's argument is rematerialized (`addi rN,r1,X`) where retail copies a live pointer (`mr r4,r3`) | The out-of-line call was made through an inline wrapper whose reference parameter is bound when the wrapper is entered | Call it through a engine-style inline member, e.g. `inline void matrix4::PreTransform(const matrix4& M) { *this = fn_802213BC(M, *this); }`, then `world.PreTransform(arm)`. `player_damage_hazard` 2764 B → exact size, 681/692 | [player_damage_hazard](../units/player_damage_hazard/index.md) |
| GCSE bucket-count lever (row above) needs more than +2 insns | Each unused `bool` that holds a comparison or a bool return value adds 2 RTL insns until cse2. A temporary `float`, a `const&` alias, a result pointer, a reversed `if`, or `x = x - c` instead of `x -= c` adds none | Stack them: `bool isLeft = (hand == 1); if (isLeft) …` plus `bool inverted = m.InvertSRT();` took 797 → 801 insns (399 → 401 buckets). Count with `-ds`: insns in `x.i.cse`, then S = (n/2) \| 1 | [player_damage_hazard](../units/player_damage_hazard/index.md) |
| GCSE bucket-count lever (above) needs **fewer** buckets (`S` too high by 2, e.g. `453/905` vs `451/903`), shifting all 14 hoisted pointer spill slots (`688..740`) without changing a single final opcode | Pre-GCSE `(set ...)` count in `x.i.cse` is slightly above retail's (`1804` vs `1798`), pushing `expr_hash_table_size` from `903` to `905` and preventing the two tail `ps[6]/ps[7]` pointer expressions from wrapping to the front of the hash table and reordering `invBasis` past `ps[3]` | Cache repeated matrix-row reads into local `float`s before a series of dot products (e.g. `float tx = Src.M[3][0], ty = Src.M[3][1], tz = Src.M[3][2];` in `matrix4::InvertSRT()`). CSE folds the duplicate loads and drops `sets_in_cse` without changing final codegen, landing `set=451, expr=903` and matching all 14/14 spill slots. `fn_8018d5ec` 1581/1581 (6324/6324 B) | [fn_8018d5ec match](../units/fn_8018d5ec/2026-12-18-match.md) |
| Retail copies a struct result through an extra temp (e.g. slerp result 424 → 376 → `qn`, or a matrix product 344 → `cur`); ours is a few insns short and builds the result in place | A declaration with an initializer lets the C++ front end build the value directly in the variable (return slot elision); an assignment goes through a temp | Declare first, then assign: `quaternion qn; qn = BlendSpherical(q, goal, t);` and `matrix4 cur; cur = MulPS(m, *local);`. `player_interact_switch` 1084 insns → exact size (1111) | [player_interact_switch](../units/player_interact_switch/index.md) |
| A stack-object address (`addi rN,r1,X`) is kept in a callee-saved register from an if/else join down to a later use, where retail recomputes it; the then-arm has `addi r0; mr r3,r0; mr rK,r0` instead of `addi r3,r1,X` | GCSE PRE: the else-arm struct copy computes `&obj` into a pseudo (dest of the block move) and the then-arm passes it in a pseudo, so the later `&obj` is fully redundant | Produce the value through an inline getter that returns the struct by value, e.g. `radian3 CSchizoRotation::GetAngles() const { if (IsQuat) return BuildAngles(Quat); return Angles; }`, and scope the variable in a block. The return-slot copy no longer leaves `&obj` in a pseudo. `player_interact_switch` 878 → 968/1111 | [player_interact_switch](../units/player_interact_switch/index.md) |
| A GC x_files `matrix4::Invert` compiles to bdnz loops and comes out ~700 B short | The GC x_files source is hand-unrolled, not a loop nest | Write the init and copy-back as explicit statements, and the variable-start k loops as fall-through switches: `switch (i+1)` cases 1–7 for normalize and eliminate, `switch (i)` cases 0–7 for back-solve. Use row pointers (`float* w = ws[j]; const float* m = M[j];`) in the init loop | [player_interact_switch](../units/player_interact_switch/index.md) |
| Double loads point four bytes early and the split starts at 4 mod 8 | ProDG aligns the doubles relative to the start of the constant pool | Check the preceding symbols and their references. Include the real leading constants and export the ones used by neighboring functions. Verify the entire pool and linked addresses. | [player_interact_switch](../units/player_interact_switch/index.md) |
| Retail recomputes two stack addresses in r3 and r4 just after a struct copy, while ours uses a move and a spill reload | GCSE reuses address pseudos and the call's register preferences affect other loops | Restore the inline constructor that calls the conversion routine. Check for direct sets of r3 and r4 in the first RTL dump. | [player_interact_switch](../units/player_interact_switch/index.md) |
| An xcolor built under a debug flag stores its bytes 3, 0, 1, 2 (`stb rX,3(rP); stb rX,0(r1); stb 1; stb 2`) | The engine `color(u8 r, u8 g, u8 b, u8 a)` constructor assigns `A` first, then `R`, `G`, `B` | Use the engine constructor body `A = aA; R = aR; G = aG; B = aB;`. `fn_80166250` | [fn_80166250](../units/fn_80166250/index.md) |
| A local array container (`begin/end/cap` + storage) is initialized through a kept `this` pointer (`addi rT,r1,X; stw 4(rT); mr`), while retail stores each field at its frame offset | An inline constructor's `this` stays a pseudo and is reused for the later `&obj` argument | Assign the three fields in the function body (`v.m_pBegin = v.m_Data; …`) instead of a constructor. `fn_80166250` 46 → 20 diff lines | [fn_80166250](../units/fn_80166250/index.md) |
| **Frame is 8 bytes larger per saved FPR** (one `stfd f31` → +8, f30–f31 → +16, f29–f31 → +24 plus alignment) and the space is never accessed; code is otherwise identical | Retail built the function with paired singles: `-mps-float` reserves the second (PS1) half of each callee-saved FPR in the save area, even when no `psq_st` is emitted | Add `extra_cflags=["-mps-float"]` to the unit in `configure.py`, **not** a `volatile` pad. Verified on `fn_8019854c` / `fn_801ac6d0` (frame 0x20 with no pad) and `fn_80166250` (301 → 315/315). Swept on 2026-12-18: 155 units converted, 8 kept their pad (the flag is per TU, so it can hurt pad-less functions in the same file; some pads are larger than the paired-single space or are really accessed); see [mps-float pad sweep](../sessions/2026-12-18-mps-float-pad-sweep.md) | [fn_80166250](../units/fn_80166250/index.md) |
| An inlined normalize's scaled results are all in the right ops, but the last product lands in `f1` (`fmuls f1,fY,f1`) where retail uses a fresh FPR, and the other results shift by one register | The `S = x_1oversqrt(L)` local is block-local, so local-alloc ties the product where `S` dies to `S`'s qty, which is suggested `f1` | Declare `float S;` once in the inline and assign it in both branches (main and fallback). `S` becomes a global pseudo (allocated `f1` by global-alloc), nothing is tied to it, and the products take `f0`/`f13`/`f12` by priority. `fn_8018b1a8` 1373 → 1440/1440 | [fn_8018b1a8](../units/fn_8018b1a8/index.md) |
| A matrix-heavy function has the right instructions but its stack slots are shifted (a later temp lands where retail has an earlier vector) | gcc 2.95 frees block-scope slots at block end and reuses them best-fit, so which slots stay busy depends on scope | Reuse one function-scope variable where retail reuses one slot for different values (e.g. `vector3 v` for an axis copy and later forward vectors). Also return `vector3(...)` directly from transform inlines; a named `Rvec` adds a copy temp | [fn_8018b1a8](../units/fn_8018b1a8/index.md) |
| Owned `.rodata` float pool has the right values in the wrong order (retail lists a constant first that the code uses late, e.g. a call's radius argument) | gcc emits pool entries in order of first RTL reference | Declare the early-listed constants first as `const float name = lit;` locals. The pool entry is created at the declaration, uses are folded to the literal, and no register is held. A plain (non-const) local pins the value in callee-saved FPRs. Also check engine macros for derived constants: `RADIAN(x)` is `x * (PI / 180.0f)` (`3c8efa35`), not `0.0174533f`. `player_health_drain` 360/360 | [player_health_drain](../units/player_health_drain/index.md) |
| A long block of constant stores comes out in an order that no statement order seems to give, and it does not follow field order | sched1 prefers the store that kills a constant register, so the last use of each constant moves ahead of the stores whose constant is still live | Read the first-use order from the `.rodata` pool, write the fields in declaration order, and let the scheduler move the last uses. `fn_8015abe8` 144/144 | [fn_8015abe8](../units/fn_8015abe8/index.md) |
| A store to a small stack value (`stw rN,8(r1)`) stays ahead of a following `lwz` through a pointer in retail; ours hoists the load above it | `alias.c` assumes a scalar at a fixed address never overlaps a struct field at a varying address, so an `int` local gives no dependence. A struct field does | Make the local a one-field struct (`struct Event { int m_code; };`) and pass its address. `fn_801a18cc` 509/509 | [fn_801a18cc](../units/fn_801a18cc/index.md) |
| A block of simple member stores has every instruction but the wrong schedule and register order, and no statement order fixes it | Expanding an inline method creates its insns and pseudos in a different order from the same statements written in place | Group the member stores that belong together into an inline method (`self->ResumeText();`) and leave stores to other objects outside. `fn_801a18cc` 489 → 509/509 (before the rodata split) | [fn_801a18cc](../units/fn_801a18cc/index.md) |
| Inlined ctor stores are correct but a `lbz`/`addi` base register pair is swapped (r10/r11) | Pseudo creation order of a hand-written body differs from a real member-init ctor | Rebuild the class layout (`x_std::list`: `root { allocator_4; links }`), write `: root(root.allocator_4)` with a by-value `RootStorage(A)` ctor, and call it from the `extern "C"` wrapper with an inline placement `new`. `fn_0x8023EB5C` 9/14 → 14/14 | [engine actor-list near-match](../sessions/2026-12-12-engine-actor-list-clear-near-match.md) |
| A variable needs extra allocation priority (callee-saved FPR/GPR order wrong), but a `do{}while(0)` around its statements breaks the schedule (stores/`addi` no longer interleave, PRE-inserted insns stuck after a barrier) | `recompute_reg_usage` (just before `local_alloc`) weights each ref by the number of open loops at that insn in the **post-`sched1`** order. A loop note in the middle of a block is a `sched_analyze` barrier (`reg_pending_sets_all`). | Put the notes on **block edges**: open `do {` at the first statement of the basic block, and leave with `if (!(cond)) goto skip; } while (0); { if-body } skip:;`, so `LOOP_END` follows the conditional jump. A `LOOP_BEG` right after a ternary's join label changes jump optimization (one insn shorter), so start before the ternary or after a whole block. Wrapping the entire loop-top block (loop start → `if` test) keeps the full `fn_8018a40c` schedule exact. | [fn_8018a40c near-match](../units/fn_8018A40C/2026-12-10-near-match.md) |
| A variable set only to constants gets a lower saved register than retail, although it has as many references as its neighbours | `local-alloc.c` `update_equiv_regs` doubles `REG_LIVE_LENGTH` (halves the priority) when the first assignment has a constant `REG_EQUAL` note; `cse` adds that note to every `reg = const` | Compare flow lengths with lreg lengths to see which registers were doubled. No source form that avoids the note is known. In `fn_8000CB58`, a `do { } while (0)` around one assignment, and a second one around a use of the pointer that must stay ahead, gave the order. This needs the project owner's approval | [gc_vram](../units/gc_vram/index.md) |
| Two globals in one register class are swapped (e.g. f10/f11) although every priority looks right | `global.c` `find_reg` pass 0 only takes hard regs already in `regs_used_so_far`, and skips `regs_someone_prefers` (full preferences of lower-priority conflicting allocnos). A free preferred reg (`hard_reg_copy_preferences`) then overrides `best_reg`. Preferences come only from `(set D (op S ...))` where D or the first operand S is a hard reg or a local-alloc'd pseudo, plus `expand_preferences` (dying non-conflicting source). | Diagnostic: dump with `analysis-notes/runs/sessions-work/fn_8018a40c-2026-12-10/cc1plus-dump.sh` (`-dg -dl`) and read `;; N preferences:` and `;; N conflicts:` in `x.i.greg`. Priority is `floor_log2(refs)*refs/live_length*10000` (int), ties by allocno number; `alloc_priority.py` prints it per hard reg. | [fn_8018a40c near-match](../units/fn_8018A40C/2026-12-10-near-match.md) |
| Retail keeps `fmuls c = m*y` and folds `a*x` into `fmadds` | Combine tries the earliest setter in the add's `LOG_LINKS` first. A new definition of an input prevents folding across it. | If the Y product must issue first, write `float c = m*y; m = a*x; float sum = m+c;`. The second definition blocks folding `m*y` and then folds away itself. Check `x.i.flow` and `x.i.combine` for the disappearing definition. | [fn_8018f2d0, 165/165](../units/fn_8018f2d0/index.md) |
| Same instruction order as retail, but two or three FPR (or GPR) pairs are swapped in a **single-block** function; `x.i.greg` says `0 regs to allocate` | `local-alloc.c` `block_alloc`: qtys ranked by `floor_log2(refs)*refs*size/(death-birth)` with insn numbers from the **post-sched1** order, then first fit in `REG_ALLOC_ORDER`. Near-ties flip when one insn is added inside one qty's range | Simulate the allocator (`analysis-notes/runs/sessions-work/fn_8018afb4-2026-12-17/sim.py`), then use `whatif.py` to find where one extra insn gives retail's map. Add a copy that vanishes after allocation, e.g. forward an unused parameter that is already in the right argument register (`callee(d, &m, b, e)` with `e` in r6). `fn_8018afb4`/`fn_8018c828` 98 → 125/125 | [§2.8](#28-forward-an-unused-argument-to-add-a-vanishing-sched1-insn), [fn_8018afb4 match](../units/fn_8018AFB4/2026-12-17-match.md) |
| The simulator says retail's FPR map needs one more sched1 insn inside a range, but there is no matching copy, and the output must not grow | Reload deletes a load into a register that already holds that memory word (`x` allocated to f13, which stored `offset[0]`). The load still counts in sched1 and local-alloc | Read the value back through its **own** single-use pointer right after the store: `const float* w = &v[2]; float x = w[-2];`. combine folds the address to a stack offset, and CSE does not forward through pointer-plus-offset, so the load survives until reload. `fn_8018f2d0` 159 → 163/165 | [§2.9](#29-a-load-that-reload-deletes-still-counts-before-reload), [fn_8018f2d0](../units/fn_8018f2d0/index.md) |
| Retail order differs by one adjacent pair right after a loop-note barrier, and every register matches | haifa issues the highest `INSN_PRIORITY` first. `insn_cost` clamps any adjusted link cost to **≥ 1**, so anti/output deps from hard-register reuse lengthen chains, and retail's registers fix the result | Dump real priorities with `-dS -dR -fsched-verbose-5` (dash; ProDG ignores `=N`). If retail's first insn has the lower priority, retail had a barrier on it. Check that combine and RTL order allow a note there before sweeping. For `fn_8018f2d0`, ending the loop after reading Y puts the barrier on the multiply (10) ahead of the M12 load (12). | [§2.9](#29-a-load-that-reload-deletes-still-counts-before-reload), [fn_8018f2d0](../units/fn_8018f2d0/index.md) |
| Callee-saved GPR ladder needs exact ref counts, and a value with paired refs (two loads/stores in one block) can only hit odd totals | Allocation priority is `int(floor_log2(n)*n/L*10000)`, and **equal ints go to the lower pseudo number**, so a one-ref tie can be enough. Wrapping a block adds refs to every insn in it. A fused decrement-and-branch loop counter sits on the back-edge jump, so `do { i++; } while (0)` doesn't change it. `LOOP_END` stops CSE1 (`cse.c:8554`), so a wrapper that ends mid-region re-loads constants and folds pointer loads into frame loads. | Count refs per depth with `analysis-notes/runs/sessions-work/fn_8018a40c-2026-12-10/refs_by_depth.py` and solve the ladder with int priorities before editing. Change parity only where a whole block can be wrapped from edge to edge. | [fn_8018a40c near-match](../units/fn_8018A40C/2026-12-10-near-match.md) |
| A wrapper calls a member function defined in another unit whose retail mangled name contains `::` (not a valid C identifier) | Symbol naming: the relocation target must be the literal retail mangled name; `::`, `,` and `<` cannot be typed in a C identifier | Declare a unit-local C-linkage `extern` stub with the exact retail signature under a safe identifier, call it, then rename with `tools/sym_fixups.json` (safe_remove_particle_references to CParticle::RemoveParticleReferences; fn_8012BAF8 15/15) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Bytes match but verify FAILs one `bl`: retail's reloc names an **in-unit** member with the literal `::` spelling, ours carries the ProDG-mangled symbol and a `.text+0x...` section reloc | verify's named-reloc fallback (csym_off) only matches when the compiled symbol table holds the retail name at the reloc target offset | Rename the **defined** symbol with a `tools/sym_fixups.json` entry (Render__Q29Rendering28CBufferedLineSegmentVertexes to Rendering::CBufferedLineSegmentVertexes::Render; fn_80125990 16/16) — intra-unit counterpart of the safe-stub row above | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Retail's scan loop is **rotated** (`b` jumps over the body into a bottom condition with a backward branch, and an end pointer is reloaded from memory every iteration); our plain `while` compiles to a top-exit `beq` with the end hoisted to a register | ProDG hoists a loop-invariant end load into a register and tests the condition at the top; reading the end inline keeps the per-iteration reload and the rotated bottom-condition layout | Write an explicit guarded do-while — `if (p != tail) do { ...; if (found) break; } while (p != tail);` — reading the end **inline** in both conditions (never hoist it into a local). fn_8012757C 15/15 | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| A guard loads a value for a comparison and the same value is the callee's first argument; ours reloads into a scratch `r0` while retail keeps the load register as the argument | CSE + register allocation: one named local gives the load a single pseudo whose live range spans both the `cmpwi` and the call | Load once into a named local and use it for both the condition and the first argument (`void* v = *(void**)self; if (v) fn(v, ...)`); ProDG emits `lwz r3,0(r31); cmpwi r3,0` and keeps r3 as the argument. fn_80130548 17/17, `Rendering::CBufferedLineSegmentVertexes::Render` 19/19 | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| Retail branches with the opposite polarity from our `if`: its `bne-` jumps to the block our fall-through takes (or vice versa) | ProDG lays out the branch target from the source condition's polarity; the fall-through path is the arm the condition does **not** take | Write the condition inverted relative to the natural reading — `if (x == 0) A else B` instead of `if (x != 0) B else A` — so the arm retail falls through to is the source's then-arm. PrintDumpInfo__FPCc 18/18, FirstActorByName__10CActorTreeCFPCc 20/20 | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| A function with a `li rX,0` before the test and a single `mr r3,rX` exit; ours uses per-block `li r3,1` / `li r3,0` returns | combine/cross-jumping: a result pseudo initialized before the branch and reassigned in the success arm collapses to one exit move | `int result = 0; if (cond) { ...; result = 1; } return result;` — the pre-branch `li` and the single-exit `mr r3,rX` fall out. CCompiledTextPart::Get 23/23 (via safe-name `extern "C"` wrapper + sym_fixups rename) | [fog_debug_fonts_spatial_trees_suite](../units/fog_debug_fonts_spatial_trees_suite/index.md) |
| First of two calls loads `r3` (`lwz r3,N(self)`) one slot before an FPR argument; retail loads the FPR first. Everything else matches | sched1 tie: a callee declared `void` leaves `r3` without the set/clobber that a value-returning call adds | Declare the callee as returning `int` even if the result is ignored. Check whether a matched sibling uses its return value. `fn_80175754` 128 → 136/136 | [fn_80175754](../units/fn_80175754/index.md) |
| Retail copies a loaded or computed value right away (`mr r8,r4`) and uses the copy only in later blocks | `cse` replaces a copy only inside one extended block; a label with two uses (such as an inline `HasAny` test) ends it, and the copy survives | Give the later tests their own variable (`unsigned int plugged = added;`). The order of the first loads then decides the last register pair. `CControllerLinkCause::ConditionIsTrue`, 55 → 0 | [link_event_parameters](../units/link_event_parameters/index.md) |
| Retail compares a flag again after a call (`cmpwi r25,0` twice); ours keeps the first compare in `cr4` and saves it with `mfcr r12` | The two equal compares of an `int` or `bool` flag are shared | Make the flag `unsigned char` when the function returns it as `int`: the two compares differ. `fn_8005F674`, 20 → 0 | [link_event_parameters](../units/link_event_parameters/index.md) |
| Two expansions of one range test differ (`li 1` without a compare in one of them) | The compare disappears only when the first operand of the `||` is the one that is already known | Use a second inline function with the operands of the `||` in the other order. `fn_800601D8`, 69 → 0 | [link_event_parameters](../units/link_event_parameters/index.md) |
| A vector assignment stores through the saved pointer of the vector (`stw r0,4(r31)`); ours stores in the frame (`stw r0,28(r1)`) | A plain assignment uses the frame address; a reference parameter keeps the pointer | Assign through an inline function with a reference parameter (`Assign(position, self->offset)`). `fn_800644D0`, 4 → 0 | [suite](../units/scene_particles_link_events_suite/index.md) |
| The destructor or constructor of a small class is missing from the object | gcc 2.95 does not emit implicit or in-class ones of a class that is defined inside an `extern "C"` block | Define the class outside the block | [suite](../units/scene_particles_link_events_suite/index.md) |
| A class stores the address of its method table by hand, or the emitted `_vt.<class>` has no place in the image | the table is in `.gnu.linkonce.d`, which the linker places after all `.data` | declare the virtual functions; pair `own_vtable` with a `.data` split, or `vtable` (comparison only) if dtk reports a cyclic link order | `mascot_inventory`, `path_node`, [`2026-12-25-method-table-trial.md`](../sessions/2026-12-25-method-table-trial.md) |
| wibo: "the compiler reported success but wrote no" object, for a class whose functions are in the file | a function that is defined with an `__asm__` name gets the invalid label `.L_f*name_s` | declare it without the name and use a pair in `sym_fixups.json` | `collision`, [`2026-12-25-collision-classes.md`](../sessions/2026-12-25-collision-classes.md) |
| A field is read from the address of the object in a register, ours reads it from the stack pointer | an inline accessor keeps `this` as the base | read it through an accessor of the class | `enemies_wallclimber`, [`2026-12-25-collision-classes.md`](../sessions/2026-12-25-collision-classes.md) |
| `stwx r0,index,base` against `stwx r0,base,index`, everything else equal | the store goes through `pointer[index]` or through an inline `operator[]` that returns a reference | write it in the other form | `level_fragments_suite`, [`2026-12-25-level-class.md`](../sessions/2026-12-25-level-class.md) |
| A constant such as 4.0 is missing and every later constant in `.rodata` has another offset | `1.0f / 4.0f` was folded; retail divides at run time | pass the divisor to an inline function with a `float` parameter: `v *= 1.0f / divisor` | `blended_camera`, [`2026-12-25-camera-classes.md`](../sessions/2026-12-25-camera-classes.md) |
| `v -= actor->m_position`: ours loads all three parts first, retail loads and stores in turn | the source reads the field through an accessor that returns `const vector3&` | `inline const vector3& Position(const CActor* actor)` | `camera_behavior_circle`, [`2026-12-25-camera-classes.md`](../sessions/2026-12-25-camera-classes.md) |
| A class makes its method table in its own file, and copies of its inline methods appear | GCC emits the inline methods of a class with the table | write the helpers as `static inline` functions | `camera_behavior_circle`, `path_node`, [`2026-12-25-camera-classes.md`](../sessions/2026-12-25-camera-classes.md) |

---

## 2. Verified levers in detail

These were recovered on `fn_80196F8C` (41/41, 164 B) and are the highest-value
reusable mechanisms found so far.

### 2.1 Share one function-scope `tmp` to defeat cse's dead-copy folding

**Retail shape** (three times, once per diamond):

```asm
lwz   r9, 0x20c(r31)
cmpwi r9, 0
beq   .L_zero
lwz   r9, 0x8(r9)
b     .L_join
.L_zero:
li    r9, 0
.L_join:
stfs  f31, 0x8(r9)
```

The naive source

```cpp
if (c) { tmp = load; v = tmp; } else v = 0;
```

collapses. Two passes are involved:

1. **`cse.c` (first cse pass).** For `(set vN tmp)` with
   `qty_first_reg[REG_QTY(tmp)] == REGNO(vN)`, cse rewrites the preceding load
   to write `vN` directly and deletes the copy (the `(set REG0 REG1)`
   dest-rename block, `cse.c` ~7960). That leaves the then-arm as a single
   instruction.
2. **`jump.c` hoist guard.** The "simplify `if (...) x = a; else x = b`"
   transform only refuses when the then-arm is not a single movable insn.
   With the copy deleted, the arm is one `lwz` and the diamond is converted to
   the branchless `li 0` form.

**Lever.** Reuse a *single* `tmp` declared at function scope for every
diamond:

```cpp
void *container, *container3, *tmp, *v1, *v2, *v3;

container = *(void **)((char *)self + 0x20C);
if (container != 0) {
    tmp = *(void **)((char *)container + 8);
    v1 = tmp;
} else {
    v1 = 0;
}
```

Because the same `tmp` pseudo is reused later, `REGNO_LAST_UID(tmp)` reaches
the last diamond. In `insert_regs`, a pseudo whose last use is beyond the
current basic block is kept as the canonical representative
(`uid_cuid[REGNO_LAST_UID(new)] > cse_basic_block_end`, `cse.c` ~1005-1015),
so `tmp` stays canonical and the `(set vN tmp)` copy is not folded at cse1.
Both instructions survive the pre-combine jump passes; `combine` merges each
`tmp = load; vN = tmp;` pair afterwards. `flow` already supplied accurate
per-block `REG_DEAD` notes for the shared `tmp`.

**Why it is safe:** liveness is real, not faked. The shared `tmp` is genuinely
dead after each diamond at the RTL level; only its *last uid* is late, which is
what the cse canonicalisation heuristic reads.

**Minimal shape:**

```cpp
void *tmp;                  // one, function scope
tmp = load1(); v1 = tmp;    // diamond 1
tmp = load2(); v2 = tmp;    // diamond 2
tmp = load3(); v3 = tmp;    // diamond 3
```

If all diamonds are identical and you do *not* need the last one to coalesce
into the return register, this alone fixes the branch shape.

### 2.2 Separate `container3` + `return v3` to coalesce the last diamond into `r3`

Retail's first two diamonds use `r9` for the container and the loaded value,
but the third uses `r3` (the return register). If all three diamonds share one
`container` variable, the register web ties all three to the same pseudo and
the third stays in `r9`.

**Lever.** Declare one extra container for the third diamond and return the
third loaded value:

```cpp
container3 = *(void **)((char *)self + 0x20C);
if (container3 != 0) {
    tmp = *(void **)((char *)container3 + 8);
    v3 = tmp;
} else {
    v3 = 0;
}
*(float *)((char *)v3 + 0x10) = first;
return v3;
```

`container3`, `tmp`, and `v3` then coalesce into `r3`; `v3` is already in `r3`
at the join label (`.L_80197010`), so the return needs no extra instruction.
The first two diamonds keep their original `container` pseudo and stay in
`r9`.

**Rule of thumb:** when the last use of a duplicated load chain is also the
return value, give that chain its own container and return the value. Do not
return a differently-named temporary or store to the container, or the
coalescing breaks.

### 2.3 Pass the second argument to the helper to flip the prologue `mr` order

Retail prologue:

```asm
mr r30, r4     ; enabled
mr r31, r3     ; self
```

`assign_parms` emits the copies in declaration order (`self` then `enabled`),
so the swap is done by **`sched1`**, not by the front end. The scheduler ranks
the copies by their same-block dependent chain.

**Lever.** Call the helper with both parameters, even if the callee's second
parameter is only a flag:

```cpp
void fn_800C2D8C(void *self, int flag);
...
fn_800C2D8C(self, enabled);
if (enabled != 0) { ... }
```

The contrast that explains the 1,212 retail functions with
`mr r30,r4 / mr r31,r3`:

- `fn(self)` only: `r4` is merely clobbered by the call, while `r3` is an
  *active argument dependency*. The `(set r3, self_pseudo)` copy feeds the
  call, so `mr r31,r3` wins the schedule.
- `fn(self, enabled)`: `cse1` folds both `(set r3, self_pseudo)` and
  `(set r4, enabled_pseudo)` to the incoming hard registers. Neither `mr` now
  depends on the call. `enabled` still feeds the same-block `cmpwi r30, 0`, so
  `mr r30,r4` has the longer dependent chain and is scheduled first.

The call itself then needs no argument setup, which is why retail has a bare
`bl` with `r3`/`r4` untouched.

**Minimal reproductions:**

```cpp
void c1(char *self, int e) { h(self); if (e == 0) return; ... }      // mr r31,r3 first
void c2(char *self, int e) { h0();   if (e == 0) return; ... }      // mr r30,r4 first
void c4(char *self, int e) { h((char*)e); if (e == 0) return; ... } // mr r30,r4 first
```

**When to suspect it:** any prologue where the second parameter's copy comes
first. Check whether the helper is called with the second parameter; if not,
pass it.

---

### 2.4 Preserve a pointer `mr` with the `make_regs_eqv` / invalidation sandwich

`fn_80196B10` closed the previously unresolved one-pointer-`mr` class. Retail
emits the sequence

```asm
li    r11, 0
subfic r10, r3, 0
adde  r0, r10, r3
mr    r9, r3
lwz   r11, 4(r9)
...
lwz   r0, 4(r3)
```

The matching C++ shape is:

```cpp
int c = fn_801782D8(self);
Sub* s2 = (Sub*)c;       // post-call birth, before the branch
if (c != 0) {
    ret = 1;
} else {
    Sub* s = *(Sub**)((char*)self + 0x144);
    int b = (s == 0);
    s2 = s;              // first guarded load uses the copied pseudo
    if (!b) v = s2->val;
    ...
    s2 = (Sub*)v2;       // invalidate before the later load
    if (!b) v2 = s->val;
    s2 = (Sub*)v;        // late touch extends the pseudo's last UID
}
```

The initial `s2` definition is dead in the nonzero branch, so `flow` removes
it without emitting code. Its position still gives `make_regs_eqv` the
pre-basic-block first UID while keeping the pseudo post-call and therefore
volatile. The late touch makes `REGNO_LAST_UID(s2)` later than the source
pointer's last UID, allowing `insert_regs` to choose `s2` as the canonical
representative and retain the copy. Reassigning `s2` before the second load
calls `delete_reg_equiv(s2)`, so the later load returns to `s` instead of
continuing through the copied register. `local-alloc` sees overlapping live
ranges and cannot coalesce the two pseudos, preserving `mr r9,r3`.

This is a real-liveness compiler lever, not an artificial volatile or inline
assembly workaround. `fn_80196B10` verifies `OK 31/31`, emits zero assembly
instructions, and the linked retail DOL hash remains valid. Direct transfers
of this shape to `fn_801AD038`, `fn_801AD12C`, `fn_8019A1C0`, and `fn_80193624`
did not match; those units require different pointer lifetimes or surrounding
register webs.

---

### 2.5 Preserve the initializer's pointer return

When retail copies the destination from `r3` into `r9`, then leaves `r3`
unchanged through the epilogue, check whether a `void` reconstruction lost
the return value. A self-returning initializer keeps the incoming pointer
live for the return while using a separate register for field stores:

```cpp
void* initialize(void* self) {
    float* p = static_cast<float*>(self);
    p[0] = first_constant;
    p[1] = second_constant;
    return self;
}
```

This fixes the missing `mr r9,r3` and the dependent register matrix on four
initializers. For `fn_80199f04`, changing only the return type and adding
`return p;` changes 180 bytes to the exact retail 184 bytes (46/46).
For `fn_80199674` and `fn_80199780`, changing only `void` to `char*` and
adding `return self;` removes the final extra instruction and 16 bytes of
frame (67/67 and 62/62).
For related initializers, use natural field assignment order before trying
to reproduce the final assembly's store order manually. See the
[controlled experiments and promotion checks](../sessions/2026-11-19-register-initializer-return-matches.md).

Also inspect the callees' real return registers and incoming argument reads.
Correcting a false `void` declaration can remove a register-copy mismatch,
but it does not justify retaining a known missing argument. The
`fn_801981dc` diagnostic in that note shows why both halves of the call
signature must be checked before promotion.

---

### 2.6 Use a shared exit when a correct argument setup is redundant

Before changing pointer lifetimes, check both the callee's incoming argument
reads and its return register. For `fn_801981dc`, the getter needs `self`
and the following setter returns a zero/one integer. Correct declarations
with two early returns still produce 148 bytes against retail's 144 bytes.

Wrap the work in a positive guard and keep one final return:

```cpp
if (enabled != 0 && state <= 1) {
    // Update fields and call the helpers with their real arguments.
}
return 0;
```

In this case the final jump pass removes the redundant `mr r3,r31` before
the getter while retaining the retail `r31` field bases. Stock `.sched2`
and `.jump2` dumps establish the pass boundary. The GCC `jump_optimize`
register-move path uses `find_equiv_reg`; avoid attributing this result to
CSE1 based only on the final assembly. Positive nested guards, a common
exit label, and a single-pass `do` scope also matched in the controlled
experiments. See [the source, dumps and gate results](../units/fn_801981DC/2026-11-19-matching.md).

---

### 2.7 Word-copy temporary and a late base pointer

Two small source choices reproduce MWCC's block-copy codegen for a struct
assigned from a local temporary (`fn_80198f9c`):

* Declare the temporary with `int` fields when retail copies the payload with
  `lwz`/`stw`. Float fields select `lfs`/`stfs` even though the block is the
  same bytes.
* When retail re-materialises a base pointer for the next statement
  (`addi r11,r31,264; lfs f0,4(r11)`), introduce the typed pointer at that
  statement. Declaring it at function scope lets the register allocator keep
  it in a callee-saved register across the preceding call; declaring it only
  where it is used produces the retail rematerialisation.

The `+= f` that follows the copy is the signal: if the compiled code folds the
displacement (`268(r31)`) while retail forms `264` + `4`, this lever applies.
See [fn_80198f9c](../units/fn_80198F9C/2026-11-19-int-copy-volatile-pad.md).

### 2.8 Forward an unused argument to add a vanishing sched1 insn

In a function with one basic block, global-alloc has nothing to do
(`;; 0 regs to allocate` in `x.i.greg`). `local-alloc.c` assigns every
register. It ranks quantities by
`floor_log2(refs) * refs * size / (death - birth) * 10000` (int; ties go to
the lower qty number). Birth and death are `2 * insn_number`, counted over
non-note insns in the **post-sched1** order. Each quantity then takes the
first free register in `REG_ALLOC_ORDER` (f0, f13..f1, f31..f14), first over
a range widened by one insn on each side. Copies tie the two pseudos into one
quantity (`combine_regs`).

So when retail and ours differ only by swapped FPR pairs, the pairs are
usually near-ties. One extra insn inside one quantity's range can flip several
pairs at once. `fn_8018afb4` had three such pairs (2545 vs 2564, 2978 vs
2941, 2500 vs 2500). Inserting one insn anywhere in sched1 positions 24–28
gave the exact retail map.

The insn has to disappear after allocation, so it must be a copy whose two
sides get the same hard register. In sched1, low-priority integer copies (call
argument moves, parameter copies) fill free integer-unit slots in order. One
more such copy lands in the next free slot. Passing the caller's unused fourth
parameter on to the callee does this: `e` already lives in r6, so
`p = r6` and `r6 = p` both become no-ops, and final code is unchanged.

Workflow:

1. Dump with `analysis-notes/runs/sessions-work/fn_8018afb4-2026-12-17/cc1plus-dump.sh <src> <dir> [-mps-float] -dl -dg` and run
   `analysis-notes/runs/sessions-work/fn_8018afb4-2026-12-17/sim.py <dir>`. Every row
   should read `sim == act` for the registers in question. If not, the model
   is missing a tie or suggestion.
2. Run `whatif.py` (edit its `SW` retail map) to list single insertions or moves
   that reproduce retail.
3. Read the sched1 trace (`-dS`; add `-dR -fsched-verbose-5` for the priority
   tables, and note ProDG spells it with a dash, not `=`) to see which slot an extra
   copy would take, and pick a source construct that adds exactly that copy.

CSE removes ordinary local copies (`void* t = b;`) and inline-wrapper
parameters before sched1, so they do not work. Only copies to or from hard
registers survive.


### 2.9 A load that reload deletes still counts before reload

When §2.8's simulator needs one more insn and no hard-register copy fits, use a
load. After `offset[0] = zero` stores f13, reading the same word back as
`x = w[-2]` (with `const float* w = &offset[2];` used only there) stays a real
load through CSE and sched1. Combine folds the single-use address into the
stack offset, and CSE does not forward the stored value through a
pointer-plus-offset address. local-alloc gives `x` the register that already
holds the word (f13), and reload deletes the load as a no-op. The insn sits
in sched1 slot 18 and shifts the quantity ranges. That is enough to turn
`fn_8018f2d0` 159/165 into 163/165 with every register matching.

Variants that fail: `p->X` at offset 0 shares the stored address rtx, so CSE
forwards it. Using one pointer twice (`q[-1]` and `q[1]`) stops combine from
folding it, which leaves a live `addi`.

### 2.10 Reuse a multiply input for a product that folds away

In [fn_8018f2d0](../units/fn_8018f2d0/index.md), the M[1][2] load had
priority 12 and the Y multiply had priority 10. Ending the single-pass
loop just after the Y load put the scheduler barrier on the multiply.
That left a second problem. Combine tried to fold the Y multiply first.

Writing `float c = m*y; m = a*x; float sum = m+c;` solves both problems
when placed after that boundary. Folding the first multiply would read
the new value of `m`, so combine folds the second multiply instead.
The second assignment disappears before allocation. Reusing `m` for
a load that survives combine would tie both loads to the same register.

### 2.11 Copy an empty allocator in a member initializer

In [actor_list_init](../units/actor_list_init/index.md), the list constructor
takes `const A &alloc` and initializes `root(alloc)`. The nested constructor
takes `A alloc` by value and initializes `allocator_4(alloc)`. Together they
produce the one-byte copy from offset 4 to the stack. Check the symbol
count as well as the instructions. Explicit instantiation of the entire
class also emitted a 36-byte out-of-line copy of the nested constructor.

### 2.12 Argument registers after an inlined constructor

In [player_interact_switch](../units/player_interact_switch/index.md),
the direct conversion call computed both stack addresses in temporaries.
GCSE reused the earlier values and introduced preferences for r3 and r4.
The inline matrix-to-quaternion constructor emitted the two adds directly
into the argument registers. That single change restored the registers
in the matrix inversion loops and both copies. An inline `Identity()`
with separate X, Y, Z and W stores restored the remaining schedule.

---

## 3. Other recurring levers

### 3.1 Frame padding

An unused local array forces a larger frame without emitting code:

```cpp
float stack_pad[4];   // 16 B, used by fn_80196f8c, fn_801a7a48 and fn_80172058
(void)stack_pad;
```

Match the retail frame exactly; removing the pad usually shrinks the frame and
changes the `addi r1, r1, -N` / epilogue offsets. Verify the saved-register
set (`stfd`/`stmw`) stays the same.

If the pad has no observable effect (no frame growth), the compiler dropped an
unused non-volatile array. Mark it `volatile`; a `volatile float pad[2];` is
retained and reserves the 8 bytes without emitting instructions, as used by
`fn_80198f9c`. Declaration order decides the slot: the pad must come **after**
the live temporary, otherwise it takes the lower stack slot and shifts every
address (see [the fn_80198f9c evidence](../units/fn_80198F9C/2026-11-19-int-copy-volatile-pad.md)).

### 3.2 Negated comparisons

`if (!(a >= b))` can materialise the predicate (`cror`/`bso`, sometimes
`mfcr`/`clrlwi`/`cmpwi`). Write the positive form `if (a < b)` when retail
branches directly. This is a different class from retail functions that
*intentionally* materialise a bool (see `fn_8019ba54` in the triage note).

### 3.3 `.rodata` ownership

A local bias constant vs a named label is an object/section problem, not a
codegen problem. Add the address range to the unit split and use
`verify_unit.py --allow-section-symbols`. Reconfigure after the split edit so
the auto-rodata blobs shrink around the owned range; then require the DOL SHA
gate to prove the retail layout. Verified on `fn_801a5484` (shared
`0x4330000080000000` bias at `lbl_8027FD18`). See
[`compiler-blockers-2026-11-11.md`](../sessions/2026-11-11-compiler-blockers.md) §1 and
[`fn_801a5484-match-2026-11-14.md`](../units/fn_801A5484/2026-11-14-match.md).

### 3.4 Address-taken local forces stack re-reads

When retail stores a field and then reloads the same field for the next
expression (`stfs f31,12(r1)` followed by `lfs f0,4(r9)`), the reconstruction
is usually forwarding the stored value. Take the address of the aggregate at
the use site:

```cpp
v.y = c;
float* pv = &v.x;
float len = sqrt(pv[0]*pv[0] + pv[1]*pv[1] + pv[2]*pv[2]);
```

Taking the address makes the following reads go through memory, so the stored
`v.y` is re-read and the rest of the contraction (load order, `y*y` first)
falls into place. This matched `fn_80194424` at 50/50. See
[the evidence](../units/fn_80194424/2026-11-19-address-taken-reload.md).

### 3.5 Share a return block with `goto`

When two branches return the same constant and retail keeps one copy of the
`li r3,N` block at the end, write both paths as `goto retN;` with a single
`retN: return N;` label. Plain `return N;` statements let GCC duplicate the
constant and if-convert the last diamond:

```
compiled:  li r3,36; fcmpu; bgt end; li r3,1
retail:    fcmpu; ble ret1; li r3,36; b end
```

Routing the first test and the final fallthrough to the same label restores
the shared block (`fn_801970a8`). The state gate must also stay separate:
`if (state == 2) { ... } return 5;` yields `bne ret5`, while an early
`if (state != 2) return 5;` is inlined and inverted to `beq skip`.
See [the evidence](../units/fn_801970A8/2026-11-19-shared-return-block.md).

---

## 4. Pass order and where each lever acts

This build's `rest_of_compilation` order (GCC 2.95.3, `toplev.c`):

```
jump1 -> cse1 -> jump -> gcse -> loop -> jump -> cse2 -> jump
      -> thread_jumps -> flow (find_basic_blocks + life_analysis)
      -> combine -> regmove -> sched1
      -> recompute_reg_usage + regclass -> local_alloc -> global_alloc
      -> reload -> reload_cse_regs -> flow2 -> prologue threading
      -> sched2 -> jump2
```

Consequences used above:

- `cse1` is the pass that renames the load destination and deletes the
  `tmp = load; v = tmp` copy. It runs *before* the jump passes that would
  otherwise hoist the `li 0`.
- `combine` is the first pass *after* the last pre-reload jump pass; it is what
  legally merges the two-instruction diamond arms.
- The post-reload `jump2` still runs the `if (...) x = a; else x = b;` hoist
  (`jump.c:507-620`, which is not gated on `!reload_completed` when
  `!SMALL_REGISTER_CLASSES` and `dest != base`), so a diamond kept intact until
  `combine` gets hoisted *after* `sched2` right between `cmpwi` and `beq`
  (`correctworldandheartcounters`). When `dest == base` (`lwz r9, 8(r9)` in
  `fn_80196f8c`), `reg_referenced_between_p` blocks `jump2` and the diamond
  stays branchy.
- `flow` computes `REG_LIVE_LENGTH`; `recompute_reg_usage` (before
  `local_alloc`) recomputes only `REG_N_SETS`/`REG_N_REFS`. Global allocation
  therefore sees **post-sched1 refs** but **pre-combine live lengths**. This
  split matters for FPR allocation puzzles (see the `fn_801a7a48` rescue).

Key source locations in `GC source code/NGC_GNU_SRC/NGC/gcc/`:

| Pass | File / line | What it does |
| --- | --- | --- |
| cse canonicalisation | `cse.c:985-1020` (`insert_regs`) | chooses the canonical pseudo for a qty; a pseudo live beyond the block is preferred |
| cse dead-copy fold | `cse.c:~7960` | rewrites `(set v tmp)` into the preceding load when `qty_first_reg[qty(tmp)] == v` |
| jump hoist guard | `jump.c:~465-560` | refuses the branchless conversion unless the then-arm is a single movable insn |
| global alloc order | `global.c:426-465`, `627`, `959` | allocno numbering, priority, `find_reg` |
| local alloc priority | `local-alloc.c:1568` | same priority formula for block-local pseudos |
| FPR order | `config/rs6000/rs6000.h:932` | `REG_ALLOC_ORDER`: `f31, f30, ...` for call-crossing float pseudos |
| flow / reg usage | `flow.c:4961` (`recompute_reg_usage`) | recomputes only `REG_N_SETS`/`REG_N_REFS` after sched1 |
| pass order | `toplev.c:4304-4460` | the sequence quoted above |

---

## 5. Diagnostic workflow

### 5.1 Fast triage & shape-probing tools

Before probing variations, check prior art to avoid re-testing ruled-out frame/pad/vector shapes:
```bash
grep -l <unit> analysis-notes/candidates/next-five-2026-11-19/*.json
```

Fast triage loop:
```bash
# 1. Fast unified diff of retail vs local build (relocations listed on separate lines)
python3 tools/diff/objdiff_uni.py <unit>

# 2. Relocation-normalized side-by-side diff (pinpoints single-instruction residual mismatches)
python3 tools/diff/objdiff_side.py build/GJXP51/obj/game/<unit>.o <candidate>.o

# 3. Parallel candidate shape prober (writes to $TMPDIR/vexx-cands/, not the repo)
python3 tools/search/probe_shapes.py <unit> <candidate.cpp>
# Or batch probe via Python script importing tools.probe_shapes:
# from tools.probe_shapes import run; run([(unit, name, src), ...], workers=4)

# 4. RTL / allocator dumps: take the compile line from ninja, then add the dump flags
ninja -t commands build/GJXP51/src/game/<unit>.o | tail -1
# append -dg -dl -df -dS -dc -dr to the cc1 step and write dumps to a temp dir
```

Read the dumps like this:

- `x.i.greg`: `;; N regs to allocate:` is the **global allocation order**;
  `Register dispositions` shows the final hard register per pseudo; conflict
  lines show which pseudos cannot share.
- `x.i.lreg`: `Register N used R times across L insns` gives the exact
  `REG_N_REFS` / `REG_LIVE_LENGTH` inputs to global allocation; the RTL below
  shows birth/death insns and `REG_DEAD` notes.
- `x.i.flow`: the pre-combine RTL, useful when a `REG_LIVE_LENGTH` change is
  suspected.
- `x.i.sched`: pre/post sched1 order, useful for prologue and store-order
  swaps.
- `x.i.combine`: what combine merged; useful for diamond and copy questions.

Promotion gates for a matched unit:

```bash
python3 tools/verify_unit.py game/<unit> --all
ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1
python3 tools/asmcheck.py game/<unit>
ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py
```

---

## 6. Evidence and reference index

Detailed, dated records (open these after the table points you at a class):

- [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) —
  shared-`tmp` diamonds, `container3`/`return v3` coalescing, two-arg-call
  prologue swap, frame padding. **The three levers in §2 above.**
- [`fn_801a7a48-rescue-2026-11-13.md`](../units/fn_801A7A48/2026-11-13-rescue.md) —
  open `f30`/`f31` global-allocation puzzle; full priority math, RTL
  birth/death, and ranked experiments. Rescue brief format.
- [`near-match-triage-2026-11-12.md`](../sessions/2026-11-12-near-match-triage.md) —
  bool-idiom/`cror` class, store-scheduling tie, permuter C-mode recipe.
- [`compiler-blockers-2026-11-11.md`](../sessions/2026-11-11-compiler-blockers.md) —
  `.rodata` ownership fix, closed extra-`mr` class, named-constant class.
- [`blocked-registry.md`](../sessions/blocked-registry.md) — live list of blocked units
  with current matched/total counts and one-line blockers.
- [`../../docs/sn_gcc_matching_guide.md`](../../docs/sn_gcc_matching_guide.md) —
  historical matching guide (research only; asm/pin examples are not for new
  source).
- `/home/lester/Documents/Findings.md` — Argon's compiler-behaviour notes
  (cse dest-rename, jump hoist, scheduling priority, pass order).
- `GC source code/NGC_GNU_SRC/NGC/gcc/` — the GCC 2.95.3 source used for all
  line references above.

For a unit-by-unit rescue brief, follow the shape of
`fn_801a7a48-rescue-2026-11-13.md`: current candidate, full diff, retail asm,
mechanism with exact numbers, ranked experiments, tooling, and promotion
checklist.

---

## 7. Contributing a new lever

When you match a unit:

1. Add a row to the symptom table in §1.
2. Add a short subsection to §2 or §3 with the **minimal source shape** and
   the pass/mechanism.
3. Write a dated evidence note next to this file
   (`analysis-notes/evidence/<unit>-match-YYYY-MM-DD.md`) with the full
   before/after, dumps, and verification commands.
4. Update `blocked-registry.md` (remove the unit or annotate it as matched) and
   `blocked-registry.json`.
5. If the lever unblocks a *class*, mention the class in the row so the next
   agent can grep for it.

Keep this file about **mechanisms**, not unit status. Status belongs in the
registry; evidence belongs in the dated notes.

### fn_801ae42c: three zero stores

With the pointer to self+0x2e8 declared before all stores, writing p490[2], p490[1], p490[0] produces retail stores +4, +8, +0. Verified 61/61 with no asm or register pins; the exact scheduling mechanism was not traced in RTL. See [evidence](../units/fn_801AE42C/2026-11-16-match.md).

### Missing outgoing argument: fn_80196814 (2026-11-16)

Inspect callee reads before treating an argument-register discrepancy as an allocator tie. fn_802519C4 reads incoming r4 as an element pointer and returns it in r3. Correcting its declaration to void* (void*, void*) and passing vector->begin changes 42/46 to 46/46. See argon-followup-results-2026-11-16.md for source diffs and assembly.

### Pointer-bound stack struct alias preservation: fn_80196dec (2026-11-20)

When a 3-word struct copy to a stack local is immediately updated in place and passed to a call, declaring `vector3 delta;` as a direct variable allows GCC's early tree/RTL optimization to address all fields as direct frame offsets (`8(r1)`, `12(r1)`, `16(r1)`). Because frame offsets are provably non-overlapping, Haifa hoists all component loads ahead of stores, and CSE maintains `f0` in a register across the block without reloading `delta.x` from the stack (`lfs f1, 8(r1)`).

Binding `delta` to a pointer local `vector3* d = &delta; *d = *(vector3*)(other + 0x48);` and modifying fields via `d->...` forces writes through register `r9`. GCC's alias analysis (`canon_true_dependence`) cannot prove that writes through `r9` do not alias `8(r1)`, flushing `delta.x` from CSE's equivalence table and preventing Haifa from hoisting loads across the pointer stores. This restores the exact retail 35/35 instruction sequence. See [evidence](../units/fn_80196DEC/2026-11-20-match.md).

## 2026-11-29: shared frames, alias scheduling, and pointer-copy lifetime

The three verified mechanisms above were tested under stock ProDG. A shared frame prevents return-by-value and copied vectors from reusing storage; placement construction preserves the intended temporary lowering, while an XZY subtraction helper restores FPR allocation. Named constants resolve relocation ownership, and a mutable zero declaration preserves observed store/load dependencies in fn_8016cd20. For three guarded reads in fn_80176224, retain the copied pointer through two reads and invalidate only before the third; use the original pointer for that read. A separate mode local after the virtual call restores the retail r3 allocation. These are observed source sensitivities, not guaranteed compiler-wide rules; see the complete evidence note for source and assembly.

## Guarded physics mass and shared float temporary

For fn_801b5050, retain `tmp = load; mass = tmp` in the guarded arm and redefine tmp later for the SetMass constant. The shared temporary preserves the branch through the jump passes; combine removes the copy afterward. A volatile scalar local accounts for the extra eight frame bytes. See [fn_801b5050-promotion-2026-12-07.md](../units/fn_801B5050/2026-12-07-promotion.md).

## Pending-turn temporary lifetime

In fn_80171858, reusing absDelta for delta minus maxTurn restores f0/f13 allocation. Declaring the output temporary after the inline call permits disjoint rotation/output lifetimes to reuse a stack slot; helper-local volatile padding preserves the retail frame. See [fn_80171858-promotion-2026-12-07.md](../units/fn_80171858/2026-12-07-promotion.md).

## String replacement frame setup

For fn_80014AE8, read the backing string length before storing the removal argument into the shared frame. Keep the address-taken shrink field separate from the local shrink count used by its guard. This preserves the retail prologue and neg-dot guard. Allocation helpers also need a shared request local before callback selection to avoid duplicated argument setup. See [x-string-assign-promotion-2026-12-09.md](../sessions/2026-12-09-x-string-assign-promotion.md).

## DVD state initializer scalar address

For fn_8000ADB0, preserve a pointer to the initialized zero temporary and use it for the +80 store; source order places +52=1 last. The address-taking survives long enough to affect allocation but leaves no stack instructions. Validate the whole initializer because direct scalar substitution changes both allocation and scheduling. See [platform-dvd-memory-bridge-promotion-2026-12-09.md](../sessions/2026-12-09-platform-dvd-memory-bridge-promotion.md).

## Engine state property and switch recovery

Use reference-returning inline property getters for the retail index/base allocation, pre-shift masks for packed color extraction, and direct short circuits for color equality. A no-op case16 preserves the switch tree; const fog-mode table reads restore argument scheduling. See [engine-states-promotion-2026-12-09.md](../sessions/2026-12-09-engine-states-promotion.md).

## Horizontal-look configured flags and constant lifetime

Probe the same per-unit extra flags as configure.py. For horizontal look, -mps-float supplies the retail frame; padding for a generic probe is incorrect. An internal Y literal and the X one-store position restore register and store scheduling. See [view-horizontal-look-promotion-2026-12-09.md](../sessions/2026-12-09-view-horizontal-look-promotion.md).

## Particle formula register allocation

A single-pass loop around the final sum increases the allocation priority of its
operands without weighting the threshold comparison. Keep the conditional return
outside the loop. ProDG emits no loop instructions for this form.

## Mixed qualifiers on external float pools

In [fn_8016673C](../units/fn_8016673C/2026-12-12-notes.md), leaving the first two external floats unqualified and the last two const lets ProDG order the initial reads against stores while hoisting the later loads. No pool ownership change was needed.

## Argument order across register classes

For StartTimer, placing the second float after the actor pointer retains the same argument registers but moves the f2 setup after the r5 setup. Verify both the call and the linked image when inferring a mixed signature.

## Signed step and positive limit

In fn_8016bfb4 the caller computes the step. Copying the parameter inside the inline helper preserves the retail f29 and f30 values across the angle call. The [promotion note](../units/fn_8016BFB4/2026-12-13-notes.md) also covers the readiness flag schedule.

## Virtual calls with two shared entry points

In fn_8017a3e4, a shared success return restored the instruction count but left three branch relocations wrong. Separate labels for dispatch and success made the intended targets explicit. See the [verification note](../units/fn_8017A3E4/2026-12-13-notes.md).

### Keep padding above the reference arguments

A separate pad can be allocated before address-taken scalars. One five-float array fixes the relative order of three argument slots and two padding words. In `fn_801b0d64`, writing the elements directly in the caller also avoids keeping a scratch pointer live across calls.

### Weight a float parameter used outside a loop

ProDG counts references inside loops more heavily. In `fn_8019d5dc`, wrapping the conditional time update in three nested single-pass loops moved dt from f29 through f30 to f31 without adding instructions. The depth depends on the competing values and their live ranges.

## Unsigned switch ordering, December 14, 2026

In `fn_80188da8`, unsigned ordering produces the retail `cmpw` equality tests followed by `cmplw` for the range splits. Grouping 0x80000 with the earlier cases loses a call site. Placing it last with its own identical call preserves all four sites and their branch destinations.

### External float qualifiers and load scheduling

In `fn_8016c970`, declaring `lbl_802A7A3C` as `extern float` placed `lfs f1,0(r11)` before `addi r9,r10,28`. Adding `const` reversed just that pair. Check the symbol declaration when a load moves past independent address arithmetic. Keep the access read-only.

### Ordering two independent comparison loads

In [fn_801b9e0c](../sessions/2026-12-16-xz-normalization.md), reading the timer and then zero through volatile-qualified lvalues kept their loads in source order. The comparison and optional call stayed unchanged. Check both offsets and relocations before using this pattern.

## Random bound load after vector scaling

In [fn_801b6630](../sessions/2026-12-16-vector-scale.md), declaring the upper bound pointer before the branch affected floating-point register allocation even when the call used the symbol directly. Dereferencing the pointer at the call moved the load ahead of the X store. Compare the scale registers and the timing of both argument loads separately.

## Moving the output pointer before a scale test

In [player_spin_cutoff](../sessions/2026-12-16-timers-collision.md), reassign the vector pointer after the length call, copy it into the outgoing pointer, and repeat that copy in the zero-length arm. This moved `mr r4,r30` before the comparison and left the component stores in retail order. A literal zero retained the separate fallback branch.

## Returning the initialized object

For [fn_80179684](../sessions/2026-12-16-vector-and-iterator.md), the callee at 0x80216924 returns the probe in r3. Even though the caller discards that value, declaring a pointer return moved the r3 argument copy after the r5 immediate and closed the final two differences. Verify the callee before applying this.

### Separate list pointers in indexed loops

When retail uses two saved registers for one list, call an inline byte-offset accessor on the list expression inside the loop and repeat the expression in the trailing size test. In both [actor list examples](../sessions/2026-12-16-actor-list-loops.md), `offset = ++i * 4` placed the pointer copy before the offset initialization. Sharing one local across both uses also works when retail uses only one saved base.

### Preserve repeated loads in separate branches

In [player_health_heal](../sessions/2026-12-16-player-mode-and-cliff.md) the second jump optimization pass merged the two loads from offset 2548. Giving each branch its own store and jump to the common exit lets GCC share the store while keeping the two loads in their original paths.

### Keep the square-root return in f1 during clamping

In [fn_801adac0](../sessions/2026-12-16-player-recovery-and-distance.md), an initial assignment of the lower bound to the distance variable kept the call result in f1 and assigned the lower bound to f3. GCC eliminated the initial load. Initializing with zero did not produce the same allocation.

### Swap two floating-point registers without changing the timer schedule

In [fn_8018a40c](../units/fn_8018A40C/2026-12-17-match.md) the angle was dead before the scale calculation. Sharing their temporary and weighting the earlier negation kept the scale in f11 without adding a scheduling boundary in the timer block.

## Stack vector copy and normalization

When the source pointer stays live during a constant load, try putting the copy and normalization in the same inline helper. Pass the destination by pointer and keep the caller’s local vector for the subsequent angle calculation. In [cliff swing](../sessions/2026-12-17-player-cliff-swing.md), this let ProDG reuse r11 and save the destination in r30 early enough.

## Repeated mode tests

For a series of guarded loads sharing cr7, start with an inline reader that computes an integer null flag and returns a zero-initialized result. Call it for each comparison. When only the middle tests use a pointer copy, the next use of that temporary can change both the copy and the registers assigned later. See [three verified examples](../sessions/2026-12-17-guarded-mode-reads.md).

## Conditional float result

When f1 is loaded before a conditional and a later call has no float argument setup, inspect the callee. In fn_80175a7c the callee overwrites f1. Capturing its result on the early path and sharing the final return with the default path moved the initial load after the last argument save. A direct return in that arm left two instructions reversed.

## Index increment and shift swap registers

The 32-byte records start at byte 228. With all 21 float constants in retail order, six instructions differed around the first random draw. Scale the original index before incrementing the count, add the base offset after the count store and form the pointer after the draw.

## Cosine interpolation loses position copies

The two coordinates feed a virtual call before the animation adjusts the draw position. The seven floats occupy 0x80275484 through 0x8027549F. The next 40 bytes contain an unrelated string. The split landed in concurrent commit 00886e8 and the promotion corrected the symbol boundary. Copy both coordinates after the setup calls and initialize alpha before the test. Reuse alpha for both default scales.

## Cosine interpolation swaps two literal bases

The upper and lower bars use separate calls through a virtual table. Reload the table for each call. The first eight constants occupy 0x80275580 through 0x8027559F. Pass both heights directly to the interpolation helper. Naming the first height before the call reversed the bases for zero and 0.21f.

## Curve copy uses a scalar loop

The material update interpolates between two of 24 samples. Retail copies 96 bytes to the stack in 24-byte groups. Assign a structure containing all samples, then index its array directly and keep the wrapped index expression inside the second access.

## Launch calculation loses its saved vertical component

The first solver takes three float arguments including 9.0f. Its vertical component survives the second solver only when the first succeeds. Save the Y word before the second call, then restore it conditionally. Negate gravity in its own assignment before multiplying.

## Float multiplication lacks a move into f1

The sample index uses a float product and a double-precision split into integer and fractional parts. Pass the scaled float to a double parameter. Declare the four vectors before the double output storage and add the table offset after scaling the index.

## Repeated sphere radii keep the wrong registers live

The first three radii are distinct mutable data symbols. The rotated copies reuse those radii and one temporary vector. Use the actual radius symbols for each virtual call and reuse one temporary when rotating the centers.

## Backward step uses a stale movement value

The earlier motion value is passed to fn_80169CA0. The displacement instead uses the comparison threshold 0.01f, after the target velocity transfer. Use the forward call output directly for the dot product and initialize the backward vector by value. This removes the extra vector copies.

## Collision query loses the saved hit address

Both failed actor checks lead to the same fallback. Only the valid path needs the vectors and collision record. Scope the temporaries inside the successful branch and take both destination and hit addresses before the first position read.

### Explicit small-data declarations under `-G0`

For an external object whose retail relocation is `R_PPC_EMB_SDA21`, declaring the object with its observed section can cause the stock ProDG compiler to emit the same small-data relocation even with the project's `-G0` flag. For example, `extern int label __attribute__((section(".sbss")));` reproduced the loads and stores in `fn_8003151C` and `fn_8003152C`. Use `.sdata` for symbols observed in that section. The section must be confirmed from the retail symbol map, and each use still requires relocation-aware verification. This lever does not resolve differences caused by the original compiler's instruction scheduling.

### Inlining accessors before repeated container operations

When retail computes a container member address independently around calls, an inline accessor returning the member's address can preserve that source shape through the ProDG optimization pipeline. In `fn_80042BDC`, repeated `self->levels()` calls matched 55/55, while holding the same address in a local pointer generated a 216-byte candidate for a 220-byte target. Confirm each function independently, because inline accessors can also leave commutative indexed loads with different register encodings.

### Indexed loads with reversed address registers

For an indexed pointer load where the two address operands are reversed relative to retail, keep the intermediate pointer explicit in an inline accessor. In `RecoveryLevelArray::at`, `char** p = begin + i; return *p;` produced the retail operand order, while `return begin[i];` did not. This recovered four level-iteration routines, including `fn_80043418` and `fn_800434BC`, and also applied to the lookup in `fn_80044120`. Check the code that calls the accessor after changing it, since the compiler may inline it into multiple functions.

### Loop motion threshold

In `platform_game_main_loop_suite`, `fn_800416C0` originally had 71 and 66 real instructions in its two ProDG loop passes. Both global address loads moved before the loop on the second pass. The cost test in `gcc/loop.c` (`move_movables`) compares the loop instruction count with the product of threshold, savings and lifetime. Moving a register reduces the threshold by three. Separate checks for states 0 and 11 and a named pointer to virtual method 7 brought the counts to 74 and 69. Only the material manager address moved, preserving the original saved registers. The ordinary build verified 78/78, including relocations. These counts are specific to this loop.

In [fn_8019CEC0](../units/fn_8019cec0/index.md), first check whether `.gcse` already placed the high address outside the loop. A separately initialized count and a top-tested loop kept it inside. The second loop pass still moved it at 71 instructions. Computing the owner slot separately brought that pass to 72. Both passes then reported `not desirable` for the one-use high address, leaving `lis r6` at the call. These counts depend on the specific loop.

### fdlibm word access

The local newlib reference uses separate union scopes in `GET_FLOAT_WORD` and `SET_FLOAT_WORD`, with the latter assigning back to the parameter before returning it. In `platform_game_main_loop_suite` this reproduced the sign-copy load order and the final floating-point move in both sign-copy and absolute value with their original float signatures. For double floor, `EXTRACT_WORDS` and `INSERT_WORDS` together with a mask based on the unsigned no-carry comparison reproduced the low-to-high carry sequence. Verify all callers after correcting a return type.

### `const` by-value aggregate parameter (`mem/s/u` / `RTX_UNCHANGING_P`)

In [fn_80179a58](../units/fn_80179a58/index.md) (144/148 → 148/148, promoted in `d954aec`), retail and ours emitted the exact same 148 instructions except for two same-cycle swaps in block 4: at `t=14` `lwz r0,0(r31)` beat `fsubs f12` (both `prio=15`, `fwd` 11 vs 3), and at `t=16` `lwz r11,8(r31)` beat `fmuls f11` (both `prio=14`, `fwd` 11 vs 5). Eight of the `lwz` loads' 11 forward dependences were memory anti-deps on stack stores (`371/376/381/398/399/408/417/426`), because GCC 2.95 runs without `-fstrict-aliasing` and treats `r31` (pointer parameter) as potentially aliasing `r1`/`r8` (stack). Changing the parameter to a `const` by-value 12-byte struct (`struct vec3i { int x, y, z; };`, same PPC EABI `r4` pointer ABI) and copying its fields directly (`*(int*)&proj.x = target_v.x; *(int*)&mp->y = target_v.y; *(int*)&mp->z = target_v.z;`) causes GCC to mark the three `lwz` loads `mem/s/u:SI` (`RTX_UNCHANGING_P`), whereas `emit_block_move` (`proj = *target`) and `*(const int*)&target_v.x` strip `/u`. Without the anti-deps, `lwz r0` keeps `prio=15` (via `stw r0,40(r1) -> stw r9/r11,4/8(r8)`) with `fwd=3` and loses the `INSN_LUID` tie to `fsubs f12`, while `lwz r11` keeps `prio=14` with `fwd=3` and loses `depend_count` to `fmuls f11` (`fwd=5`).

### Lowering GCSE hash-table size via local scalar caches (`InvertSRT` `tx/ty/tz`)

In [fn_8018d5ec](../units/fn_8018d5ec/2026-12-18-match.md) (1581/1581 link-resolved exact, 6324/6324 B, 60/60 B `.rodata`, 0 asm), every opcode, register, local offset, and `.rodata` float matched retail verbatim, yet all 14 `reload` spill slots (`688..740`) were permuted: ours produced `[328, 496, 512, 520, 536, 552, 3776, 3784, 3792, 232, 3800, 3808, 3816, 3824]` while retail had `[3816, 3824, 328, 496, 512, 520, 536, 552, 3776, 3784, 232, 3792, 3800, 3808]`. In `-dG` (`t.i.gcse`), `PRE/HOIST` assigned pseudo numbers `r2352..r2396` in `expr_hash_table` bucket order (`905` buckets from `sets_in_cse = 1804`, `SET hash table = 453`), and `reload` (`alter_reg`) assigned stack slots `688..740` in ascending pseudo-number order. In retail's slightly smaller table (`set=451, expr=903`), `3816` and `3824` wrap past the end to the front (ahead of `328`) and `3792` moves past `232`. Hoisting `float tx = Src.M[3][0], ty = Src.M[3][1], tz = Src.M[3][2];` before the three translation dot products in `matrix4::InvertSRT()` removes 6 redundant `(set ...)` RTL insns in `t.i.cse` (`1804 -> 1798`, `set=453 -> 451`, `expr=905 -> 903`) with zero change to the emitted instructions, matching all 14/14 spill slots.

## Cross-unit helper wrappers and callee-saved argument preservation, December 19, 2026

Several fog-suite wrappers call helpers that are stubs in other units and have
no valid C identifier (retail names with `::`, `,` or `<`). The reproducing
pattern: declare the helper as a unit-local C-linkage `extern` stub with the
exact retail signature under a safe identifier, call it with the raw self and
offset arguments, and rename the safe identifier to the literal retail symbol
via `tools/sym_fixups.json` (`safe_remove_particle_references` to
`CParticle::RemoveParticleReferences` for `fn_8012BAF8`, 15/15). The wrapper
body stays a plain call sequence; ProDG keeps the incoming arguments in
callee-saved `r29`/`r30` across the calls (`stmw r29,16(r1)` frame), so a
two-call wrapper (`fn_80126744` / `fn_80127768`: helper(self, arg) then
helper(self+0x10, arg)) matches retail without register pins. A wrapper that
only forwards an uninitialized stack slot and returns self (`fn_801272C8`, via
`fn_80248E4C`) reproduces retail's `mr` base copy through the self-return
lever.

## Offset-plus-base addressing and volatile field pointers, December 19, 2026

In the fog-suite batch 8 (30 funcs, 103 → 133/350), two scheduling levers
matched previously stuck near-misses. (1) *Offset-plus-base address*:
`fn_8012E2C8`/`fn_8012E310` copy four bytes from `self[0x14] + index*4`; the
natural `base + index*4` form emits `lbzx r10,r11,r9` (base = loaded value,
index = scaled), while retail has `lbzx r9,r11,r10`. Writing the load address
as integer arithmetic, `(char*)((int)index * 4 + (int)base)`, flips the
indexed-address expansion so the scaled offset is the base register and the
loaded value the index (18/18). (2) *Volatile field
pointer*: **withdrawn on 2026-12-22**. `fn_8013058C` and `fn_8012BD28` match with
plain stores once the callee is declared as returning a pointer. Related batch-8 levers:
a *single-exit null guard* for `Find*` searches, *per-branch volatile table
reloads* plus splitting a mask/shift into two statements to keep a shared
`slwi` tail (nibble functions), and a *precomputed `int* out`* to land a
global's address in `r8`.

### Stock ProDG leaf stack pointer (2026-12-18)

For the frameless OSGetStackPointer in platform_game_main_loop_suite
(fn_80032254), the zero-level frame builtin alone emits addi r3,r1,-8.
Returning (unsigned)__builtin_frame_address(0) + 8 yields the observed
mr r3,r1 and blr, verified 2/2. The local rs6000/sysv4.h defines the
32-bit non-AIX fixed area as two words. Verify the actual frame first.
This observation is specific to the leaf getter with no calls or locals.

## Inline accessor for a nested member (2026-12-21)

Symptom: the matrix multiply in `m_grip.Left() + m_grip.Right()` has the right instructions in the
wrong order, and the load of the second actor comes after the stores of the first result.
Lever: read the member through an inline accessor, `const T& Grip() const { return m_grip; }`, and
write `self->Grip().Left()`. Verified in `fn_8016e2c8` and `fn_80174920`. `fn_8017416c` needs the
direct `self->m_grip.Left()`, so try both.

## Argument evaluated after an inline call (2026-12-21)

Symptom: retail loads a constant or adds two floats after an `AddPhysics` call, ours does it before.
Lever: make the operation a method on the returned object, `Velocity().SetComponent(direction, a + b)`,
so the object is evaluated first (`player_cliff_drop`). When the value is a literal or a member, read
it inside the inline instead of passing it (`player_cliff_jump`).

## Address of a compare limit taken before a call (2026-12-21)

Symptom: `lis rN` for a float constant sits before a call, and its `lfs` after it.
Lever: `const float& limit = lbl_X;` with an `extern const float`, then compare the call result with
`limit`. A literal is addressed and loaded after the call. Verified in `player_uppercut`.

## Variadic list helpers (2026-12-21)

Symptom: `crclr 4*cr1+eq` before calls to `list::begin`, `end` or `erase`.
Lever: declare the helper with a trailing `...`. Verified in `fn_8017ed88` and `player_water_buoyancy`.

## Literal constants change float register allocation (2026-12-21)

A float read through `extern const float lbl_...` can take a different register
from the same value written as a literal. In `fn_8013156C` and `fn_801312A4`
the running sum and the first extent swap f11/f12 until the initial value is
`0.0f`. When only FPR names differ, try literals for the function's constants
before permuting declarations. Literals land in the unit's own `.rodata`, so
`verify_unit.py` still fails the function until that section is owned and
identical. Use `tools/diff/check_literal_pool.py` to confirm that nothing else differs.

## Variadic call returning int (2026-12-21)

`fn_8012C2C8` and `fn_8012CF3C` were one `mr` short with printf declared `void`.
Declaring it as returning `int` gives the retail argument schedule. The result
does not need to be used.

## Empty switch cases shape the compare tree (2026-12-21)

GCC balances a switch by its case nodes, including cases that only `break`.
In `Open__17CCompiledTextPartFPCv` the retail tree needed a range below and
a range above the active cases (`case 0..3: break;` and `case 11: case 12:
break;`). A `ble`/`bgt` straight to the end label is the sign of such ranges.

## Repeated byte extraction instead of a shared local (2026-12-21)

Symptom: retail masks a byte (`clrlwi r0,rX,24`), copies it with `mr`, tests the
first register, and copies it again before a later loop. A single `int a = c & 0xff`
gives one register and no copies. Lever: write the extraction at each use
(`(unsigned char)c == 0` for the test, `unsigned char a = c;` inside the loop) and
let GCSE create the copies. Verified in `fn_80132E74`. A redundant `& 0xff` on the
top byte (`(c >> 24) & 0xff`) or an `(unsigned char)c` cast on the low byte also
changes extraction order without adding an instruction (`fn_80132CCC`).

## Player and camera units: levers from 20 promotions (2026-12-21)

Each row is verified in the named unit. See its `units/<unit>/index.md` for the source.

| Symptom | Source shape | Unit |
|---|---|---|
| `0.0f` is loaded again right after a vector is scaled, then reused | `bool SetLength(float)` that returns `length > 0.0f`, with the result unused | `fn_8017d100`, `fn_8017da74`, `fn_8016b124`, `CalculateRedirectedStepParallelToWall` |
| Wrong FPRs around `x_1oversqrt` in a normalise with a scaled fallback | One variable holds the squared length and then its inverse root, in both branches | `CalculateRedirectedStepParallelToWall` |
| `cmpwi` comes before `li r31,0` | Accessor with a `const char*&` out parameter, or a constructor that takes the owner | `fn_801624f8` |
| Guarded one-time initialiser with its own `.bss` | Function-scope `static const`; add a `.bss` split and map `name.N` and `_.tmp_K.N` in `tools/sym_fixups.json` | `fn_8017f34c` (vector, guard at +0xC), `fn_8019b070` (float, guard at +4) |
| Two range tests are folded into one unsigned compare | Use a `switch`, or keep the lower limit in a variable | `fn_8017da74`, `fn_80189d38` |
| Later stack temporaries should reuse an earlier slot | Put the earlier ones in a block scope or an inline helper | `fn_8017f34c`, `fn_80179ca8` |
| A value moves between FPRs in a chain of steps | Compound assignment on one variable (`acc = a / b; acc *= dt;`) | `fn_8016fcc4`, `fn_8016b124` |
| Two equal vector copies share one tail and load straight from the stack | `SetVelocity(const vector3&)` called in both branches; declare it after the inline accessor it calls | `fn_80189d38` |
| All components are loaded before the first store | Compute the differences into locals, or pass them to `Set(x, y, z)` | `fn_801777d0`, `fn_8019b070` |
| `li r9,1; andi.; bne; li r9,0; cmpwi` for a flag test | Accessor with `bool set = true; if (!(flags & f)) set = false; return set;` | `fn_801777d0` |
| `lis` for a constant sits in a saved register across a call, with the `lfs` after it | `const float` local declared before the call; also puts the constants first in `.rodata` | `player_cliff_detection` (open) |
| Operands of `position - lastPosition` load in the wrong order | Read the subtracted vector through a `const vector3&` accessor | `player_dive_strike` |
| One flag of a 32-bit bitfield word is tested with `lhz` + `andi.`; ours has `lwz` + `andis.` | The bit is read through an accessor: `bool InWater() const { return inWater; }`. Testing the bitfield directly gives the word load | `enemies_cyabuguarddog` |
| Code is identical but two floats are swapped in the literal pool | The first constant was expanded before the call or expression it is compared with. Name it first: `const float reach = 20.0f; if (f() > reach)` | `enemies_cyabuguarddog` |
| Three float loads from a `const Vec3&` sit after stores to a stack vector; retail loads them first | Bind the source reference before the first change to the stack vector | `enemies_cyabuguard` |
| `mr r3` and `fmr f1` before one call are swapped, other calls in the function are right | The callee returns `int`, not `void`; the declared return type changes the argument schedule | `enemies_cwhisper_snicker` fn_801CC49C |
| Distance between two vectors: order of the six loads differs | Bind `const Vec3& position = self->position;` after the call that gives the other vector, and take the differences in scalars before storing them | `enemies_cwhisper_snicker` fn_801CC82C |
| `addi r11,rN,table` early, then `addi r9,r9,-1; slwi; lfsx` | Bind the table to a reference first and index it through a member function `At(int)` | `enemies_cshadowminion` |
| Table entry read with `lbzx`/`lhzx` | `table[index].member` each time, not a `const T&` to the entry; an `unsigned char` flag, since `bool` normalises | `DeterminePauseMenuHintText` |
| Constructed points are copied from stack temporaries into an array | `const vector2 points[8] = { vector2(..), .. }`; without `const` the temporaries are elided | `fn_8015d888` |
| End points of a blend are loaded before the cosine call | Pass them by value to an inline `Ease(from, to, t)` that calls the cosine itself | `fn_8015e43c` |
| A zero-check ternary flips its branch once `0.0` is external | `if (v == zero) r = zero; else r = v;` | `fn_80165884` |
| `li r0,1; stb` shares its `1` with the next flag accessor | Inline setter `void SetFlag(bool on)` | `fn_80165884` |
| A colour is copied to a second slot before `UNREF` | Pass it through two by-value inlines | `fn_80174ca4` |

The masked diff hides float values. Compare `.rodata` with retail before promoting: `fn_8019b070` had
zero masked differences with three wrong constants.

Before adding a `.rodata` split, check three things. A failed link prints only exit code 99.

- **The end is 8-byte aligned, or the object has no `double`.** The section is padded to 8 bytes and would push
  the next unit (`DeterminePauseMenuHintText`). If it does not fit, own only the pooled `double` and keep
  the other constants external.
- **No 4-byte zero constant is left alone in a gap next to the split.** The splitter drops it as padding and its
  symbol becomes undefined (`fn_80165884`).
- **No symbol crosses the split ends.** Some float symbols in `symbols.txt` are declared too long. Cut them at the
  constant and add a symbol for the rest (`fn_8015d888`, `fn_80174ca4`).

## Struct copied from the stack with no store forwarding (2026-12-21)

- **Symptom:** a temporary is filled on the stack, then every word is reloaded from
  `N(r1)` in order and stored to the destination. A plain `*dst = T(a, b)` instead
  reuses the registers that still hold the values.
- **Lever:** pass the temporary **by value** to an inline member that assigns it:
  `void Set(T other) { *this = other; }` with `dst->Set(T(a, b))`.
- **Related:** if one member is stored through `r1` while its neighbours go through the
  constructor's `this` register, give that member its own class with a constructor.
- **Evidence:** `fn_8012C6D0` and `fn_8012D0B0`, 42 to 19 with the setter, then 17 to 6
  with the member class. Not byte-exact yet (a 4-byte frame slot is left).

## Two equality tests that must stay separate (2026-12-21)

- **Symptom:** retail has `cmpwi 0; beq` then `cmpwi 1; beq`; ours has one `cmplwi 1; ble`,
  or a compare tree from a `switch`.
- **Lever:** nest the tests: `if (x != 0) { if (x != 1) f(); }`. Joining them with `&&`
  lets the compiler fold them into a range check.
- **Evidence:** `fn_80128CF4` (264/264).

## Constant loaded inside the loop instead of before it (2026-12-21)

- **Symptom:** retail has the `lis`/`lfs` of a constant in the loop body; ours moves it
  in front of the loop.
- **Lever:** read it through a volatile pointer: `x = *(volatile const float*)&lbl;`. It
  gives the retail bytes, but the original source probably looked different.
- **Evidence:** `fn_80136078` (117/117).

## Vector size recomputed in the loop condition (2026-12-21)

- **Symptom:** retail has an extra register copy of the element count before the loop.
- **Lever:** use a small vector class and write `i < v->size()` and `(*v)[i]`; do not cache
  the count or the first pointer in locals.
- **Evidence:** `fn_801240EC` (exact code, literal pool open).

## Player collision units: levers from three promotions (2026-12-21)

| Symptom | Lever | Evidence |
|---|---|---|
| Real calls to `Dot`, `operator*`, `operator-=` appear although all are in-class inlines | An in-class inline was defined before the operators it uses. Move it below them in the class | `fn_801766C0` |
| Store, load constant, store, where ours loads both constants first | Set the fields in one member function that also reads the last value itself (`Restart()`) | `fn_801766C0` |
| A result variable lives on the stack (`stw`/`lwz`) instead of a saved register | It was passed as `bool&` to an inline helper. Write the test out in both places; the compiler merges the copies | `fn_801766C0` |
| Leftover `li r0,0; cmpwi r0,0; bne` after a test of the same value | A bool helper wrapped in another bool helper; each level uses up one constant-folding pass | `fn_801766C0` |
| `li r0,0` for a bool comes after the absolute value | `float slope = Abs(y);` first, then `bool steep = false; if (slope < limit) steep = true;` | `CheckForGroundJustBelowFeet` |
| Angles written straight into the final slot from two branches | Return by value from two `return` statements, with the callee declared returning the struct | `CPlayerObject::Setup` |
| `switch` compare tree has a different pivot from retail | A case is missing whose body is empty; retail shows no compare for it. Count nodes (ranges count twice) | `HandleFootSphereCollision` (open) |
| Dot product has f12/f13 swapped | Read the vector through an accessor returning `const vector3&` | `HandleFootSphereCollision` (open) |

**Section start not on 8 bytes:** when the object holds a double, the split must start on a multiple of 8. Own the
constants from the next such address and keep the earlier ones `extern const` (`CPlayerObject::Setup`).

## Dead stores and `volatile`: levers from game_main_loop (2026-12-21)

| Symptom | Cause | Lever |
|---|---|---|
| Struct copied as strict `lwz`/`stw` pairs that only `volatile` reproduces | Memberwise copy of a class with string members | Declare the struct with its strings and use plain `a = b` or `T x(a)` |
| Retail keeps a store that is overwritten a few instructions later, with a global read between | GCC drops the first store only if the read cannot alias it. A lone global scalar never aliases a struct member; a member of a global struct may | Make the global a struct member. Check its size in `symbols.txt` (`lbl_8030A8B4` is 8 bytes, not 4) |
| Null store of a default-constructed iterator is kept before the real value | Same rule, through the list pointer | STL-style list with `begin/end/rbegin/rend` called on the member directly (not through a pointer accessor) |
| `f30`/`f31` swapped between a parameter and a constant hoisted from a loop | The constant is an `extern const float` | Write the literal and claim its `.rodata` word |
| One zero lives in its own register | It is an argument of an inlined setter | `reset(member, 0)` helper, not a shared `zero` local |

One file cannot mix `-mps-float` settings (no pragma or attribute works), so a suite whose functions need both must be
split. **First remove the padding**: a unit that "refuses" the flag almost always has a fake local (`stack_pad[6]`, `pad[2]`, an
unused vector, a `spacer` with a dead sum) or a buffer that is too large, and that stands for the same bytes. Of 124 such units 123 are
exact with the flag after that ([paired-float flag](../sessions/2026-12-25-paired-float-flag.md)). The compiler reserves nothing for a
function that keeps no float across a call, so a small frame is no proof that the flag was off.

## Compiler-generated code written by hand: levers from snapshot_effect (2026-12-21)

| Symptom | Cause | Lever |
|---|---|---|
| `f(int, int)` tests one argument against `0xFFFF` and fills globals; a tiny function calls it with `(1, 0xFFFF)` | `__static_initialization_and_destruction_0` and its `_GLOBAL_.I.*` stub | Define the globals as objects with constructors and own their `.bss` |
| Empty `bdnz` self-loop inside that function | Default constructor of an array member's class, with an empty body | `T value[N]` where `T` has `T() {}` |
| `li rN,72; addic. rN,rN,-24; bne` copy that no hand loop reproduces (we get `mtctr`/`bdnz`) | GCC's block move | A local array with an initializer: `int modes[18] = {...};` |
| `lwzx`/`stwx` operand order differs between a getter and the setters of one class | Reference and by-value reads expand differently | `const T& Get()`, and a `Set()` that returns the previous value |
| Function sits between the static initializer and the `_GLOBAL_.I` stub | Deferred `inline` | `#pragma implementation` + `#pragma interface` before the inline definition: strong symbol in `.text`. Plain `inline` goes to `.gnu.linkonce` |
| Functions follow the `_GLOBAL_.I` stub | The stub ends a source file | Split the unit there |

Linking: retail's constructor table is `.ctorsdtors`. Add the stub to `tools/sym_fixups.json` with a third element
`"ctor"`; `symfix.py` makes it global and drops the object's `.ctors`. Do not use `/DISCARD/` in the linker script:
this `ngcld` exits 99 without a message.

## SN library units (2026-12-22)

SN's prebuilt libm and libgcc were built by another SN compiler. No source change makes 3.9.3 give their code. Signs:
branchless comparisons (`subfc`/`subfe`) where 3.9.3 branches, dependent float instructions spaced about three apart, and
constants in `.sdata` next to `.sdata2`. Use `toolchain_version=library_toolchain` (rules in `AGENTS.md`, evidence in
[the session note](../sessions/2026-12-22-older-library-compiler.md)). SN's formatting code (`crt_format`) is stock 3.9.3.

| Symptom | Cause | Fix |
|---|---|---|
| Every function matches but the image is shifted after a small-data range | A split hides padding, or a dropped function left its constant | Compare `main.dol` with the retail one address by address, then give the bytes their own range (`libm_sinf`) or add `align:8` to the next symbol |

---

## CodeWarrior SDK units (2026-12-21)

Dolphin SDK code is built with CodeWarrior GC/1.2.5n, not ProDG. Recognise it by `stw r0,4(r1)` before `stwu r1`.
Evidence: [`sessions/2026-12-21-codewarrior-sdk-code.md`](../sessions/2026-12-21-codewarrior-sdk-code.md).

| Symptom | Cause | Lever |
|---|---|---|
| Retail keeps a register block base (`addi r3,r3,20480`, `lhzu`), ours folds each address | Cast pointer to registers | `extern volatile unsigned short REGS[32] : 0xCC005000;` |
| Extra `clrlwi rN,rN,24` or `rlwinm ...,27,24,31` on a comparison result | C++ `bool`; the retail file is C | `-bool off` (already in `cflags_sdk`) |
| Unfolded `addi` + `lwz 36(r3)`, `b` to a lone `blr` | The file holds an earlier `asm` function, which stops the peephole pass | `#pragma peephole off` over that file's range |
| Helpers from another SDK file appear inlined | Our unit merges several retail files | `#pragma auto_inline off`, or split the file out |
| Two zero stores swapped | Chained assignment stores right to left | `q->head = q->tail = 0` |

Added 2026-12-22, from ten SDK files (`sdk_os_error` … `sdk_vi`, 99 functions):

| Symptom | Cause | Lever |
|---|---|---|
| Many functions wrong in a merged SDK suite, variables addressed one by one | One retail file is one inlining and data-pooling scope | One unit per original file, with its own `.data`/`.bss`/`.sbss` variables defined in address order. This alone made most functions exact |
| Registers allocated in another order, code otherwise equal | SDK `s32`/`u32` are `long`, not `int` | Use `long`/`unsigned long`, including loop indexes and return types |
| Fixed low-memory word reloaded or scheduled differently | Cast pointer instead of a variable | `extern unsigned long busClock : 0x800000F8;` |
| Frame 8 bytes too small, or a stack buffer 4 bytes too low | A missing named local: every named local counts, even one kept in a register | Name the value the code already computes (call result, register image). Do not add a dummy |
| Frame 8 bytes too large | A parameter or local is wider than in retail | Narrow it to `u16`/`u8` |
| Pair of `lwz`/`or`/`stw` on two adjacent words | One 64-bit variable (`mask \|= 1ull << (63 - n)`) | Declare it `unsigned long long` and merge the two labels in symbols.txt |
| Schedule around the first `sth` differs with `u16` values | Retail narrows a 32-bit expression at the store | `reg = (u16)(value & 0xFFFF);` (`fn_800398CC`) |
| Helper inlined one level too deep | The inliner counts statements and depth | Keep the helper's extra statement, or call the public function instead of the helper |
| A function every caller calls gets inlined | Retail kept it out of line | `#pragma dont_inline on` … `reset`, only if no natural form works |
| Constant and flag registers in another order around inlined helpers, no source order fixes it | The helpers return success, and callers do `failed \|= !Helper();` even when it is always 1 | Return `BOOL` from every step and collect it in every caller (`x_strings`) |
| Dead `clrlwi rN,r0,16` in a poll loop, one instruction short | A comparison whose result is unused, probably a disabled assertion | `(mail \| LOW) != EXPECTED;`, only if the expected value has its own evidence (`sdk_os_audio`) |
| `blt` range test before a `switch` compare | Extra empty cases | `case 1: case 2: default:` |
| `.text` longer than retail although every function matches | CodeWarrior emits unused copies of `static` helpers and our linker keeps them | `static inline` |
| `.sbss` order wrong by one variable | Function statics take their place in definition order | Declare the global `extern` and define it after that function |
| `ngcld` exits 99, undefined `__shl2i`, `__shr2i`, `__shr2u`, `__div2i` | 64-bit runtime helpers have other labels in retail | An entry in `tools/sym_fixups.json` (applied to CodeWarrior objects since 2026-12-22) |
| A constant of ours lands in another order than in retail `.sdata2` | Retail kept the constant of a function that its linker removed | Own only the part of the section that we emit and use the other constant through its label (`sdk_gx_transform`) |
| Retail has `lis`/`addi` of an address outside every section | A symbol made by the CodeWarrior linker (`_stack_addr`, `__ArenaLo`, `__ArenaHi`) | `PROVIDE` it in `config/GJXP51/ldscript.ld` (`sdk_os`) |
| One table base is kept in a saved register for the whole function; ours loads it at every use | The tables are defined in the same file (CodeWarrior pools its own `.data`) | Give the unit its `.data` split and `static` tables (`sdk_mix`) |
| Frame too large by one word for each use of an inlined lookup | A local copy of the argument in the inline function | `int index = volume;` (`sdk_mix`), `u32 samples = register; return samples;` (`sdk_ai`) |
| `lhz` of a register moved above a spill store, hi/lo halves in other slots | The halves of an address are cast to `u16` | `(u16)(address >> 16)`, `(u16)(address & 0xFFFF)` (`sdk_ar`) |
| `mr r3,r29` before a call, ours `addi r3,r29,0` | The loop body is an inline function that takes the element's address | `ResetChannel(&channels[i])` (`sdk_mix`) |
| Two table sums or field sums load in another order | Grouping of the additions | Try the plain left-to-right sum first (`sdk_mix`) |
| `mtlr r0` between the register loads of the epilogue, all else equal | Built with CodeWarrior GC/1.2.5 or older, not 1.2.5n | `toolchain_version=sdk_mtx_toolchain`, approved for `sdk_mtx` only; see `AGENTS.md` |
| Frame larger than the variables need, code equal | Every named local counts, also one in a macro block that never reaches the stack | Name the values where the original did (`sdk_ax_command`: one local in the command macro; `sdk_gx_init`: the register numbers) |
| The same, in a function that uses inline helpers | Parameters and locals of inlined functions take stack words, also when they are folded away | Write the accessors as nested inline functions (`sdk_os_memory`) or give a helper a pointer to its queue (`sdk_os_reset`). Never add an unused variable |
| `mr` and chains of `b` where we give `addi rX,rY,0` and none | The peephole pass is off after an assembly function in the same file | `#pragma peephole off` at that place (`sdk_gx_init`, `sdk_os`) |
| Pointer copied (`addi r26,r3,0`) where retail computes it in its own register, or an array address loaded too late | Assignment and test are separate statements | Assign inside the condition (`sdk_ax_voice`, `sdk_ax_studio`) |
| A constructor stores the method table first and loads its constant late; ours loads the constant before | The field is set by an inline member function that the constructor calls. A spare copy of the constant right before the used one is the trace of its separate copy | `GameMaterial` |
| A string is passed by its label, and the object has a second copy of the text at the end of `.rodata` | The array is defined above its use, so GCC 2.95 replaces some uses by the text itself and makes a new constant | Declare the array at the top (`extern const char x[];`) and define it at the end of the file (`PlainTextFileParser`) |
| Two pointers to one array and two copies of one index (`addi r25,r31,952` before the loop, `addi r28,r31,952` and `mr r29,r0` inside) | GCSE makes the second set; there is no pointer variable in the source | Write `m_array[i]` at every use, without a local pointer or reference (`RingsGameReferee`, `Update`) |
| `this` or a parameter needs one or two uses more to get its saved register, and the function has a `switch` whose cases share a block | GCC merges equal cases after the register allocation, so each written copy counts as a use | Write the call out in every `case`; the order of the cases sets the jump targets, which only the real object check compares (`RingsGameReferee`, `NotifyOfPlayerDamage`) |
| A new object gets a stray byte copy from one of its last bytes to the stack (`lbz r9,745(r30)`, `stb r9,8(r1)`) | GCC 2.95 copies an empty class as one byte, and the policy parameter is an empty class | A policy class: `X(T* a, Policy policy = Policy()) : Base(1), m_behavior(), m_policy(policy)`. Name both members in the list, or the byte goes through r0 (`Referee`) |
| `subfic`/`adde` make a flag from a pointer once, and `cmpwi cr7` tests it several times | The pointer test is an inline function that returns `m_object == 0` as an int | `actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current`; with `Get()` there is no flag (`Referee`, `IsPlayerStunned`) |
| A file has large functions, then `fn(1, 65535)` code, then small functions, then the 44-byte initializer | The small functions are inline candidates; GCC writes them after the static initializer, and `_GLOBAL_.I` last | A real static object with a constructor makes both initializer functions (pair with `ctor`). Define the small functions `inline` at the top, in retail order. A class without a non-inline virtual function needs `#pragma interface`/`implementation` (`VexxAI`) |
| A constant 0 is loaded before a call and kept in a saved register, but retail loads it where it is used | An extra inline wrapper around an external destructor has a 0 of its own, and cse shares it | Declare the member's destructor as a real external one and map its name in `sym_fixups.json` (`VexxAI`) |
| The unused struct result of a call is 8 bytes behind the functor and not 1 | The functor is passed by value, as in `for_each(T*, T*, F)` | Declare the parameter by value, not `const F&` (`VexxAI`) |
| `li r0,-95` for a byte that is 161 | The value came through an `int` parameter of an inline function | `static inline void SetOrder(T* t, int order) { t->m_order = order; }`; a direct assignment gives `li r0,161` (`Sun`) |
| `li r3,1` stands behind a forward `beq`, and the call of the base class follows | The source has no `return` before the last call | `if (Get(...)) return 1; Base::Parse(parser);` (`Sun`) |
| Several float members are set, and the last constant is loaded first | A small inline `Set(x, y)` of a two-float type | `m_place.Set(0.9f, 0.1f);` and not two assignments (`PowerBar`) |
| Non-virtual small functions stand behind the static initializer | Inline functions whose class has its home in this file | Header with `#pragma interface`, source with `#pragma implementation "header.hpp"`, definitions marked `inline` (`LetterBoxBars`, `PowerBar`) |
| Ours has a separate copy of an inline constructor, and the class has its method table in this file | GCC writes out all inline members of a class whose table it emits | Make the constructor a template: `template <class Name> CSlash(Name name, Name className, Name file) : CActor(name, className, file) {}`. The table stays in the file and the build compares it (`GameHUD`, `ScreenSlash`, `AccentLight`) |
| dtk: "Cyclic dependency encountered while resolving link order" after a file gets a method table in `splits.txt` | A file at or after it in `.text` owns early `.data`, which must stand before all tables. No C++ change helps; see `sessions/2026-12-26-method-tables-and-link-order.md` | `TikTok` (blocked by `Whisper`) |
| `list[i] = new X(i)` with a constructor that has to be written out: the address steps of `list[i]` come after the object, or in another order | Allocate first, then build and hand over in one expression: `X* const object = ...operator new(...); list[i] = (Construct(object, i), object);`. A maker that returns the object is a call, and the compiler then computes the place after it; a comma expression is not, as with `new` | `GC_MaterialManager` (`CreateNewMaterial`, `NewMaterialFromBitmap`) |
| An array index is increased, and the element address is formed late (`slwi`, `addi` before a call, `add` after it) | The reference and the increase are two statements | `T& item = m_items[m_count]; ++m_count;` and not `m_items[m_count++]` (`HealthMeter`) |
| A string of a small function stands before the constants of the large function in front of it | The compiler writes a string when it reads the function, but the constants when it writes the code | Define the small `inline` functions above the large one (`AstaniTranslatingText`) |
| A float constant is one bit below a round number (0.2 as 0x3E4CCCCC) | The source has a sum | Try the neighbours: `0.12f + 0.08f` (`InventoryCounters`) |
| `slw` of 1 and `and.`, but ours has `sraw` and `andi. 1` | The mask is a variable; the compiler turns `bits & (1 << n)` around | `unsigned int mask = 1u << n; if ((bits & mask) == 0) has = 0;` (`GameCauses`) |
| `li 2`, `li 1`, `ori x,8`, `ori x,4`: bits are collected in new registers | One expression with several `?:` | `(a ? 1 : 2) \| (b ? 4 : 8)`, not `kinds \|= ...` (`GameCauses`) |
| Two short texts appear a second time at the end of `.rodata` | GCC copies a plain `const char[]` that it knows when the array is passed to a function | Put the text in a struct with a `char` array (`TextIterator`) |
| The address of a constant is formed before a call and its value is loaded after it | A `const float` local that is defined before the call | `const float rate = 25.0f; int n = Get(); m_used += time * rate;` (`PlayerAttack`) |
| `li` of the last argument comes before the moves of the others, and the result is not used | The called function returns an `int`, not `void` | Correct the return type in the header (`CLevel::SpawnActor`) |
| The reverse: `mr r3` of the object comes before the other arguments, ours has it last | The called function returns `void`, not `int` | Correct the return type (`Iff::readS16` and the others, seen in `Morph`) |
| Texts in `.rodata` that no function reads, in the order of the code | Names given to an inline constructor that ignores them, such as a timer | `CLoadTimer timer("Load collision faces");` with `CLoadTimer(const char* name) { ... }`. Gave all 632 bytes of `CollisionOctree` at once |
| A small inline function of a class is called instead of expanded | It stands after its caller in the class | Move it before the caller, or write its body there (`CollisionOctree`) |
| The object has no code, and the compiler prints nothing | A crash of the compiler. Seen when a class is defined that an earlier header only declared (`CLevel` behind `particle_types.hpp`) | Compile the file in parts to find the line, then use a view with another name (`Emit`) |
| The texts of a later function stand before those of an earlier one | The later function is `inline` and stands above the earlier one in the source: texts are written when the function is read, code when it is needed | Define it `inline` above; its class needs `#pragma implementation` (`MemoryBucket`) |
| A constant without a reader stands between the constants of small functions behind the static initializer | The separate copy of an inline function was removed by the linker. Constants of `inline` functions come after all named data | Write the static initializer out and make the small functions normal ones; then a named constant can stand there (`PlayerAttack`, `BlastBug`) |
| Every function exact, but the `.data` of a unit lands 4 bytes early | Retail aligns each `.data` section to 8, ours has 4, and the unit before ends at 4 mod 8 | `__attribute__((aligned(8)))` on the first variable of the section (`Whisper`) |
| Every function exact but later data moves, or `verify_unit.py` rejects addresses in `.bss` | The split claims alignment padding | End the split at the size of our section and give the padding its own symbol (`sdk_ax_voice`, `sdk_ax_alloc`); align DMA buffers with `aligned(32)` |
| Only the first functions of a file have folded addresses and scheduled prologues | They come before the file's first asm function, so the peephole pass still ran | Put `#pragma peephole off` after them, not at the top (`sdk_os_memory`) |
| Interrupt mask code swaps callee-saved registers | The effective mask is a separate local, and declaration order counts | `u32 user; u32 current; int enabled; u32 previous; u32 pending;` (`fn_80032DDC`) |
| `lwzx r31` straight into the saved register, frame 8 bytes larger | Retail inlined a small getter | Read the table through a `static inline` getter (`fn_80032EEC`) |
| A stand-in for an asm function gets inlined into its caller | Retail could not inline asm | `#pragma auto_inline off` around the stand-ins only, `reset` after |
| Retail stores a variable and loads it straight back after an inlined setter | The parameter and the variable have different types (`unsigned int` against `unsigned long`), so the value is not forwarded | Give the setter the other type (`fn_8001F6FC`) |
| Byte-extraction instructions in another order | `(x & 0x180000) >> 19` and `(x >> 19) & 3` schedule differently | Try shift then mask (`fn_8001F5B8`) |
| Code equal, stack buffer offset and saved registers differ | Declaration order sets both | Shuffle the declarations in a grid first, then name missing values above the buffer (`fn_8001F7C0`) |
| 64-bit reads through `addi rN,base,8` + `lwz 4(rN)` | Loop counts bytes | `for (i = 0; i < 32; i += 8) *(unsigned long long*)&bytes[i]` (`fn_8001F388`) |
| Retail merges `x == 4 \|\| x == 5` into `addi`/`cmplwi`/`ble` after a load in `r3`; ours compares one by one from `r0` | The field is read through a volatile pointer, so the load is not folded into the first compare | Only where an interrupt really changes the field: read it through a `volatile` view (`fn_80023E54`) |
| Frame of a caller 8 to 16 bytes too small, the inlined callee itself already exact | Parameters and named locals of an inlined function count in the caller's frame; the callee's own frame can hide a missing one through rounding | Name the value the callee computes (`count`), or read a member through a small getter (`fn_800288CC`) |

`tools/verify_unit.py` compares pooled references (`...bss.0`, `@12`, `name$34`) by section offset, only when the whole section matches.

## Constants, pointers and scopes in long float functions (2026-12-21)

Verified in `game/fog_debug_fonts_spatial_trees_suite`.

- **Use float literals, not `extern const float lbl_…`, when a constant survives a
  call.** Retail keeping `0.0f` in f29 across `bl` means a literal: the compiler
  reloads an `extern const` after every call. `x_pow__Fff` went from 58 to 7
  differences from this change alone. The function then becomes literal-only until
  the unit owns `.rodata`.
- **`ori rX,rY,2` for the low halfword of a float:** write
  `unsigned short* p = u.h; p++;`. `&u.h[1]` and `u.h + 1` give `addi`.
- **Counter and angle registers per loop:** declare `for (int i = …)` and the loop's
  running float inside each block. One function-scope variable reused by three
  loops swaps the callee-saved registers (`fn_80124E74` 22 → 0, `fn_80124704` 40 → 18).
- **Addresses loaded in a different order:** `lis` loads are ordered by a hash of the
  symbol name, so an alias declaration (`extern T name __asm__("symbol")`) can fix it.
- **One zero register for many stores:** chain them, `a = b = c = 0`.
- **`cror so,eq,gt` + `bso` around a "less than" body:** the source condition is
  `!(a >= b)`; `a < b` gives a plain `bge`.
- **Compiler rejects `~T() __asm__("fn_…")`** unless the name starts with `_._`. Use
  an inline destructor that calls the function with `(this, 2)`.

## Rebuild the classes before tuning registers (2026-12-21)

Verified in `game/fog_debug_fonts_spatial_trees_suite` (`fn_801280FC` 25 → 0,
`fn_801288DC` 167 → 0, `fn_80129114` 133 → 0).

- **Many wrong registers in a function that uses `self + offset` helpers:** replace the
  `char*` arithmetic with a struct whose members are real classes. An inlined method
  creates its own `this` pseudo, and that decides which address stays in a register.
- **Vector code:** use a class with a value constructor, `operator+/-`, `*=`, `+=` and
  `SquaredLength()`. A getter returning the vector by value (`GetAngles()`) gives retail's
  direct return slot.
- **Frame 16 bytes too large, code otherwise equal:** a named vector local should be an
  unnamed temporary (`f(actor.GetAngles().y)`), so its stack slot is reused.
- **`li r0,1; cmpwi r0,0` on a value that is always 1:** the source sets the flag in both
  arms of the preceding `if/else`; the arms are merged after constant propagation.
- **Constructor stores in an odd order:** use a member initializer list in declaration order.
- **A constant and a later variable share one FPR:** they are one source variable
  (`float fe = 0.0f; … x = fe; … fe = (float)e;`).
- **An inline method defined after its first use in the same class is not inlined.**

## A stack slot is 4 bytes off and list iterators are involved (2026-12-21)

**Symptom:** every later stack slot is 4 bytes too low, or `!=` is materialised as `li r11,1/0` while `==` compares directly.

**Lever:** write a one-pointer iterator class. Return it and pass it by value, and put a repeated
"merge and erase" step in one inline helper that takes its iterators by value. The by-value parameter gets its own
slot. Keep the class without user constructors: adding a copy constructor changed 6 differences into 117.
Verified on `fn_8012C43C`, `fn_8012C6D0`, `fn_8012D0B0`, `fn_8012D338`.

Empty allocator or tag arguments (`addi r4,r1,12` then `addi r4,r1,13`) are locals of inline helpers, one per helper.
Function-scope `char` variables shift the slots instead.

## A struct is copied out through a pointer and back through direct stack addresses (2026-12-21)

**Symptom:** the copy out uses `stw 4(r11)`/`stw 8(r11)`, and the copy back reads `92(r1)`/`96(r1)`.

**Lever:** plain assignment on the way out, inline `SetPoint(const Vec&)` on the way back. Verified on `fn_80130C54`.

## A cleared constant stays in a register instead of being re-materialised (2026-12-21)

**Lever:** pass the size or value to the inline clearing helper as `const int&`. On `fn_80129590` this reduced
237 differences to 15 (not yet exact).

## A global is zeroed, searched for in a loop, and stored once after it (2026-12-21)

**Symptom:** `li r11,0` before the loop, tests on `r11` inside it, and a single `lis`/`stw r11` to the global after it.

**Lever:** write to the global inside the loop (`while (p != 0 && g == 0) { if (...) g = p->start; p = p->next; }`).
The loop pass keeps it in a register. It stops doing so if the loop reads memory through a cast of the same type as the
global, so test two adjacent `short` fields as fields, not as `*(int*)&field`. Verified on `fn_801378C4`.

## Output values sit in the registers of an earlier loop's temporaries (2026-12-21)

**Lever:** the original reused one set of variables (`a = px >> 24` in the loop, `a = aSum / area` after it). Declare them once
outside the loop. The order of the accumulator declarations then sets the callee-saved registers. On `fn_80133EB8` a search
over declaration orders found it (b, g, r).

## Several calls each get their own 4-byte result slot, but retail shares one (2026-12-21)

**Lever:** one function-scope object filled through its address by each call. If its slot must come before a later temporary,
give the class an empty destructor, which keeps the object in memory from its declaration. Verified on `fn_80133140`.

## Two floating-point registers are swapped and the constant is a named extern (2026-12-21)

**Lever:** write the literal. A pooled constant gets a different allocation priority from an `extern const`.
Verified on `fn_801357B8`; no effect on seven other functions that still use named constants.

## Container and resource code (0x80200000–0x8022C000), 2026-12-21

Shared bodies are in `src/game/x_vector.hpp`, `x_list.hpp`, `x_text.hpp` and `resource_table.hpp`. Try those
templates first: most of this region repeats them. Units: `spatial_partition_trees`, `nav_data_traversal`,
`lightning_navlink_quaternion`, `resource_manager_entries`, `resource_pak_manager`.

| Symptom in the diff | Source lever |
| --- | --- |
| Loop over a vector is not strength reduced to one pointer, or retail has `add r9,r9,rI` (base first) and ours index first | Read items through an accessor that returns a pointer (`T* EntryAt(i) { return first + i; }`) and dereference its result; call it for each member read |
| `found = true` block is out of line after the loop | `if (...) { found = true; break; }` in a loop whose test calls `size()` each time |
| List walk stores the next link to the stack and tests `li r0,1; cmpw; li r0,0; cmpwi r0,0` | One-member iterator class with `operator!=` written as `position != other.position` (not `!(a == b)`) and `end()` called in the loop test |
| `mr. r3,r3` after a call | Keep the call result in a variable and return it |
| Copy loop has the two `addi` in the other order | Swap `++to` and `++from` |
| List insert: retail loads the old last link before it stores the new item, ours after | Write the linking code in the function with a local `position` (`fn_8023AE88`, `fn_802232CC`). One inline level also works: `Append` in `engine_runtime_tail_types.hpp` (`fn_80254298`, `Add__25CActorInfoList<6CActor,f>`). Through an inline helper the alias analysis loses the base of the list head |
| Two saved registers swapped in `reserve` or similar code with a limit | Take the larger value with an inline by-value `max` helper instead of an `if` (`larger` in `x_vector.hpp`, `fn_80222684`) |
| A copied item clears one word of its source | An `auto_ptr` member whose copy calls `release()`, with no other hand-written copy code (`fn_802232CC`) |
| Paired-single code with `stfd` of `f26`-`f31`, instructions interleaved | Not hand assembly: `__builtin_ps_*` with `-mps-float` (`fn_802213BC`, `fn_8018afb4`) |
| Two saved-register loads of `first`/`last` in the other order | Swap the declarations of the two locals |
| `stwx` with base, index for a whole-item assignment | `Entry& target = first[slot]; target = entry;` |
| A template body matches as a macro but not as an inline template function | The extra inlining level changes the copies; generate each function's body directly |
| Global counter is reloaded after an earlier member store | Wrap the global in a one-field struct with an inline member function |
| Struct result pointer has an extra `mr` | Return the struct by value from the function |
| `.rodata` words that nothing reads, between two pools | Constants of dead-stripped functions: define them as named constants and fix the symbol sizes |

**Input bindings and container tails (2026-12-21, second batch)**

- A zero constant that is both held in f31 and reloaded in a conditional: declare `const float zero = lbl;` inside the
  loop for the held uses, and read a second non-const `extern float` view of the same label in the conditional.
- One `beq` shared by two arms (`cmpwi a; b L; cmpwi c; L: beq`): write an if/else in each arm with opposite sense, so
  that cross-jumping merges the tails.
- `addi rX,rBase,offset` before `lwz 4(rX)`: the access goes through an inline member of the sub-object.
- `lwz r9,4(pak)` before the null test of `delete pak` and before `lwz r0,36(self)`: read the member through an inline
  accessor (`self->pakBytes -= pak->Size();`), not directly.
- List erase that returns the next position: work on a raw `link*` parameter and build the iterator only in the
  return (`x_std::list::eraseLink`). The by-value iterator version adds or misplaces a copy.
- List header built in place (`stw self,12; stw 0,16; stw self,8`): zero both links in the anchor's initializer list,
  then assign `next`, `previous`, `count` in the constructor body.
- `li r3,1; blr; li r3,0; blr` with the store in the first arm: assign a `bool` local in both arms and return it.
- Extra registers holding `index * 20`: check the branch targets first. In the resource unload functions the final
  two stores run on every path, not only in the last arm.

### More container levers (engine_quaternion_spline_trees, 298/298, 2026-12-22)

- **Wrapper or real member?** An inline member called from a one-line `fn_…` wrapper copies any parameter it modifies
  (`mr r7,r4` at entry, wrong registers later). When retail modifies the parameter in place, put the body in the
  function itself (`DEFINE_TREE_INSERT` in `x_tree.hpp`).
- `addi rN,r1,16` computed in both arms of a branch and then `lwz r9,4(rN)` after the join: bind the returned
  temporary to a named reference (`const iterator& nearest = lookUpNearest(...); where = nearest;`) and declare
  `where` before `exists`. PRE then keeps both slot addresses in registers.
- `lbz rX,0(this); stb rX,8(r1)` with no matching initialisation: the allocator is an **empty class** copied by value.
  Give it `EmptyAllocator() {}` and initialise with `alloc(EmptyAllocator())`. When the byte is loaded as `20(r31)`
  and not `4(r11)`, group allocator and root node in one inner struct with its own constructor.
- Parameter order of an inline copy helper decides the operand order of `add` for its pointer arguments and whether
  the old pointers survive as copies: `copyItems(T* to, const T* from, unsigned int count)`.
- `cmplwi rX,9; bgt` for a minimum of 10: keep `if (size < 10) size = 10;` on a separate local. A `larger()` helper
  gives `cmplwi rX,10; bge`. Use the helper only for the step where retail compares two registers.
- A second copy of a member pointer (`mr r10,r9` after `lwz r9,60(r3)`): read `self->first` directly in the loop and
  let the optimiser hoist it, without a `first` local.
- Order of the two loads in a key comparison: copy the other key by value (`const StringHash aboveKey = …`) to load it
  first, or bind it by reference to load it second. Retail has both, one per tree type.
- A class with a user-written copy constructor lives in memory and takes low stack slots first. One without becomes a
  register pair and takes a late, high slot. Retail iterators mix both kinds.
- Out-of-line helpers are template **arguments** (`unlink<fn>`), not function-pointer parameters.
- A list step through a stack temporary (`stw r0,8(r1); lwz r3,8(r1)`) is an iterator class with a user-written
  `operator=` and an `operator++` that assigns a new object.
- Constants owned by an earlier file: name them with `extern const float` and load each into a local where retail
  loads it. The local is then held across calls like a literal, without owning `.rodata`.

### Effect and timer classes (post_processing_effects, 2026-12-22)

- **Virtual tables without `.data` ownership:** declare real classes with `virtual` members after `#pragma interface`. The compiler then refers to `_vt.<len><Class>` instead of emitting it, and `tools/sym_fixups.json` maps that name to the retail `lbl_` symbol. This also puts the table store in the place a constructor has it.
- **The compiler exits without a message** when an `__asm__("name")` label is put on a constructor or destructor. Use a fix-up entry (`__5Timeri`, `_._5Timer`) instead. A fix-up table with the same target twice is refused.
- **Constant load placed after a store** (`stw`, then `lis`, `addi`, `mr`, `lfs`): retail treats the load as if the store could change it. Declare the constant as a non-`const` array element and read it once into a local.
- **A store lands later than its constant's register suggests** (`li r11,0` first, `stw r11` second): the member is set twice, once in the initialiser list and again in the body. Flow analysis deletes the first store but keeps the order of the constants.
- **The address of a class result is set in both branches** (`addi r9,r1,8; mr r28,r9` against `addi r28,r1,8`): write `T value = test ? stored : call();` in the function itself. An inline helper with two returns gives one address.
- **C library data through the small-data area** (`R_PPC_EMB_SDA21`) in a `-G0` build: declare it with `__attribute__((section(".sdata")))`.
- **A fresh register directly after another one died** (retail reuses `r9`, ours takes `r11`): local allocation avoids a register whose life ended one instruction earlier. Look for a block boundary there.
- **Two callee-saved registers are swapped, all else equal:** a call may lack an argument that is already in its register. Read which argument registers the *callee* uses; one more use of a variable raises its allocation priority (`CCreature::HandleFailedStep`).
- **`li rN,1` comes before unrelated stores, ours after:** the constant is an argument of an inline helper, not a literal in its body (`fn_801CF280`).

## Performance controller: levers (2026-12-22)

Evidence: [performance](../units/performance/index.md).

| Symptom | Cause | Lever |
|---|---|---|
| `cmpwi rA,0; li rS,0; beq; lwz rS,8(rA)` with a saved `rS`, but ours hoists the `li` above an earlier call | Our `if/else` was if-converted before scheduling. Retail's was converted after register allocation | Make the taken arm two instructions: `shape ? shape->GetSpeeds() : 0` with a nested inline accessor, or load into a temporary and copy it. `correctworldandheartcounters` uses the same shape |
| The same getter appears with both `li` placements in one function | Two accessors in the source | Keep a flat and a nested accessor and choose per use |
| Fields that hold the same constant are stored late, from the register of the first one | Later fields copy the first field | `o->field44 = o->field40;`, not the constant again |
| Stores after an allocation are ordered as if the new object cannot alias `this` | GCC knows that the result of the real `operator new` is fresh memory | Plain `new T` plus a `__builtin_new` -> `__nw__FUi` entry in `tools/sym_fixups.json`. A class `operator new` that calls `__nw__FUi` loses this |
| A static table is filled through one 16-byte stack temporary: clear call, direct stores, then a copy through a pointer | Array initializer whose elements are inline calls that return `T().Set(...)` | One inline helper per entry, so that the name is loaded after the constructor call. `Set` takes `const int&` |
| Rebuilt `addi r3,rThis,off` where ours reuses a saved copy | The access starts from another copy of the object pointer | Try the untyped and typed pointers (`s`, `c`) per access |
| `lfs; fmuls f,f,f` of a constant that could be folded | The constant was an argument of an inline function | `Square(0.01f)` |

`tools/diff` scores count shifted instructions, so one missing instruction looks like 100 differences. Rank variants by
an aligned diff instead: it showed that a variant scored 129 was closer than one scored 28.

## Global option objects: levers (2026-12-22)

Evidence: [game_language_settings](../units/game_language_settings/index.md).

| Symptom | Cause | Lever |
|---|---|---|
| Static initializer calls a tiny function out of line although its class is inline | The inline constructor calls a member that is defined later in the file | `T() { Clear(); } void Clear();` in the class, and `inline void T::Clear()` after the objects |
| Stores of one object are out of declaration order | The constructor assigns in its body. An initializer list always runs in declaration order | Use the list for objects in order, body assignments for the others |
| `addi r9,rThis,off; mr r3,r9` before a call on a member | The member is a sub-object whose own constructor makes the call | `Direction(float, float, float) : ... { fn(this); }` |
| `volatile` was needed to order stores in a static initializer | It was hand-written initialization code | Real global objects. The scheduler then gives retail's order |
| Retail symbols split one object into several | The splitter cut at addresses used elsewhere | Merge them in `symbols.txt` and index the object in the units that use the inner names |

## Look outside the function: constants, PS2 code, deleted code (2026-12-22)

Evidence: [fog](../units/fog/index.md), [x_memory_heap](../units/x_memory_heap/index.md). In both units, large sweeps of
the visible code failed because the missing statement leaves no instruction behind.

| Symptom | Cause | Lever |
|---|---|---|
| All instructions match, but the constants of one function are in another order | The compiler stores a constant when it first meets it | A constant that comes too early was a named local: `const float kTolerance = 0.1f;` at the top. It loads exactly like the literal |
| Only scratch registers differ in one block | A statement that the compiler deleted, such as a store of a value back to its own address | Look for a setter that writes two members: `SetColor(m_DesiredColor)` stores `m_Color` and `m_DesiredColor` |
| The instruction order is right except for two address loads, and registers are swapped, also in the next loop | A first store that the compiler deleted because the same variable is set again later | Add one extra store at a time: `arena_free = 0; ... arena_free = 0x7FFFFFFF;`. Rank variants by order alone first, ignoring registers |
| The frame is 8 bytes too large, and a local is reloaded right after its null test | Unreachable code after a `return`, with a loop in it. Its stack slots and loop notes survive, its instructions do not | Copy the retry loop of the sibling function after the `return` |
| `volatile` was needed to order the stores of a setter or constructor | The scheduler moves the last store of a run to the front | Real members in declaration order, no `volatile` |
| `volatile` was needed to load a vector end pointer twice: once for the loop test, once for the last element | The loop used inline `begin()` and `end()` members | `while (v->end() > v->begin()) { item = v->back(); ... }` with `x_std::vector` from `game/x_vector.hpp`. The operand order matters: `begin() < end()` swaps the two loads |
| `volatile` was needed to reload an iterator after a retry loop | The loop was written with `goto` | `while (1) { ...; if (it == end) { ...; continue; } break; }`, then pass the iterator directly |
| A single shared store after an `if/else` (`b L; ...; L: stfs`) is duplicated in ours | The conditional was assigned straight to memory | Assign it to a local first, then store the local |
| A block of constants that no function reads | Functions that the retail linker removed | Compare with the PS2 function list, then name them `extern const` in order |

**Read the PS2 build early.** `analysis-notes/runs/root-data/vexx_ps2_funcs.tsv` lists every PS2 function with its address. That
compiler (CodeWarrior) inlines less, so its calls show the original helpers. `tools/names/ps2_disasm.py <name>` prints one function.

## Inline copies, tie-breaks and shared constants (2026-12-22)

Evidence: [fn_80227A94](../units/fn_80227a94/index.md), [resource_pak_release](../units/resource_pak_release/index.md),
[fn_8022b8e0](../units/fn_8022b8e0/index.md).

| Symptom | Cause | Lever |
|---|---|---|
| Two scratch registers are swapped, and one copy of a parameter is scheduled one place early | The parameter is a pointer in our source and an integer handle in the original | Read the PS2 signature. Take `unsigned int handle` and copy it to a typed local first |
| Retail keeps a condition in `cr4`, ours saves it in a general register with `mfcr` | Two pseudos have equal priority. The tie is decided by their numbers, which follow the size of the gcse hash table (half the instruction count, made odd) | Change how many register copies exist, not the visible code: loops in place or in a helper, parameters by value or by reference, plain pointers or iterator objects. Unused locals and wrapper calls change nothing |
| The start pointer of a copy loop adds its operands in the other order | `T* p = base + n` names the result directly. A constructor or helper argument goes through a temporary | Build it as an iterator object: `const_iterator from(last + n);` |
| The unit is byte exact but owning its `.rodata` gives "Cyclic dependency encountered while resolving link order" | A shared inline copy: its code is placed after all files, its constants stay with the file that made it | Float or string: `extern const`. A constant that the compiler makes itself: a `"rodata"` entry in `tools/sym_fixups.json`, which is checked against the retail image |

To see the tie, compare `;; N regs to allocate` in `x.i.greg` and the `PRE: redundant insn` order in `x.i.gcse` for a
variant that is right and one that is wrong.

## C runtime: formatting code and prebuilt libraries (2026-12-22)

Evidence: [crt_format](../units/crt_format/index.md), [older library compiler](../sessions/2026-12-22-older-library-compiler.md).

| Symptom | Cause | Lever |
|---|---|---|
| Float constants load with different registers or order although the values are right | The constants are `extern const` symbols in our source and literals in the original | Use literals and give the unit its `.rodata` range |
| `crclr 4*cr1+eq` before a call to `__udivdi3` or `__umoddi3` is missing | The compiler's own library call sets it, a normal prototype does not | Write `a / b` and `a % b`, and map the names in `tools/sym_fixups.json` |
| A two-byte array filled with two stores becomes one `sth` | The array is 2-aligned and the stores are merged | Try a size of 3: it also moves the frame offsets |
| Many small scheduling differences in libm or libgcc code that no source change removes | Another compiler build made the library | Check the session note before you spend time on it |
| Constant arithmetic such as `256 * 256 * bpp / 8` is emitted as shift, sign test, `addi 7`, `srawi`; ours folds it to one shift | The constants arrive as inline parameters or locals, after the front end has folded | Move the call into an inline helper with the values as parameters (`GC_Font`) |
| Only the order of `mr r3` and the other argument moves before a call differs | The callee is declared `void` but returns a value that the caller ignores | Declare the real return type (`char* x_strncpy`, `s32` seek); three functions of `GC_MemoryCard` |
| `cmpwi cr7,r3,-1; beq cr7` before a `switch`, and cr7 is used again inside its compare tree | The value is tested before the `switch` and is also one of its cases | Keep the early exit and add the value to the matching case group (`fn_800089A8`) |
| `li r0,1; cmpwi r0,0; beq` around the last call of a function | A constant local tested directly folds away | Set the flag at the top of the function, before a large `if/else`, and test it after (`fn_80004CC0`) |
| Small functions, `main` included, come after the static initializer in retail | The unit was probably built with `-finline-functions` | Evidence only: the flag needs the project owner's approval. See `units/gc_engine/index.md`. Most of the game was probably built so, but the flag breaks units and improves no open function: [`2026-12-25-inline-functions-flag.md`](../sessions/2026-12-25-inline-functions-flag.md) |
| Two equal constants stay in separate, consecutive registers and are stored to two adjacent words (8-byte aligned), where ours shares one | One 64-bit constant is a register pair; equal 32-bit constants would be merged | Declare one `s64`/`u64` field instead of two words (`GC_MemoryCard`, `fn_80008508`) |
| A few constants of a stripped function sit after the constants of the last real functions | Pools of late functions are written after all named data, so an array comes out too early | Stand-in functions in `.stripped`; needs the project owner's approval for each unit (`units/gc_engine/index.md`) |
| Frame 8 bytes too large, saved registers one lower | A constant struct or a matrix is declared at the top of the function | Declare it just before its first use, so its initializer is not live across the earlier code (`fn_800056FC`) |
| Loads through a walking pointer stay in order with stores to globals; ours moves the loads up | The pointer was assigned a second time, so the alias analysis has no base for it | Walk part of the data with a second (byte) pointer and assign it back (`fn_800063A8`) |
| `cmplwi`-free range test that ours folds to `addi` + `cmplwi` | The original is a `switch` with consecutive cases | `switch (x) { case A: case B: break; default: ... }` (`GC_Input`) |
| The object does not change after a rebuild, with no message | An `__asm__` label with `::` stops the assembler, exit code 0 | Use a safe name and `tools/sym_fixups.json` |

## Named constants, inline members and masks (2026-12-22)

Evidence: [jinxed_game](../units/jinxedgame/index.md), [jinxed_level](../units/jinxedlevel/index.md), [mascot_saved_game](../units/mascotsavedgame/index.md),
[level_entry_tasks](../units/level_entry_tasks/index.md).

| Symptom | Cause | Lever |
|---|---|---|
| Retail tests the same flag twice (`cmpwi rX,0; bne` before and after a guarded call); ours jumps straight to the body | `bool popup = false; if (!world && f()) popup = true;` lets jump threading remove the second test | `const bool popup = !world && f();` (`Setup__12CJinxedLevelFv`) |
| The `lis` of a float argument sits before earlier calls and its base is in a saved register | The constant has a name in the source, before the call | `const float scale = 16.0f;` and pass `scale` |
| Two dead `mr` copies in a run of `unsigned`-to-`float` conversions have swapped registers | `x & 255` is an `and` pattern, other channels are bit-field extracts, and the first scheduler treats them differently | Write every channel as shifts, `(rgba << 24) >> 24`: the final instruction is the same `clrlwi` |
| Stores to a color or vector go through a saved address, the last member first | The values pass through an inline `Set(float, float, float, float)` | Give the class a `Set` overload that takes the packed source |
| `li r,1; cmpwi; li r,0` for a null test | An inline member with a flag; `? true : false` folds | `bool x = true; if (!p) x = false; return x;` |
| `mfcr`/`rlwinm` of a bit test has an extra `xori` | `!(x & 1)` or `(x & 1) == 0` as the returned value | `if (x & 1) return false; return true;` |
| `andi.` result is kept and compared again later with `cmpwi cr7` | The masked value is stored in the condition | `if ((world = Flags() & 1) && ...)` |
| A list member's destructor is called with `li r4,0` | The list type derives from a class with a member `operator delete` | An inline empty destructor in a derived struct (`ActorHandles`) |
| A class temporary is 4-byte aligned where retail aligns it to 8, or a call that returns the class has an extra `crclr` | The compiler keeps a one-word class in an integer mode unless it has its own copy constructor | Declare the copy constructor (`string(const string&);`), and return the class by value |
| One array field in a loop is stored with `stwx` where retail has a pointer of its own; `.loop` says `giv ... not worth while, 73 vs 75` | The address of `a[i].field` is worth one unit, below the loop's instruction count | Store the field from a member function or through a reference to the item: the item address is one more instruction and pays for the reduction |
| A parameter's saved register is later the zero of many stores | The parameter is cleared after its last use | `delete settings; settings = 0;` |
| Function-local statics: value and guard addresses use the wrong saved registers | `static int` values are re-read; constant ones are not | `static const int length = f(text);` |

## Audio driver and platform layer (2026-12-22)

Evidence: [audio_driver](../units/layer2/index.md), [audio_platform](../units/audio_platform/index.md).

| Symptom | Cause | Lever |
|---|---|---|
| A value that is loaded, compared and then scaled before a call keeps its FPR (`fmuls f31,f31,f11`), ours scales into the register of the constant | The constant has its last use in that product, because the product is scheduled last | Compute another sum before the values that share the constant, and hold it in a variable that is set again later (`distance = x * x + z * z;` ... `distance = result`): its extra move raises the priority of its loads (`collision_subspace`) |
| One 4-byte stack slot that no instruction uses, before the address-taken scalars | A small object with a destructor in the outer scope: it lives in memory, and slots of 1-4 bytes are not rounded to 8 | A scope guard whose destructor makes the last call (`struct CDrawScope { ~CDrawScope() { DRAW_SetL2W(0, 0); } };`). An object inside an inline function gives an 8-byte hole instead (`fn_8016859C`) |
| The link fails with code 99 and no message after a unit takes over its `.rodata` | A gap of 4 bytes to the next owned range is taken as padding, so its label is undefined | Give those bytes to the unit that uses them, as a literal (`player_region_exit`) |
| `stwx rV,rB,rI`: the index gets r9 and the value r0, ours has index r0 and value r9, and registers around it rotate | The base register is not flagged as a pointer, so the index counts as a possible base and cannot use r0 | Get the object pointer from a one-pointer holder class that an accessor returns by value (`CRefereePtr Referee() const { return m_referee; }`, then `CReferee* referee = level->Referee();`) (`fn_8019C594`). To test the idea, use an `unsigned` base in a scratch file |
| One function with a saved FPR has a frame 8 bytes too small, its neighbours match | `-mps-float` is missing, and a wrong buffer size in a neighbour hides it | Test the flag before any shape. Suspect odd buffer sizes (260 instead of 256) |
| `ori rX,rX,8` where ours has `addi rX,rX,8`, in the size of a header plus an array | The size was written with `count - 1` | `sizeof(Pool) + (count - 1) * sizeof(Item)` for a struct that ends in `Item items[1]` |
| The size of an allocation is computed in both branches of the allocator test | The size is an expression in each branch, not an inline parameter | Write the conditional out: `!allocator ? new char[n * size] : allocator->allocate(n * size)` |
| `addi r9,obj,24; mr rN,r9`: the address of a member is copied for a loop | An inline accessor is called again in the loop | `object->Info()->type` at each use, no local pointer |
| `li r31,0` comes before the first test of a function that returns 0 | `int result = 0;` at the top, and the zero is shared with the stores | Declare the result first and return it, also when it never changes |
| The address of a global is formed late and kept for two calls | A pointer local, set after the values are computed | `AudioTime* now = &m_FrameTime; f(now, a); g(now, b);` |
| `lha`/`sth` in the copy of a short member, ours has `lhz` | The value goes through an `int` | A setter with an `int` parameter, or an `int` local |
| Range test with shared tails | Two nested tests, not one combined `||` | `if (start < end) { if (p >= start && p <= end) x = true; } else { if (p >= start || p <= end) x = true; }` |
| `cmpwi 0; bgt; li 1` for "at least 1", ours has `cmpwi 1; bge` | `?:` is folded to a maximum | `int n = copies; if (n <= 0) n = 1;` |
| A frame has 8 bytes that no instruction uses, and fewer tests are moved out of a loop | A float-to-int conversion that the compiler deleted: its stack slot and its weight in the loop stay | Look for a value that is computed and not used (`PlatformSet3DSampleModulatorValue`, still open) |
| A load from a small-data global comes before the copy of the parameter | The global is `volatile` in the SDK | `extern volatile int __OSCurrHeap` (`lbl_8031FF80`) |
| One `addi rN,rM,offset` of a member address is one or two stores too early in a constructor | The stores of a free function `T* f(T* self)` are all in one statement list; members with their own constructors are expanded separately | Write a real C++ constructor, with an inline constructor for the first member and the other member in the initializer list ([engine_actors_animations](../units/engine_actors_animations/index.md), `fn_8020D034`) |
| `while (list.last > list.first)`: retail loads `last` again at the start of the body, ours reuses the register | A local reference to the list lets the compiler see one address | Pass the member itself to small inline functions (`IsEmpty(self->list)`, `Back(self->list)`) (`fn_8020D0B0`) |
| Small functions come after all others in `.text`, but their strings sit between those of earlier functions | They are deferred inlines: strings are written when the function is parsed, code and float pools when it is emitted | `inline` after `#pragma implementation` + `#pragma interface`; place each group in the source by its strings. A function with its own `static` variable is never deferred: use a file static (`audio_platform`) |
| A string comes before the strings of all functions that use it | It belongs to a small inline helper that is parsed earlier | `static inline` helper around the call, at that place (`OpenForReading`, `SystemAllocate`) |
| One store or `li` is one place too early at the end of a block, and `return -1` follows | The function has an early return, not an `if` around the body | `if (started) return -1; ... return -1;` (`fn_80148EC0`) |
| A member address is made late and copied, but ours keeps one header pointer from the start | The source keeps the object in a local, not the header | `ItemObject* object = instance->object;` before the other locals, then `object->Info()->x` at each use (`fn_8014A50C`) |
| Registers rotate in a function with several loops, or `bdnz` where retail has `addic.; bne` | One function-scope counter is shared by the loops | `int j;` at the top, `for (j = 0; ...)` in each loop (`fn_8014A250`) |
| An `mr` copy of an index or pointer that ours removes | The address of the variable is passed to an inline function | `static inline void SelectCopy(T* self, int* index)`, called with `&index` (`fn_80149028`) |
| Argument moves before a call are in the wrong order | The callee has another return type (`void` or `int`) | Try the return type of the callee and of the calls just before it |
| `subfc; adde.; xori` for a comparison that is used twice | A `bool` local that is tested and then stored inverted | `bool ended = a >= b; if (!ended) {...} else result = !ended;` |
| Two exits of an `if` chain set the same result | Retail tests in another nesting | `if (mode != ENDED) r = 1; else if (...) ... else r = 1;` instead of a combined condition (`fn_8014A250`) |
| CodeWarrior: a `volatile` register is read before the write of another one, and no expression form gives it | 1.2.5n reorders accesses to different `volatile` registers, so the disassembly's order is not the source's | Permute the statements first, before any change of expression (`fn_8014E89C`: the volumes are set before the control register) |

## Animated mesh base: levers (2026-12-22)

From `hud_ui_overlay_suite` (43/43). See its [`index.md`](../units/hud_ui_overlay_suite/index.md).

| Symptom | Cause | Source lever |
|---|---|---|
| In a long initializer, the last store of each constant (-1, 0, 1.0) comes too early in ours | `sched1` prefers an instruction where a register dies. In retail the register was still in use at that point | The original writes some members twice. Read the PS2 code of the function: it keeps those stores and their order. Do not guess them (`fn_802092D4`) |
| Callee-saved registers and `cr3`/`cr4` differ around `new[]`/`delete[]` | Stores to the pointer after `delete[]` were removed late, but counted for the allocator | `delete[] list; list = 0;` also for local pointers (`fn_8020ABB4`) |
| Only two hoisted stack addresses are swapped (`addi r23,r1,384` / `addi r24,r1,388`), with equal refs and live lengths in the `.lreg` dump | Equal priority goes by pseudo number. GCSE numbers hoisted expressions in hash order, and the size of the hash table depends on the number of instructions | Change nothing near the addresses. Try natural rewrites elsewhere in the function that add or remove an early instruction, such as a `short` variable or a second conversion |
| The operands of the `add` for `&list[index]` as a call argument are swapped | The address is computed as an inline parameter | Put the call in an inline function that takes `list[index]` as a `const T&` (`fn_802097B8`) |
| The argument slot of a by-value iterator is before the result slot in the frame | The callee takes the iterator by value, not by `const&` | Declare it as in the PS2 name (`fn_80208D58`) |
| A second vector reuses the stack slot of the first and is stored without a pointer | Two variables in separate scopes | Put the first one in its own block (`fn_8020B668`) |
| An `mr` copy of a data pointer in `data ? data->count : 0` | The two forms of the test give different copies | `int count = 0; if (data) count = data->count; return count;` (`fn_8020B34C`) |

## Camera behavior: stack slots and references (2026-12-22)

From `camera_behavior_follow` (51/51). See its [`index.md`](../units/camera_behavior_follow/index.md).

| Symptom | Cause | Source lever |
|---|---|---|
| Members of a large stack object are stored through a register (`stfs f0,4(r30)`), ours use `r1` offsets | The code works on a reference to the member | An accessor that returns a reference: `space.Box().Set(center, radius)`. A constructor or a direct `space.box.Set` uses `r1` |
| The reverse: an int copy of a vector uses `r1` offsets, ours goes through a register | The copy is in an inline function, where the address of the argument is substituted | `inline void Reverse(vector3& out, const vector3& a) { out = -a; }` (`fn_802176C8`) |
| A buffer has its own slot, but in retail it overlaps earlier vectors | `combine_temp_slots` joins free neighbours, but the joined size is the sum of the real sizes (12 bytes per `vector3`, not 16) | Make the buffer smaller than that sum (`char text[32]`, `fn_802148B0`) |
| A free slot is skipped and a later vector gets a new one | The first user of a joined slot takes 16 of its bytes, and a rest of 8 is too small for a vector | Do not add dummy variables. Declare the vectors that are used in both branches before the `if` (`fn_80216BA4`) |
| Two vectors are in slots that a branch does not use | They are declared at function scope | Move the declarations out of the branch; the same holds for a `float` that has one register in both branches |
| All orders of the argument loads for one call give the same wrong schedule | The parameter order of the callee is wrong. The registers do not show it, because float, int and pointer arguments are numbered apart | Use the PS2 name of the callee: `FloatBlend__FffRffi` is `(float, float, float&, float, int)`, not `(float*, int, float, float, float)` (`fn_80215500`) |
| `addi r4,r1,N` right before a call, ours has `mr r4,rN` and two swapped callee-saved registers | The call is in an inline function with a `const T&` parameter | Wrap the call (`Place(self, best)`, `fn_802148B0`) |

## Water mesh and follow camera: addresses, signatures and constant order (2026-12-22)

From `water_mesh_simulation` (59/59). See its [`index.md`](../units/water_mesh_simulation/index.md).

| Symptom | Cause | Source lever |
|---|---|---|
| Retail has `add r9,w,w; lhzux r0,r9,base` (or `add r9,r9,base; stw; lha`), ours has `lhax` and a separate `add` | The address is taken through a by-reference parameter, so the offset and the sum share one pseudo and cse cannot fold the sum into the load (read from the RTL dumps) | Pass the element to an inline function as `const T&` and take its address there: `MoveTo(*(center + w))`. For the row above, `*(center - w)` matches and `center[-w]` does not (`IsRealVertex`, `fn_8020D980`). An integer cast also gives the bytes, but it is a fakematch |
| `li r4,0` and `mr r3,rN` are swapped before a call | The callee was declared `void`, but it returns the object | Give it its real return type; `operator=` returns `*this` (`fn_8020EB00`) |
| Two FPRs are swapped around a division, and no reordering of the expression helps | The divisor was computed before the dividend | Name them in that order: `range = b - a; over = v - a; 1.0f - over / range` (`fn_8020F628`; about 630 other forms failed) |
| The constant pool order is wrong, or a `lis` comes too late | A constant enters the pool, and its address is loaded, where the source first uses it | Name it earlier: `const float push = 0.1f;` before the test or call (`fn_802111F4`, `fn_80212A38`) |
| 0.0 is in the pool before the first constant that the code needs | A variable is initialised at its declaration and assigned again on every path | `float speed = 0.0f;` (`fn_802126EC`). Use it only for a variable that the function really has, never for an added one |
| Load and store of `member += v` are scheduled differently | The original worked on a reference | `vector3& total = self->movement; total += v;` (`fn_802111F4`) |
| Fields of a stack object are stored through a pointer, retail uses `r1` offsets | The constructor writes through `this` | Leave out the constructor and set the fields on the local (`CCollisionSubspace`, `fn_802111F4`) |

- **`verify_unit.py` and constants:** functions that use the unit's own constants stay FAIL until the whole `.rodata` section matches (22/59 rose
  with no code change). Compare the section bytes before you change their code.
- **Compiler-numbered `.bss` symbols:** a function-local static and its guard are `name.N` and `_.tmp_0.N`. N changes when a declaration is added
  before the function, so read the new numbers with `objdump -t` and update `tools/sym_fixups.json`.
- **Removed debug drawing:** a debug branch that builds colours, points or text and does nothing with them needs no empty `DrawLine(...)` function.
  Keep the values as plain locals: `xcolor lineColor(255, 0, 0);`. The colour constructor's byte stores stay in the code, as in `fn_80166250`.
  Keep a call whose result is dropped too: `vector3 point = SourcePosition(...)`. Exact in `fn_80213590`, `fn_802148B0`, `fn_80215F30` and
  `fn_802164E0`. Deleting the values makes them 12 to 40 instructions short; copying every vector argument makes them too long.
- **Test without a call:** after you restore a source file, `touch` it. A restored timestamp leaves the old object in place, and `verify_unit.py`
  then scores the wrong code. Check also that the test version compiled.
- **Comparing disassembly text:** make branch targets relative to the function's own start on both sides. Otherwise a size change in an earlier
  function shows up as false differences in the later ones.

## Pins and barriers replaced by real classes (2026-12-22)

All nine units that needed `register ... asm("rN")` or empty constraints match without them. In each, the pin replaced something real that was
missing. Full list, with the exceptions that stay: [`2026-12-22-exception-recheck.md`](../sessions/2026-12-22-exception-recheck.md).

| Symptom | What was missing | Source lever |
|---|---|---|
| A function stores a table address at 608, then destroys things and passes its second argument to another function | It is a destructor that the compiler wrote | Declare the members and the base class, and write `Arena::~Arena() {}`. Declare another virtual function first, so that the table stays in its own file (`fn_801a001c`, `fn_8019b670`) |
| `addic. r0,rN,984` and a loop that counts down over 12-byte objects | An array member with a destructor | `safe_ptr<CActor> actors[4];` |
| A zero byte is stored on the stack and its address passed, with a second byte for the result | An empty function object, built with `Destroyer<T>()` and returned by value from `for_each` | A class **without** a constructor, passed on by an inline function that takes `const Function&` (`fn_8019b670`) |
| A value is loaded into an argument register before a null test, then a call follows that seems not to use it | The callee has one more parameter | Look at other callers of the function, and pass it (`fn_80193748`) |
| The same null test is repeated, with `li r0,0` each time, and one pointer copy | An inline accessor | `int Kind() const { return IsNull() ? 0 : mode->kind; }` in every comparison (`fn_801b2c84`) |
| `addi rA,rB,10; addi r3,rA,9` where ours gives `addi r3,rB,19` | The variable was changed in place | `count += 10;` on the parameter of an inline helper (`x_string_reserve`) |
| A global is loaded before two stores that come first in the source | It was read earlier | Read it into a local before the stores (`x_string_reserve`) |
| An argument computed in place comes one instruction too early (`subf r5` before `mr r4`), and every form after the call gives the other order | The value was computed **before** an earlier call. combine does not move an insn across a call (`can_combine_p`, `last_call_cuid`), so it stays separate, gets a higher priority, and the scheduler still places it after the call | Move the computation above the call: `uint extra = count - length; reserve(count); fill(data + length, value, extra);` (`x_string_resize`) |
| Retail repeats `addi rN,r1,40` for each use of a local object; ours keeps its address in a callee-saved register | The address went through a pseudo that the loop pass hoisted | Use the object through its own inline methods (`packed.Set(in)`), not `f(&packed, ...)` (`collision_octree_load_faces`) |
| A pointer from `new T[n]` is copied to its register before the constructor loop in retail, after it in ours | Ours changes the pointer itself (`p++`), so the result of `new` is a second variable | Index it: `faces[i]`. The loop pass makes the walking pointer after the guard of the loop, and it can share the register |
| `mr r4; addi r3; li r5` against `mr r4; li r5; addi r3`, with an increment after them | The increment was in the loop body or in the argument (`in++`) | Put it in the loop header: `for (...; ++i, ++in)` |
| A zero has its own callee-saved register, while a counter that starts at 0 has another one | The counter is set later in the source, so cse did not merge them; the scheduler moves its `li` up | Declare `int block = 0;` right before its loop |
| Object with a member size that is not its stack size (`mulli rN,13`, but 16 bytes apart on the stack) | A packed file record | `struct { char bytes[13]; }` and pointer arithmetic on it |

## CodeWarrior: levers from the THP decoder (2026-12-22)

Each made its function exact in `sdk_thp_dec` (GC/1.2.5). Details: [`units/sdk_thp_dec`](../units/sdk_thp_dec/index.md).

| Symptom | Source lever |
|---|---|
| A loop over blocks differs in the index arithmetic (`fn_80219634`) | A `u8` loop index and `&buffer[i * 64]` |
| Two saved special registers are in the wrong order (`fn_8021A420`) | Declare both in one declaration at function scope |
| Fields of one byte, such as a table class and number, differ (`fn_80219C8C`) | Two `u8` locals, and the index built in two steps |
| The additions of an address are in another order, and no pointer form gives it (`fn_8021A1D4`) | Add as integers: `*(u8*)(code + valPtr + (s32)values)` |
| Registers differ in a function that inlines an asm helper (`fn_8021A52C`, `fn_8021BFB4`) | The number and order of locals, parameters and parameter copies in helper and caller decide them. Try copies such as `in = source` |
| A loop-invariant value and an address are in each other's saved register | A plain expression in the loop (`idctWidth = width / 2`) ranks before the address, a named local after it (`fn_8021DA40`) |
| Pointer registers in short code after the inlined blocks are one too high (`fn_8021DA40`) | Read the count into a variable that already exists (`x`), and re-read the global into one named pointer for the next statements |
| One inlined copy of an asm helper has a wrong pointer register, and each fix breaks another copy (`fn_8021DA40`) | Two helpers with the same code: change the declaration order, or pass an index instead of the pointer, for only some of the calls. Test every assignment |
| In code partly in asm, a "temporary" is always in the register of an asm variable | That code was probably in the same asm, with that variable. Assembly still needs its own approval |

## Collision results and packed records: levers (2026-12-22)

Details: [`units/collision`](../units/collision/index.md), [`units/collision_octree_records`](../units/collision_octree_records/index.md).

| Symptom | Source lever |
|---|---|
| A constant stays in a callee-saved FPR and is used again after an `if`/`else`; ours loads it a second time after the join | Write the second use in **both** branches (`if (a) { v = x; v.Normalize(); } else { v = y; v.Normalize(); }`). cse follows a path into each branch but stops at the join, and jump optimization merges the equal tails later (`CalculateUnitTangent`, 156/156) |
| Two vector temporaries have each other's stack slot | Name the first one |
| Byte loads of a packed little-endian field are in another order | Read all 32 bits and mask or shift the result; unused bytes disappear (`fn_8011DA38`) |
| The compiler writes no object and gives no message (`ngcas` exits with 138) | A function **defined** in the file has an `__asm__("name")` label: the size label gets a `*`. Use labels on declarations only, and `tools/sym_fixups.json` for definitions |

## Small camera behaviors and part lists: levers (2026-12-22)

Details: [`units/camera_behavior_vector`](../units/cameravectorbehavior/index.md),
[`units/camera_behavior_point_attract`](../units/camerapointattractbehavior/index.md),
[`units/collision_geometry_parts`](../units/collision_geometry_parts/index.md).

| Symptom | Source lever |
|---|---|
| Retail stores a copied vector straight to `8/12/16(r1)`; ours goes through a pointer | Copy it through an inline accessor that returns by value: `vector3 CopyOfPosition() const { return m_position; }` |
| The result of a call that returns a vector is read from its stack slot directly, and its slot comes after the one of the argument | Name the argument, copied from an inline function, and pass the result to an inline setter that takes it by value (`fn_8011A864`) |
| The last use of a pointer is in r3, but nothing follows that needs r3 | The function returns it (`AddPart`) |
| A float argument is computed before an integer argument that comes first in our prototype | Floats and integers use separate registers, so the prototype can have them in the other order. Swap them (`fn_80118D9C`) |
| Property parser, `li r31,0` after the first call, saved registers rotated | `int found = 0; if (a) found = 1; else if (b) found = 1; return found;` (`fn_8011A8F0`) |

## Gameplay and scene code: levers (2026-12-23)

From eleven span 1 units and ten span 2 ranges. The scores were measured by the agents that found the levers. Where the text
does not name a pass or a dump, the mechanism is inferred. The linked notes have the templates and more levers.

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| Two `switch` cases have the same cast-and-test code; in the earlier one retail ends with `mr. r3,rX`, ours tests `r3` with `cmpwi` | One variable declared before the `switch` and assigned in each case. Its last use is after the first case, so cse keeps the copy (read in the `-ds` and `-dg` dumps; section 2.1 for a named variable) | [`fn_80162cdc`](../units/fn_80162cdc/index.md) 150 → 153/153 |
| Same code, but saved registers are permuted, and a branch jumps straight into a short tail that another path falls into | Write the assignment in both branches (`if (a) { if (b()) x = y; } else x = y;`). `REG_N_REFS` is counted before `jump2` merges the tails | [`fn_8019fbc0`](../units/fn_8019fbc0/index.md) 118 → 140/144 |
| One address is computed, tested and overwritten, with the test on the other arm in ours | The second arm of `?:` is computed first: `!p ? a : b` gives `b` first | [`fn_80164168`](../units/fn_80164168/index.md) 1089 → 1093/1093 |
| A box or vector is filled through a second register, and the source is read again for each field | An inline member function that takes the centre by reference | [`fn_80164168`](../units/fn_80164168/index.md) |
| A returned vector is read as `0(r31)`, `4(r31)`, `8(r31)` | Bind the result to a reference: `const vector3& forward = ForwardInWorld(actor);` | [`fn_80166940`](../units/fn_80166940/index.md) |
| A local object's member is read as `4(rN)` after a call, ours as `N(r1)` | Pass a named reference to the inline (`ActorArray& actors = space.actors; Search(actors);`). For the reverse, copy in an inline setter | [`fn_80166940`](../units/fn_80166940/index.md) |
| A global float is loaded before stores to stack vectors | It is a member of a global vector. Declare the whole object and use `.y`: a scalar at a fixed address does not depend on struct stores (`alias.c`) | [`fn_8017383c`](../units/fn_8017383c/index.md) 5 different → 0 |
| `lis rX` of a constant is before a call and its `lfs` after it | `const float limit = K;` before the call or just before the `if`. A plain `float` loads the value at once | [`fn_8017383c`](../units/fn_8017383c/index.md), [`fn_8015b634`](../units/fn_8015b634/index.md) 382 → 384 of 386 |
| The array offset is added to the index first (`addi rN,rN,156`), ours hoists `self+160` out of the loop | Use a reference to the element: `const CSlot& slot = self->m_slots[i];` | [`fn_8015b634`](../units/fn_8015b634/index.md) 357 → 382 of 386 |
| A float constant is one bit away from the short decimal | It was a product of two literals (`0.79f * 0.09f`), folded in single precision | [`fn_8015b634`](../units/fn_8015b634/index.md) |
| The address of an event local comes first in the argument setup of a virtual call | Give the event struct an inline constructor (mechanism inferred). `fn_801a18cc` has the other order without a constructor | [`fn_801a1028`](../units/fn_801a1028/index.md) 550 → 553/553 |
| `crclr` before a call that returns an 8-byte object through `r3` | The class has no copy constructor of its own. Use a real return type; no `(T* out, ...)` declaration is needed | [`fn_801b8430`](../units/fn_801b8430/index.md) |
| Hoisted `addi rN,rBase,off` instructions are in another order | GCSE inserts them in the order of first use. Bind the member reference where retail's order puts it | [`fn_801b8fd4`](../units/fn_801b8fd4/index.md) 534 → 545 of 628 |
| A shared 0.0 sits in a general register, and a distance test loads its fields in another order | The inline distance helper takes the two actors, not two `const vector3&` (reason not looked up) | [`fn_801bb990`](../units/fn_801bb990/index.md) |
| Retail keeps an `fmr` copy of a product before a test | The same operand order in both places: `gcse` treats `a * b` and `b * a` as different | [`cvexxtextmessage_render`](../units/cvexxtextmessage_render/index.md) |
| No object, no message, exit code 0 (or `ngcas` crashes); or error 42 with labelled destructors | Do not put an `__asm__` label on a function that the file defines, or on a destructor. Rename it in `tools/sym_fixups.json` | [`cvexxtextmessage_render`](../units/cvexxtextmessage_render/index.md), [materials_paths](../units/scene_materials_navigation_suite/2026-12-23-materials_paths.md), [materials_textures](../units/scene_materials_navigation_suite/2026-12-23-materials_textures.md) |
| Frame 8 bytes too small per saved FPR, but the saves are plain `stfd` | `-mps-float` can still be the reason. Test it again after a rewrite: a sweep on an old draft gave the wrong answer | [`fn_80164168`](../units/fn_80164168/index.md), [`fn_801bb990`](../units/fn_801bb990/index.md) |
| `lwzx rD,base,index` has its operands swapped | Index through an inline `operator[]` that returns a reference | [level_front](../units/scene_level_management_suite/2026-12-23-level_front.md), [materials_paths](../units/scene_materials_navigation_suite/2026-12-23-materials_paths.md) |
| `used & (1 << i)` becomes `sraw; andi.` | `static int Mask(int n) { return 1 << n; }` keeps `slw; and.` | [level_front](../units/scene_level_management_suite/2026-12-23-level_front.md) |
| A member's address stays in a register (`addi r9,r3,212`, then `4(r9)`) | Reach its fields through its inline methods, not `level->list.first[i]` | [level_tail](../units/scene_level_management_suite/2026-12-23-level_tail.md) |
| `if (A) return 1; return B();` is 4 bytes short | `int result = 0; if (A) result = 1; else result = B(); return result;` | [materials_links](../units/scene_materials_navigation_suite/2026-12-23-materials_links.md) 34 functions |
| `srwi; mulhwu; srwi` where ours has `mullw; srawi` | Unsigned division: `static_cast<unsigned int>(bytes) / sizeof(T)`, not a pointer difference | [swoosh_particles](../units/scene_effects_swoosh_runtime_suite/2026-12-23-swoosh_particles.md) |
| A division copies its operand first (`mr r9,r31`) | One variable per section instead of one `count` that four sections share | [swoosh_particles](../units/scene_effects_swoosh_runtime_suite/2026-12-23-swoosh_particles.md) |
| Range test `cmpwi 0; beq; blt; cmpwi 5; bgt` | A `switch` with `case 0` and `case 1` to `case 5`, not a comparison pair | [particles_tail](../units/scene_particles_link_events_suite/2026-12-23-particles_tail.md) |
| A member function pointer call is too short | The class must be polymorphic | [particles_tail](../units/scene_particles_link_events_suite/2026-12-23-particles_tail.md) |
| Three floats of a returned vector go straight into an object | Pass them to an inline setter of the object that owns the fields, not of a nested struct | [particles_front](../units/scene_particles_link_events_suite/2026-12-23-particles_front.md) |
| `addi rN,rBase,off` for a member comes after the first compare of a `switch`, ours before it | Do not bind the member to a reference. Use its inline methods in the `switch` and in the cases (`switch (m_mode.Kind())`): `gcse` adds the address at the end of the block, before the jump (`insert_insn_end_bb`) | [`auto_spin`](../units/autospin/index.md) 688/688 |
| `lis` of a constant takes a different register, and the first block copies a vector with other registers | A `const float k` at the top of the function shares the address for the whole function. Write the constant in the block that uses it | [`auto_spin`](../units/autospin/index.md) 18 lines → 0 |
| A constructor loads 0.0 before the integer zeros are stored | Use the literal `0.0f`, not an `extern const float` or a parameter. The zero of a constructor lies just after a header string or just before a property table, so it looks as if another file owned it | [`channel_change_behaviour`](../units/channelchangebehaviour/index.md), [`auto_spin`](../units/autospin/index.md) |

## Materials, navigation and post effects: levers (2026-12-23)

From the eight units split out of `scene_materials_navigation_suite`. Each lever made the named function exact. Only the first row was read in a dump; the other mechanisms are inferred.

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| After a call, retail has `cmpwi r3,0; lwz rN,0(rM); bne`, ours loads first. Two loops do the same thing to two lists | One iterator variable for both loops, not one per loop (next section) | `fn_8007C340`, `fn_8007C430` in [`post_processing`](../units/postprocessing/index.md) |
| Before a call that takes `r3 = &member`, stores or registers are swapped | Declare the callee's real return type: `x_std::string::operator=` returns the string, a constructor returns its object, `x_memset` returns `void*` | `fn_8006C578`, `fn_8006CB84` in [`link_events_part2`](../units/link_events_part2/index.md) |
| A float constant is loaded after earlier stores; ours loads all constants first | Put the literal in an inline member (`Zero()`, `ResetLimits()`, `SetInfiniteMass()`), not in the function, an argument or an `extern const` | `fn_8006D3C0` in [`link_events_part2`](../units/link_events_part2/index.md); constructor of [`basic_physics`](../units/basicphysics/index.md) (61 statement orders gave at most 6/26) |
| Two branches of a clamp share their stores in retail, ours has them twice | The same inline member lets `jump2` merge the tails | `fn_8007A734` in [`basic_physics`](../units/basicphysics/index.md) |
| `x = counter++` keeps a copy (`mr r0,r9`) and stores the counter first | `inline int nextId() { return counter++; }` | `fn_8007B84C` in [`post_processing`](../units/postprocessing/index.md) |
| Member addresses are formed as `addi r9,rS,16; mr r26,r9` | Use the members directly; named references change the order | `fn_8007BA64` in [`post_processing`](../units/postprocessing/index.md) |
| A second vector does not reuse a free 12-byte slot and lands 16 bytes later | It is the local of an inline function | `fn_80075FF0` in [`nav_data`](../units/navdata/index.md) |
| The loop is not rotated around an early exit | `return count;` instead of `break` in the inlined function | `fn_800756FC` in [`nav_data`](../units/navdata/index.md) |
| Constants of small functions follow those of later functions | Deferred inlines: `inline` after `#pragma implementation` and `#pragma interface` | [`nav_node`](../units/navnode/index.md) |
| The object has its own copy of a virtual table and destructor (`.gnu.linkonce`) that retail has once | Declare the class in a header that has `#pragma interface`, and define the destructor in the source | `CEffectUser` in [`post_processing`](../units/postprocessing/index.md) |

### A load that must stay behind the compare

PRE (`gcse`) puts the second `*item` after the compare, where retail has it. Then `sched` can move it up beside the call. Both instructions have priority 2, but `adjust_priority` in `haifa-sched.c`
raises an instruction that sets a register which is live at the end of the block and has only one set (`birthing_insn_p`, `REG_N_SETS == 1`). With one iterator per loop, each `*item` is a different expression
with its own register, so the load is raised to 3 and goes first. With a shared iterator, both loops use one expression and one register with more than one set. The priorities stay equal, and the compare wins.

```cpp
T** item;                                                   // not one per loop
for (item = first.begin(); item != first.end(); ++item) ...
for (item = second.begin(); item != second.end(); ++item) ...
```

To see the priorities, add `-dS -fsched-verbose-6` to the compile line (a hyphen before the number, not `=`). The dumps go to `$TMPDIR/<source>.*.TMP.sched`.

## Constructor store order: the last store goes first (2026-12-23)

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| In a run of zero stores through one base register, one store is far too early (`stfs f0,52(r9)` before `stfs f0,4(r9)`) and the rest are in order | That store is the **last** one in the source for this base register or value: move its assignment to the end of the group. For a vector, `z, y, x` (`SetAll`) and `x, y, z` (`Clear`) are told apart the same way | `fn_80111BE0` in [`platform_behaviour`](../units/platformbehaviour/index.md) 56/72 aligned to 72/72 |

The mechanism is inferred from the order, not read in a dump: the scheduler seems to prefer an instruction that ends the life of a register. The lever is
useful because it lets you read the original statement order from the retail code.

## Order of the two loads of a virtual call (2026-12-23)

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| Retail has `lwz r0,N+4(r9); lha r3,N(r9); mtlr; add`, ours has `lha; lwz; add; mtlr` (or the reverse) | The block of the call has more (or less) code after it. `lwz` goes first when `r0` is set again later in the same block. Look for a call or load that retail merged with another copy after scheduling, and check the target of the branch that ends the block | `AddTypeInfo` in [`actor_type_list`](../units/actortypelist/index.md): a missing `parser.next()`, 5 instructions off to 491/491 |

Read from the `-dR` dump: both loads have the same priority after reload, and `rank_for_schedule` then prefers the one with more dependents in the block. A
diff that hides branch targets does not show the missing call, so compare the targets too.

## Deleted statements leave a trace, vector operators, and constructor stores (2026-12-23)

Evidence: [light_manager](../units/light/index.md).

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| Two address registers (`addi r21,r1,120` / `addi r23,r1,136`) are swapped, nothing else | Their priorities in `global.c` are equal after rounding to an integer (`refs * log2(refs) * 10000 / live length`), so pseudo numbers decide. One more or one less instruction in their live range breaks the tie. See "Find the missing instruction" below | `fn_800DE324`, 5 differences to 0 |
| Retail loads `li r0,0` twice, ours keeps one zero in a saved register | A variable with more than one assignment is set to 0 between the two uses, so cse makes it the owner of the constant. A variable that is set once does not do it | `fn_800DE324`, 14 to 5 |
| Stack temporaries of a vector sum are in other slots | Write the sum with operators: `positions[slot] += Vector4(away * weight);`, not named locals and members | `fn_800DFE60`, 23 stack differences to 541/541 |
| Address of a local vector is kept in a register for its `y` and `z` stores | A constant passed to an inline constructor makes `integrate.c` store through `this`. `Vector3 v(0.0f, 0.0f, 0.0f)` gives the register; a constructor that sets `w(1.0f)` itself, `Vector4(const Vector3&)`, gives plain stack addresses | `fn_800DE324` |
| Float registers of a "smallest so far" loop are rotated | The variable is used again later in the function for another value (`length`) | `fn_800DE324`, 6 differences |
| A constant of a pool is before another one, code equal | Order of the declarations: the first use in the source makes the constant | `fn_800DF968` |
| `add r3,r3,delta; mtlr; blrl` through two loaded words, without a test of the index | Call of a pointer to member function of a class without virtual functions: `(this->*search)(...)`. Put the constant pointers in an array; a named single constant is folded and appears twice in `.rodata` | `fn_800E0CF4` |

**Find the missing instruction.** Dump with `-dl -dg`. The `.lreg` file gives the references and the live length of each register, so you can
compute which lengths give retail's order. `flow.c` adds `(use (const_int 0))` when a call is the last instruction of a block. It counts in the
live length and prints nothing. If a statement follows the call and is deleted later, the marker is not there. So a length that is wrong by
one can mean a deleted statement after a call. Changes in a function that is inlined twice always change the length by two and cannot be the cause.

## Variables shared between the cases of a switch, and pointers instead of references (2026-12-23)

Evidence: [skeleton_stream](../units/animationcompressor/index.md), [spring_system](../units/springsystem/index.md).

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| Similar `switch` cases: retail loads a value in one register and converts it in another (`lhax r7; xoris r0,r7`), ours uses one register. A scratch such as `andi. r7,r6,4` is also different | The values are variables declared before the `switch` and used in more than one case. Read the names from the registers: a variable has the same register in the cases that share it | `fn_800F9750`, 36 differences to 0 |
| A parameter is copied to its saved register too early (`mr r22,r7`), and the function walks through it | Walk with a second pointer: `const unsigned char* next = tracks;` | `fn_800F9750` |
| Only float registers and load order differ in a loop that changes two array elements | `T* a = &items[i]` instead of `T& a = items[i]` | `fn_800EE2F8`, 41 differences to 0 |
| The block that ends in `continue` or `break` is at the head of an endless loop | `while (true)` instead of `for (;;)` | `fn_800F94A4` |

**Why the shared variables matter.** `local-alloc.c` handles a register that lives in one basic block, and ties it to the result of the instruction where
it dies, so both get the same register. A variable set in more than one case is not local. `global.c` allocates it later and separately. The
values that stay local then take the first registers, and a scratch that `reload1.c` needs gets the first register that is free at that point.

## Large channel switches: levers from machine_connection (2026-12-23)

Evidence: [machine_connection](../units/machineconnection/index.md). For the rows with a count, the lever was undone in the matched source and measured again.

| Symptom | Verified source lever | Without it |
| --- | --- | --- |
| Two limits are loaded before the old value in some cases of a `switch` | Pass the number by reference to an inline function that calls a second one: `Apply(color.r, ...)` with `number = Applied(number, ...)`. `color.r = Applied(color.r, ...)` reads the number first | `fn_80105714` 2812/2818 |
| The result is in one register in all branches | One `result` variable and one `return` in the inline function. A `return` in every branch adds copies | `fn_80105714` 11,324 bytes, not 11,272 |
| Two integer registers swapped before a call with a clamped argument | Assign the clamp to the parameter first, then call | `fn_80105714` 2805/2818, `fn_8010A25C` 1937/1961 |
| The address of an object is made before the value for its setter | Put the value in a variable, then call the setter: `float red = Applied(...); fog.SetRed(red);` | `fn_80105714` 2731/2818 |
| `fmr` copy of an argument after a product | `x = ToRadians(value)`, an inline function that returns the product. `value *= k` stays in one register | `fn_8010831C` 813/819 |
| A constant appears earlier in the pool than its first use, and its address is made before a call | A local `const float size = 0.1f;` before the call. The front end folds its uses, but the declaration makes the constant | `fn_80103418` and `fn_801045CC` 8 bytes too long |
| A flags member is not read again before each test, or the result takes a second register | Choose per call: by reference (`ApplyEnvelopes(value, flags)`) reads the flags again; written out keeps `result` in one register | `fn_8010C100` 536 bytes, not 524 |
| `compare` tree of a large `switch` has another pivot | Empty cases count. Give every channel its case, also those that do nothing | not measured again |

**A constant that dtk does not relocate.** `range_check.py` prints FAIL, and the only different word is a `lis`: its `lfs` is in code that another case shares, so
dtk does not pair them. Add the `lis` to `add_relocations` in `config/GJXP51/config.yml` (type `ha`). This is a gap in the retail object, not in the source.

**A zero variable in `.data`.** Retail has `static int flag;` in `.data`, ours is in `.bss`: write `= 0`.

**A `.data` claim that is too large.** `Split ... overlaps` or a cyclic link order for `.data` can come from another unit's claim. List which code reads the range:
data follows the order of the code, so the readers show the true owner.

## Walks over packed lists: levers from AudioInstance (2026-12-23)

Evidence: [AudioInstance](../units/audioinstance/index.md).

| Symptom | Verified source lever | Without it |
| --- | --- | --- |
| Tests for neighbouring values stay separate (`cmpwi 129; beq; cmpwi 130; beq`), ours is a range test | Read the value through an inline function in each test: `object->Info()->type == 129 \|\| object->Info()->type == 130`. The front end merges two direct member reads | `AllPartsLoaded` 47/71 |
| `lwzx r3,base,offset`, and the offset grows by a saved step | A separate `offset` variable: `*(T**)(numbers + offset); offset += stride;`, with `stride *= sizeof(int)` as its own statement. An index expression becomes a pointer that is moved | `AllPartsLoaded` 4 bytes too long |
| The offset is computed early and copied (`slwi r0; ... mr r31,r0`) | A second variable for the loop: `int position = offset;` | `PlayInstancesAtStop` 228 bytes, not 232 |
| A pointer is in a saved register although no call follows its last use | A statement after the call used it and was deleted. Write the full computation, also the part that has no effect (here the item size, for item 0) | `GetProxyInstance` 29 instructions, not 30 |
| A member is read again in both branches of `if (!allocator) ... else ...` | A macro instead of an inline function, so that the argument is evaluated in each branch | destructor 49/63 |
| `andi.; mfcr; rlwinm` for one flag bit, ours is a shift and `xori` | Put the test in an `&&`: `status = state == 0 && !(flags & 8);` | `GetObjectStauts` 20 instructions, not 21 |
| Two constants for stores are hoisted out of a loop (`li r23,2; li r24,0`), ours are inside | Pass each constant through an inline function or constructor: `object->SetState(2)`. As a parameter it lives longer, and `loop.c` moves it | `StartPlayback` 866/1010 |
| Several 8-byte objects share one stack slot, ours have a slot each at the end of the frame | A named object: `DiskRequest request(this); AddRequest(request);`, not a temporary in the call | `UpdateInstancePlayStatus` 1401/1688 |
| An object is copied member by member (`lhz; sth`), ours 8 bytes at once | `operator=` written out in the class | registers move in four functions |
| `li r8,0` of an inline test is in its second block | `if (a) return true; if (b) return true; return false;`, not `return a \|\| b;` | 2 words for each use |
| `bl; cmpwi; li 0; beq; li 1`, ours has `li` before the call | `flag \|= f() != 0;` | `Set3DParameterModulatorValue`: 34 other forms gave at most 194/220 |
| A constant is in the pool before others, although it is stored after them or not at all | An inline function whose arithmetic was folded: `time.SetSeconds(0.0f)` with `* 1000.0f` in it. The pool keeps the place of the first use | constructor: pool 0, 1000, 1 |
| A `switch` tree has another root | Cases that do the same as `default` still count: write them | `Play` 165/194 |

## Which pass sees a value: levers from morph_targets and skeleton_stream (2026-12-23)

Evidence: [morph_targets](../units/morph_targets/index.md), [skeleton_stream](../units/animationcompressor/index.md).

| Symptom | Verified source lever | Without it |
| --- | --- | --- |
| First pass of a search loop: `lwz r0,0(base)` before `li index,0`, ours is `li index,0; lwzx` | Index a pointer (`ids[slot]`), not the array member (`entry.ids[slot]`). cse does not simplify a sum inside a load, only one that is computed first | `fn_800FBF80` 131/134 (about 300 other forms) |
| The same load is `lwz r0,4(entry)`, not `lwz r0,0(pointer)` | Set the pointer in an earlier block, so that cse does not know what it is equal to. gcse then joins it with the other copies of the address | 126/134 |
| `and; subf; extsh`, ours `and; extsh; subf`, and the raw value has the register of the result | In a bit reader: keep the position, skip, then shift and mask in the `return` | `fn_800F94A4` 165/171 |
| `add r0,delta,change` in a small loop, ours writes the sum into the register of `change` | Declare `change` once for two loops. A variable of one block shares its register with the sum | 167/171 |
| Two scratch registers are swapped in a block that makes two masks | Exchange the two statements (`low` before `sign`) | 158/171 |
| A member is copied to a second register (`mr r7,r0`) after a test, before it is used again | There was a label between the two reads when cse ran. Look for code that is compiled away: a loop or a test on a constant argument | `fn_800F94A4` 170 instructions, not 171 |

`range_check.py` and `d.py` write their object to `build/GJXP51/range/<source stem>.o`. Give each source its own file name when you run several at once, or they read each other's object.

## Particles and swooshes (2026-12-23)

Details and more levers: the notes in [`scene_effects_swoosh_runtime_suite`](../units/scene_effects_swoosh_runtime_suite/index.md).

| Symptom | Lever | Measured |
|---|---|---|
| Retail keeps the address of a returned iterator in a register for the next call; ours is 4 bytes short | Take the key through an inline accessor: `findNearest(KeyOf(entry), exists)` | `LoadMesh` 656 to 660 bytes, `fn_800A59DC` 372 to 376 bytes and exact |
| Vector floats load before the copy of a position, or a vector result is stored late | Read the member through a const-reference accessor (`Velocity()`) | `Render` 407 to 431/431, `fn_80096CF0` 929 to 989/1023 |
| Float registers rotated in an inlined vector helper | Use the accessor for one operand only | `fn_8009829C` 619 to 647/653 |
| `-max` computed again for the second clamp | Test the member, then copy it to a local inside the `if` | `fn_80096CF0` 989 to 1012 |
| Retail reads a list link, copies it and tests it again; ours keeps one variable | No local: repeat an inline getter in every condition | `fn_800A2130` 102 to 119/121 |
| Test of a flag that is always 0 stays in the code | Declare the flag at the top of the function | `Spawn__15CParticleSystem` 497 to 502/502 |
| Inline member is a call in ours, inlined in retail, and its own copy comes last in the file | `inline` definitions with `#pragma interface` and `#pragma implementation`, in the order of the original | `Spawn__15CParticleSystem` size 1740 to 455/502 |
| Functions follow the static initializer in retail, as with `-finline-functions` | First try `inline` definitions after `#pragma implementation` and `#pragma interface`, placed after the types of the file. No flag needed | `swoosh`: nine functions in order |
| A constant that nothing reads, between the constants of two late inline functions | Own `.rodata` only up to that constant, and read the few constants after it through their labels (`extern const float lbl_X;`), as in `sdk_gx_transform`. Works when no constant after it is made by the compiler itself. **Try this before you ask for a `.stripped` exception** | `particle_system` 26/26, matched without an exception |
| Two float registers swapped, all priorities known | Count the references. A condition with `?:` that selects between two results can be four branches with two equal pairs: merged code, but more references | `fn_800965C8` 176 to 215/215 |
| `lis` of a constant and the `lwz` after a stored quotient are swapped | Store in each branch: `if (a) x = b / c; else x = b / d;`, not `x = b / (a ? c : d)` | `fn_80099A58` 177 to 178/178 |
| An inlined helper's result is in a later stack slot than ours, with the same frame size | The helper has locals before it that it never writes | `fn_8009829C` 647 to 653/653 |
| A matrix copy through a local lacks one `mr` of the target address | Accessor by value into a setter by const reference: `SetExtraMatrix(spawn.Matrix())`, not a setter by value | `Spawn__9CParticle` 687 to 725/725 |
| Retail copies a pointer (`mr r11,r9`) before a chain of tests; one branch reads through the copy, a later branch through the original | cse chooses between two equal registers for each path: the copy wins when its last use is after the end of the path and after the last use of the original (`make_regs_eqv` in `cse.c`). Read the tested member first (`int type = m_pDef->...;`), then take the pointer (`def = m_pDef;`), use it in the first branch, and assign it again late in the last branch | `fn_80095FD0` 366 to 382/382. The place of the reads alone gives nothing (126 combinations) |
| Constants that nothing reads come just before the constants of the late inline functions | Named constants at the end of the file (`extern const float lbl_X[] = {0.0f, 1.0f};`): named data is written before the constants of late functions. If they stand *between* the constants of two late functions, own only part of the section (row above) | `swoosh` .rodata 272 to 320/320 |
| A pointer and a value loaded through it share an argument register (r6), although r0 is free | The pointer is also a call argument. Look for a missing argument in a nearby call, above all a printf-style format with a `%s` that nothing fills | `fn_800A9158` 169 to 181/181 |
| `fmr f30,f31` (a copy of a constant) at the start of the block after an inline function with a test; ours uses `f31` | The test had one more case, which compiles to nothing: a `switch` with an empty `case`. The PS2 build may have the function as separate code | `AdjustLineOfSight` in `MiniGameCameraBehavior` |
| `addi r9,r31,72` + `mr r28,r9`, with `r28` used much later | Write the accessor (`Position(this)`) out both times; a reference in a local gives `addi r28` | `AdjustLineOfSight` in `MiniGameCameraBehavior` |
| Retail copies a vector anew for each use, addressed from `r1` | A getter that returns the `vector3` by value | `AdvanceFirstPerson` in `JinxedCamera` |
| The code is the same, but two constants are swapped in `.rodata`, or they load at other places | The limit is a `const float` local before the test, not a literal in it | `FloatBlend` in `CameraParms`, `HandleJoystickCameraControlAxes` in `JinxedCamera` |
| `addi r4` + `mr r27,r4`, or `lwz r10` + `mr r28,r10`, for values that a later loop uses | A block boundary existed when gcse ran and is gone now: PRE inserts at the end of the block and `cse2` makes the copy. Look for a condition whose body compiles to nothing. Copies written in the source do not work (`cprop` removes them) | `fn_800A8834` 107 to 136/136, with an approved inferred block |
| Code 99 after a unit takes over its `.rodata`, and `python3 tools/match/undefined.py` lists `lbl_...` strings inside that range | Tables after the range share the strings (`"N"`, `"C"`). Give each a named `extern const char lbl_X[] = ...` in retail order and use the name everywhere in the unit, or a second literal is emitted (`predefined_link_causes`) |
| The link of a newly promoted unit fails with ngcld code 99 and no message | Compare the undefined symbols of all objects in `main.elf.inputs.ld` (`nm`). A unit with a static initializer needs `"ctor"` on its `_GLOBAL_.I` entry in `sym_fixups.json`, and its `.bss` in `splits.txt` | `swoosh` |
| A late inline function calls helpers that should have been expanded, and its strings come before the constants of earlier functions | Its body is an inline helper defined before those functions; the late function only forwards. Strings are written when a body is parsed, float constants when the function is written | `RenderOne` in `particle` |
| A second copy of a function's constants that nothing reads | The linker removed the separate copy of an inline function. First try the label form (own `.rodata` up to the gap); static arrays and template static members come out too early | `particle_system` (labels work); `particle` 72/72 with an approved `.stripped` exception |
| A constant read by label reloads or is scheduled differently inside an expanded body | `integrate.c` drops the "unchanging" flag. Pass the label as `const float&` to a small helper called directly from the function | `AlignFlat`, `AlignFlatDown` 88 to 133/133 |
| All functions are equal but the linked DOL differs | Check the `"ctor"` entry and unread words at the end of `.data` | `particle` |
| Call arguments move above the branch before them in a small loop; retail does not do this | Above a size of 100 (`too_large` in `haifa-sched.c`) the loop is not one scheduling region. Deleted instructions and notes count, so inline accessors help | `fn_800A5220` 25/60 at size 97, 60/60 at 101 |
| Our cse keeps one or two more member addresses in registers than retail in a long run of assignments | A cse path ends after 10 branches, and branches that fold away count. Look for inline helpers called with a constant, such as `Abs(0.0f)` | `CPartDef` constructor 1136 to 1128 bytes, exact |
| Result register and argument saves are rotated in a function that tests `a \|\| b` | `if (a) r = 1; else if (b) r = 1;` | `fn_800EB44C` 17 to 26/26, `fn_800E1CD0` |
| `lwz` of another argument is scheduled before the last load of a vector | Copy x, y and z to float locals first, then construct the vector | `fn_800EB820`, `fn_800EBB44` |
| Stores of a derived constructor in an order that no flat source gives | Expand the base constructor inline, then set the derived fields | `fn_800EB414` (48 flat orders failed) |
| `addi r3,r1,N` is scheduled after the `fmr` argument moves; retail has it before | The callee returns `void` (for example an out-of-line `Set(a, b)` called by a constructor). A callee with a result sets r3 and changes the priority | `fn_800EF804` |
| Retail tests a found flag again at the entry of a second search loop | Write the list accessor as `if (!count) return 0; return x;` in place of `count ? x : 0`, for that loop only | `fn_800F1DD0`, `fn_800F1EDC` |
| The two loads of a division are swapped | Divide in an inline function with `const float&` parameters | `lightning` `UpdateBranch` |
| Two groups of values use the same callee-saved FPRs in retail | Share one set of variables between them | `lightning` `UpdateBranch` 382 to 411/433 |
| Every field is 4 bytes off and the first word of the object is never set | An empty base class takes 4 bytes. Remove the invented first field | `actor_type_data` |
| A value is in a saved register before `new`, ours loads it after | Take it into a named local before the `new` expression | `fn_800DA540` |
| Strings of late inline functions sit between those of normal functions | Define each inline function at the place that its string shows | `actor_type_data`, `particle` |
| `li 0` and `stb` to the stack before a container constructor | Give the empty allocator struct an inline constructor `Allocator() {}` | `portal` |
| A stack struct is filled directly by a call or a copy, with no second copy | Return it by value: `cond ? Build(x) : member` | `fn_800E771C` |
| Float load order differs in a grid lookup | Read both bounds into locals before the two divisions | `render_grids` RenderProps 128 to 132/132 |
| The address of a member pointer is computed before the null test, and stored late | A small owning pointer class with `reset` | `render_grids` |
| An extra bool is built inside a loop condition | Write the `\|\|` and `&&` test in the `if`, not in an inline function that returns bool | `fn_800D79A0` |
| The compile returns 0, or fails without a message, and there is no new object | Avoid `__asm__` labels on constructors, destructors and functions that the file defines. Rename in `sym_fixups.json` | `part_def`, `render_grids` |
| An unread constant sits between the constants of the static initializer and those of a later function | A `static const` array that the later function also reads. It is written after the initializer's constants; an `extern const` is written before them | `lightning` 19/19 |
| A member's address stays in a saved register, while its first field is still read from the object pointer | Name a reference to the member and pass x, y and z by value to the inline function | `fn_800DCEDC` 280 to 369/369 |
| A local matrix reaches both a copy and a product call through one pointer register | Write the product as an inline member `operator*=` with a local result | `fn_800DCEDC` |
| A base destructor call passes 2, retail passes 0 | Give the base class its own `operator delete` | `fn_800E25E4` 97 to 98/98 |
| An inner loop has `bdnz`, retail counts down in a register | Declare the loop variables once for the function, not in each loop | `portal` |
| A cast result is loaded with 0 first, retail copies the pointer first | `if (!is) p = 0; else p = actor;` | `portal` |
| Retail keeps a loop index (`slwi` in each round), ours turns it into a byte offset | Move the increment after the inner loop. An increment before it lets `loop.c` reduce the index | `ParseTransitions`, `ParseAnimations` in `actor_type_data` |
| Two callee-saved registers are exchanged in a destructor that empties lists | `while (!list.empty())` in place of `end() > begin()` | `fn_800D9878` 260/260 |
| Only the first call on a stack object uses `addi r3,r1,N`, the later ones a saved register | Take a reference to the object after the first call | `ParseVariables` 189/189 |
| An unused string sits between the strings of one function | A local `static const char[]` at that place. It is written when the body is parsed | `actor_type_data` ParseCollisionParts |
| A named empty string appears as a second literal | Use `&name[0]`: the plain name of a constant array is folded into a literal | `ParseTransitions` |
| A constant is loaded before an `Abs` or a test, retail loads it after | Write the constant inside the inline helper. As an argument it is loaded before the helper body | `fn_800E2870` 79 to 97/97 |
| Loads of one vector wait for its stores, and the copy of a second vector is stored after a later scalar load | The source reads in that order: fill the first vector field by field, read the scalar into a local, then copy the second vector. Test all orders of the steps | `fn_800E3998` 63 to 82/82 |
| A matrix or vector result is built in a temporary and then copied word by word; ours writes it in place and is shorter | Declare the variables first and assign them later. The order of the declarations gives the order on the stack | `fn_800E6AD8` 300 to 329/329 |
| A loop counter and a parameter have swapped registers, and a second loop uses the same counter register | One counter variable for both loops | `fn_800E6AD8` |
| Retail copies a member address to a second saved register (`mr r26,r9`) after its first use; ours keeps one register or copies later | gcse adds the copy when a later block computes the address again. If the argument of `m *= f()` contains a branch, read `f()` into a reference first, so the address of `m` is taken after the branch | `fn_800E56F4` 112 to 0 lines |
| Ours keeps the address of a local object in a saved register, retail computes it for every call (`addi r3,r1,56`), and other locals have shifted registers | Declare the callee as a member function and call `view.SetMatrix(m)`, not a free function with `&view` | portal `Render` 556 to 372 lines |
| Two members are computed from `obj->size.x` and `.y`; retail reads `.y` once before the first store and again after it, through `addi r10,obj,148` | Compute both sums into locals first (`dx`, `dy`), then divide and store. Also sets the order of the constants | `widget` `FinalizeX` 25 lines to 3 |
| Retail unpacks a color with `rlwinm 24,24,31` / `16,24,31`, ours with `srwi` | Put the parts in `unsigned char` locals, declared in the order of the stores: `unsigned char w = v >> 24, z = v >> 16, y = v >> 8, x = v;` | `widget` `ParseProperty` 8 lines to 0 |
| The linker stops with code 99 and no message | A symbol is missing. Often the unit's `_GLOBAL_.I.*` name in `sym_fixups.json`: it follows the first global in the file, so new constants at the top change it. A gap of 4 bytes in `.bss` gets no object either | `widget` |
| The link fails with undefined `lbl_...` data after an SDK function got its real name | dtk knows some SDK functions by name and then renames their data and callees in `symbols.txt` itself. See `git diff config/GJXP51/symbols.txt`; rename the sources too, or keep the address | `sdk_dvd` (`DVDGetDriveStatus`) |
| A test loop over a constant string first reads element 0 by address, then uses base + index | `if (text[0]) do { ... } while (*(text + i));` with `int i = 0` declared before the first `return`; `text[i]` swaps the operands of `lbzx` | `text_file` |
| A store sits after the argument moves of a call through a function pointer | The call is in a small inline wrapper (`OpenFile`); the plain call schedules the store before them | `text_file` |
| Clearing a vector: retail loads `last` again and has `mr. r10,r9` before the empty `bdnz` loop | `clear()` calls `erase(0, size())`, the general body of `x_vector.hpp`. A direct loop never gives it | `engine_camera_mesh_transform_suite` (27 functions) |
| A global counter is loaded only after an earlier store through a pointer; ours loads it first | The counter is a member of a struct (`count.value`), not a plain `int` | `engine_camera_mesh_transform_suite` (`fn_80244A00`) |
| `base + index * size` is added into a new register; ours reuses the index register | Index through an accessor that returns a reference (`at(index)`) | `engine_camera_mesh_transform_suite` (`fn_80245E58`) |
| A struct made on the stack is copied with direct stack addresses (`lwz 40(r1)`, `44(r1)`, `48(r1)`), ours goes through a base register | The assignment stands in a small inline method that takes the value by reference (`contact.SetNormal(v)`) | `intersection` (`fn_800B4184`, `fn_800B4720`) |
| The same unscaled vector is stored to two stack places before it is scaled | The operand is copied by a constructor from floats first: `Copy(a - b) * (1.0f / length)` | `intersection` (`fn_800B4720`, `fn_800B5540`) |
| Stack places of vectors are shifted by 16 or 32 bytes | Vectors that later calls take are named variables declared BEFORE the shifted one, not temporaries in the call | `intersection` (`fn_800B5540`) |
| In `start + t * direction`, only the last component is loaded late | The three components are passed or used directly, with the factor in a local variable, not through a reference to the vector | `intersection` (`fn_800B44A4`) |
| After a struct copy, a field goes to a call by `mr` from the copying register, not by a new load | The copy is read through a reference: a small inline function that takes `const Entry&` | `resource_cache_manager` (`FlushAny…`) |
| `addi r3,r30,8` ... `mr r31,r3` around a loop that empties a vector | The loop stands in the function itself with `end() > begin()`, not in an inline `clear()` | `resource_cache_manager` (`fn_800AC618`) |
| A loop count is computed in r0, compared, then copied with `mr` | The count is an expression in the loop condition, not a variable | `resource_cache_manager` (`fn_800ACE48`) |
| A constant string address is loaded with `lis r11` before the argument moves | The string is in a local variable (`const char* mode = "rb"`) | `texture_resource_manager`, `animation_resource_manager` |
| The compiler stops without a message | An `__asm__` label with a comma, `<`, `>` or `::`. Use a plain name and rename it in `sym_fixups.json` | `string_group`, `font` |
| The compare of the next `if` comes before the store of a result whose address is taken later | The variable is `const` (`const unsigned int offset = Add(...)`) | `string_group` |
| Around calls of `append`, `this` is loaded last and the count is in another register than its argument | The callee returns a reference (`string& append(...)`), also when nothing uses it | `calculator` |
| `li rN,0; cmpwi lo; blt; cmpwi cr7,hi; cror; mfcr; clrlwi` for `c` in a range | `bool InRange(char c, char first, char last)` with the limits as arguments; with constants in the helper the compiler folds the test to `addi; cmplwi` | `calculator` |
| A method calls another small method in one place, but has it expanded in a second | All are defined in the class, in the order of the address: a method is expanded only in the methods that come after it | `text_file` |
| `obj->part->force += v * k`: retail loads `obj->part` before the multiplications, ours after. The bodies of a switch are also cross-jumped in ours only | Read the pointer first: `Part* part = obj->part; part->AddForce(v * k);`. A direct call or an inline helper does not do it | `region` `ApplyTo` 286 lines to 59 |
| `lwz r3,524(rA); cmpwi r3,0; beq; lwz r3,48(r3); b; li r3,0`, ours loads `li r3,0` first and has one arm | Nested accessor: `return part ? part->Damage() : 0;` instead of `part->damage` | `region` `ApplyTo` 6 lines to 0 |
| `subfic; adde; cmpwi cr7` for a null test that is used twice | `bool none = part == 0; return none ? 0 : part->damage;` | `region` `ApplyTo` |
| Both limits of a clamp are loaded before the first compare | Pass them as parameters: `Clamp(value, 0.0f, 1.0f)` | `region` `ApplyTo` |
| `lwz r11,A(self); stw r0,4(r11)` twice in a row: only the choice of r10/r11 and one load position differ | Setter with a getter argument: `track->SetLevel(actor->Level())` | `player_portal_cross` 6 lines to 0 |
| Loop bound read through `addi rX,obj,132; lwz r0,8(rX)`, ours reads `140(obj)` | Return the container by const reference: `obj->Children().count` | `player_portal_cross` |
| `lwz rA,324(self); mr rB,rA`, and the cases of a switch use rA and rB in another split than ours | Partial redundancy elimination: cases up to the last repeated read (in source order) use the copy. Find the case where retail changes registers and look for a second read there | `player_claw_slash` |
| Squared distance: only r9/r11 and f9/f10/f12 differ | Accessors on both sides: `other->Position().DistanceSquared(self->Position())` | `player_claw_slash` 11 lines to 0 |
| A new array element: retail stores the flag, then z, y, x; ours moves one store | A method that sets the numbers first and the flag last | `player_claw_slash` |
| A divided difference `(v - low) / (high - low)` loads `high` first | Pass the value last: `Fraction(low, high, value)` | `player_claw_spin` |
| A member pair is loaded high word first and stored low word first | Pass both as arguments of the constructor: `Request(info.a, info.b, ...)` | `player_claw_spin` 73 lines to 34 |
| Alpha of a new colour is stored before red is computed | Fill the colour in place (`BlendTo(color, a, b, t)`), alpha first; no constructor with four arguments | `fn_80095FD0` 82 to 55 different lines |
| Switch tree has another root than ours | A case that does nothing (`case 'd': break;`) still counts for the balance of the tree | `add_operator__Fc` |
| `if` body reloads a member that was stored just before | The `if` belongs outside the enclosing block | `fn_800A7EEC` 296 to 300 bytes |
| `lis` of a string comes before the `mr` of the arguments | Local `const char* mode = "rb"` | `fn_800AA02C` 146 to 152/152 |
| Exit code 99, and a label inside another file's array is undefined | A table with a first index above 0: dtk takes the shifted base for an object. Add `ha` and `l` entries with a negative `addend` to `add_relocations` | `lbl_803093D4-0x120` in `RotateShape` |
| `range_check` or `verify_unit` differs only at a `lis` without relocation | dtk missed the high half. Add a `ha` entry to `add_relocations` | five places in this suite |

## Repeated stores and the return type of a callee (2026-12-24)

| Symptom | Lever | Example |
|---|---|---|
| All instructions match, but two loads swap registers or two stores next to a loop swap places, and no order of the statements helps | A store that the original made twice. The compiler drops one, but the order of the rest and the register choice keep the trace. Search: repeat each store of the block at each later place | `field2352` and `CSwing::Clear` in `player_portal_teleport` |
| After an inlined delete, retail loads two members again in a small block of its own at the end of the delete path, and the other path reuses the copies (`mr r11,r0`) | `delete text; text = 0;` in the inline function. The dead store keeps the end of the delete as a separate block until the loads are placed | `strings::erase` in `x_std_strings` |
| All instructions match, but callee-saved registers of a result parameter and of locals are rotated | Assign the result parameter inside each branch (`if (c) value = a; else value = b;`). The compiler joins the stores later, but each one counts for the register priority | `x_atof_2` in `x_sscanf` |
| Retail has `fmr` or `mr` from one register to another before the only store of a value | One variable serves two separate paths of the function. The copy joins them | `result` of `x_atof_2` |
| A local array is filled in one stack area and then copied to another | The array itself is `const` (`const T* const list[4] = { ... };`) | `CMemoryBucket::ShowStats` in `bucket_stats` |
| Retail loads `li r4`, `li r5` before `mr r3` for a memset with `crclr`; ours moves `mr r3` up | Declare the callee as `void* f(void* to, int value, int size, ...)`, not as `f(...)` | `fn_802541C4` in `engine_level_runtime_tail` |
| `li r4` and `mr r3` before a call are swapped | The return type of the callee. `int` against `void` changes the order of the arguments' moves, although nothing reads the result | `fn_8016A2E8` in `player_portal_teleport`; `safe_ptr::link` returns `safe_ptr&` (constructor of `CEmit`) |
| Only two registers are swapped, and one of them is a copy (`mr`) of a value that was just loaded | The original reads the member twice into two variables. A copy `b = a` gives the other assignment | `numPts` and `pts` in `fn_8008CBE8` |
| `lis rX,-32728` without relocation, and later `lfs fY,-16212(rZ)` after `mflr`/`mfctr` | dtk cannot follow an address through LR or CTR. Add `ha` and `l` entries to `add_relocations` | same function |

When a script counts differences, compare the total, not a shortened list: a list cut after 14 entries hid a wrong result here.

## Constant loads that wait for stores, and constant order (2026-12-24)

| Symptom | Lever | Example |
|---|---|---|
| All instructions match, but the load of a float constant comes right after its `lis`; retail loads it later, after stores to a local vector | Put the comparison or the whole step in an inline function. A literal in the function itself gives `mem/u` (`-dR`), which may pass any store. The copy that comes from an inlined function has lost the `/u`, so it waits for the stores | `NormalizeFlat` in `enemies_blower_push` |
| Two saved registers swapped in a large function, about one instruction away in the allocator priority, **and** one constant comes last in the retail pool although the code uses it early | The constants before it were named `const float` locals, declared before its first use. That also moves their loads in sched1 (here one instruction leaves the last block). Compare the pool order first: `check.py` and `constants.py` do not report it | `fn_801E8C94` in `wall_climber` (11 to 0) |
| Retail makes a comparison in `r3` and copies it (`mfcr r3; clrlwi r3; mr r11,r3`), ours makes it in `r11` | Write the comparison in both arms (`ok = isForward ? dot >= -a : dot >= -b;`) and copy the named result. The arms are merged after the register allocation, so the variable lives in two blocks | `fn_801E87E0` in `wall_climber` |
| Code matches, but two constants are swapped in `.rodata` | `const float limit = ...;` at the top of the function, before the call that uses the other constant. A plain `float` changes the code | `fn_801E17C4` in `enemies_cghost_reappear` |
| Retail computes `addi r9,rN,72; mr r29,r9` and uses both | An accessor that returns a reference (`self->Position()`), written again at each use, not a local reference | `enemies_blower_push` |
| A static local: its value is computed before the guard test, with one store after it | A constructor whose initialiser list calls an inline function | `RisingRate` in `enemies_blower_push` |
| A NonMatching unit is exact, but its constants lie in several separate runs of `.rodata` | Split the unit at the functions where the run changes. Each part then owns one run | the seven units from `enemies_csliph_ctiktok_combat` |
| Two constants of an inlined step or clamp have their registers and their `.rodata` order swapped | Take the constant target as `const float&` in the inline function | `Approach` in `enemies_ghost_guard.hpp` (`fn_801E1D64`) |
| Retail has `li r0,1; slw; and.`; ours has `sraw; andi. 1` | Make the bit in an inline function: `KindBit(kind) & mask` | `fn_801E3350` in `enemies_cyabuguard_attack` |
| Retail multiplies a constant by itself at run time (`fmuls f0,f0,f0`) | `Square(2.0f)` with `inline float Square(float v) { return v * v; }` | `enemies_lunger_modes` |
| A distance test reads one position directly (`lfs 80(r31)`), ours makes its address first | The inline distance function takes the two actors, not their positions | `FlatDistanceSquared` in `enemies_ghost_guard.hpp` |
| Three virtual calls in an if/else chain share `add r3; mtlr; blrl` also with the last one. In a plain `void` function the last call always stays separate | Something follows the calls and left no code. Look first for a real use of the result. If there is none, all branches collect a converted result (needs an exception) | `fn_801E3BB4` in `enemies_flink_modes` |
| Two instructions before a call with an output pointer have changed places (`stw` of a copied vector and `mr r3`), all else is equal | Check the return type of the called function: `int` with an ignored result instead of `void` or a returned structure | `fn_801CFB68` in `enemies_projectile_throw` |
| `lis` of a constant comes before a call, its `lfs` after the call, and earlier constants come first in `.rodata` | `const float` at the start of an inner block, not of the function | `fn_801CFCC0` in `enemies_projectile_throw` |
| Retail makes the address of a local vector again for each of two calls (`addi r4,r1,24`), ours keeps it in `r29` | Make the calls in an inline function with a `const Vec3&` parameter | `AimAt` in `enemies_brutes.hpp` (`fn_801D6568`) |
| Two virtual calls share `add r3; mtlr; blrl` in retail but not in ours | Give both virtual functions the same return type (`int` or `void`) | `fn_801D6DD8` in `enemies_brute_follow` |
| `lis rN` of one constant stands in both branches of an `if` (dtk shows one of them without relocation), then one shared rest | The statements after the `if` are in both branches of the source; the compiler joins only the equal end | `EaseSpeed` in `enemies_carrier_flight` (`fn_801D259C`) |
| Retail makes the address of a global before a call and stores the result after it | `float& value = global; value = Call();` | `fn_801D2A14` in `enemies_cflymbee_modes` |
| A vector that a function returned is read through a register, ours reads the stack directly | `const Vec3& view = forward;` before the use | `fn_801D1B88` in `enemies_cflymbee_approach` |
| Retail shares the end of several virtual calls (`li r4,N; b <tail>`) that end a `void` function, ours writes each call out | Call through an inline helper that keeps the result in a local and returns it: `bool changed = TryMode(self, mode); return changed;`. A direct return of the expression does not do it | `ChangeMode` in `enemies_ghost_guard.hpp`; `fn_801DACB4`, `fn_801E3BB4` (this replaced an exception) |
| A 0.0 in a general register (`lwz`/`stw`), and the address of a local `static float` made before the call that gives its value | The variable is a `static const float` | `minimumCosine` in `fn_801DA548` |
| Retail stores 0 or 1 to a byte field and later the same value to a word field from one register that lives across calls | The byte is set by an inline setter with an `int` parameter | `SetSolid` in `enemies_rex.hpp` |
| Strings of a function come before the constants of functions that stand above it in `.text` | Its strings came from an inline function: write the body as an inline function above those functions and call it. A named `extern const char x[] = "..."` that the code uses is emitted twice | `ParsePathProperty` in `path` |
| Constants of a constructor (0, -1) stand in `.rodata` between two functions, but no function uses them | The separate copy of an inline constructor was stripped by the linker. End one unit before the gap and start the next after it; no stand-in is needed | `enemies_rex_modes`, `enemies_rex_waiting`, `enemies_rex_hidden` |
| Between two calls retail has `li r4,0; addi r3,rX,N`, ours has `addi r3` first | The callee is declared `void`. Declare it with a return value (`ActorPtr* linkPointer(...)`), even if nobody reads it | `fn_801C1864` in `enemies_electricute_join`, `fn_801C2638` |
| A copied vector is stored to `8/12/16(r1)` directly and `&copy` gets its own `addi r4`; ours goes through `addi r9,r1,8` | Copy it through an inline function that returns the vector by value: `Vec3 place = CopyOf(position);` | `fn_801C0E5C` (order still open) |
| A limit from `.bss` is loaded once before a loop that makes calls | The variable is `const`, with a value that is worked out at the start of the program (`static const float x = Square(7.0f)`) | `lbl_8031EB94` in `fn_801C1864` |
| A constructor sets fields from temporary structs: retail uses `8/12/16(r1)` directly, ours a base register (`addi r10,r1,8`) | Put the whole constructor in an inline function (`return Construct(static_cast<T*>(operator new(sizeof(T))), ...)`) and give the temporaries names there | `fn_801DD5FC` 62/62 (was 34 away); also keeps the store that is overwritten later in `fn_801DFF20` |
| The linked image is shifted by 4 to 32 bytes, all functions are exact | The object of a unit that owns a `double` is padded to 8 bytes, but retail has data of another file right after its last `float`. End the unit's `.rodata` before that float and use `extern const float` | `lbl_80286058` in `enemies_hider_attack` |
| An inline method must be defined late (order of its strings), but then the object has a separate copy that retail does not have | After `#pragma implementation` every inline method gets a copy. Write it as a `static inline` function of the file, which is written only if it is used | `Send` in `link_event` |
| A method table (`.gnu.linkonce.d._vt...`) is in our object but stands elsewhere in retail | `#pragma interface` before the class, and the pair `#pragma implementation` / `#pragma interface` only after it | `font` |
| A constant that nothing reads stands between the constants of late inline functions and a `static const` table | Put the table and that constant in a unit with only data, or read what follows by labels | `link_event_names`, `material_manager` |
| Every function is exact in `check.py`, but `verify_unit.py` reports another symbol count or wrong sizes | The functions are in another order, or there are more of them. `check.py` compares by name. Compare `nm -n` of both objects | `engine_camera_mesh_transform_suite` |
| The constants of a function are in the right order, but the address loads (`lis`) of two of them are swapped, or the reverse; the function has function statics | Declare the first constant as `const float` before the statics: it is created there, but its load stays in the last block | `fn_801D4E28` 44/44 |
| `x == -1 \|\| x == -2` becomes `addi; cmplwi`, retail has two compares | Put the first test in a `bool` (`bool copied = x == -1; if (copied \|\| x == -2)`) | `CGooBeast::CopyStateFrom` 21/21 |
| A block that returns from inside a loop stands after the loop in retail, but inside it in ours | Put the endless loop with its `return` in an inline function: the compiler moves the return block out | `fn_801D97F8` in `enemies_predator_modes` |
| `lwzx` has base and index in the other order | An `operator[]` with an `unsigned` index gives `lwzx base,index` | `fn_801DA154` in `enemies_predator_path_choice` |
| About 10 instructions around a call differ, and no form of the arguments changes the number | Declare **all** literal arguments as `const float` before the `if` that guards the call; one alone is not enough. The scheduler then does not see their address loads in the block | `fn_801C84A0` in `enemies_creature_touch` 262/262 |
| The registers of a repeated inline function with a literal differ | Make the literal a parameter, with a `const float` declared right before the first call | `fn_801C88B8` (21 to 8 differences) |
| A three-word struct copy uses other registers (`r11, r0, r8` for `r0, r11, r0`) | A named `const Vec3&` for the member that is used after the copy | `fn_801C88B8` 727/727 |
| The constant and address loads of a constructor are interleaved with the stores in another way | Put the `Set` calls of one member struct in an inline function that takes the struct by reference | `fn_801D80F0` 124/124 |
| Constants right, but the image is 4 bytes per section too long | A `double` literal makes the section 8-aligned at both ends: the neighbour units belong to the same original file | `enemies_creature_contact` |
| The same null test is made twice, retail keeps one compare in `cr6` | Read the pointer in the function itself with a conditional expression, not through an inline getter that returns it: then both tests use one register | `fn_801CB4E0` 132/132 |
| `x += y * s` on a member: registers and an extra reload of the temporary | A named reference to the member first (`Vec3& push = self->push; push += ...`) | `fn_801CAC00` 167/167 |
| `mr r3,rN` that nothing uses, after the last call of a branch | The function returns that pointer | `fn_801CC2F4` 106/106 |
| A virtual call shares its ending with another one in retail, or the reverse | Both slots must have the same kind of result; test the slots in pairs, not one by one | slots 101 and 102, `fn_801DE1EC` and `fn_801CA94C` |
| Order of the first register copies in the prologue differs | Move the float parameters among the integer ones: their position changes the order | `enemies_wallclimber_dialog_countdown` |
| Two calls of a condition use separate stack slots in retail (or share one) | `c ? f() : g()` gives separate slots, `if`/`else` shares one | `enemies_wallclimber_dialog_countdown` |
| The z of a new vector is read back from the stack | The vector was filled in the order z, x, y | `enemies_wallclimber_dialog_countdown` |
| Only `lis` of a constant is early, the load is late | A `const float` local before the `switch` or call | `enemies_csnuffle` |
| A string literal is used by two units of one original file | Define it in the first unit as `extern const char lbl_X[] = "..."` at its place in the order, declare it in the second | `countdown_display_end`, `wall_climber_collision` |
| Instructions move for no visible reason in a function with many constants | Compare the constant values first: a wrong value that equals another one is shared by the compiler and moves code | `fn_801EC214` 1499/1499 |
| Retail reloads a pointer in one arm only; ours reloads it after the join | A store before the join blocks the move: write it in an `if`/`else`, not `x = c ? a : b` | `fn_801EE1A0` 76/76 |
| `addi r3,r1,N` is computed again for the next call; ours keeps it in a register, and a by-value vector gets another slot | Put the pair of calls in an inline function (`Vec3 p = f(self); return g(self, p);`) | `fn_80187A78` 495/495 |
| Retail keeps `self` in a saved register over the last call and never uses it again | A value that nothing reads, chosen by a condition after the call (`x = self->a ? self->a : global->a;`). A plain unused read or an empty `if` leaves no trace. Needs an approval | `fn_801F43CC` 11/11 |
| Retail has a 1.0 among the constants at a step that never loads it | A local with a default value that is written again before its use: `float scale = 1.0f; if (condition) { scale = ratio; x *= scale; }`. `x *= 1.0f` and `x *= c ? ratio : 1.0f` leave no constant | `fn_801690A8` 690/690 |
| The code matches but two constants of a `switch` are in the other order | An empty case used the first constant: a local that gets it and that nothing reads. Needs an approval | `fn_801E6E58` |
| `subfic`/`adde` makes "pointer is 0" as a value, and several later checks test it again | `IsNull(p) ? 0 : p->id` with an inline `bool IsNull(const void*)`; plain `p ? p->id : 0` tests the pointer | `fn_801690A8` 690/690 |
| Huge function with `cmpw r4,65535`, `memset` of a temporary, field stores and copies to rising addresses | It is the start-up code of a global array with an initializer list. Write only the array (`T table[] = { {1, speed, 1.0f, 0.0f, p}, ... };`), with a non-`const` `extern` for the values that are not constant | `fn_8018F87C` 3653/3653 |
| An open function in a large file looks like library code | Look for a matched twin: compare the instructions without branch targets with all matched functions of the project. 43 open functions had one on 2026-12-24 | `engine_audio_render_context_suite` 245 to 271 of 294 |
| The code is exact but the frame is 8 bytes too small for each saved float register | `-mps-float` | `fn_8018F87C`, `fn_801690A8` |
| A constant used early in a function is stored after all others | A named constant (`extern const float k;`) defined after the function | `fn_801E8C94` (constant order) |
| The string of an inline function comes before a string that its caller uses earlier | Strings of an inline function are written when it is parsed. Write its body in the callers, or move the inline function | `skeleton` (`fn_800F7AF0`), `scene_level_management_suite` (`ReportAtrBytes`) |
| `extern const char x[] = "";` is defined first, but a use still makes a second empty string | The compiler replaces the array by its value. Write `&x[0]` | `scene_level_management_suite` (`ParseNextActor`) |
| Before every call of a series, retail loads a constant argument (`li r5,4`) before an address (`addi r3,rN,K`); ours the other way | Declare the helper with its real return type, even if the result is ignored: `void* x_memcpy_pointer(...)`, not `void`. `tools/search/flip_returns.py UNIT` tests this for each near match | `SL_3DParms::Load3DParmsFromBuffer` 22 to 0 |
| A null test stands twice (`beq` around stores, then `beq` before `delete`) | An inline function that takes the pointer out and returns it: `delete node->Detach(i);` | `fn_8024783C`, `fn_802478B8` |
| The score does not change after an edit, and no error is shown | The compiler can crash without a message (an `__asm__` name on a constructor of a class with inline `delete`). ninja then keeps the old object. `tools/match/check.py` now reports it; use plain names and `tools/sym_fixups.json` | `OctreeNode` |
| `check.py` says exact, but `verify_unit.py` reports `R_PPC_REL14` differences | `check.py` does not compare branch targets. Run `python3 tools/match/branches.py UNIT`. Cause found twice: a search loop (`found`, then `if (!found)`) in an inline function; written in the function itself (with the use of the result inside the `if`), its exit jumps to the end | `AddPassenger`, `fn_800CC4C8`, `fn_800CC600` |
| Two saved registers are swapped | Priority is log2(refs) * refs / length, and counts references before later passes remove them. One more reference: a nested conditional with the default written twice (`a ? (a->b ? a->b->n : D) : D`), or a virtual call that also takes the parameter (still in `r4`, so no instruction) | `fn_800CC758`, `fn_800D0454` |
| Order of the loads and `fsubs`/`fadds` of a vector sum on a member | Name the member first: `const Vector3& from = self->position; m.Add(target - from);` | `fn_800D12E8`, `FindPartCollisionToActor`, `SpawnParticle` |
| A parameter from the stack is loaded one place too late | Declare it `const int` | `SpawnParticle` 658/658 |
| The store of a local passed by `const&` comes too early | Evaluate the other arguments into locals first | `fn_800CD740` |
| An 8-byte temporary gets a later stack slot than retail and is stored through a pointer | The class has a copy constructor (declare it), so the value never lives in a register. A destructor called through a saved register: the object is the member of a wrapper class | `fn_800CF90C` |
| `li r0,1; cmpwi r0,0` stays although the value is known | One more conditional: `HasCollision() ? 1 : 0` around the inline test | `RefreshWorldSphere` |
| `addi rN,r1,8` for an iterator that retail addresses directly | Write the step in the `for` line instead of calling `operator++` | `fn_800CCB48` |
| Stack addresses of a struct copy: `lwz N(r1)` or through a pointer | One more inline level folds the address; one less keeps the pointer | `fn_800CE2AC`, `fn_800CFA18` |
| `li 1` before `andi.` | `(settings & mask) ? 1 : 0` instead of two `return` | `fn_800D1EE8` |
| Address of a global object is taken before the call that computes its constructor argument | Placement construction: `new (&global) Cosine(f())` | `fn_800D20B0` |

## Shared variables and loops that vanish: levers from world_effects_front (2026-12-24)

| Symptom | Lever | Example |
|---|---|---|
| A loop writes through a stepping pointer (`stw r31,0(r11); addi r11,r11,4`), but its counter is set with `li rN,1`; ours has `stwx` | After `count == 0`, the source still searches the list (`count == 0 && IsNew(list, count, i)`). The search leaves no code, but it hides the value of `count` from the first pass | `fn_801FD0C8` |
| All matches except one volatile register at the start of a loop far away (`extsh r4,r6` against `extsh r0,r6`) | The loop counter is used again later as another variable (here the stage index of the main loop) | `fn_801FD0C8` |
| Callee-saved registers of a counter differ between loops | Try each loop with its own `int i` and with the shared one; retail can mix both | `fn_801FD0C8` |
| The places of spilled variables in the frame are rotated | Slots follow the order of the declarations, not of the first use | `fn_801FD0C8` |
| A sum of an index is regrouped, and spill slots change places | Add in steps: `b += row * width; b += 1; b += column;` | `world_effects_front` |
| A vector result is copied with direct frame addresses | A setter with `const Vector3&`: `hit->SetPoint(start + direction * time)` | `world_effects_front` |
| `fmr` or `mr` in the prologue in another order | The place of the float parameters in the signature | `world_effects_front` |
| `verify_unit.py` reports one compiled symbol too many (`__Q2...0_3...`) | A struct inside a function has members with constructors. Move it to file scope | `fn_801F8138` |

### Levers of 2026-12-24 (paths, mesh containers)

| Symptom | Cause | Lever |
|---|---|---|
| Two saved registers are swapped in the whole function | `global.c` priorities (`log2(refs) * refs / live length`) are nearly equal | Read both from the `-dl` dump. One more instruction before allocation turns the order: a separate variable for a changed parameter (`fn_80242AE8`), or `return self` (`fn_80243278`) |
| `ble` on the count before a loop, ours compares `i` with the count | A `for` loop with a zero that another variable holds too | `int i = 0; if (count > 0) do { } while (++i < count);` (`CPath::GetPosition`) |
| A struct returned by value is copied through the stack; ours forwards the values | The copy sits in a nested inline function | Write the statement in the function itself (`CPath::GetPosition`) |
| Fields of a returned struct are read through a pointer (`4(r29)`), stores are direct (`12(r1)`) | A reference is bound to the returned value | `const vector3& start = path->NodePosition(0);` (`fn_800785A0`) |
| Copies `mr rX,r3` differ and `li r0,1; cmpwi r0,0` follows an inline call | The inline function returns a variable that is set at its top | `int result = 1; ... return result;` (`fn_8007A248`) |
| A local array or class has `addi r3,r1,8` again before each use | Its constructor and destructor are separate functions | Declare them without a body and rename them in `sym_fixups.json` (`fn_80078B3C`) |
| The compiler writes no object and no message | A declared C function has the mangled name of an inline member (`__opP6CActor__Ct8safe_ptr1Z6CActor`) | Use another name with an `__asm__` label |

| An address or counter gets another saved register, and the block that uses it is shared by several failed tests | Each test had its own copy of the statement (`if (a) ++skipped; else if (b) ++skipped; else ...`); the compiler merges the copies, but counts every use for the priority | `fn_8004CE00` 270/270 |
| `cmpw r9,r6`-like order of a compare in an inlined loop over parts, two registers with the same address | Call the getter each time (`file->Parts().Size()`, `file->Parts()[i]`) instead of a local reference | `fn_8004DC2C` 372/372 |
| `found = 1` is scheduled into the struct copy before a call | Put the assignment after the call; the scheduler moves it before the `bl` | `fn_8004CE00`, `FindClosestSolidCollision` |
| One pair of instructions before a call is swapped, no source form helps | Change the return type of that callee (`void*` for `memset`, `strcpy`), then of the others, one at a time | `LoadVisibilityInfo` 119/119 |
| `crclr` missing and the stack slots of two temporaries swapped at `resize(n, 0)` | The value is a one-word class with a default constructor, passed by value (`ActorSlot()`) | `AddChildren` 62/62 |
| A global set by a function in the static initializer: retail loads its address before the call | The global is `unsigned int` and the function returns `int` (the conversion does it) | `fn_80050530` 60/60 |
| A vector is emptied with a temporary: constructor, `swap`, destructor; the address of the member comes after the constructor | A named empty vector in its own block, then `swap(member, none)` | `fn_80047188` |
| `x *= y` for vectors: all products first, then all stores | `v.Set(v.x * s.x, v.y * s.y, v.z * s.z)` at the call, with a named reference to `s` | `ParseNextActor` 482/482 |
| Retail moves a constant out of a loop (`lfs f25` before it), ours loads it at each use | Let an inline function return the constant (`static float InfiniteMass() { return 1e30f; }`): the value then gets its own register with a longer life | `CActor::Update` 1e30 |
| Ours moves one address too many out of a loop | The loop has too many instructions before optimization. Write a vector sum out in the constructor (`vector3 arm(a.x - b.x, ...)`) in place of `a - b` | `CActor::Update` |
| `x += v` or `x.Dot(v)` on a member: y and z are loaded in another order and other registers | An inline accessor that returns the member by reference (`EditMove() -= ...`, `Position() + move`) | `CActor::Update` (28 instructions) |
| A static struct is addressed as `symbol+12`, retail uses `addi r7,r30,12` | Fill the struct in one member function of its own (`s_update.Start(*this)`) | `CActor::Update` (30 instructions) |
| Retail reads the end of a list again at each step of a loop, ours once | `end()` as inline member of the list, called on the member itself, not through a local reference | `CActor::Update` |
| A product of quaternions: other registers in all 30 instructions | A named result that is filled in the order w, x, y, z | `CActor::Update` |
| The constant for a static vector is loaded late, just before the stores | Clear it in an inline function of its own | `UpdateBasicPhysics` 433/433 |
| A zero register is shared by two arms that end in the same test and body | The original wrote test and body in both arms; the compiler merged them. Put the vector temporary in an inline helper, so that both copies use the same stack slots | `HandleCollisionToActor` 611/611 |
| `li rN,0` stands after the `cmpwi` of a null test, not before it (or the reverse) | `Get() ? p->Accessor() : 0` with a nested accessor, or `IsNull() ? 0 : p->member` | many functions in `actor_collision_response` |
| `lwz r0,N(r28); mr r3,r0; cmpwi r0,0` before a call on a part of an object | The test is `parts ? parts->Part() : 0` with an inline accessor. With a plain member instead, the default goes first and the copy is gone | `fn_800C9194` 1659/1659 |
| `subfic`/`adde`, then `lwz r3,N(r3); b; li r3,0` (value first, 0 last) | `bool none = IsNull(p); return !none ? p->Part() : 0;` with an accessor. `none ? 0 : ...` puts 0 first; a plain member gives `li r0,0` and `mr r3,r0` | `fn_800C9194` 1659/1659 |
| `mr r3,rX` of the object is one instruction late before an assignment of a whole structure | Declare `operator=` with its usual result `T&`, not `void` | `fn_800C9194` 1659/1659 |
| Two member loads through one pointer are in the wrong order (y before x) | No locals for the members: a pointer to their structure, and each member written where it is used | `fn_800C8D08` 136/136 |
| Address of a vector argument is computed late, and saved registers are rotated | Pass the vector as a temporary (`f(..., vector3(0.0f, -h, 0.0f), ...)`), not as a named local | `fn_800C8D08` 136/136 |
| A comparison appears twice with cr0 and then cr4 | An extra `int` copy of the test through an inline function that returns bool | `Turn__6CActor...` |
| A constant differs from the decimal value by one in the last bit | The original computed it: `0.3f - 0.01f` is 0x3E947AE2, `0.29f` is 0x3E947AE1 | `fn_800C77F8` |
## 2026-12-24: constants inside inline functions, and other order levers

| Symptom in the diff | Verified source lever | Evidence |
|---|---|---|
| A float constant is loaded after a store or late in the block; ours loads it earlier, all else is equal | Put the statement WITH its constant in an inline function. A constant that is passed as an argument does not help | `fn_801C0E5C` 15 to 0, `fn_80249F18` 27 to 17, `fn_80249334` |
| The old value is loaded before the factors of `value += speed * time` | Inline function `value + speed * time` with three `float` parameters | `fn_80249F18` |
| `fsubs` of a squared distance one load later, two register pairs exchanged | Write each difference twice: `(a.x - b.x) * (a.x - b.x) + ...` | `fn_801C1AE8` 8 to 0 |
| `addi rN,r1,X` of the first array element's field, and stores to `0(rN)`, `16(rN)`, `32(rN)`; ours stores to the stack directly | The index is a variable with known values (`side = 1; ways[side].x = ...`) | `fn_801CA1F4` 34 to 4 |
| Loads or `li` of the start values of a loop in another order | Declare the counter before the last start value: `float a; int i = 0; int best = -1; for (; ...)` | `fn_801CA1F4` 4 to 0 |
| A comparison stands between the stores of a neighbour's start values | Compare after the initialiser and also change the store order in it; test both together | `fn_801E6F30` 12 to 0 |
| `cmpwi rX,4; bne`, the body, then a switch tree that starts with `bgt` on the same comparison | `if (type == 4) {...} else { switch (type) { case 4: default: ... } }` | `fn_8024A4C4` |
| Only the spill slots of addresses are in another order | They follow the hash table of the PRE pass, whose size is half the number of instructions. A form with a few more instructions that later passes remove changes it, for example two equal case bodies | `fn_80249334` 24 to 0 |

| One address or load is made a little too early and lives in a saved register across a loop | Remove the local that caches it (`lights = &self->lights`) and write the expression at each use; the compiler shares it itself | `fn_80202C7C` 355/355 |
| A constant is stored to two members and the order of all stores around it differs | `a = b = K` stores `b` first. Try both chains with the natural order of the other stores before a search over orders | `THPPlayerOpen` 274/274 |
| Two float registers are swapped in a function that wraps an inline function | Write the body out, with an early `return` for the range check. The inline can still be right elsewhere | `SetMaterialAlpha` 63/63 |
| A last argument move, or a jump to the end, differs in nested `if`s | Early `return` for the failure case | `fn_80200958` |
| A float stays in `f1` before a call without a visible use | The prototype lacks an argument: compare with the definition | `enemies_world_combat_tail` |
| Loop with `count - saved[level]` in the test: other registers throughout | Write the expression out in each loop test, not in an inline function | `fn_8020492C` 143 to 15 (the rest is the write-gather pipe) |
| One zero register is shared by `stb` and `stw` | An inline setter with several `int` parameters | `fn_80202C7C` 57 to 8 |
| `u8 * float` converts with an extra `xoris` | `(uint)` before the `u8` | `fn_8020492C` |
| Ring-buffer loop reads its index again each time | `volatile int` for the member that an interrupt changes | `fn_80206078`, `fn_80206508` |
| `li r0,-1; stw` again for each call with a colour | A struct with one `GXColor`, built from a literal | `fn_80207100`, `fn_802072B0` |
| Order of the pointer sums of an array element | Take the element by reference (`MeshChunk& chunk = chunks[i]`) | `CDynamicMeshResource::Load` |
| Shifted index in `r0`, pointer in `r11`, sum in `r9`; ours ties the sum to the index | One variable takes the sums of two statements: it is then allocated globally and not tied | `fn_80203244`, `fn_802034D8`, `fn_802038C4` |
| `mr rX,rY` of a loaded member before a loop that holds an (approved) asm block | The block does not name `"memory"`: the load is moved out of the loop and becomes a copy | the same three |
| Approved asm: loop branch is 0x4200 and not 0x4220, or the object file is missing without a message | SN's assembler ignores the hint of `bdnz-`: write `bc 17,0,1b`. It does not know `mtgqr`: write `mtspr 912+n`. `check.py` does not see the hint, `verify_unit.py --symbol` does | the same three, `fn_80203208` |
| `addi rN,r1,X` (address of a local object) is set just before the loop and used only after it; ours keeps a `lis` in rN instead | The test after the loop goes through an inline method: `if (!bounce.IsEmpty()) p = new C(bounce);`. Its `this` is the pseudo that gcse moves up | `fn_80070C98` 149/149 |
| `li r6,0; li r7,0` stored in two neighbouring words, although r0 holds 0 already | One 64-bit member: `unsigned long long time` set to 0 | `fn_800708D8` 66/66 |
| The compiler writes an object without functions and without a message | Do not put `__asm__` names on constructors, destructors and methods that the unit defines. Use the mangled names in `tools/sym_fixups.json` | `scene_materials_navigation_suite` |
| Paired singles: built-in or assembly? | `__builtin_psq_l(p, W, GQR)` and `__builtin_psq_lu` always give `addi` and `0(rX)`; a plain load through a `mode(PS)` type gives `psq_l f,8(rX),0,0`; `__builtin_psq_st(p, value, W, GQR)` does fold the displacement. Retail `psq_lu f24,8(r20),0,6` on fixed registers is therefore probably an asm block | `fn_80203244` |

### Two tests of one value that ours joins (2026-12-24)

| Symptom | Lever | Example |
|---|---|---|
| Same instructions, but `branches.py` shows a `bne cr7` that lands one instruction too far: it skips the second test of the same value (`beq cr7`) | Jump threading joined the tests. Test a copy: the second test stands in an inline function with a local, `int index = renderIndex; if (index) ...`. A parameter alone (also `const`, `unsigned`) is replaced by the original value | `RenderActor` and `UpdateActor` in `scene_level_management_suite`, six functions |

## Function-scope pointers and allocation order (`skeleton`, 2026-12-24)

- **Loads are repeated after each store through a pointer, but ours are kept:** the base of the pointer must be unknown to cse. A pointer variable that is set again with `p = param + 1` at several
  places of the function has no known base; `param[i]` or a new variable for each loop does.
- **Two saved registers are swapped (`REG_N_REFS`):** give one of the loops its own copy of the pointer (`const Bone* bone = bones;`). Place the copy after the last use of the first name, else a `mr` stays.
- **`param + 1` is computed and spilled before a call at the top of a branch:** the assignment stands after the last call of that block. gcse inserts the shared value at the end of the block, combine merges
  the two only if no call is between them, and sched1 moves the result up.
- **A pointer increment stays next to a reduced address in a loop:** the address has no benefit for loop.c. A second use inside the loop (local `const T* p = &b;` in the inline helper) removes the increment.
- **Order of the `addi` at the end of a loop:** it follows the order in the `for` header, with the addresses that belong to a counter directly after that counter. Try `++pointer, ++i`.

## An address is computed a second time (`mr` in ours, `addi rX,rObj,off` in retail; `portal`, 2026-12-24)

gcse joins two reads of `object.field` when both use the same pointer register. If retail computes the address again, the first read went through a pointer that was still in "memory" for cse:
an inline function with the parameter `const T* const& pointer`, or a small wrapper object. `static inline vector3 PositionOf(const CActor* const& a) { return a->position; }`, `position = PositionOf(&camera);`.
Do not pass a function parameter itself this way (`PositionOf(self)`): that puts it on the stack (frame 8 bytes too large).
| `add r9,a,b` has its operands swapped, or a shared `base + n` is computed too early, in a vector `insert` | Expansion order of the arguments of an inline copy | Write the copy as an inline function with the target first, `(to, from, count)`; a backward move takes `(to, distance, count)` (`fn_80248020`) |
| `lbz r0,8(r31)` ... `stb r0,8(r1)` for an empty class | The empty member is assigned from a by-value parameter | `void Init(Empty source) { member = source; }` (`fn_8024F5F8`) |
## Inline helpers and constants: levers from the sound manager and Yabu (2026-12-24)

| Symptom | Lever | Example |
|---|---|---|
| The load of the next constant stands before the `fadds` and `stfs` of the statement before it | Put the statements in an inline method (`swing.Restart()`), with the sum in its own method (`Random()`) | `fn_801BFD4C` |
| A returned structure is copied through a saved pointer (`addi r30,r1,24`), retail copies from the frame | Put the `if (stale) value = Build();` in an inline function that returns a reference to the value | `fn_801BEB98` |
| Two `lis` for float arguments `-x` and `x` are swapped | One `const float` variable for both: `f(-spread, spread)` | `fn_801BE014` |
| Constants of a loop sit in other saved float registers | Declare them as variables inside the loop and try the orders; outside the loop the registers differ | `fn_8007CC5C` (5 to 2) |
| Each call of an inline helper with a reference argument needs its own stack slot | The helper takes the value: `UseHeap(unsigned int heap) { f(heap); }` | `scene_post_processing_sounds_suite` |
| Extra registers for `this` of a small vector | Assign the members directly, not through `Set()` or a constructor | `fn_8007D2EC` |
| The slot of a local string is 4 bytes too small | `std::string` has its allocator after the pointer: 8 bytes | `CSoundInfo::Parse` |
| A search loop is rotated, retail tests at the top and jumps back | `for (;;) { at = find(); if (at != -1) {...} else break; }` | `CSoundInfo::Parse` |

## Links, pre-cache lists and materials (2026-12-24)

Evidence: [material_manager](../units/materialmanager/index.md), [pre_cache_manager](../units/precachemanager/index.md), [link](../units/link/index.md).

| Symptom | Lever | Example |
| --- | --- | --- |
| Retail moves the arguments in order (`mr r3; mr r4; li r5`), ours puts `mr r3` last, at every call of one function | The callee returns `void`, not `int`. The reverse also occurs: `x_memset` returns a pointer | `Iff::read`: `CBaseTextureStage::Load` 62 to 10; `fn_80072914` 7 to 0 |
| Several loops of a function use one saved register for their counters, ours uses different ones and other variables rotate | One `int i` for all these loops, declared before them. A counting-down copy of a loop shows it too: the count is in the register of `i` | `fn_80072F58` 97 to 2, `fn_80072B88` 14 to 0, `fn_80072678` 24 to 0 |
| The string of a search loop is loaded again (`lis; addi`) before the loop, inside it and after it, ours keeps the address in a register | Write the loop in the function with the literal at each call, not as an inline function with a `const char*` parameter | `fn_80072678`, `CBaseTextureStage::Load` |
| A list walk starts with a jump to its test (`b test`), ours has a copy of the test before the loop | Put the compared value in a local before the loop (`int key = material->sortKey;`) | `fn_80073C78` |
| Two loads of a virtual call are swapped and the null test of `delete` jumps past the store of 0 | The source tests the pointer itself: `if (p) { delete p; p = 0; }` | `fn_800741C4` 3 to 0, three functions |
| Bit fields are stored before the constructor of a later member | All fields are in the initialiser list, in the order of the class | `fn_80074588`, `fn_800745F4` |
| A return block in an inlined loop stands before the loop | Two `if`s that each return, not one with `\|\|` | `CBaseTexture::IsLoaded` in `fn_800743EC` |
| The address of an array element is made before `new`, the store comes after a long setup | The setup belongs to the constructor: `list[slot] = new T;` | `fn_800740E4` 15 to 0 |
| The stores of a class follow in retail's order of its inline functions, but one constructor is only inlined and has no copy | `#pragma interface "other_name"` before that one definition and `#pragma interface` after it: the compiler then writes no copy | `CRenderTargetTexture` |
| `frequency.x` is loaded again after a call that got its value | The inline function takes `const float&` | `Wrap` in `fn_800711DC` |
| `mr r3,rN` before a call through a function pointer, ours uses `addi r3,r1,N` again | An inline function with a `const char*` parameter around the call | `FileExists` in `LoadPreCacheFiles` 17 to 0 |
| `lha` and a compare against `n` of a loop index that is 0 | An inline accessor with the index as a parameter | `Stage(0)->GetTextureIndex(0)` in `SetupDefaultMaterial` |
| Loads of the arguments come before the stores of a new object | The real `operator new`; an inline wrapper hides from the compiler that the memory is fresh | `Add__15CLevelFragmentsFi` |

**Out-of-line copies of inline members.** `#pragma implementation` and then `#pragma interface`, both without a name, before the first `inline` member of the
source file: each inline member is then written out after the normal functions, in the order of the definitions, and the tables of virtual functions stay
external. A member must be defined before the functions that inline it, and after the functions that only call it.

**Order of stores.** For a constructor or a clear function of up to 20 stores, a script that moves one line at a time and keeps the better result found the
exact order in under a minute (`DeferredPreRender`, `CBaseTextureStage::Initialize`). When it stops at 2 to 5, repeat one store.

## A constant is loaded late, as if a block ended (`intersection`, 2026-12-24)

Symptom: `lis` is early, but `lfs` of `1.0f` and its `fdivs` come after earlier stores. Lever: the constant stands in an **inline function**, here `operator/(const vector3& v, float s) { return v * (1.0f / s); }`,
not at the call. The scheduler then makes the constant load wait for the stores. If only the order of equal stores to two stack temporaries differs, the temporaries have swapped slots: the outer copy
(`Copy(a - b)`) gets its slot before the inner result.

The same lever for a constructor (`fn_80044A4C`, `save_files_front`): retail loads the constants of some fields directly before their stores and reuses f0/f13, others all at the top. The fields with late loads
are set in an inline function (`Clear`, `Reset`), the others in the constructor itself. Move the border one statement at a time, and write `a = x; b = x;` in place of `a = b = x` for the last swap.

## A second copy of a pointer is missing (`link_event`, 2026-12-24)

Symptom: two instructions fewer than retail, all saved registers shifted by one, and near a `do { } while (actor != start)` loop retail keeps `start` and `actor` apart and tests a condition register that it saved
in a general register. Lever: declare the value that never changes `const` (`CActor* const start = ...`, or `const CActor* end = start`). 88 of 389 different became 0.
A `const int` works too: `const int base` keeps `base + offset` as two separate additions (`fn_80045C68`, `save_files_front`).

## `li rN,0` for the last argument comes before `addi r3,r1,X` (`level_tail`, 2026-12-24)

Lever: the constructor call stands in an inline function whose result sets the flag (`damaged = Hurt(...)`, returning 1), not `damaged = 1;` before it. 2 of 74 different became 0.

## Owning `.rodata`: strings and tables in the right order (2026-12-24)

| Symptom | Fix | Example |
|---|---|---|
| A named string (`extern const char lbl_X[] = "C";`) appears a second time in our `.rodata` when it is an argument of a call | The compiler replaces the array by its value. Pass `&lbl_X[0]`, or put the literal in a small inline function that stands earlier in the file | `link`, `post_effect_link_events`, `water_warp` |
| Strings of a late inline function come first in retail, its code comes last | Define the inline function early, in the order of the retail code. A `static const` table inside it makes the compiler emit the function at once: use a named table before it | `link_cause`, `link_conditional` |
| A table with its strings stands at the end of the file, after the constants of the late functions | A file-level `static const` array: it is written last | `lbl_8025B50C` in `link_cause` |
| Property tables of functions in another unit stand between the strings of this unit | Several units are one original file. The unit with the ordinary functions owns the whole range, tables included, as named data before the function whose strings follow | `scene_particles_link_events_suite` |
| The range is a multiple of 8 only without its last `float` | End the range before it and read it through its label | `lbl_80288CE0` in `render_stage`, `lbl_80260620` |
| One unit repeats the "x_debug.hpp" strings several times in its range | It is several original files: cut it there. Each part owns one run | `world_effects_front`, twelve units |
| Four saved registers are rotated in a huge function; the allocator needs ONE instruction less in a long life | Change one inline setter at a time in the whole live range and compile all of them at once. Here `Set(const string& text)` in place of `member = string(word)` | `fn_8008FCF4` 3158/3158 |
| `li rN,0` in one arm is missing in ours, and so is a second copy of an object's address | cse saw through an earlier test. Write the merged code twice: `if (length > 0) scale; else { other way; if (length > 0) scale; }`. The compiler joins the two copies later | `fn_801E894C` 210/210 |
| A flag is compared twice with `cmpwi r8,0`; ours keeps the comparison in cr7 | The flag comes from an inline function that returns `bool` | `fn_80253ECC` 143/143 |
| `beq; cmpwi rA,0; b L; cmpwi rB,0; L: beq` for a test with two sources; ours has one more branch | `if (a && b) X; else if (!a && c) X; else Y;` with X written twice, not `a ? b : c` | `fn_80253ECC` 143/143 |
| Two boolean results have each other's register in a function with several ranges | Leave out a test that the earlier branches have already decided (`else if (!everyHour)`), and try the order of the flags | `fn_8005B898` 31 to 5 |

## Read the PS2 code first for the order of statements (`level_tail`, `material_manager`, 2026-12-24)

`python3 tools/names/ps2_disasm.py NAME` prints the PS2 function (name from `ps2-gc-function-matches.tsv`). Its compiler moves far less, so repeated stores and the order of statements are still visible. It solved three functions that had resisted 20 or more forms each.

| Symptom | Lever | Example |
|---|---|---|
| `li r6,0; addi r3,r1,8` before a constructor, ours the reverse, and a result flag is set nearby | The flag is set **after** the next call (`TakeDamage(damage, 1); damaged = 1;`). The scheduler moves it up, but the order of the arguments keeps the trace | `fn_8005191C`, `fn_8004EDAC` 2 to 0 |
| Order of the stores in an initialiser, and no order of single stores matches (all 362,880 tried) | One member is set twice. The PS2 code shows which one and where; many other repeated stores match too, so do not choose one by search alone | `CBaseMaterial::Initialize` 10 to 0 |
| Retail saves a null test in a register (`mfcr r30`, later `mtcrf 128,r30`), ours compares again | The first test and the later ones must use the same variable. `gcse` replaces a copy of the pointer only outside the block of the copy, so a helper `Ready(bitmap)` breaks it: put the test in the same inline function that sets the local | `CBaseTexture::ReadyBitmap` in `LoadImageFile` 3 to 0 |
| `mr r3,r10; mr r10,r3; mr r3,r10` at the end, and the saved registers of reference parameters are rotated | Repeat the assignments in each branch of nested `if`s and put the value in a separate result variable. The compiler joins the branches after register allocation, but each store counts for the priority | `CBaseTexture::GetFrameInfo` 29 to 0 |
| A constructor loads float constants one by one, right before their stores | Groups of members are set by inline functions **without parameters** that contain the constants. The group whose constants load last is a second function | `CGameSettings` 49 to 0 |

### Levers of 2026-12-24 (second pass over near matches)

| Symptom | Lever | Example |
|---|---|---|
| Constructor: the member values are loaded before the address of the virtual table, although a sister class has the other order | The class derives from the sister class. Expand the base constructor: it stores the base table first, the dead store is deleted, but it moves the final table store to the end | `fn_8005E694` 19/19 |
| Two spill slots of addresses are swapped, all else is equal | Slots follow the bucket of the address in the gcse hash table (`(register number + constant) % size`, see `-dG`). A parameter with the right type instead of a cast copy lowers all pseudo numbers by one | `fn_80047188` 544/544 |
| A copied struct is read back through a pointer (`12(r8)`), ours forwards the values from the registers; or an address is computed again | Pass the source in a small object that holds a pointer (`struct Source { const T* value; Source(const T& v) : value(&v) {} }`), or as `const T* const&` | `Turn` 1663/1663, `fn_8004F6CC` 160/160 |
| `addi` of a member's address stands before `addi rN,r1,X` of a local in a vector subtraction, ours the reverse | Inline getter that returns the member by reference: `CameraPosition(camera) - position` | `fn_80062240` 456/456 |
| Two uses of a loaded value are in two registers (`mr r8,r10` after the load) | Something with a second jump to its end must stand between the load and the uses: a getter with an early `return`. One use reads the member again, the other the local | `fn_80061228` 57/57 |
| `extsb r0,r0; cmpwi r0,0; beq; bge` on a `signed char` member, ours `extsb.` | The second test is an inline function (`UpdatesEarly(actor)`) | `fn_8004AEA4` 3 to 1 |
| Format text address (`addi r3`) one place too early before a variadic call | The function returns `int`. `flip_returns.py` does not see functions behind a macro or with an `__asm__` name: test those by hand | `fn_802054EC` 115/115 |
| Address of a container is computed for each call before a block, and kept after it | Real class: the container derives from the vector and has an empty inline constructor, elements go in through an inline `Add(text)` | `LoadPreCacheFiles` 87/87 |
| Registers of two variables are swapped and one gets the preference of the other | Read the operands of `subf rD,rA,rB` (= rB - rA) again: the subtraction can be the wrong way round in our source. Then the code is wrong, not only the registers | `fn_8004F6CC` 4 to 0 |
| `li r0,1; bgt; li r0,0` after a call, ours sets the 1 before the call in a saved register | `return f() > 0;` instead of a variable set to `true` first | `CLevel::Render` |
| Two loads of the same constant from another file stay apart in retail; ours joins them | Give the label a second extern name (`extern const float noLevel __asm__("lbl_80280FD4");`) and use one name for each meaning | `fn_80253ECC` 143/143 with labels |
| Constant order: a float that is only passed by reference comes before an earlier 0.0 | `const float x = 0.0001f;` at the start of the function and `float(x)` at each call | `fn_800614B8` 105/105, .rodata equal |
| Our object has a separate copy of an inline constructor that retail does not have | The class has its first virtual function in this file, so the compiler writes the constructor out. Only declare it in the class and define it `inline` in the file that uses it | `dynamic_mesh_morph_targets` |
## 2026-12-24: sounds suite, containers, Yabu

| Symptom in the diff | Source lever | Evidence |
|---|---|---|
| A constant is loaded too early, before stores that stand above it in the source | Put the code in an inline function: constants of an inlined body lose their "unchanging" flag and stay after earlier stores. The whole body of the function can be the inline one | `fn_801BEA80` 15 to 0 |
| A byte store of 0 stands after a word store of 0 in ours, before or after it in retail | Set the byte through an inline function with an `int` parameter | `fn_801BE168` 2 to 0 |
| `first` and `count` registers swapped in an inlined `erase` | No variable for a repeated difference: write `length - index` twice, cse merges it | `fn_8024CB50`, `fn_8024E92C` 11 to 0 |
| A field update stands one place too early near the return | Compute the full result in one expression before the updates; then test all orders of the updates | `fn_80245BF4` 4 to 0 |
| Two branches end with the same call; retail shares `extsb; bl`, ours repeats it | Put the statement after the call in both branches, not after the `if` | `fn_8007F598` 5 to 0 |
| Loop constants in another load or pool order | Write the whole expression with literals inside the inner loop; loop.c hoists it | `fn_8007CC5C` 2 to 0 |
| Update of a loop variable one instruction too early | Put the updates in the `for` header after the counter | `fn_8007D2EC` |
| A temporary returned by an inline function has a too early stack slot | Declare the function as an external member that returns the class | `CSoundInfo::Parse` |
| Address of a local object kept in a saved register up to its destructor | `do { ... } while (at != -1)` instead of `for (;;)` with `break` | `CSoundInfo::Parse` |
| Retail keeps a stack variable in a register over the loop end (`mr r11,r0` beside the compare), ours loads it again in the `switch` | Put the `++item` in every case and in `default`, not after the `switch` | `fn_8007F9A8` 8 to 0 |
| `addi rN,r1,X` or another address is moved out of a counted loop, retail computes it inside | Set the count variable (`int steps = 16;`) in an earlier block, before an `if`: the loop test then still exists when gcse runs | `fn_8007C52C` 94 to 8 |
| A constant 0 or 1 is moved out of a loop in retail and not in ours, or the reverse | `loop.c` compares threshold x life with the instruction count: change the depth of nested constructors (life) or use small `bool` methods (count) | `Update(CGame, CLevel)` 14 to 0 |
| Order of member stores in a constructor | Search all orders (up to 5 stores) or climb by swaps (9 stores); set vector members one by one | `fn_8007D648`, `fn_8007F0F4` |
| Order of the first stores of a message object | Pass the slot to the constructor: `SoundMessage(int slot, int kind)` | `Update(CMicrophone, CActor)` 29 to 9 |
| Retail loads a field again where ours reuses the first load, and nothing is stored between | One of the two reads goes through a member object that starts before the field (`actor->traits.has(0x80)`), so gcse sees another address. `volatile` also works but is a fake | `fn_800D7084`, `fn_800D739C` |
| A compare is repeated or copied (`mcrf`) at a loop for no visible reason, or registers differ after a chain of tests | The source has a test or a whole block that is never true and leaves no instructions. Do not guess it: read it in the PS2 code (`tools/names/ps2_disasm.py`) | `fn_800B0C98` 6 to 0, `fn_8005B898` 5 to 0 |
| `fneg` of a loaded constant, and the order of the constant loads does not fit | The constant comes from an inline function: `-StandardGravity()`. A literal `-9.8f` becomes one constant | `fn_80052EBC` 5 to 0 |
| After a small struct copy the destination address is in the first register (`addi r9,r1,N`) and the stores are in source order; ours has them swapped | A later use of the same local goes through an inline function with reference parameters: gcse adds a copy of the address that reload deletes | `portal` `Render`, section at the end |

## A loaded value goes straight into the register of the variable it is copied to; retail has `lfs f0` ... `fmr f1,f0` (`fn_800C13C0`, 2026-12-24)

- Mechanism (`global.c`, `expand_preferences`, read in the `-dg` dump as `;; N preferences:`): at a copy `B = A` where `A` dies and `A` and `B` do not conflict, `A` takes over
  the hard register preferences of `B` (here f1, because `B` is a float argument of later calls). The pass reads the instructions once, in order. Without a preference a float gets f0.
- Retail's `lfs f0; fcmpu; ...; fmr f1,f0` therefore means that `A` and `B` conflict: the pseudo of `A` is live again while `B` is live. One user variable held two values.
- Lever: use one variable for both values (`factor = material->m_friction` in the test, later `factor = self.m_physics ? ... : 0.0f; friction *= factor;`). The second value must be
  written to the variable directly (a ternary or `if`/`else`); a copy from an inline function (`factor = self.Friction()`) is forwarded by gcse and the variable disappears. 3 to 0 of 458.
- What does not work, and why: a second variable only for the product (the choice then has no f1 preference: 6), an inline function or a named temporary for the choice (cse and gcse forward single copies: 3 or 6).

## Before an indirect call, `lwz r0` (function pointer) and `lha r3` (`this` offset) stand in the other order; tail joined after sched2 (`fn_800C812C`, 2026-12-24)

- Mechanism (`haifa-sched.c`, `rank_for_schedule`; dump with `-dR -fsched-verbose=4`): after reload the two loads have the same priority (each is 2 cycles from its user and 4 from the call).
  The next rules are the relation to the last scheduled instruction, then "the instruction with more later instructions that depend on it", then the original order (`lha` first).
- The load of the function pointer writes r0. If a later instruction **of the same block** also writes r0 (here `lwz r0,140(r29)` of the test after the call), it depends on the load, and the load wins: `lwz; lha; mtlr; add`.
  A call does not end a block, but a label does.
- Cross-jumping runs **after** the second scheduling pass. So retail's code can show a label right after the call (a shared tail) although the block went on at scheduling time.
- Lever: where retail has the pointer load first and a shared tail follows the call, write the tail twice in the source (two early returns with the same statements) instead of one `if` around the first part. 3 to 0 of 321.
- Check: another call site of the same function in retail (0x364) has `lha` first; there a label really follows the call.
## `lwz r0,END; ...; mr rN,r0; cmpw rI,rN` before a list loop (`pad_opponent_choice`, 2026-12-24)

Retail loads the end of a list into a scratch register and copies it before the first compare; a plain `end` gives a direct `lwz rN`, an iterator structure gives the copy after the branch.
Lever: the end goes through a long-lived variable that is assigned again in the same block: `IntList::Iterator last(list.end()); near = last.p; int* end = near; for (near = list.begin(); ...)`.
cse keeps `near` as canonical and writes `end = near`; gcse cannot propagate that copy because `near` changes later in the block; combine and regmove leave `tmp = mem; end = tmp`.
Without the temporary object cse swaps `tmp = mem; near = tmp` and one more `mr` appears. Evidence: `analysis-notes/units/pad_opponent_choice/index.md`.

## Order of several `li` at the start and which local is on the stack (`ps2_material_and_shadow_managers`, 2026-12-24)

When the registers run out, the order of ALL declarations with a start value decides which local is spilled and whether reload takes its constant from another register (`stw r14,124(r1)`
instead of `li r0,-1; stw r0`). Try all orders of the neighbours too (120 for five), not only of the two variables in the difference. A load that retail does after the `this` adjustment of a
virtual call is an assignment inside the argument list (`f(a, last = p->x)`).
## Loop instruction count and leftover givs (2026-12-24)

Evidence: [font](../units/font/index.md), `fn_800B1CA0`, 62 differences to 0.

| Symptom | Cause | Lever |
|---|---|---|
| One address fewer (or more) is moved out of a loop (`addi rN,r1,K` before the loop), and the frame and the saved registers shift | `loop.c` `move_movables` moves a value when `threshold * savings * life >= instructions of the loop`, and the threshold drops by 3 for each one moved. `-dL` prints "Loop from A to B: N real insns" for both passes. The second pass also counts the increments that the first pass left for reduced givs | Remove a derived index: `int vertex = quads * 6` with `vertex + k` leaves six increments. A counter of its own (`vertex += 6` beside `quads++`) leaves none. Read the PS2 code: two `addiu` on two registers show two variables |
| Retail has `fadds fA,..; fmr fB,fA` and compares `fA`, and computes the same sum again in the block of the `||` | gcse PRE: the sum is in the condition and again after it | Write the test plainly and the sum again after it (`float nextX = x + width;`); do not assign inside the condition |

## An address is moved out of a loop in ours and computed inside in retail, or the reverse (`Update__6CActorFf`, 2026-12-24)

- Mechanism (`loop.c`, `move_movables`, read in the `-dL` dump as `Insn N: regno R (life L), savings 1 moved / not desirable` and `Loop from A to B: N real insns`): an address with one set moves when
  `threshold * life >= N`. The threshold starts at 71 in a loop with calls and falls by 3 with each move. The loop pass runs twice; the second pass starts at 71 again with the smaller count. Notes other than line notes count in a life.
- Lever: change N without changing the code. A `bool` accessor that negates another one (`bool IsValid() const { return !IsNull(); }`, used as `IsValid() ? a : 0`) leaves two instructions until combine. `Get() ? a : 0` is the base, `IsNull() ? 0 : a` gives 2 more, `IsValid()` 4 more.
- Compute the range first: read the lives and the count in the dump, and solve for the count that moves exactly retail's addresses. 11 to 0 in the passenger loop.

## Retail loads a member before a branch (`lwz` between `cmpwi` and `beq`) or copies it (`mr`) where ours loads it once at the join (`Update__6CActorFf`, 2026-12-24)

- Mechanism: gcse (PRE, `-dG` dump: `PRE/HOIST: end of bb N, copying expression E`) puts the load at the end of every block that enters the join. It does so only when one entry comes from a block where the value is lost (after a call).
  That entry needs a block of its own. Two labels that follow each other are joined by `mark_jump_label` (jump.c) unless an instruction or `NOTE_INSN_LOOP_BEG` stands between them.
- So retail had a loop or a statement without code at the end of the inner block (`do { } while (0)` of a debug macro, or a dead assignment). Both are inferred code: they need an approval. Not put in `Update__6CActorFf` (13 of 1599 left, 0 with it).

## The destination address of a struct copy gets the first register (`addi r9,r1,N`) and the stores are in source order (`portal` `Render`, 2026-12-24)

- Symptom: after `a = b` of a small struct retail has `stw x,4(r9); stw y,8(r9)` with the destination address in the first register; ours has the two stores the other way round and the address in a late register.
- Mechanism: the destination address must have one more use after the stores. Before allocation `rank_for_schedule` prefers the instruction with more `REG_DEAD` notes, so the store in which the address dies comes first;
  and local-alloc gives 3 uses a lower priority than 4. The extra use is the copy that gcse adds after the block copy when a later block computes the same stack address into a pseudo (`(set new addr)` with
  `REG_EQUAL (plus fp N)`). local-alloc makes the note `REG_EQUIV`; when the new pseudo gets no hard register, reload deletes the copy and writes `fp+N` at each use. Nothing of it is left in the code.
- Lever: a later use of the same local goes through an inline function with **reference parameters** (`Difference(saved, portalPosition)` instead of `saved.x - portalPosition.x, ...`). A direct member read or a
  direct call argument (`r4 = fp+8`) is not a pseudo and gives no copy. 40 to 26 of 1797.
- Limits: a reference declared in the same block as the copy becomes the same register (cse), and the address then lives in a saved register. If the gcse copy gets a hard register, a `mr rN,r9` appears.

## Two stores of the same constant: which one comes first tells the source order (`fn_8007DE70`, 2026-12-24)

- Before reload, `rank_for_schedule` compares priority first and then `INSN_REG_WEIGHT`: of two ready stores with the same priority, the one that ends the life of its register is issued first. When one `li` feeds two stores,
  that is the store that came LAST in the source. So retail `stw r9,40; ...; stw r9,36` means the member at 36 was assigned before the member at 40. The same holds for one `lfs` and two `stfs`.
- Registers that are used twice in one block (`li r9,3` ... `lis r9,vtable`) show the order of the first pass: the first value was dead before the second was loaded. The second pass cannot change that order.
- Dump both passes with `-dS -dR -fsched-verbose-6` (a hyphen; `=N` is refused).

## A dead store that retail keeps (`stw rA,N(r1)` directly before `stw rB,N(r1)`; `CLevel::Render`, 2026-12-24)

**Solved on 2026-12-26:** read through a pointer variable that is set twice. `CLevelList<CCamera*>* cameras = 0;` before the `if`, `cameras = &level->m_cameras;` in it, then `it.position = cameras->last`: alias.c does not know the base of
`cameras`, so the read may alias the stack slot and flow keeps the first store. Each loop also needs its own local `CCamera* camera = *it;`. 194 of 194 instructions (the stack offsets are another question).

These are the rules that a form must meet (SN `flow.c`, `mem_set_list`, and `toplev.c`; measured on `scene_level_management_suite`).

- flow deletes the first store when a later store of the same basic block has an `rtx_equal_p` address. Between the two, only these keep it: a call, a label, a store that may alias, or a read that may alias.
  A read through an argument (`level->x`, a reference to a member) never aliases a stack slot. A read through a pointer that was loaded from memory (`cameras[0]`, a member of `*it`, a variable that is set twice) does.
- Unreachable code does not make the label: gcse deletes unreachable blocks, the jump pass before cse2 deletes the unused label, and cse2 ignores loop notes. Only its stack slots are left.
  Two objects in one dead block each get a slot; two dead blocks share one. The place of the dead block in the function does not change the offsets.
- A reference to the object made before a label gives `(mem (reg))` after cse1 only; cse2 makes the direct address again when the label is gone. If the label stays, the address gets its own register (`addi r27,r1,N`).
- The same store at the end of both arms of an `if` is joined by cross-jumping (jump2) and is kept, at the start of the join block.
- No jump pass runs between cse2 and flow. A label that loses its last use in `thread_jumps` is still a block boundary for flow and is removed by jump2, before sched2.
- Use `-da` and count the insn in each dump to find the pass that deletes it (order: jump, cse, addressof, gcse, loop, cse2, flow, combine, regmove, sched, lreg, greg, flow2, jump2, sched2).

Note (2026-12-24): two sections above disagree on whether cross-jumping (jump2) runs before or after the second scheduling pass. Neither was confirmed from a `-dJ`/`-dR` pair. What is measured: in `fn_800C812C` the
tail written twice gives retail's order before the call, and one shared tail does not. Check the pass order in a dump before building on either statement.

## Addresses of members are computed once before the first test (`addi rA,rSelf,N` before `cmplw`); ours computes them again in each block (`MoveWithoutStepping`, 2026-12-24)

Symptom: retail has `addi r30,r31,284; addi r24,r31,72` in the first block and uses `4(r30)`, `8(r30)` in the whole function, but reads the first field as `284(r31)`. Ours has a new `addi r9,r31,284` in every
block. Cause: the PRE of gcse (`-dG`, lines `PRE/HOIST: end of bb N, copying expression E`). It is block-based lazy code motion (`lcm.c`) and places a computation only at the entry of a block. If the first
test is in block 0, together with the parameter copies, nothing can be placed there. Retail had a block boundary after the parameter copies that still existed at gcse time: a loop that never runs
(start value and test, folded later). `do { } while (0)`, an empty `if` and `goto` vanish in jump1 and do nothing. Reference locals in the source give the `addi` too, but then the first field is read as
`0(r30)`: that tells the two causes apart. Open: which real statement stood there (see the unit's `index.md`, Fable pass 2).

## Joining a large file: constants, labels and late functions (`Sumo`, `PlayerObject`, 2026-12-25)

- **Functions after the static initializer, without `-finline-functions`:** put `#pragma implementation` and `#pragma interface` (in this order) before them and define them
  `inline`. The compiler then emits them late. Example: `PlayerObject.cpp`.
- **An inline function with a `static const` local** is not delayed: it is emitted at its place.
- **`static const float` locals are emitted in the order of first use**, not of declaration. A wrong pool order can be fixed by a named constant that is used earlier.
- **A missing 0 before a double** in the pool is often only the padding to 8 bytes.
- **Inline methods in a class of a header with `#pragma implementation`** are written out as separate functions, and `main.dol` grows. Put a small value class (`color`) in a header of its own with `#pragma interface`, and a helper that only
  one file needs in that file as `static inline` (`GameEvents`, 2026-12-25).
- **One saved register too few around the last argument of a call:** `f(..., *Cast(level->Player(0)))` against `CPlayerObject* victim = Cast(level->Player(0)); f(..., *victim);`. The local brings back retail's copy
  of the object (`Apply` of `CLinkEventToApplyJinxAttackDamage`, 116/116; eleven forms of the test before the call changed nothing).
- **The method tables need `vtable` pairs** in `sym_fixups.json` (`["_vt.X", "__vt__X", "vtable"]`). Without them the linker adds the tables again and `.data` grows by their size.
- **Constants that nothing reads, after the pool of the initializer:** the file cannot own them. Give it `.rodata` up to there, read the rest by label, and put them in a unit with data only.
- **A label instead of a literal changes the code.** What brings retail's code back:

| Retail | Form |
|---|---|
| One load, used several times | `const float& none = lbl_X;` or a named local |
| The value belongs to the caller | the helper takes `const float& zero` |
| `fmr` in a late branch | `float none = lbl_X; float& r = none; return r;` in an inline helper |
| Loads stay in the order of the source | declare the label without `const` (`extern "C" float lbl_X;`) |

- **`lis` loads of several constants in the order of the arguments, a zero included:** make every argument of the call a named `const float`, the zero too. Example: `CMonsterYabu::AdvanceFlankMode`.
- **Two groups of constant loads, one before and one after a call:** define the second `const float` after the call. Example: `CBaseNormalYabu::EnterScreamMode`.
- **Temporary objects at swapped stack places in a constructor call:** pass the class argument by value instead of by reference. Example: the constructor of `CNormalYabu2` (`Pillar value`).
- **A byte member set from a shared zero register:** an inline setter that takes `int`. Example: `SetTouchesPlayer`.
- **The address of a table comes first in retail:** give the table to the inline helper as a reference. Example: `CMonsterYabu::ValueNow`.
- **A `const char` array that is used by name gives a second copy of the text:** put the text in a structure with one array. Example: `lbl_802825AC` of `Yabu.cpp`.
- **The first constant of a file:** a file with an integer-to-float bias has 8-byte alignment in `.rodata`. If all offsets are 4 off, the constant before the assumed border belongs to the file. Example: 0x80281F48.
- **Unread `int` in `.bss`:** a global `int` comes last; an object with an empty constructor keeps its place in the source.
- **`lis rN,-32728` without a relocation in the retail object:** dtk did not find it. Add it under `add_relocations` in `config.yml`; do not search for a source form.
- **The linker stops with code 99 and no message:** an undefined name. Compare `nm` of our object with the retail object and look for `U` names that `symbols.txt` knows under another name.
- **Retail calls a small late function that our compiler expands:** define it as `extern "C" inline T retail_name(const CActor* self)` and only declare the method in the class. Callers of the method keep the call. Example: `HasPublicSettings` in `Actor.cpp`.
- **Texts are written when the compiler reads the function, float constants when it writes the function.** The place of a text among the constants shows where a late `inline` function stood in the source. Example: `ChooseActorTypeName`.
- **An inline method with a `static` object is written at once, before the static initializer:** put the object in a `static inline` helper that returns a reference. The method then keeps its late place. Example: `Black` for `CActor::Color`.
- **`f12` and `f13` swapped with a label for 0:** only the literal `0.0f` gives retail's registers in `if (t > 0) t = max(0, t - time);`. Own the constants instead, with a table for those that nothing reads. A `const` array of the file
  that is not `static` is written at its place in the source, before the constants of the late functions. This replaces a unit with data only. Example: `s_constants` in `Actor.cpp`.
- **A constant of the static initializer gets a second place in `.rodata`:** declare `extern const float a __asm__("lbl_X")` for the readers and define the value under another C++ name with the same symbol, after the objects. An array of one value
  also keeps the place, but changes the order of the instructions.
- **One stack slot too few at a call with `const T* const&`:** give it a local `const T*`, not a `T*`; the conversion makes a temporary. The other way round it removes one. Example: `AddChannelConnection`.

## Where the compiler writes texts, numbers and method tables (2026-12-26)

Found with `PredefinedLinkEvents` (308 functions) and the small actors. Use it to find the original order of a file.

| Retail shows | The source had |
|---|---|
| The texts of an inline function stand early in `.rodata`, its code and its numbers late | the inline function stood where its first text is; texts are written when the compiler reads the function, code and numbers at the end of the file |
| Texts of a function stand before texts that its code uses first | a part of it was a function of its own above it (`RadiiAreInOrder` in the camera event) |
| An unread copy of a function's numbers | an inline function whose separate copy the original linker removed (`ComputeLineEndPoints`); needs the approved exception |
| Numbers of a normal function before the text of an inline one | the inline function stood below it, not in the class |
| Method tables of one file in the reverse order of what you expect | tables come out in the reverse order of the class definitions; a nested class whose table comes first was only declared inside and defined behind its owner |
| A table differs in one slot after a rename | a name that you invented replaces a virtual function of a base class (`Reset` is slot 66 of `CActor`) |
| `subfic`, `adde` before a test of a text | `string::empty()`, which returns a `bool`; `length() == 0` differs |

- A text whose value the compiler knows is copied when a function uses its label. Write the text itself, in the right place, or give the label a second name with `__asm__`.
- `#pragma interface` counts for one header file. A class gets its table in its own `.cpp` when it stands in a header without the pragma, and its first virtual function that is not inline is defined there.

### Structures and helpers when two halves become one class (2026-12-26)

| Symptom | Lever | Verified on |
|---|---|---|
| One saved register too many: it holds the address of a local structure that is passed twice; retail computes the address again | A member of the structure has a constructor (`vector3`). Give C structures plain members | `CSounds::SetOffset` 42/42 |
| The class makes its method table, and extra copies of its inline helpers appear | The compiler writes out inline members of such a class. Put the helpers in the base class (another file makes its table) or make them free functions | `CDynamicMeshBase` 47/47 |
| Floats are copied one by one where a plain copy uses word registers | The function gives another vector type (`Anim::CVector3`) that converts to `vector3`; see the PS2 name | `CDynamicMeshBase::Update` |
| A file has its own short form of a list, and every field behind it is 4 bytes off | Compare the sizes first (`Portals` has 12 bytes, the real list 16) before you look at the code | `CWaterWarpFullscreenEffectPS2` |
| A class must write its method table, but `#pragma implementation "x.hpp"` also gives copies of inline helpers that retail does not have | Move the bodies behind the class, after `#pragma interface "x_inlines"` (a name that no file implements); end with `#pragma interface`. In a `.cpp` one such line after the last include is enough | cameras, `PathFollower`, `ScreenSprite`, `CFreeFollowCameraBehavior` |
| The same, for one class of a big header with many small functions in its body | `#pragma interface "some_name"` before the class, a plain `#pragma interface` right after its opening brace, `#pragma implementation "some_name"` in the `.cpp`: only the table is added | `CCreature`, `CPlayerObject` |

## Two parameters have each other's saved register, and their priorities are equal (2026-12-26)

Evidence: `SpawnParticle` of [ParticleContainer](../units/particlecontainer/index.md), 4 different to 0.

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| `mr r22,r5; mr r23,r6` in retail, `mr r23,r5; mr r22,r6` in ours, nothing else. `-dl`: the priorities (`refs * log2(refs) * 10000 / live length`, as an integer) are equal | Take the address of the parameters that must lose: `const int& f = flags;`, or pass them to an inline function by `const&`. `gen_mem_addressof` moves such a parameter to a **new pseudo with a higher number**, and in a tie the lowest number goes first. Do it for every parameter that must come after the winner (`flags` alone or `vars` alone changes nothing). A parameter that is a reference itself cannot move: `&matrix` is its value | 4 to 0 |

The code does not change: the address is resolved again before `gcse`. It works only for ties; it does not change references or live lengths.

## The two address registers of a struct copy are swapped (2026-12-26)

Evidence: `Render__7CPortalFR7CCamera` of [Portal](../units/portal/index.md), 26 different to 0 of 1797.

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| The copy loop of a large struct (`m = Product(a, m);`) has source and destination in each other's register (`r6`/`r7`), the rest is equal | Assign through an inline function that takes the **pointer to the destination by reference**: `static inline void AssignTo(matrix4* const& to, const matrix4& from) { *to = from; }`, called with `&m`. A plain reference, a plain pointer or `operator=` changes nothing | 26 to 0 |

The pointer is then an address-taken temporary until after `cse`, so the address is one instruction and one register more when the first scheduler and the allocator count. It is the lever of `PositionOf(const CActor* const&)`
and of "Two parameters have each other's saved register": **pass an address or a parameter to an inline function by `const&`** when only registers differ. It is cheap to try with `tools/search/variants.py`: one variant for each argument.

## A constructor stores its members in an order that no order of the source gives (2026-12-26)

Evidence: the constructor of [WaterWarpFullscreenEffect](../units/waterwarpfullscreeneffect/index.md), 36 different to 0 of 198, after more than 4,000 forms that only changed the order.

| Symptom | Verified source lever | Evidence |
| --- | --- | --- |
| A constructor sets many members to constants. Retail stores some of them (the sizes and limits that nothing changes later) first, before it loads the next constants and before the method table store; ours has another order of stores and loads | Make the members that never change **`const`** and set them in the initializer list. Look for members that only the constructor writes; try whole groups, because one member too many or too few gives 23 to 27 | 36 to 0 |

A store to a `const` member and a load of a constant carry the "unchanging" flag, so the scheduler sees other dependences between them than between ordinary stores and loads. Before you search over store orders, list the members that only the constructor writes.

## CodeWarrior: an unread `0.5, 3.0` (doubles), once or twice, at the start of the `.sdata2` of an SDK file (2026-12-26)

These are the `static const` locals `_half` and `_three` of the inline `sqrtf` and `sqrt` of the C library's math.h. GC/1.2.5n writes the static constants of an
`extern inline` function into each file that includes it, also when nothing calls it. Include `game/sdk_math.hpp` first. Six files use it (`sdk_gx_light`, `sdk_gx_pixel`,
`sdk_mtx`, `sdk_mtx44`, `sdk_axfx_reverb`, `sdk_thp_dec`).

## An unread constant between the constants of late functions: find the real function first (`Portal`, 2026-12-26)

| Symptom | Lever | Evidence |
| --- | --- | --- |
| One unread word between the constants of two late (small) functions, and no function of the PS2 build fits | Look for a helper that is **expanded in place** in a large function and stands between the two in source order. Its separate copy was written late and removed by the linker. Count its constants: they must be the unread words, in order. Put the definitions in source (PS2) order and give that helper the `.stripped` form | `ActorIsNear`: one constant 0, behind `Update`; `Portal` 71/71 and `.rodata` 1280/1280 |

How to see that a file was compiled with `-finline-functions`: sort its functions by size. If all below a size (about 0xD0 to 0xEC bytes) are late and all above are in place, the late ones are not
`inline` in the original; every small function of the file has a late copy, also those whose calls were all expanded. An invented function is then never needed for an unread constant.

## Traces of code that left no instructions: three kinds and what each does (2026-12-26)

| Symptom | Lever | Evidence |
| --- | --- | --- |
| Loads at the start of a function are in another order, or a `lis` is computed twice where retail keeps one register; a label seems to end the block chain of cse | A loop that never runs (`for (int k = 0; k < 0; ++k) { }`) or `do { } while (0);` at that place: its loop notes end the chain of cse1 and are a barrier for both scheduling passes | `Scale`, `Move` of `actor_hierarchy_behavior_suite` (exact with `do { } while (0);` as first statement) |
| The order inside one block is right only if the block is split at a place where retail has no jump | A test whose arms only set a value that nothing reads (`if (a == 1) v = 1.0f; else v = 2.0f;`). flow deletes the sets, but the jump stays until jump2, after sched1, the allocation and sched2 | `PostRenderAfterOverlays` of `shimmer_effect_draw` (84 to 0 with piece 2) |
| A constant that is stored several times is copied to a second register (`fmr f13,f31`) | A variable that is set to the constant twice (once before the stores, once later, unread): `zero = 0.0f;` | same function |
| A `lis` from the start of the function is not used again after an `if (flag)` | Count the uses of the label: cse follows a jump only to a label with **one** use. Nest the tests so that the other jumps go elsewhere (`if (a && b) { if (c) missing = 0; if (!missing) {...} }`) | `PostRender` 99 to 82 |

All but the last row are inferred code: each needs an approval (see `AGENTS.md`).

## A constant's `lis` outside the block, and the order of a function's constants (2026-12-26)

| Symptom | Lever | Evidence |
| --- | --- | --- |
| A float load (`lfs fN,K(r9)`) comes later than ours, last before a call, behind stores of the same priority | In retail its `lis` was not in the block at the first scheduling pass: the load then gets no raised priority and loses the tie. The constant went into a variable first and a test changed the variable: `float v = 0.01f; if (c) v = 0.0f;` and then the literal again. Needs an approval | `MoveWithoutStepping` 5 to 0 |
| The code is exact but two constants of a function are in the other order in `.rodata` | A constant takes its place when the source first makes it, also in code that leaves no instructions. Find the lost statement that made it; a dead loop on a float (`for (float t = 0.0f; t != 0.0f; t = 0.0f) { }`) puts 0.0 first | `Scale`, `Move` of `actor_hierarchy_behavior_suite` |
| Three or four unread constants between the constants of two functions, equal to those of the function after them | A named array at that place (`extern const float lbl_X[3] = {...};`); named data keeps its place between the constants of ordinary functions | `lbl_802677AC` |
| All instructions are right, but a copy of a constant (`fmr f13,f31`) is in the wrong scratch register | The register comes from local-alloc and follows the place of the copy after sched1. Move the assignment to the other side of the call before it, also when nothing lies between | `PostRender` of `ShimmerEffectPS2` (3 to 0) |
| A dead test of `x.Member()` has no effect, of `x.member` it has | The accessor makes a copy that cse removes with the test; read the member directly | `space.actors.first` 0, `space.Actors().begin()` 116 |

Reading the scheduler (haifa, first pass): `adjust_priority` runs only when an instruction becomes ready through another one. An instruction that is ready at the start of the block keeps its priority. An instruction that sets or uses a register which crosses no call
depends on the call before it. The weight counts +1 for every `SET` (a store too) and -1 for every register that dies. The loop pass (`move_movables`) moves a constant when `threshold * savings * lifetime >= instructions of the loop`; the threshold starts at 1 + the number of free registers and loses 3 for every move.
PS2 names of the unnamed (`DEFAULT`) functions: read the symbol table of the ELF itself; they are the separate copies of inline functions, and where the PS2 code calls one, its compiler did not expand it.

