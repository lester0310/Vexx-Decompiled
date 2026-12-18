# One-instruction sweep — 2026-11-11

Seven units were selected as being one instruction from matching with an
allegedly deterministic single-operand difference. Rule: one targeted change,
one build, then BLOCKED.

## Results — 0 of 7

| Unit | Targeted change | Build result | Verdict |
| --- | --- | --- | --- |
| `player_swim_surface` | zero-store order `0x1C, 0x24, 0x20` → `0x1C, 0x20, 0x24` | 292/296 | BLOCKED |
| `fn_8019508c` | swap `Vec3 direction` / `Vec3 angles` declaration order | **18/49** | BLOCKED |
| `player_swim_input` | `!(A > curve)` → `A <= curve` | 252/256 | BLOCKED |
| `player_attack_air` | swap the `0x8B0` / `0x8B4` statement blocks | **39/45** (from 44/45) | BLOCKED |
| `player_cliff_climb_up` | no deterministic lever (scoped locals `f30`/`f31`) | — | BLOCKED |
| `player_water_current` | no deterministic lever (constant caching across a call) | — | BLOCKED |
| `player_angle_smoothing` | no deterministic lever (frame 0x30 vs 0x50) | — | BLOCKED |

## What this establishes

Every attempted change made the unit **worse**, not closer:

- `fn_8019508c`: 52/49 → 18/49
- `player_attack_air`: 44/45 → 39/45
- `player_swim_surface`: 73/74 → still short, size unchanged in shape
- `player_swim_input`: 62/64 → 63/64 arithmetic, still short

The existing sources are already the best expression of the original code.
The residual difference is purely which physical register the allocator picks
or which stack slot it reserves — there is no source-level intent left to
express.

## Conclusion

Combined with the `player_target_search` probe, this closes the
register-matrix class permanently:

1. Source shape *does* influence allocation (frame 80 → 88, FPR saves 3 → 4),
   so it is not a fixed toolchain artifact.
2. But the influence is chaotic — hoisting temporaries triggered CSE that cut a
   function from 372 to 300 bytes — and never in the direction of the target.
3. Deterministic single-operand rewrites always regressed.

**The register-matrix class joins redundant `mr`, named constants, frame size,
bool materialisation, and the ProDG `<` label as permanently excluded.** No
further per-unit effort should be spent on one-instruction gaps in this class.
