# `fn_801972C8` Exact Linked-Byte Match

- **Target:** Vexx GameCube PAL GJXP51, `fn_801972C8`
- **Address and size:** `0x801972C8`, 112 bytes (28 PowerPC instruction words)
- **Source:** `src/game/player_attack_end.cpp`
- **Retail DOL offset:** `0x1942C8`
- **Status:** The function body matches exactly; the enclosing source unit remains `NonMatching`

## Result

The positive guard form in C++:

```cpp
if (player_state != 0 && secondary_state == 0) {
    // clear state and flag, dispatch the mode callback
    return 1;
}
return 0;
```

produces the retail instruction stream. A focused ProDG compile and `ngcld`
link placed this function at `0x801972C8`; all **112/112 bytes (28/28 words)**
equal the retail DOL range at offset `0x1942C8`. This is exact function-level
parity, not a fuzzy score. Neighboring functions in `player_attack_end.cpp`
remain unmatched, so the unit is still `NonMatching` and aggregate exact-match
counters include only this proven function.

The refreshed ObjDiff report independently recognized this 112-byte function:
`player_attack_end` is now 112/444 matched bytes, 1/4 matched functions, and
73.09009% fuzzy similarity for the enclosing unit. Project totals moved from
61,388 to **61,500 matched game-code bytes** and from 709 to **710 matched
functions**; the unit remains incomplete.

The key code-generation difference was source control-flow shape. The original
combined negative early return caused ProDG to lay out an early failure path.
Expressing the successful condition as a positive `&&` guard made both failure
branches target a shared false return after the callback path, matching retail.

## Isolated ProDG link

The target function has no external relocations. The test compiled the exact
function body from the source with the project's production ProDG flags, then
linked its object at the retail address with this temporary linker script:

```ld
ENTRY(fn_801972C8)
SECTIONS { .text 0x801972c8 : { *(.text) } }
```

The candidate ELF was converted with `build/tools/dtk elf2dol`; the 112-byte
candidate function range at DOL offset `0x100` matched the retail range at
`0x1942C8` exactly. A full-project response-file attempt was not a valid proof:
the candidate suite object defines an unrelated neighboring function as
`fn_80197478` rather than the retail `CPlayerObject::EndAttack` symbol, and
`ngcld` returned 99 because that neighboring symbol was unresolved. The
isolated function-only link avoids that unrelated suite-symbol issue.

## Verification

- Production ProDG object build — passed; `fn_801972C8` is 112 bytes.
- Focused ProDG compile + `ngcld` link at `0x801972C8` + DOL conversion —
  **112/112 bytes equal**, 28/28 instruction words.
- `ninja build/GJXP51/report.json` — passed; reports 112/444 bytes and 1/4
  functions matched in the still-`NonMatching` enclosing unit.
- `python3 tools/asmcheck.py src/game/player_attack_end.cpp` — 0 inline
  assembly instructions.
- `g++ -std=c++17 -fsyntax-only -Isrc src/game/player_attack_end.cpp` — passed.
- The full project DOL hash and native sanitizer suites were not rerun for this
  function-level change.
