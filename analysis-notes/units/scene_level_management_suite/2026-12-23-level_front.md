# scene_level_management_suite: front range 0x80044584 - 0x80046F80 (77 functions)

Stopped early by the coordinator (account usage limit). The suite source, `splits.txt` and `configure.py` are unchanged, so the suite's own
`verify_unit.py` score does not include this work. Not run: `verify_unit.py`, `asmcheck.py`, `lint_fakes.py`, the DOL gate.

## Scores

| Source | Range | Functions |
|---|---|---|
| `src/game/game_controllers.cpp` | 0x80044618 - 0x80044A4C | 17 written |
| `src/game/history.cpp` (with `history_types.hpp`, `level_front_types.hpp`) | 0x80045EFC - 0x80046F80 | 24 written |
| not written | the other 36 | see below |

Output of a corrected copy of `rangecheck.py`, at this commit:

```
game_controllers
TOTAL EXACT=14 CONST=3 FAIL=0
history
FAIL  fn_800460EC 108/138
FAIL  fn_800467B0 size 468/464
FAIL  __ct__12CHistoryItemFv size 24/28
TOTAL EXACT=16 CONST=5 FAIL=3
```

Output of the shared `rangecheck.py`: controllers `TOTAL EXACT=14 CONST=0 FAIL=3`; history `TOTAL EXACT=16 CONST=0 FAIL=8`. It never prints CONST: `compare_function` returns the relocation
at the start of the word, but ADDR16 relocations sit at +2, so `c and r` is always false. The corrected copy reads the relocation inside the word and
also compares the first four bytes of the constant with the retail image. CONST here means that, not a match.

## Open in history.cpp

- `fn_800460EC` (InitializeItemFlags) 108/138: same size, registers r29/r31 and r23/r24 swapped, and the arguments of 0x80015058 in another order.
  Not tried yet: call the constructor directly, `number = x_std::string(text, open + 1, close - open - 1)`, without the `substr` inline.
- `fn_800467B0` (AddByParsing) 468/464 bytes: ours keeps the address of `names` in a register. Not tried yet: derive `strings` from a vector base whose
  constructor is 0x80223C28, with an empty inline constructor in `strings`.
- `__ct__12CHistoryItemFv` 24/28 bytes: retail has a separate zero for the two halfwords. Not tried yet: `history = item = 0; id = 0;`.

## Not written

- 0x80044584 - 0x80044618 (4): `operator delete[]` of CGameClassAllocator, two empty functions and a static initializer stub that calls `fn_80044488`.
  They look like the end of `game_allocator.cpp` (inference from the code and the call target), so they are the first candidate for a split at the front.
- 0x80044A4C - 0x80044B68 (3): CGameSettings. The array at +76 has 8 ints, the virtual table is `lbl_802A8378`.
- 0x80044B68 - 0x80044D24 (6): CHostInfo.
- 0x80044D24 - 0x80045EFC (23): CTreeFileManager and CLookAheadBuffer. The manager pointer is `lbl_803039FC`; the lists are at +52 and +72, the vector at +92.

Next step: the three untried edits above, then CGameSettings and CHostInfo, then the small CTreeFileManager forwarders.
`fn_800460EC` is `CHistory::InitializeItemFlags`; the PS2 match list names it HandleCheckAvailableSpaceComplete, which is wrong.

## New levers

- `used & (1 << i)` tested against zero becomes `sraw; andi.`. An inline `static int Mask(int n) { return 1 << n; }` keeps retail's `slw; and.`
  (`fn_80044618`, `fn_800449D4`).
- An indexed read whose inline `operator[]` returns by value gives `lwzx rD,index,base`; returning a reference gives retail's `lwzx rD,base,index`
  (`fn_80046D78` 37/38, `fn_80046CEC` 34/35, `fn_80046600` 70/71 before; all exact after).
- `first[item - 1]` gives `slwi; addi`; passing `item - 1` to an inline `operator[]` gives retail's `addi; slwi` (`fn_80046ACC`, `fn_80046B20`).
