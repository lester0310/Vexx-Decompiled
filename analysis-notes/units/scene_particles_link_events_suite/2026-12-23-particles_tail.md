# particles_tail: 0x80065FE8 - 0x8006C578 (back of the suite)

New source `src/game/link_events_tail.cpp`, types in `src/game/particles_tail_types.hpp`. Compiled with `-mps-float`. Not in `configure.py`, not split:
the original file continues into the next suite (constructors from 0x8006C578 on), so there is no whole file at the back edge.
The suite source itself is unchanged.

| Source | Range | Exact | Const | Written, not exact | Range total |
|---|---|---|---|---|---|
| `link_events_tail.cpp` | 0x80066FB8 - 0x8006C578 (with gaps) | 77 | 20 | 2 | see "Not written" |

`CONST` was measured with a private copy of `rangecheck.py`. The shared copy reports those functions as `FAIL`: `compare_function` returns
`None` for the relocations of `lis`/`addi`/`lfs`, because they sit at word offset +2, and its `CONST` test needs them. The private copy looks them up
at +2 and still requires the same relocation type, an own `.rodata` target and equal upper instruction halves.

## Newly written (stubs in the suite source)

`fn_8006BB10`, `fn_8006C4F8` (exact); `fn_8006BBF8`, `fn_8006BD7C`, `fn_8006BE34`, `fn_8006BF94`, `fn_8006C044`, `fn_8006C298`,
`CLinkEventToChangeFog::Apply`, `fn_80069594`, `fn_80069864`, `fn_80069B3C` (constants only).

## Open

- `fn_80069708` 62/87: only the registers of the key sequence accessor differ. Retail has the specialties pointer in r3 and `li r31,0` after the compare, so the
  null diamond was still open at register allocation. Plain `?:`, `if` and an `IsNull()` wrapper on the specialties pointer all gave 62/87.
  Next, not tested: make the members `keySequence`, `pathFollower` and `counters` owning pointers too; or playbook 2.1 (shared `tmp`).
- `fn_800699CC` 360 of 368 bytes: same diamond (`Counters()`), and the inlined counter lookup keeps a copy of the number (`mr r11,r5`).
- Not written: `fn_80065FE8`, `fn_80066590`, `fn_8006697C`, `fn_80066B00`, `fn_80066BF4`, `fn_80066DE4`, `fn_8006707C`, `fn_800674D4`, `fn_80067660`,
  `fn_8006827C`, `fn_800683A0`, `fn_80068790`, `fn_80068CE0`, `fn_80068E1C`, `fn_80069C5C`, `fn_80069D0C`, `fn_80069FCC`, `fn_8006A300`, `fn_8006A67C`,
  `fn_8006A884`, `CInstanceValueLinkEvent::Apply`, `fn_8006ABC8`, `fn_8006ADC4`. Start with `fn_80066B00`, `fn_8006827C`, `fn_80069C5C`, `CInstanceValueLinkEvent::Apply`.
- `fn_80066BF4` ends in the same `case 0` / `case 1..5` switch as the volume helper. `fn_80066DE4` tests `IsNull()` twice (`cr7` reused).

## New levers

- **Range test `cmpwi 0; beq; blt; cmpwi 5; bgt`.** Source is a `switch` with `case 0` and `case 1` to `case 5` on one label. `if (c > 0 && c <= 5)` folds to
  `addi -1; cmplwi 4`. `fn_80069594` 77/93 -> 80/93, then constants-only with `-mps-float` and an inline `Channel(i)` accessor (gives `lfsx f31,r11,r9`).
- **Frame 8 bytes too large with a saved FPR.** `-mps-float`, also when the save is a plain `stfd`: `fn_8006BD7C` 30/46 -> constants-only.
- **Materialized flag test `li 1; andi.; bne; li 0; cmpwi`.** Member `bool Has(unsigned mask) const { return (flags & mask) != 0; }`. The same test with the mask
  written inside the member (`IsPortal()`) still folds: 132 against 148 bytes (`fn_8006BBF8`).
- **Member function pointer call.** Use the polymorphic class (`void (CActor::*)()`); a class without virtual functions gives the short form (112 against 232 bytes, `fn_8006BB10`).
- **A name loaded into r5 for its length test.** It is the second argument of the virtual call that follows (`fn_80069864` 75/90 -> constants-only).
