# `fn_801A32C8`–`fn_801A32F8` one-based flag array

The three retail listings operate on 32-bit words beginning at `this + 0x2F0`. Each subtracts one from the second argument before scaling it by four, so the public index is one-based.

- `fn_801A32C8` writes `0` to `values[index - 1]`.
- `fn_801A32E0` writes `1` to `values[index - 1]`.
- `fn_801A32F8` returns `values[index - 1]` in `r3`.

The source stubs now implement the matching indexed operations. All three objects remain `NonMatching`; no byte comparison or dashboard update was performed.
