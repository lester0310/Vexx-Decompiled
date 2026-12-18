# W2-B and W2-C matches

- Date: 2026-11-11
- Units: nine small near-match functions

## Matched units

| Unit | Instructions | Bytes | Key change |
| --- | ---: | ---: | --- |
| `fn_801a9588` | 27/27 | 108 | `volatile` dummy local stabilizes the stack layout |
| `fn_801a9bfc` | 27/27 | 108 | `volatile` dummy local stabilizes the stack layout |
| `fn_801a8f48` | 27/27 | 108 | `volatile` dummy local stabilizes the stack layout |
| `fn_801adeb0` | 27/27 | 108 | vector field store order |
| `fn_80193490` | 27/27 | 108 | write `value > constant` instead of negated `<=` |
| `fn_801a6420` | 33/33 | 132 | inline the two constants instead of naming locals |
| `fn_801a3fcc` | 35/35 | 140 | left/right operand order in the phase expression |
| `fn_8019cb10` | 46/46 | 184 | single-assignment `hasFlag` boolean |
| `fn_801965b8` | 34/34 | 136 | float-array stores at `+0x1C` instead of three separate offsets |

## Verification

All nine units:

- `python3 tools/verify_unit.py game/<unit> --all`: `OK` for every function.
- `python3 tools/asmcheck.py game/<unit>`: 0 asm instructions.
- ObjDiff: `100.0%` / `complete: true`.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.

## Blocked in W2-C

`fn_801985e4` (scheduler hoists `li r29,0`), `fn_8019ec60` (reversed
`stw 0x260`/`stw 0x268`), and `fn_801ab47c` (`mr r3,r31` before `cmpwi`).
These remain `NonMatching`; details are in `/tmp/vexx-w2-c/RESULTS.md`.
