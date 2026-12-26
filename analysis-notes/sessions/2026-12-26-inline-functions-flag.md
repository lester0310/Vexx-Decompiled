# The creature files were probably built with `-finline-functions` (2026-12-26)

**Approved by the project owner on 2026-12-26 for the creature and boss files, where the whole file stays exact.** In use in 13 files; see the end.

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

## Full trial in the build (2026-12-26, asked for by the project owner; taken out again)

| File | Source | Functions | `.text`, `.rodata` | `main.dol` |
|---|---|---|---|---|
| `TikTok`, with the flag | no `inline` at all (18 removed) | 23/23 | identical | identical |
| `TikTok`, same source without the flag | | initializer at 0x668, retail 0x2E0 | | |
| `Mummy`, with the flag | order of the PS2 build | 84/84 | identical | identical |
| `Mummy`, same source without the flag | | initializer at 0x2834, retail 0x1BB4 | | |

All gates passed with both files. Patch: `analysis-notes/runs/joins-tools/trial_flag_tiktok_mummy.patch` (git-ignored).

What `Mummy` shows:

- The functions of `CBaseMummy` stay in `.text`, in retail's order. With `inline` they went into shared sections.
- `CMummy` and `CMummyBall` call `CBaseMummy::Update`, `Setup` and `HandleHey`. Our helpers for their bodies (`UpdateInArena`, `SetupBase`, `NoticePlayer`) are not needed.
- The source follows the order of the PS2 build. The compiler puts the large functions first by itself.
- The constant 0x8028163C belongs to `GetMummyBallAttackTime` (PS2 0x00107080), which the original linker removed. It is part of `EnterAttackMode` in our source.
- A function moves to the large ones by its size before optimization, so the wording matters: `Player(this)` in place of `Player__6CLevelCFi(m_level, 0)` moved `CMummy::HandleHey` to its place.

## Request to the project owner (the flag: approved; the three further removed copies in `Mummy`: open)

1. **Levers and results.** Without the flag: `inline` on each small function gives 23/23 for `TikTok`, but for `Mummy` it leaves 6 functions in shared sections, and no form without the flag was found. With the flag: the table above. The flag does not replace the exception for removed copies: `TikTok` still has the constructor copy with it (0x754 against 0x6F4).
2. **Earlier approvals.** The flag: `GC_Engine` alone (2026-12-22), with the same evidence, small functions behind the initializer. Removed copies: `Creature`, `PlayerLineMonitor`, `Particle`, `TikTok` and 14 creature files. For `Mummy` three more are needed: `GetMummyBallAttackTime` left a constant, as before; the constructor and the destructor of `CBaseMummy` left none, which is **weaker evidence** than in all earlier cases (the PS2 build has both).
3. **What it does, and a port.** The flag changes no behaviour: the compiler may expand small functions by itself. A port needs neither the flag nor the removed copies; it gets plainer source, with ordinary functions in place of `inline` and of the helpers.

Not tested: `Sumo`, `Yabu`, and the flag in the other creature files beyond the scratch copies above.

## In use (2026-12-26)

13 files are exact with the flag: `BlastBug`, `Flemblossom`, `Flopper`, `GooBeast`, `Krunk`, `Podling`, `Rex`, `ShadowCreep`, `Shark`, `Sliph`, `Snuffle`, `TikTok`, `Whisper`. Not with it: `ShadowMinion`, `HobbleTrod`, `YabuGuard`,
`Flymbee` and `Creature`; they keep their exact form without it (reasons in their notes).

**How the compiler sorts.** A function without `inline` is small when it has at most 8 * (8 + arguments) instructions before optimization; `this` counts as an argument. Small functions come behind the static initializer, large ones where they are defined.
A function at the limit therefore depends on the wording, also where the final code is the same. `analysis-notes/runs/joins-tools/insncount.py` counts them, `variants.py` compares wordings (both git-ignored).
Wordings that add instructions and leave the code as it is: `Position()` for `m_position`, `ModeAge(this)` for `ModeTime()`, `Player(this)` for the plain call, and a named `const float` for a literal.
