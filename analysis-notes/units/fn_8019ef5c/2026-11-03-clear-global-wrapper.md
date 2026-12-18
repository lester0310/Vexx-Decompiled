# `fn_8019EF5C` global clear wrapper

Retail instructions for `fn_8019EF5C` (`0x8019EF5C`–`0x8019EF84`) pass `1` in r3 and `0xFFFF` in r4 to `fn_8019E710`. The callee listing (`0x8019E710`–`0x8019E734`) clears `lbl_8031E774` only when r4 equals `0xFFFF` and r3 is nonzero. The wrapper is now expressed with that exact call and argument pair. `fn_8019EF5C` remains `NonMatching`; no build or byte comparison was run.
