# Match report: `game/player_vtable_dispatch` (2026-11-15)

- **Unit:** `game/player_vtable_dispatch.cpp`
- **Address range:** `0x80168524` - `0x8016859C` (0x78 bytes / 30 instructions)
- **Symbol:** `fn_80168524`
- **Result:** Promoted to `Object(Matching, "game/player_vtable_dispatch.cpp")`
- **Verification Gates:**
  1. `tools/verify_unit.py game/player_vtable_dispatch --all` -> `OK fn_80168524 30/30`
  2. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `8b48e23a123a4a5509f5ee924bda11bfc780b76e` (MATCH)
  3. `tools/asmcheck.py game/player_vtable_dispatch` -> `0 asm instructions`
  4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> Clean generation

---

## 1. Initial State (Far From Matching)

The candidate was previously sitting at **39.8% fuzzy match** (160 bytes compiled vs 120 bytes retail).

### Discrepancy analysis:
1. **Spurious null checks:** The previous draft assumed defensive pointer guards (`if (limb != 0)`, `if (table != 0)`, `if (obj != 0)`, `if (vtbl != 0)`), generating branches, `cmpwi`, and labels. Retail is a single straight-line basic block of 30 instructions with zero branches.
2. **Incorrect call argument:** The virtual method call was passing `1.0f`, whereas retail computes `lbl_802A7A28 * lbl_80279ED4` via `fmuls f1, f1, f0`.
3. **Register death heuristic on store ordering:**
   When writing `obj[48] = 0; obj[49] = 0;`, `obj` dies on the second store (`49`). In Haifa scheduling (`sched1`), instructions carrying `REG_DEAD` notes are prioritized to reduce register pressure, inverting the stores to `stb r0, 49(obj); stb r0, 48(obj)`. Writing `obj[49] = 0; obj[48] = 0;` places the death note on `48`, restoring retail's exact `stb r0, 48; stb r0, 49` emission order.

---

## 2. Matched Source Implementation

```cpp
extern "C" {
extern const float lbl_80279ED4;
extern float lbl_802A7A28;

void fn_80168524(void* player, unsigned char b1, unsigned char b2)
{
    char* p = static_cast<char*>(player);
    char* limb = *reinterpret_cast<char**>(p + 0xA4);
    char** table = *reinterpret_cast<char***>(limb + 0x0C);

    char* obj0 = table[0];
    char* obj1 = table[1];
    char* obj2 = table[2];

    obj0[49] = 0;
    obj0[48] = 0;

    obj1[49] = 0;
    obj1[48] = 0;

    obj2[49] = b2;
    obj2[48] = b1;

    char* vtbl = *reinterpret_cast<char**>(obj2 + 52);
    short delta = *reinterpret_cast<short*>(vtbl + 16);
    typedef void (*Func)(void*, float);
    Func fn = *reinterpret_cast<Func*>(vtbl + 20);
    fn(obj2 + delta, lbl_802A7A28 * lbl_80279ED4);
}
}
```
