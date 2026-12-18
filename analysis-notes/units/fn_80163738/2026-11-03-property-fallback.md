# `fn_80163738` parser property fallback

Retail listing: `build/GJXP51/asm/game/fn_80163738.s` (`0x80163738`–`0x80163794`, `0x5C` bytes). The property descriptor table begins at `lbl_80276750` in rodata.

The function receives a target and parser, calls `GetProperty__15CTextFileParserFPvPC9CProperty(parser, target, lbl_80276750)`, and returns `1` when that lookup succeeds. On a miss it returns the result of `fn_800588B4(target, parser)` directly.

`src/game/fn_80163738.cpp` now expresses the lookup and fallback, preserving the fallback's unnormalized return value. The unit remains `NonMatching`; no compiler comparison was run.
