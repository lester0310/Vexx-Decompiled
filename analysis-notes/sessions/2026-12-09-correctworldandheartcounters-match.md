# Match report: `game/correctworldandheartcounters` (2026-12-09)

- **Unit:** `game/correctworldandheartcounters.cpp`
- **Address range:** `0x8016169C` - `0x80161888` (0x1EC bytes / 492 bytes / 123 instructions)
- **Symbol:** `CorrectWorldAndHeartCounters`
- **Result:** Promoted to `Object(Matching, "game/correctworldandheartcounters.cpp")`
- **Verification Gates:**
  1. `python3 tools/verify_unit.py game/correctworldandheartcounters --all` -> `OK CorrectWorldAndHeartCounters 123/123`
  2. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `build/GJXP51/main.dol: OK` (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`)
  3. `python3 tools/asmcheck.py game/correctworldandheartcounters` -> `0 asm instructions`
  4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> clean generation (1957 reported game units)

---

## 1. Residual Symptom

Baseline (`121/123`, `first@0024`) swapped two instructions in block 0:

```text
Retail:
  0018: lwz     r11, 524(r29)
  001c: mr      r28, r5
  0020: lwz     r30, 0(r9)          # _g_JinxedGame@l
  0024: cmpwi   r11, 0
  0028: li      r31, 0
  002c: beq-    0034
  0030: lwz     r31, 68(r11)

Baseline:
  0024: li      r31, 0
  0028: cmpwi   r11, 0
```

With the naive ternary `char* listObj = (p20C != 0) ? *(char**)(p20C + 0x44) : 0;`, `jump` (pass 1) immediately simplified the `if (...) x = load; else x = 0;` diamond by hoisting `li r31, 0` into block 0 before `beq`. Because `lwz r11, 524(r29)` has a 2-cycle load latency and `li r31, 0` has no input dependencies, `sched1` and `sched2` always issued `li r31, 0` at cycle 3 before `cmpwi r11, 0` became ready at cycle 4.

---

## 2. Mechanism & Source Lever (`jump2` post-schedule hoist)

To prevent `sched1` and `sched2` from moving `li r31, 0` above `cmpwi r11, 0`, the diamond must remain unsimplified until **`jump2`** (which runs after `sched2`):

```cpp
    char* tmp;
    char* p20C = *(char**)(actor + 0x20C);
    char* listObj;
    if (p20C != 0) {
        tmp = *(char**)(p20C + 0x44);
        listObj = tmp;
    } else {
        listObj = 0;
    }
    ...
    tmp = *(char**)(actor + 0x260);
    char* vt = tmp;
```

1. **Pre-combine `jump` passes refuse to hoist:** Reusing function-scope `tmp` late (`vt = tmp`) keeps `REGNO_LAST_UID(tmp)` beyond the block so `cse` cannot fold `listObj = tmp` into the load (`cse.c` `insert_regs`). Because the then-arm contains two instructions, `jump.c` (~line 507) leaves the diamond intact through all pre-`combine` jump passes.
2. **`combine` merges, `sched1`/`sched2` cannot hoist:** `combine` merges `tmp = *(char**)(p20C + 0x44); listObj = tmp;` into one instruction, while `li r31, 0` stays in its own `else` basic block throughout `sched1`, register allocation, and `sched2`.
3. **`jump2` hoists after scheduling:** In `GC source code/NGC_GNU_SRC/NGC/gcc/jump.c:507-620`, the `if (...) x = a; else x = b;` simplification is **not** guarded by `!reload_completed` (unlike `fn_80196f8c` where `lwz r9, 8(r9)` was blocked by `reg_referenced_between_p` because `dest == base`, here `dest = r31` differs from `base = r11`). After `sched2` completes, `jump2` inserts `li r31, 0` directly after `cmpwi r11, 0` and before `beq`, matching retail 123/123 with no subsequent rescheduling.
