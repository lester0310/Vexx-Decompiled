# Recheck of the approved exceptions (2026-12-22)

Every exception that the project owner had approved was checked against the rules in `AGENTS.md`, "Before you ask for an exception".
"Removed" means compiled without the exception and compared with the retail object. The new forms are recorded in the unit pages.

## Removed

| Unit | Exception | What replaced it |
|---|---|---|
| `fn_80193748` | pin `r4` | The callee `fn_800D5944` takes a second argument, the animation |
| `fn_8019b670` | pins `r28`-`r30` | A real destructor: vector member, base class, `for_each` with a function object |
| `fn_8019e804` | pins `r29`-`r31` | `result = 0; if (...) result = 1; else if (...) result = 1;` (already in the playbook) |
| `fn_801a001c` | pin `r0` | A real destructor: string member, array of four `safe_ptr`, base class |
| `fn_801b2c84` | pins `r9`, `r11`, statement expressions | An inline accessor `Kind()` that tests for null |
| `x_string_cstr_ctor` | pin `r3` | `x_std::string` with an inline `New()` (`x_std_string.hpp`) |
| `x_string_reserve` | pins, five empty constraints | The same class; see the unit page |
| `sn_debugger_stub`, `fn_80003910` | assembly | An empty C++ function: it is one `blr` |

## Kept

| Unit | Exception | Result without it | Effect on a port |
|---|---|---|---|
| `GC_Input` | empty `ReportPadError` call | 70 of 72 instructions. An unread local (`s32 err = ...`) also matches, but it is as much a guess and hides that something is missing | None: it does nothing |
| `GC_Engine` | two stand-in functions | The constants 1.0, 1.0, 1000.0 are missing | Not compiled without `MATCHING_BUILD` |
| `GC_Engine` | `-finline-functions` | `.text` is 0x1854 instead of 0x19B0 bytes | None: use any flags |
| `HandleFootSphereCollision` | stand-in block | 737 instructions, other registers; four new forms fail too | Not compiled without `MATCHING_BUILD` |
| `GC_VRAM` | two `do { } while (0)` | 261 instructions, three registers rotated | None: each runs once |
| `sn_heap_grow` | `-G8` | 29 of 28 instructions. `__attribute__((section(".sbss")))` on `lbl_8031FF80` matches without the flag. The flag stays: it is how the library was built, and the attribute would be a GNU extension in the source | Replace the function: it uses the console's memory |
| `sn_va_arg` | CodeWarrior | 57 of 61 instructions with ProDG | Replace with `<stdarg.h>` |
| `sdk_mtx` | GC/1.2.5 | `fn_800300A0` fails with 1.2.5n, the other seven match | Rewrite the matrix functions |
| `collision_octree_load_faces` | empty constraints | Best clean form: 49 instructions differ. Open | None, but the constraints must go: other compilers may reject the register names |
| `x_string_resize` | pin, empty constraint | One pair of instructions swapped (`subf r5` / `mr r4`) after about 300 forms. Open | The same |

## Reviewed, not compiled again

- Assembly: 120 entries. 76 contain instructions that a compiler never emits (paired-single, cache, system registers). The other 44 have the
  register or frame evidence in `docs/asm-exceptions.md`; one of them, `fn_80003910`, was removed. A port must replace all of them: the SDK
  and debugger code belongs to the console, and the square roots in `x_math` become `sqrtf`.
- The SN library compiler (`libm`, `libgcc`): evidence in `2026-12-22-older-library-compiler.md`. A port uses its own C library.
- `sdk_thp_dec` (GC/1.2.5): still in work on its own branch.
