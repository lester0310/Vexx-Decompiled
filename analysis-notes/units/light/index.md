---
unit: game/light_manager
symbol: light_manager
status: matched
score: 25/25
---

# light_manager

## Summary

`CLight` and `CLightManager`: the light actors, the list of lights, and the choice of the (at most four) lights for a point.
Range 0x800DDCA0-0x800E0D24, .rodata 0x80268800-0x80268A58. The .rodata has the bytes of retail.

All 25 functions are exact. `fn_800DE324` (`CLightManager::GetPointLightsNearPoint` in the PS2 build) needs the counter below.

## Request: a counter that nothing reads

Status: **approved by the project owner on 2026-12-23**, for this unit only. A comment in the source says that it is inferred.

```cpp
fn_80242820(&field18, count, false);
int pairs = 0;                          // (1)
...
SortWeight(weight, n, b, 0);
++pairs;                                // (2)
```

**1. Levers tested.** About 2,600 spellings of the visible code, most of them with a zero store like (1) already in place. None is
exact without a statement like (2).

| Source | Result for `fn_800DE324` |
|---|---|
| Without the variable | 1424/1425, 20 differences |
| Only (1), or only (2) | 1424/1425, 20 differences each |
| (1) and (2) | 1425/1425, 0 differences; unit 25/25, DOL SHA-1 OK, lint 0, 0 asm |
| A flag, `paired = false` and `paired = true` | exact |
| Counter of the "bad juju" message in place of (2) | exact |
| An unused `bool`, `continue`, an unused `size()` call | 20 differences each |
| `bool` elements and the `unsigned` parameters of `SortWeight`, from the PS2 names | kept, but 20 differences |
| `do { } while (0)` at five places | not exact |

Retail has two separate traces, and one variable explains both: a second `li r0,0` for `count = 0`, which needs a variable that is set
more than once, and the swapped registers r21/r23, which need a deleted statement after the call of `SortWeight` or of `x_printf`.

**2. Earlier approvals.** `GC_Input` (`ReportPadError`, an empty debug call) is the nearest: its notes say that an unread local is exact there too,
and is no better evidence. `HandleFootSphereCollision` has a stand-in block for code that left no instructions, `GC_Engine` has two stand-in
functions, `GC_VRAM` has two `do { } while (0)` blocks. Unlike them, this one is two ordinary statements, with no macro and no dead branch.

**3. What it does, and a port.** The function finds the lights near a point. When there are more than four, it compares every pair and merges the most
similar ones. The variable would count the compared pairs. It has no effect and leaves no instruction. That there was a variable is well supported; its name,
its type and its purpose are guesses. The PS2 build shows no trace of it, but its compiler deletes such a variable too. A port can drop it.

## Attempts

- 2026-12-23: 24/25. `fn_800DE324` written from nothing to 1424/1425. `fn_800DFE60` is exact with vector operators, `fn_800DF968` has its constants in
  order, the .rodata is complete, and the choice of lights is a real pointer to member function. A trial with the counter was 25/25 with DOL SHA-1 OK.
- 2026-12-23: matched, 25/25 (DOL SHA-1 OK, lint 0, 0 asm), with the approved counter.
- 2026-12-26: CLight is a real class on the shared CActor (light.hpp); the compiler writes its method table (792 bytes, unit Light_table). All functions stay exact.

## Blockers

None.

## Sources

- Levers: "Deleted statements leave a trace, vector operators, and constructor stores" in the [playbook](../../evidence/compiler-lever-playbook.md).
- PS2 code: `python3 tools/names/ps2_disasm.py GetPointLightsNearPoint__13CLightManager`.

The source file was `light_manager.cpp` until 2026-12-26; it is `Light.cpp` now.
