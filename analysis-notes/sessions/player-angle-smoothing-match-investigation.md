# `fn_80117414` Linked-Byte Progress (Not Exact)

- **Target:** Vexx GameCube PAL GJXP51, `fn_80117414`
- **Address and size:** `0x80117414`, 96 bytes (24 PowerPC instruction words)
- **Source:** `src/game/player_angle_smoothing.cpp`
- **Retail DOL offset:** `0x114414`
- **Status:** In progress; the source unit remains `NonMatching`

## Result

The current C++ candidate matches **22/24 linked instruction words (88/96
bytes)**. The two remaining differences are both in the initial step-count
clamp:

| Offset | Retail | Candidate |
|---|---|---|
| `+0x04` | `cmpw r0,r4` | `cmpwi r4,1` |
| `+0x08` | `bge +8` | `ble +8` |

The function symbol in the candidate ELF is at `0x80117414` and is 96 bytes.
The linked comparison used the 96-byte function range at DOL offset
`0x114414`. This is a raw word comparison, not a fuzzy score; no exact match
is claimed and no exact-match dashboard counter was increased.

The source now references the retail threshold symbols `lbl_8026D788` and
`lbl_8026D78C`, and uses an explicit count local with the loop decrement after
the interpolation. These changes account for the 22 matching words. The
remaining schedule is difficult to express directly: ProDG folds the
constant-based comparison to an immediate compare, while experiments that
kept the value volatile forced stack stores/loads and changed the function
schedule further.

## Isolated linked comparison

The candidate was compiled with the production ProDG toolchain, substituted
for the angle-smoothing object in the existing full project link response,
linked with `ngcld`, and converted to DOL. The retail address-to-file-offset
mapping is `0x80117414` to `0x114414`.

```sh
ninja build/GJXP51/src/game/player_angle_smoothing.o
build/tools/wibo build/compilers/ProDG/3.9.3/ngcld.exe \
  -T config/GJXP51/ldscript.ld \
  -o build/GJXP51/angle_candidate.elf \
  @build/GJXP51/angle_candidate.rsp
build/tools/dtk elf2dol build/GJXP51/angle_candidate.elf \
  build/GJXP51/angle_candidate.dol
```

The comparison covered exactly 96 bytes at offset `0x114414`. It found 22
matching words and only the two clamp differences above.

## Source experiments and verification

The source order was varied using a direct conditional and a reversed ternary.
Both produced the immediate-compare schedule. A volatile register local and an
inline helper with a volatile value parameter generated stack loads/stores and
additional instructions, so neither improved the linked result. Those
experiments were discarded. A `register int` hint on the best-source local
left the object instructions unchanged. A count-first clamp (`count = steps;
if (count < 1) count = 1;`) produced an 88-byte function starting with
`cmpwi r4,0; bgt; li r4,1`, so it was discarded as it no longer matched the
target's 96-byte shape. The best 96-byte source was restored and re-linked;
the 22/24 result and the exact two clamp deltas above were reproduced.

- ProDG object build — passed; `fn_80117414` is 96 bytes.
- Isolated `ngcld` link and DOL comparison — 22/24 words; two differences;
  **not exact**.
- ProDG count-first clamp experiment — compiled to an 88-byte function and
  was rejected; `register` qualifier test had no code-generation effect.
- `python3 tools/asmcheck.py src/game/player_angle_smoothing.cpp` — 0 inline
  assembly instructions.
- `g++ -std=c++17 -fsyntax-only src/game/player_angle_smoothing.cpp` — passed.
- Full retail DOL hash check and native sanitizer suites were not run for this
  non-exact candidate.
