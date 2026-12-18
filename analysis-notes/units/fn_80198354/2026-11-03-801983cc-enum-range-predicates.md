# `fn_80198354` and `fn_801983CC` enum range predicates

Both retail routines read an optional pointer from `this + 0x144`; a null pointer produces zero. When non-null, they load its first word and use `subi`/`subfic`/`adde` to materialize an inclusive unsigned range test:

- `fn_80198354` returns true for values `0x26`, `0x27`, or `0x28`.
- `fn_801983CC` returns true for values `0xDC` through `0xDF`.

The sources now implement the null-safe range checks directly. Both objects remain `NonMatching`; no byte comparison or dashboard update was performed.
