# The creature files were probably built with `-finline-functions` (2026-12-26)

**Not applied.** The build flags of these files are unchanged; the project owner decides. Only `GC_Engine` has this flag (AGENTS.md).

## Observation

In the creature files retail has the large functions first, then the static initializer, then the small ones in the order of the source. Our sources get this with `inline` on each small function.

## Test, on scratch copies

`inline` and the exception were removed from the functions of the source file, and the file was built with `-finline-functions`. The destructors stay inline in the header.

| File | Order of the functions | `.text`, ours / retail |
|---|---|---|
| `TikTok` | as retail, plus the constructor copy | 0x754 / 0x6F4 |
| `Snuffle` | as retail, plus the constructor copy and one helper | 0x828 / 0x78C |
| `Shark` | as retail, plus the constructor copy | 0x1204 / 0x1124 |
| `GooBeast` | as retail, plus three constructor copies | 0x16AC / 0x1468 |
| `ShadowMinion` | `Begin` in another place, else as retail, plus the constructor copy | 0x11C8 / 0x1178 |

Only names and order were compared, not the instructions.

## What it would mean

- The small functions would need no `inline`. That word is our means, not a finding about the original.
- It explains classes whose functions are all small, such as `CBaseMummy`: with `inline` the compiler puts them into shared sections, and retail has them in `.text`. INFERRED: with the flag they would stay there; not tested for `Mummy`.
- It does not replace the exception for the constructor copies: they are still written, and the original linker removed them.

## Open

The flag for these files, and the removed copies in `Mummy`, `Sumo` and `Yabu` that the approval of 2026-12-26 does not cover: `CBaseMummy`, `CBaseYabu`, `CBaseYabuShadowWraith`, `CYabuShadowWraith2`, `CYabuSmallFireball` (constructors without constants), `PlayerIsBehind` and `DoDashAttack` (ordinary functions with constants).
