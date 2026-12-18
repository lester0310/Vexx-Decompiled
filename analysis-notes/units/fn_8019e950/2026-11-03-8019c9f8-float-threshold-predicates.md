# `fn_8019E950` and `fn_8019C9F8` float threshold predicates

Each function computes a threshold from the receiver and compares the float at the second argument's `+0x4C` against it. The retail listing uses `fcmpu cr7` followed by `mfcr` and `extrwi ..., 1, 28`; this extracts CR7's less-than bit. Unordered comparisons therefore return false.

- `fn_8019E950`: `entry[0x4C] < object[0x2D4] - lbl_8027D918`.
- `fn_8019C9F8`: `entry[0x4C] < object[0x380] - lbl_8027D6A0`.

Both source stubs now implement the less-than predicates. The units remain `NonMatching`; no compiler comparison or dashboard update was performed.
