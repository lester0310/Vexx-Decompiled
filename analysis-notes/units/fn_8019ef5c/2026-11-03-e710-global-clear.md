# `fn_8019EF5C` and `fn_8019E710` global clear

The retail instructions show `fn_8019EF5C` passing `(1, 0xFFFF)` to `fn_8019E710`. The callee compares its second argument to `0xFFFF`, checks the first argument for nonzero, and clears the word at `lbl_8031E774` only when both conditions hold. Both source units now encode that behavior: `fn_8019EF5C` is the exact argument wrapper, and `fn_8019E710` performs the guarded global clear. Each remains `NonMatching`; no build or byte comparison was run.
