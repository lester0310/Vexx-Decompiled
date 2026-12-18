# `actor_damaged` and `fn_801a37a0` promotions — 2026-11-16

Both units were promoted from `NonMatching` to `Matching` after stock ProDG
3.9.3 `-O2 -G0` output verified exactly against retail.

| Unit | Retail symbol | Verification | asmcheck | Code bytes |
| --- | --- | --- | --- | ---: |
| `actor_damaged` | `fn_800D6BA4` | `OK fn_800D6BA4 17/17` | 0 instructions | 68/68 |
| `fn_801a37a0` | `fn_801A37A0` | `OK fn_801A37A0 63/63` | 0 instructions | 252/252 |

After changing `configure.py`, `python3 configure.py` and
`ninja build/GJXP51/main.dol` succeeded; `sha1sum -c config/GJXP51/build.sha1`
returned OK (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`). The report and
dashboard were regenerated; both rows report `complete: true`, 100% code, and
100% functions. Both entries were removed from `blocked-registry.json`; their
historical Markdown rows are marked resolved so existing numbering stays stable.

## `actor_damaged` — `fn_800D6BA4`

Winning source (`src/game/actor_damaged.cpp`):

```cpp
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

Levers that mattered:

- The `bool valid = p != 0;` temporary preserves the retail guard shape. The
  direct `if (p != 0)` spelling folded the null check differently.
- Keeping the shift count in an `int b = 1` local (`b << kind`) reproduces the
  retail `slw`/`and.` idiom; `1U << kind` changed the compare form.
- `p[4]` (offset `0x10`) is equivalent to the previous
  `*(const unsigned int*)((char*)p + 0x10)`, but the indexed spelling matched
  the retail address calculation.

### Symbol fixup

The source compiles the member function as
`IsDamagedByKind__C6CActori`, while retail suites reference the stripped name
`fn_800D6BA4`. `tools/sym_fixups.json` now contains:

```json
"actor_damaged.o": [
 ["IsDamagedByKind__C6CActori", "fn_800D6BA4"]
]
```

Without this rename the link fails with an undefined `fn_800D6BA4`
(`ngcld.exe` exit 99, `bl +1` left at `0x8008BA32`).

## `fn_801a37a0` — `CParticle` time helper

Winning source (`src/game/fn_801a37a0.cpp`):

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

Levers that mattered:

- **One result variable, `>=` arm first.** Writing the final ladder into a
  single `float result` with the `end >= lbl_8027F964` arm first restores the
  retail `cror so,eq,gt; bns` sequence and loads the final constant into `f0`.
  Separate `return` statements selected the other arm first and produced a
  direct `blt`.
- **`float stack_pad[4]; (void)stack_pad;`** grows the compiled frame from
  `0x20` to the retail `0x30` without emitting instructions. Smaller pads are
  absorbed; 8 bytes is not enough.
- **Call spelling.** The call must be `UpdateEffectiveTime__9CParticleFv(p)`.
  The class-method form (`p->UpdateEffectiveTime()`) mangles without the
  trailing `Fv`, so relocation comparison fails even though the code shape is
  right.
- Keeping each load behind a fresh `m_pParticle` read (`p`, `q`, repeated `q`)
  preserves the retail reload sequence.

## Verification commands

```bash
python3 tools/verify_unit.py game/actor_damaged --all
python3 tools/verify_unit.py game/fn_801a37a0 --all
python3 tools/asmcheck.py game/actor_damaged
python3 tools/asmcheck.py game/fn_801a37a0
ninja build/GJXP51/main.dol
sha1sum -c config/GJXP51/build.sha1
```
