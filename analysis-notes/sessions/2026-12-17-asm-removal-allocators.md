# Inline asm removed from five allocator units (2026-12-17)

## Summary

Five units that were `Matching` but used inline asm and register pins now
match with pure C++ and **0 asm instructions**. The sixth unit,
[actor_list_init](../units/actor_list_init/index.md), reached 14/14 in pure
C++ on 2026-12-21 after its earlier demotion. `AudioInstance`, `bucket_core` and `x_memcpy` were
out of scope (user request).

| Unit | Symbol | Result |
|---|---|---|
| `allocator_callbacks` | `fn_801597B0` | OK 24/24, 0 asm |
| `string_allocate` | `fn_80159860` | OK 24/24, 0 asm |
| `allocator_context_allocate` | `fn_80159910` | OK 24/24, 0 asm |
| `allocator_context_debug` | `fn_80159970` | OK 28/28, 0 asm |
| `allocator_context_release` | `fn_801599E0` | OK 23/23, 0 asm |
| `actor_list_init` | `list<safe_ptr<CActor>>::list(const A &)` | OK 14/14, 0 asm on 2026-12-21 |

Gates: `ninja build/GJXP51/main.dol` and `shasum -a 1 -c config/GJXP51/build.sha1`
OK (`8b48e23a…`); `asmcheck.py` 0 for all five; report and dashboard regenerated.

The `extern ... __asm__("__nwa__FUiPCci")` declaration stays in the
allocate units. It is a symbol alias, emits no code, and is ignored by
`asmcheck.py` (same form as 44 other matched units).

## Lever 1: record-form `mr.` for a null test after an if/else

Retail:

```
bl fn_8024F6EC / li r3,0     ; two arms set r3
mr.  r3,r3                   ; record-form move = test
bne  skip
```

The natural `if (!block) block = game_allocate_bytes(total);` gives
`cmpwi r3,0`. Copying the merged value into a fresh local first makes combine
fold the copy and the compare into `or.`:

```cpp
void *block;
if (total <= 256) block = fn_8024F6EC(pool, total);
else block = 0;
void *result = block;          // the lever
if (!result) result = game_allocate_bytes(total);
```

Shapes tried and rejected for `fn_801597B0`: ternary initializer (23/24),
`unsigned int *` result (23/24), `block = 0` then `if` (size 92/96),
`char *` result (23/24), typed header write (23/24).

## Lever 2: keep `lwz -4(rX)` and `addi` apart (no `lwzu`)

`fn_801599E0` retail reads the size header and then decrements the pointer
from two copies of the argument (`mr r3,r4; mr r9,r3`). Every form that
derived both from one `char *` gave `lwzu` (size 80/92). A second typed view
of the original pointer matches:

```cpp
char *block = static_cast<char *>(pointer);
if (block) {
    unsigned int *header = static_cast<unsigned int *>(pointer);
    block -= allocator_header_size;
    if (header[-1] <= 256) ... else if (block) delete[] block;
}
```

A `static inline` wrapper around the sibling `fn_80159810` body did not help
(size 80/92).

## Original blocker in `actor_list_init` (resolved 2026-12-21)

Retail copies one byte of `root.allocator_4` (an empty `x_std::allocator`) to a
16-byte stack frame, then stores `previous = 0`, `next = 0` through a separate
`&root` base, then `previous = &links`, `count = 0`, `next = &links`:

```
lbz r11,4(r9); addi r10,r9,4; addi r8,r9,8; stb r11,8(r1)
stw r0,8(r10); stw r0,4(r10); stw r8,12(r9); stw r0,16(r9); stw r8,8(r9)
```

Findings, about 150 candidates in all:

- GCC 2.95 elides copy construction and copy assignment of an empty class, so
  no `A` copy ever loads the byte (best 52/56 bytes, `stb` of an unset
  register).
- A one-element `char` array copy is deleted as dead (size 40/56).
- `volatile char copy = *(char *)&r->allocator_4;` restores all 14
  instructions, but the byte store sinks below the zero stores and the
  registers rotate. Best 6/14 across store orders, `static inline` pointer
  routing and a named `&root.links`.
- Routing the zero stores through `root_storage *r = &root;` reproduces the
  separate `&root` base register.

Next experiments: give the allocator a non-empty layout only in this unit's
view (would change `actor_list.hpp` for five other units, so check the
DOL SHA-1), or reproduce the original inline `root_storage` constructor that
takes `A` by value.

## Follow-up: bucket_core (same day)

`bucket_core` (231 asm instructions, two functions) now matches in pure C++:
`fn_80207BE0` 134/134 and `fn_80207DF8` 97/97, asmcheck 0, DOL SHA-1 OK.
Both fixes were about **cross-jumping**: retail inlines `add_page` more than
once and GCC merges identical tails. Merging only happens when the inlined
copies get the same hard registers.

- Separate `page` variables per branch. One shared variable is also assigned
  from a call result, which biases the whole pseudo toward `r3` and breaks the
  merge between the first two branches.
- Use the same member expression (`bucket->empty`) for the inlined call that
  the earlier check computed. CSE then reuses the `r10` address register, and
  both `add_page` copies become identical.

See [`units/bucket_core/index.md`](../units/bucket_core/index.md).

## Follow-up: x_memcpy (same day)

`x_memcpy` (88 asm instructions) matches 88/88 in pure C++. Retail looked
hand-written because it parks the source pointer in CTR and moves counts in
and out of CTR. It is compiler output: SN GCC 2.95 emits `mtctr`/`bdnz` only
for `do { ... } while (--n)` with an **unsigned** counter (checked: `for`,
`while (n--)` and signed counts give compare-and-branch loops). Reusing one
`unsigned int n` that starts as the source address puts that pseudo in CTR
for the whole function. See [`units/x_memcpy/index.md`](../units/x_memcpy/index.md).
