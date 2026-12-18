# Scene particle and link-event suite recovery — 2026-12-17

`scene_particles_link_events_suite` stays `NonMatching`, but it is not
toolchain-blocked. It is a large unit (467 functions) that still needs function-by-function recovery.

| | Functions | Code bytes |
|---|---|---|
| Before (2026-12-11) | 276/467 | 18,748/104,744 |
| After | **304/467** | **21,464/104,744** |

Every count comes from `python3 tools/verify_unit.py game/scene_particles_link_events_suite --all`.
The full run showed no regressions against the previous run. `main.dol` still hashes to
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

## Newly matched (28)

| Function | Insns | Shape / lever |
|---|---|---|
| fn_80057668 | 12 | `int mask = (unsigned char)self[0xE]`, single-expression flag test |
| fn_80057884 | 14 | `goto checkEnd; for (;;)` pair-list search |
| fn_8005A944 | 19 | vtable call through `self+0x28` entry 5 |
| fn_8005DB80 | 16 | materialized `(x & m) != 0` via `static inline bool` helper |
| fn_8005E550, fn_8005EB18, fn_8005E3E4 | 19, 23, 24 | constructors: shared `emptyName` local, store order from permutation |
| fn_8005EA6C, fn_8005E4F4 | 22, 23 | mask checks with an explicit `hit`/`result` local |
| fn_8005A990, fn_8006BAB4, fn_8006BEE0, fn_8006C48C | 23–27 | parse wrappers: `int result = 0; if (GetProperty…) result = 1; else result = fn_800588B4(…);` |
| fn_8005E254 | 23 | vtable entry fetched before the global store |
| fn_80055C78, fn_80055CD8, fn_80055D44, fn_80055DA4 | 24–27 | precache resource handles: **destructor on the out-param struct** |
| fn_8005AC08, fn_8005ADE8, fn_8005B380 | 25–29 | **inline helper that takes the zero as a parameter** |
| fn_8005B570 | 28 | constructor; float stores written in reverse of retail order |
| fn_80052D48 | 26 | **`T* const& at(unsigned)` accessor** inside `GetByNumber` |
| fn_8005DDE0 | 25 | nested `x < 0 \|\| x == t[i]` time test |
| fn_8005E1E0, fn_8005E604 | 29, 36 | x_std string length at `data-8`, `stricmp` chains |
| fn_80058090 | 30 | `switch` with three tail calls; arguments `(self, parser, mode, 0, value, extra)` |
| fn_80055E04 | 36 | null branch first: `if (info == 0) LogWarning(...); else AddReference(...)` |

`fn_80057C00` (still a stub) now has its real prototype
`int (void*, void*, int, int, int, int)`, so `fn_80058090` can call it.

## Levers

### Destructor on an out-param struct keeps `addi rX,r1,8` per use

Retail precache wrappers recompute the handle's stack address for each call.
We instead cached it in a saved register (`addi r30,r1,8`, one extra `stmw`
register, 4 bytes larger). Return-by-value and inline wrappers did not help.
Giving the handle struct an inline destructor that does the release call fixes it:

```cpp
struct SceneTextureHandle {
    void* resource;
    void* owner;
    ~SceneTextureHandle() { fn_0x80229BAC(owner, resource); }
};
SceneTextureHandle handle;
fn_80228A98(&handle, _gTextureResourceManager, *name);
fn_8022A604(self, &handle);
```

The cleanup region stops CSE from sharing the frame address, which matches
retail's reloads. The loader stays an `extern "C"` function, so its symbol is
unchanged.

### Two `li rX,0` for zero stores

When retail loads zero twice (`li r10,0` and `li r0,0`) where we would reuse
one register, put one group of stores in an inline helper that takes the
value as a parameter. Then pass `0`:

```cpp
static inline void SceneClearFlagBytes(char* flags, char value) {
    flags[3] = value; flags[2] = value; flags[1] = value; flags[0] = value;
}
```

The inlined parameter gets its own pseudo. Fix the store order afterwards with
`perm.py`. Descending source order gave retail's `1,3,2,0` schedule.

### Unfolded `number - 1` index with `lwzx base,index`

Retail computes `addi r9,r3,-1; slwi; lwzx r3,r11,r9`. A plain
`begin[number - 1]` folds the `-1` into a `-4` displacement. An unsigned
index keeps the subtraction but gives `lwzx index,base`. Returning a
**const reference** from the accessor gives retail's operand order:

```cpp
LevelFragment* const& at(unsigned int index) const { return begin[index]; }
LevelFragment* GetByNumber(int number) const {
    if (number <= size()) return at(number - 1);
    return 0;
}
```

When the outer function returns 0 separately, the two `li r3,0` exits stay
apart, as in retail.

## Parked near-misses

| Function | Best | Remaining difference |
|---|---|---|
| fn_800575F4, fn_8006C4F8, fn_80057EBC | 26/29, 29/32, — | destructor family: `lwz r8,empty` is scheduled after `addi r3,this+4; mr r30,r4` (retail loads it first). Inline string-release helper, local orders and a full statement permutation were tried |
| fn_80057594 | 22/24 | needs two zero registers; the helper lever gets them but with swapped `stb 14`/`stb 15` |
| fn_8006BE34 | 21/23 | either FPRs are swapped or the stores `4`/`0x30` are reversed |
| clear__18CPendingLinkEventsFv | 100/104 bytes | retail reloads `end` in the loop body; every loop shape CSEs it from the test |
| fn_8005E694 | 12/19 | `lis` register reuse |
| fn_8005F06C | 88/92 bytes | needs retail's `mr r9,r0` mode copy |
| fn_80060A64 | — | calls a symbol literally named `CLinkConditional::IsTrue`; not attempted |
