# Round 18B — player_* single-function units

Worktree: `/tmp/vexx-r18b-2`. Shell budget: 14/14 used. Codegen experiments: 1 build
cycle (no unit reached a real verify/compare cycle).

## Disposition

No unit is MATCHED or BANKED. All four existing sources are short placeholder stubs
(15–21 lines, one small function each) against very large retail bodies; there is no
partial reconstruction to finish. See table for retail size.

## Retail bodies (disassembled from `orig/GJXP51/sys/main.dol`)

| unit | text span | bytes | insns |
|---|---|---|---|
| player_claw_slash | 0x80180660–0x80180E90 | 2096 | 1048 |
| player_ground_pound | 0x80180F88–0x801815D8 | 1616 | 808 |
| player_health_drain | 0x80187280–0x80187720 | 1184 | 592 |
| player_dive_strike | 0x8018228C–0x80182754 | 1224 | 612 |

Disassembly dumps saved under `analysis-notes/evidence/dis/`.

## Gate status

1. `verify_unit --all`: **FAILS for every unit.** The verifier looks for the compiled
   object at `build/GJXP51/src/game/<unit>.o`; that path is never produced.
   `ninja` succeeded and emitted `build/GJXP51/obj/game/<unit>.o`, but `objcopy` on the
   missing `src/game` object exits non-zero.
2. `asmcheck`: prints `TOTAL asm instructions: 0`, but with the compiled object absent
   this is not evidence of a match.
3. Link + `sha1sum -c config/GJXP51/build.sha1`: not attempted (needs gate 1 object).

## Why no experimentation was possible

The existing source bodies total ~70 instructions versus 3,060 retail instructions.
A 2-build reconstruction budget cannot produce an exact 500–1000-instruction body per
unit, and the first build never reached a compare (object-path failure). Per the brief,
stubs at this mismatch are stopped rather than half-fixed.

## Recommended follow-up

- Fix the worktree build so `build/GJXP51/src/game/<unit>.o` is emitted (the compile
  output currently lands only in `build/GJXP51/obj/game/`), then re-run `verify_unit`
  to obtain a real baseline.
- Re-scope these four units: they are full 1.2–2.1 KB function reconstructions, not
  near-matches. They need a dedicated large-function round with more than two
  experiments each.

## Symbol changes

None.
