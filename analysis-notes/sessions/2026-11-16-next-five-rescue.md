# Rescue brief — next five Argon candidates — 2026-11-16

Self-contained hand-off for the next five units in the Argon promotion queue
after `fn_80161d70`, `fn_80196814`, `fn_8019a1c0`, `fn_801a87bc`,
`fn_801a77a8`, `fn_80194ca0`:

1. `fn_801ad12c`
2. `fn_80177690`
3. `player_interact_push` (`fn_80184B88`)
4. `fn_801a37a0`
5. `fn_801a02d0`

It also records a **free preflight promotion**: `actor_damaged`
(`fn_800D6BA4`) already verifies `OK 17/17` while still configured
`NonMatching`.

All source paths are relative to this evidence directory. Verification was
freshly re-run for this note with:

```bash
python3 tools/verify_unit.py game/<unit> --all
```

Current states:

| Unit | Verifier | Retail / compiled | Frame retail / compiled | Class |
| --- | --- | ---: | ---: | --- |
| `actor_damaged` | **`OK fn_800D6BA4 17/17`** | 68 / 68 B | 0 / 0 | promotion-ready |
| `fn_801ad12c` | `FAIL fn_801AD12C size 260/264` | 264 / 260 B | 48 / 40 | register matrix + frame padding |
| `fn_80177690` | `FAIL fn_80177690 size 316/320` | 320 / 316 B | 24 / 24 | pointer `mr` / `cse1` |
| `player_interact_push` | `FAIL fn_80184B88 size 284/288` | 288 / 284 B | 16 / 16 | pointer `mr` / `cse1` |
| `fn_801a37a0` | **`OK fn_801A37A0 63/63`** | 252 / 252 B | 48 / 48 | **resolved + promoted** |
| `fn_801a02d0` | `FAIL fn_801A02D0 33/48 first@0000` | 192 / 192 B | 40 / 32 | frame-size only |

Size output is `compiled / target`. When instruction counts differ,
`verify_unit.py` reports only `size`; use `tools/fdiff.py` and the two-object
form of `verify_unit.py` for per-word progress.

Hard constraints (unchanged): pure ISO C++98, stock ProDG 3.9.3
`-O2 -G0`, no inline asm, no register pins, no empty barriers, do not touch
the untracked `GC source code/` tree.

---

## 0. Preflight: promote `actor_damaged` (`fn_800D6BA4`)

- Source: [`actor_damaged.cpp`](../../src/game/actor_damaged.cpp)
- Configure entry: [`configure.py`](../../configure.py) line 343
  `Object(NonMatching, "game/actor_damaged.cpp")`
- Current verifier: **`OK fn_800D6BA4 17/17`**
- `asmcheck.py`: `0 asm instructions`
- Built symbol: `IsDamagedByKind__C6CActori` (retail slice symbol
  `fn_800D6BA4`; `--all` pairs it positionally, so no alias change is needed
  for the verify gate).

Current source:

```cpp
#include "game/actor_internal.hpp"

bool CActor::IsDamagedByKind(int kind) const
{
    bool damaged = false;
    const unsigned int* p = *(const unsigned int**)((const char*)this + 0x200);
    bool valid = p != 0;

    if (valid) {
        unsigned int mask = p[4];
        int b = 1;
        if (mask == 0 || (mask & (b << kind)))
            damaged = true;
    }

    return damaged;
}
```

The body is already byte-identical to retail (17 instructions; no frame, no
saved registers). This is the cheapest promotion in the tree.

Promotion sequence:

1. Change line 343 to `Object(Matching, "game/actor_damaged.cpp")`.
2. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1`
   (must remain `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
3. `python3 tools/asmcheck.py game/actor_damaged` → 0.
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py`.
5. Remove the `actor_damaged` row (registry #80) from
   [`blocked-registry.md`](blocked-registry.md) /
   [`blocked-registry.json`](../evidence/blocked-registry.json), and write a dated
   promotion note.

Do not rebuild or promote anything before checking that the working-tree
source is the one that produced the current object; the tree contains many
pre-existing source modifications.

---

## 1. `fn_801ad12c`

- Source: [`fn_801ad12c.cpp`](../../src/game/fn_801ad12c.cpp)
- Current verifier: `FAIL fn_801AD12C size 260/264`
- Retail 66 instructions / 264 B, frame 48; compiled 65 / 260 B, frame 40.
- Blocker class: register matrix (list pointer / end-list copy) **plus**
  independent 8-byte frame padding.

Current source:

```cpp
// NONMATCHING: 260/264 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: - `fn_801ad12c` — 65/66 insns (260/264 B). Same single missing list-pointer `mr`. Class 4 register matrix.

struct MiniCamIterator { void* node; };

template <class T> static inline T vmax(T a, T b) {
    return (a < b) ? b : a;
}

extern "C" {
extern const float lbl_802810B8;

int list_size_safe(void* list);
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* Info_safe(void* iterator);

float fn_801AD12C(char* self);
}

extern "C" float fn_801AD12C(char* self)
{
    void* list = self + 0x2F8;
    float result = lbl_802810B8;

    void* endList = list;
    if (list_size_safe(list) > 0)
    {
        MiniCamIterator it = fn_802545F8(list);
        void* endList = list;

        for (;;)
        {
            MiniCamIterator end = fn_80254608(endList);
            bool more = (it.node != end.node);
            if (!more)
                break;

            float* info = static_cast<float*>(Info_safe(&it));

            float v = info[0];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            v = info[1];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            it.node = *static_cast<void**>(it.node);
        }
    }

    return result;
}
```

### Exact residual

Everything after 0x44 is retail shifted by one instruction. The sole body
difference is the missing copy at 0x44:

```asm
# retail
0034: mr   r4,r31        ; list
0038: mr   r3,r30        ; &it (r1+8)
0040: bl   fn_802545F8
0044: mr   r29,r31       ; <-- missing: endList = list
0048: addi r31,r1,12     ; &end reuses r31
004c: b    loop
```

Compiled has only `addi r31,r1,12` at 0x44. Retail's allocation is
`r31 = list` (born early, dies at the copy) and `r29 = endList` (born after
`fn_802545F8`, live through the loop); compiled coalesces the two into
`r29 = list/endList` (live through the loop) and gives the loop-local end
iterator `r31`. In other words the allocator inversion *causes* the missing
`mr`: once `list` and `endList` are one pseudo, there is no copy to emit.

Retail frame is 48 (`stmw r29,0x1c`; `stfd f31,0x28`), compiled is 40
(`stmw r29,0x14`; `stfd f31,0x20`) with the same saved set. The 8-byte gap
between locals (`r1+8`, `r1+12`) and the save area is the standard frame
padding symptom.

### Prior failed experiments

- Direct transfer of the verified `fn_80196b10` pointer-`mr` sandwich
  (post-call birth, invalidation between guarded loads, late touch) **did not
  match**. `fn_801a7a48`/`fn_80196b10` notes list `fn_801ad12c` among the
  units where the shape does not transfer: this copy is a plain pointer copy,
  not a copy after a booleanized null test.
- `fn_801ad038` is the sister unit with the same missing list-pointer `mr`
  and the same class-4 diagnosis.
- Register-order, declaration-order, and scope experiments did not move the
  allocation.

### Ranked next experiments

**H1 — frame padding (do this first; cheap and independent).**
Add an unused 8-byte local at function scope:

```cpp
float stack_pad[2];
(void)stack_pad;
```

Expected signature: retail frame offsets `stwu r1,-0x30`, `stfd f31,0x28`,
`stmw r29,0x1c`, epilogue `addi r1,r1,0x30`. Text size stays 260/264 until the
copy is restored, but every frame-related word should align.

**H2 — make `endList` a genuinely distinct pseudo.**
Remove the inner shadow declaration so the single function-scope `endList` is
the loop argument:

```cpp
void* endList = self;        // deliberately not `list`; dead on unused paths
if (list_size_safe(list) > 0)
{
    MiniCamIterator it = fn_802545F8(list);
    endList = list;          // real copy after the begin call
    ...
}
```

The initial definition gives the pseudo a pre-branch first UID while its value
is *not* equivalent to `list` (so cse has nothing to fold at birth); the later
assignment and loop uses extend `REGNO_LAST_UID`, which is the
`cse.c`/`insert_regs` mechanism from the playbook. This is the most direct way
to try to make `mr r29,r31` survive. The initial assignment should be removed
by `flow` without emitting code (it is dead on the zero-length path).

**H3 — force four simultaneously-live callee-saved pointers.**
If H2 still coalesces, give `endList` a real later use that `list` does not
share (e.g. reuse `endList` after the loop in a live-but-unused computation on
the non-empty path) so the live ranges overlap and `local-alloc` cannot
coalesce them. Keep the extra work behaviour-neutral; verify the linked DOL.

**H4 — re-check `fn_801ad038` at the same time.** Both units share the
blocker; a shape that fixes one is likely to fix the other.

Success criteria: `OK fn_801AD12C 66/66`, 264 B object, frame 48, DOL SHA
unchanged.

---

## 2. `fn_80177690`

- Source: [`fn_80177690.cpp`](../../src/game/fn_80177690.cpp)
- Current verifier: `FAIL fn_80177690 size 316/320`
- Retail 80 instructions / 320 B, frame 24; compiled 79 / 316 B, frame 24.
- Blocker class: pointer `mr` after the `subfic`/`adde` null test, plus the
  register rotation that follows from the coalesced pointer.

Current source (abridged to the affected block; full file has the
dynamic-cast preamble):

```cpp
int fn_80177690(void* self) {
    int ret = 0;
    void* cam = Camera__6CLevelCFi(*(void**)((char*)self + 0x58), 0);
    int isType;
    if (cam != 0) {
        char* vtable = *(char**)((char*)cam + 0x260);
        isType = 0;
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)cam + offset);
        const void* dci = &m_dynamic_cast_info__13CJinxedCamera;
        if (dci == ti) {
            isType = 1;
        } else if (ti != 0) {
            void* base = *(void**)ti;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(dci, base) != 0) {
                isType = 1;
            }
        }
    }
    cam = isType ? cam : 0;
    if (cam != 0) {
        ret = 0;
        void* p = *(void**)((char*)self + 0x144);
        void* q = p;                    // <-- coalesced by the compiler
        bool isNull = (p == 0);
        int t1 = 0;
        int t2 = 0;
        if (!isNull) t1 = *(int*)q;
        if (t1 == 1) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)q;
        if (t2 == 0x3F) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)q;
        if (t2 == 0x34) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)p;      // original pointer used last
        if (t2 != 0x35) goto done;

matched:
        ...
    }
done:
    return ret;
}
```

### Exact residual

Retail from 0x8c:

```asm
008c: lwz    r11,0x144(r30)
0090: li     r28,0
0094: li     r10,0
0098: subfic r8,r11,0
009c: adde   r0,r8,r11
00a0: mr     r9,r11          ; <-- missing
00a4: cmpwi  cr7,r0,0
00a8: bne    cr7,0xb0
00ac: lwz    r10,0(r9)       ; copy used for first three loads
...
00e8: lwz    r0,0(r11)       ; original used for the last load
```

Compiled:

```asm
008c: lwz    r9,0x144(r30)
0090: li     r28,0
0094: li     r11,0
0098: subfic r10,r9,0
009c: adde   r0,r10,r9
00a4: cmpwi  cr7,r0,0
00a8: bne    cr7,...
00ac: lwz    r11,0(r9)       ; same pseudo for every load
```

The whole difference is this block plus branch displacements. Retail's copy
is used for the three `1`/`0x3F`/`0x34` loads and the original pointer for the
`0x35` load; the compiled code coalesces both onto `r9` and rotates the
loaded-value temp from `r10` to `r11`.

### Prior failed experiments

- Wave 1-A reconstructed the whole body; every plain copy, `const`/`register`
  copy, second member read, cast, ternary, if/else, inline identity helper,
  wrapper struct, and indexed-array form was copy-propagated away. A
  conditional form kept the `mr` but added a branch.
- The bounded permuter session on the sister `fn_8019ed20` (79 k iterations,
  best score 530 vs baseline 925) did not reach zero.
- The verified `fn_80196b10` shape has **not** been tried on this unit; the
  earlier wave predates that match.

### Ranked next experiments

**H1 — exact `fn_80196b10` birth/invalidate/touch, adapted to three guarded
loads.**
The critical difference from the current source is that the copy pseudo must
not be born as `q = p`. Birth it with a *different* value, make the real copy
after the null test, use it for the three early loads, invalidate it before
the `0x35` load, and touch it afterwards:

```cpp
void* p = *(void**)((char*)self + 0x144);
void* q = cam;                 // distinct initial value; dead on used paths
bool isNull = (p == 0);
int t1 = 0, t2 = 0;

q = p;                         // real copy after the test
if (!isNull) t1 = *(int*)q;
if (t1 == 1) goto matched;

t2 = 0;
if (!isNull) t2 = *(int*)q;
if (t2 == 0x3F) goto matched;

t2 = 0;
if (!isNull) t2 = *(int*)q;
if (t2 == 0x34) goto matched;

q = (void*)t2;                 // delete_reg_equiv: later load goes back to p
t2 = 0;
if (!isNull) t2 = *(int*)p;
q = (void*)t2;                 // late touch: extends REGNO_LAST_UID(q)
if (t2 != 0x35) goto done;
```

Expected signature: `mr r9,r11` after `adde`, `li r10,0` for the null
temporary, and the three early loads through the copy. Verify that the
`q = cam` initial definition is removed with no emitted instruction; if it is
not, use a different dead initial value or move the declaration.

**H2 — if H1 emits a stray copy, split the three early loads.** Give the copy
a single use (the first guarded load only) and use the original for the rest,
matching the minimal `fn_80196b10` shape, then extend one use at a time.

**H3 — inspect `-dc`/`-dl` dumps.** Confirm `REGNO_LAST_UID(q) > REGNO_LAST_UID(p)`
at cse1 and that `local-alloc` sees overlapping live ranges. If not, the
initial definition was folded; change its value source (a call result or a
different pointer) rather than adding dead stores.

Success criteria: `OK fn_80177690 80/80`, 320 B, frame 24.

---

## 3. `player_interact_push` (`fn_80184B88`)

- Source: [`player_interact_push.cpp`](../../src/game/player_interact_push.cpp)
- Current verifier: `FAIL fn_80184B88 size 284/288`
- Retail 72 instructions / 288 B, frame 16; compiled 71 / 284 B, frame 16.
- Blocker class: identical pointer `mr` / `cse1` class as `fn_80177690`.

Current source:

```cpp
extern "C" {
void fn_800D6328(void* player, int action);
void fn_800D62F0(void* player, int action);

void fn_80184B88(void* player) {
    fn_800D6328(player, 4);
    fn_800D6328(player, 3);

    int type = 0;
    void* p144 = *(void**)((char*)player + 0x144);
    if (p144 != 0) {
        type = *(int*)p144;
    }
    if (type == 0x1A) {
        fn_800D6328(player, 2);
    } else {
        fn_800D62F0(player, 2);
    }

    void* p = *(void**)((char*)player + 0x144);
    void* p11 = p;                  // <-- coalesced by the compiler
    void* node1 = 0;
    bool isNull = (p == 0);
    if (!isNull) {
        node1 = *(void**)((char*)p11 + 0xC);
    }
    if (node1 != 0) {
        void* node2 = 0;
        if (!isNull) {
            node2 = *(void**)((char*)p + 0xC);
        }
        int flag1 = 1;
        if ((*(int*)((char*)node2 + 0xC) & 8) == 0) {
            flag1 = 0;
        }
        if (flag1) {
            if (*(int*)((char*)player + 0xF54) != 0) {
                int flag2 = 1;
                if ((*(int*)((char*)player + 0x40) & 0x02000000) == 0) {
                    flag2 = 0;
                }
                if (flag2) {
                    fn_800D6328(player, 9);
                    fn_800D6328(player, 0xA);
                    return;
                }
            }
        }
    }
    fn_800D62F0(player, 9);
    fn_800D62F0(player, 0xA);
}
}
```

### Exact residual

Retail at 0x60:

```asm
0060: lwz    r9,0x144(r31)
0064: li     r10,0
0068: subfic r8,r9,0
006c: adde   r0,r8,r9
0070: mr     r11,r9          ; <-- missing
0074: cmpwi  cr7,r0,0
0078: bne    cr7,0x80
007c: lwz    r10,0xc(r11)    ; copy used for the first load
...
008c: bne    cr7,0x94
0090: lwz    r11,0xc(r9)     ; original used for the second load
```

Compiled has only `li r11,0; subfic r10,r9,0; adde r0,r10,r9` and uses `r9`
for both loads. Everything else, including the call sequence, the two
`andi.`-based flags, and the 16-byte frame, already matches.

This is the cleanest `fn_80196b10` analogue in the batch: retail uses the copy
for exactly one guarded load and the original for the next one, which is
precisely the verified shape.

### Prior failed experiments

- Wave 1-A: identical negative result to `fn_80177690`; every pure-C++ copy
  form was coalesced. The current `p11 = p` at declaration is the failed
  form.
- The `fn_80196b10` birth/invalidate/touch shape has not been tried here.

### Ranked next experiments

**H1 — exact `fn_80196b10` shape.** Do not initialize `p11` from `p` at
declaration. Birth it from a different value, copy after the null test, use
it for the first load, invalidate before the second, and touch afterwards:

```cpp
void* p = *(void**)((char*)player + 0x144);
void* p11 = (void*)player;       // distinct initial value; dead on used paths
void* node1 = 0;
bool isNull = (p == 0);
if (!isNull) {
    p11 = p;                     // real copy after the test
    node1 = *(void**)((char*)p11 + 0xC);
}
if (node1 != 0) {
    void* node2 = 0;
    if (!isNull) {
        p11 = node1;             // invalidate: second load returns to p
        node2 = *(void**)((char*)p + 0xC);
    }
    p11 = node2;                 // late touch
    ...
}
```

Expected: `mr r11,r9` at 0x70, `li r10,0` at 0x64, first load
`lwz r10,0xc(r11)`, second load `lwz r11,0xc(r9)`. If the initial `p11`
definition emits code, use a call result or another live pointer instead of
`player`.

**H2 — freeze the register roles.** If H1 restores the `mr` but rotates the
loaded-value temp, try giving `node1`/`node2` separate scopes or an explicit
`int` temporary so the `r10`/`r11` roles settle as in retail. Do not add
volatile or asm.

**H3 — verify with the two-object form** so the size-only report does not
hide progress:

```bash
python3 tools/verify_unit.py build/GJXP51/obj/game/player_interact_push.o \
  /tmp/opencode/cand_push.o --all
```

Success criteria: `OK fn_80184B88 72/72`, 288 B, frame 16.

---

## 4. `fn_801a37a0` — **RESOLVED / PROMOTED 2026-11-16**

- Source: [`fn_801a37a0.cpp`](../../src/game/fn_801a37a0.cpp)
- Current verifier: **`OK fn_801A37A0 63/63`** (252 B, frame 0x30)
- `asmcheck`: 0 instructions; `configure.py` entry is now `Object(Matching, ...)`.
- Evidence: [`actor_damaged-fn_801a37a0-promotions-2026-11-16.md`](2026-11-16-actor-damaged-fn-801a37a0-promotions.md)

The unit was solved with the H1+H2+H3 levers from the original rescue brief,
combined as a single `float result` variable instead of early returns:

```cpp
extern "C" {
extern CParticle* m_pParticle __asm__("_m_pParticle__23CParticleFormulaHandler");
extern const float lbl_8027F960;
extern const float lbl_8027F964;
extern const float lbl_8027F968;
extern const float lbl_8027F96C;
void UpdateEffectiveTime__9CParticleFv(void* particle);

float fn_801A37A0(void);
}

extern "C" float fn_801A37A0(void)
{
    float stack_pad[4];
    (void)stack_pad;

    CParticle* p = m_pParticle;
    if (p->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(p);
    float start = p->m_time;

    CParticle* q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(q);
    float current = q->m_time;

    float value;
    if (current < lbl_8027F964)
        value = start * lbl_8027F968;
    else
        value = start * lbl_8027F960 * lbl_8027F968;

    q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(q);
    float end = q->m_time;

    float result;
    if (end >= lbl_8027F964)
        result = value + lbl_8027F96C;
    else
        result = value + lbl_8027F960;
    return result;
}
```

What actually mattered:

- The final ladder must be written through **one `float result`** with the
  `end >= lbl_8027F964` arm **first**. The `>=` spelling (not `!` / not early
  returns) produces retail `cror so,eq,gt; bns`.
- Because both arms assign the same variable, the `lbl_8027F96C` load lands in
  `f0` and `fadds f1,f31,f0`, exactly as retail.
- `float stack_pad[4]; (void)stack_pad;` grows the frame 0x20 → 0x30 with no
  emitted instructions.
- Calls must be spelled `UpdateEffectiveTime__9CParticleFv(p)`. The
  class-method form mangles without the trailing `Fv` and fails relocation
  comparison.

This closes the section; no further experiments are needed.

## 5. `fn_801a02d0` — text shape fixed, frame still blocked

- Source: [`fn_801a02d0.cpp`](../../src/game/fn_801a02d0.cpp)
- Current verifier: `FAIL fn_801A02D0 33/48 first@0000` (48/48 instructions,
  192 B, but frame 0x20 vs retail 0x28)
- Blocker class: frame-size only (the old `cror`+`bso` guard defect is fixed).

### 2026-11-16 experiment results (H1 + H2)

H1 worked: nesting the body under `if (f > lbl_8027DBF8)` and the second
guard under `if (n > 0)` removes the `cror`/`bso` and produces exactly 48
instructions / 192 B, matching the retail text shape. The source in the tree
is now this nested form.

H2 did **not** work. The compiled frame stays 0x20 unless the pad crosses the
compiler's next 16-byte frame step:

| Pad | Frame |
| --- | ---: |
| `float stack_pad[2]` (8 B) | 0x20 (absorbed) |
| `double stack_pad` / `char stack_pad[8]` (8 B) | 0x20 (absorbed) |
| `char stack_pad[9..15]` | 0x30 (overpads) |
| `float stack_pad[3]` / `float stack_pad[4]` | 0x30 (overpads) |

Retail needs exactly 0x28, which is not reachable through a dead pad because
the next allocation step is 0x30. A `volatile float` pad forced 0x28 but
emitted store/load instructions and changed semantics.

### Exact residual (current source)

```asm
# retail                          # compiled
0000: stwu r1,-40(r1)             0000: stwu r1,-32(r1)
0008: stfd f31,32(r1)             0008: stfd f31,24(r1)
000c: stmw r30,24(r1)             000c: stmw r30,16(r1)
0010: stw  r0,44(r1)              0010: stw  r0,36(r1)
... all stack-slot offsets shift by 8 ...
```

The branch/comparison text now matches retail; only the frame size and the
stack-slot displacements differ. Do not promote until the frame is solved.

### Remaining ranked experiments

**F1 — make the 8 bytes belong to a live value that costs no extra text.**
Candidates: reuse an existing temporary as a `double`/`long long` that is
already dead across the call, or a named 8-byte union member that is read and
written through the same register pair retail already uses. Inspect `-dc` to
see whether the pad is being eliminated before frame layout.

**F2 — stack-arg/outgoing-area occupancy.** Determine whether retail's 8
bytes are an outgoing argument area from `fn_801A0390` (stack arguments) or a
separate live local; if the call signature has a hidden stack-passed
parameter, model it correctly in the declaration.

**F3 — `volatile` pad with text repair.** A volatile 8-byte pad reaches 0x28;
try to express it so the forced stores/loads fold away (for example a
`volatile` only read once on a path the optimizer can prove dead), then check
whether the emitted text returns to 48 instructions.

Success criteria: `OK fn_801A02D0 48/48`, 192 B, frame 40, DOL SHA unchanged.

Current source:

```cpp
// NONMATCHING: 196/192 instructions (-16 bytes)
// BLOCKER: constant-pool
// NOTES: ## fn_801a02d0 — BLOCKED (class 2)

extern "C" {
extern const float lbl_8027DBF8;
extern const float lbl_8027DC08;

int fn_8019ECF0(void*);
void fn_801A0390(void*, void*, int);

void fn_801A02D0(void* a, void* b, float f) {
    if (f <= lbl_8027DBF8) {
        return;
    }
    int n = fn_8019ECF0(a);
    if (n <= 0) {
        return;
    }
    int m = (int)((float)n * f / lbl_8027DC08);
    if (m > n) {
        m = n;
    }
    if (m == 0) {
        m = 1;
    }
    fn_801A0390(a, b, m);
}
}
```

### Exact residual

```asm
# retail
0028: fcmpu cr0,f31,f0        ; f0=lbl_8027DBF8
002c: ble   0xa8              ; f <= lbl -> return
0030: bl    fn_8019ECF0

# compiled
0028: fcmpu cr0,f31,f0
002c: cror  so,eq,lt          ; extra word
0030: bso   0xdc
0034: bl    fn_8019ECF0
```

The rest of the conversion path (the `xoris`/`lfd` int→double magic, `fsub`,
`frsp`, `fmuls`, `fdivs`, `fctiwz`, clamp, zero→one) is register-for-register
correct, modulo stack-slot offsets caused by the frame:

```asm
# retail frame 0x28
0000: stwu r1,-0x28(r1)
0008: stfd f31,0x20(r1)
000c: stmw r30,0x18(r1)
0040: stw  r0,0x14(r1)
0050: stw  r11,0x10(r1)
0054: lfd  f13,lbl_8027DC00@l(r10)
005c: lfd  f0,0x10(r1)

# compiled frame 0x20
0000: stwu r1,-0x20(r1)
0008: stfd f31,0x18(r1)
000c: stmw r30,0x10(r1)
0044: stw  r0,0xc(r1)
0054: stw  r11,0x8(r1)
0058: lfd  f13,.rodata@l(r10)
0060: lfd  f0,0x8(r1)
```

The magic constants are the standard unsigned-int→double sequence; they are
correct in value (compiled object uses local `.rodata` because this function's
constants are auto-owned, which is fine as long as the linked DOL proves it).
The only text-shape defect is the first guard; the extra word comes from
`cror`+`bso`, which is why the compiled unit is 4 bytes *longer*.

### Prior failed experiments

- Logged only as "constant-pool class 2"; the earlier triage concentrated on
  the conversion magic and did not test the guard form.
- `fn_801a7a48` and the playbook document both the `cror` symptom and the
  `stack_pad` frame lever.

### Ranked next experiments

**H1 — rewrite the first guard as a positive body instead of an early
return.**

```cpp
void fn_801A02D0(void* a, void* b, float f) {
    if (f > lbl_8027DBF8) {
        int n = fn_8019ECF0(a);
        if (n > 0) {
            int m = (int)((float)n * f / lbl_8027DC08);
            if (m > n)
                m = n;
            if (m == 0)
                m = 1;
            fn_801A0390(a, b, m);
        }
    }
}
```

Rationale: with the early `return` the compiler canonicalises the *exit*
condition to `f > lbl`, forcing `cror`+`bso`; with the positive body the
fall-through condition is `f > lbl` and the exit branch is the single `ble`
retail emits. The second guard (`n <= 0`) already emits `ble` in the compiled
object, so nesting it as `n > 0` should preserve that shape. Expected: 48
instructions, 192 B.

**H2 — frame padding.** Add an unused 8-byte local:

```cpp
float stack_pad[2];
(void)stack_pad;
```

Expected: frame 0x28, saved-register and conversion stack slots shift from
`0x8/0xc` to `0x10/0x14`, matching retail. This is independent of H1 and
should be combined before verifying.

**H3 — if H1 still emits `cror`.** Try the explicit negated form
`if (!(f <= lbl_8027DBF8))` or a local `bool` for the guard; inspect
`-dc`/`-df` to see which comparison tree canonicalisation produced the
`cror`, and prefer the form whose fall-through is `f > lbl`.

**H4 — confirm the linked DOL section ownership.** A local `.rodata` entry for
the two magic constants is acceptable if the DOL hash matches; if not, the
playbook's split/ownership procedure may be needed. Do not change the
constants' values.

Success criteria: `OK fn_801A02D0 48/48`, 192 B, frame 40, DOL SHA unchanged.

---

## 6. Cross-unit clusters

### 6.1 Pointer `mr` after `subfic`/`adde` — `fn_80177690`, `player_interact_push`

Both units have the exact retail sequence:

```asm
li     rT,0
subfic rS,rP,0
adde   r0,rS,rP
mr     rC,rP          ; missing in our objects
cmpwi  cr7,r0,0
```

and both use the copied pointer for early guarded loads and the original for
a later load. This is the verified `fn_80196b10` shape. Before the
`fn_80196b10` match, wave 1-A tried all plain forms on both units and failed;
that negative result does **not** cover the birth/invalidate/touch shape.
Treat these two as one experiment: fix one, then transfer the exact source
shape to the other.

### 6.2 Plain pointer copy with allocator inversion — `fn_801ad12c`, `fn_801ad038`

Both are `begin()`/`end()` list walks with a missing `mr r29,r31` and a
48-byte retail frame. There is no null test here, so the `fn_80196b10`
mechanism does not directly apply; the missing copy is a consequence of
`list` and `endList` being coalesced into one pseudo. Try the frame pad
first, then the distinct-initial-value/birth experiment, then compare
`fn_801ad038` and `fn_801ad12c` side by side.

### 6.3 Missing `mr r9,r3` (self copied into `r9`) — `fn_80199df8`, `fn_80199e7c`, `fn_80199fbc`, `fn_80199f04`

Current verifier states measured for this note:

```text
FAIL fn_80199DF8 size 128/132
FAIL fn_80199E7C size 132/136
FAIL fn_80199FBC size 136/140
FAIL fn_80199F04 size 180/184
```

These are constant-field initializer/accessor functions where retail copies
`self` into `r9` (`mr r9,r3`) while the compiler keeps `self` in `r3`. They
are the next cluster after this batch. The relevant experiment is a separately
scoped `self` pointer or an aggregate store that forces the copy; record
whether the same source lever moves all four before spending time on
unit-specific constant ordering.

### 6.4 Floating-point guard shape — `fn_801a37a0`, `fn_801a02d0`

Both have a single guard whose branch form differs, plus a frame that is
8–16 bytes too small. They are opposite directions of the same mechanism:

- `fn_801a37a0`: retail `cror`+`bns`, compiled direct `blt` → source must be
  the *negated* comparison.
- `fn_801a02d0`: retail direct `ble`, compiled `cror`+`bso` → source must be
  the *positive body* form.

Do not apply the playbook row mechanically; match the retail mnemonic and
branch target.

Both levers are now confirmed. `fn_801a37a0` was solved and promoted by using
one `float result` variable with the `>=` arm first plus an unused
`float stack_pad[4]` (frame 0x30). `fn_801a02d0`'s guard is fixed by nesting
the positive body, but its 0x28 frame is still blocked: dead 8-byte pads are
absorbed and 9+ bytes round to 0x30 (see section 5).

---

## 7. Tooling

Working-directory-relative commands. The temporary helper scripts referenced
by older notes (`/tmp/opencode/try_unit.sh`, `diffobj.py`, `dumpcc.sh`) are
not present in this environment; use the commands below.

### 7.1 Compile one candidate without touching the tree

Copy the candidate over a temp path and invoke the same ProDG pipeline as the
ninja rule:

```bash
cp <candidate>.cpp /tmp/opencode/cand_<unit>.cpp
env SN_NGC_PATH=$PWD/build/compilers/ProDG/3.9.3 \
  tools/wibo build/compilers/ProDG/3.9.3/ngccc.exe \
  -O2 -I include -I src \
  -I src/Speed/GameCube/bWare/GameCube/dolphinsdk/include -I include/libc \
  -DTARGET_GC -I build/GJXP51/include \
  -DBUILD_VERSION=0 -DVERSION_GJXP51 -DNDEBUG=1 \
  -O2 -G0 -x c++ \
  -c /tmp/opencode/cand_<unit>.cpp -o /tmp/opencode/cand_<unit>.o
```

### 7.2 Authoritative verify

```bash
# configured unit (uses build/GJXP51/obj and build/GJXP51/src)
python3 tools/verify_unit.py game/<unit> --all

# arbitrary compiled object (same verifier, explicit paths)
python3 tools/verify_unit.py build/GJXP51/obj/game/<unit>.o \
  /tmp/opencode/cand_<unit>.o --all
```

### 7.3 Side-by-side diff / rebuild

```bash
python3 tools/fdiff.py game/<unit>          # rebuilds the configured object
python3 tools/fdiff.py game/<unit> --all    # include matching lines
```

`fdiff.py` shows raw branch placeholders in compiled objects as
`(reloc diff)`; do not chase those unless the resolved verify count changes.

### 7.4 RTL dumps

```bash
env SN_NGC_PATH=$PWD/build/compilers/ProDG/3.9.3 \
  tools/wibo build/compilers/ProDG/3.9.3/ngccc.exe \
  <same flags> -dg -dl -df -dS -dc -dr \
  -c /tmp/opencode/cand_<unit>.cpp -o /tmp/opencode/cand_<unit>.o
```

Look for `x.i.greg` (allocno order/conflicts), `x.i.lreg`
(`REG_N_REFS`/`REG_LIVE_LENGTH`), `x.i.flow` (pre-combine RTL), and
`x.i.sched` (prologue/store order). For the `mr` cluster, the question is
whether the copy pseudo's `REGNO_LAST_UID` survives past the source pointer's
last UID; for the frame cluster, whether the pad is actually reserved in the
`flow`/prologue dump.

### 7.5 Reference notes

- [`compiler-lever-playbook.md`](../evidence/compiler-lever-playbook.md) — symptom → lever
  index; §2.1 shared `tmp`, §2.2 container3, §2.3 two-arg call, §2.4
  pointer-`mr` sandwich, §3 frame padding / `cror` / rodata.
- [`fn-80196b10-match-2026-11-14.md`](../units/fn_80196B10/2026-11-14-match.md) —
  verified pointer-`mr` shape and the `cse.c`/`insert_regs` mechanism.
- [`mr-class-reopening-2026-11-14.md`](2026-11-14-mr-class-reopening.md) —
  which direct transfers failed (`fn_801ad12c`, `fn_801ad038`,
  `fn_8019a1c0`, `fn_80193624`).
- [`argon-40-promotion-candidates-2026-11-16.md`](2026-11-16-argon-40-promotion-candidates.md)
  — queue and per-unit leads.
- [`fn_801a7a48-rescue-2026-11-13.md`](../units/fn_801A7A48/2026-11-13-rescue.md) —
  full rescue format and the `f30`/`f31` priority math (not needed here).

---

## 8. Promotion gates

A unit is promoted only when all of these pass:

1. `python3 tools/verify_unit.py game/<unit> --all` → `OK <SYMBOL> N/N`.
2. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1`
   → `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
3. `python3 tools/asmcheck.py game/<unit>` → 0 asm instructions.
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py`.
5. Change the `configure.py` entry from `Object(NonMatching, ...)` to
   `Object(Matching, ...)` and rebuild/verify again.
6. Update `blocked-registry.md` / `blocked-registry.json` and write a dated
   evidence note.
7. Commit with the verification result in the message.

For `actor_damaged`, steps 1–3 are already satisfied; only the configuration,
rebuild, report, registry, and commit remain.

---

## 9. Pitfalls

- **Size-only reports hide progress.** Any unit with an instruction-count
  difference reports only `size`. Use the two-object verify and `fdiff.py`.
- **`cror` direction is not uniform.** `fn_801a7a48`/`fn_801a02d0` need the
  positive-body form; `fn_801a37a0` needs the negated form because retail
  itself uses `cror`+`bns`. Always match the retail mnemonic and target.
- **Frame pads are load-bearing and instruction-free.** Add them at function
  scope and `(void)` them. Removing a pad silently shrinks the frame and
  shifts every saved-register/stack slot.
- **Do not initialize a copy pseudo from the same variable.** `void* q = p;`
  is exactly the form that gets folded. For the `fn_80196b10` shape, birth the
  pseudo from a different value (call result, another pointer, or `player`),
  make the real copy after the null test, and invalidate before the later
  load.
- **Raw branch bytes in compiled objects are relocations.** `fdiff.py`'s
  `(reloc diff)` rows and objdump's raw branch offsets are not the linked
  targets. Trust `verify_unit.py` and the linked DOL.
- **Do not modify `GC source code/`, build flags, or add asm/register
  pins.** `asmcheck.py` does not detect register pins; review source
  manually.
- **The working tree is dirty by design.** Many sources, the registry, the
  dashboard, `configure.py`, and `splits.txt` already have modifications.
  Make only the promotion edit you intend and do not reset unrelated files.
- **The `actor_damaged` success depends on the current working-tree source.**
  Re-run the verifier after any rebuild before changing its status.
