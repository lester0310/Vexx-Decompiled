# `fn_80197078` absolute float predicate

The retail listing loads `entry + 4`, compares it with `lbl_8027CEA4`, and negates it only when it is less than that threshold. It then compares the resulting float with `lbl_8031E400` and returns the equality bit as integer `0` or `1`.

The source now implements the conditional negation and equality predicate. For unordered/NaN comparisons, the retail `fcmpu` branch does not negate the value and the final equality result is false, as with the C++ comparisons used here. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
