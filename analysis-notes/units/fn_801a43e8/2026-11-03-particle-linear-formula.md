# `fn_801A43E8` particle linear formula

The retail function loads the global particle-formula object, reads its float at `+0x58`, then evaluates `value * lbl_8027FAD8 + lbl_8027FADC` with `fmadds` and returns the result in `f1`.

The C++ source now expresses this linear formula in the same operand order. The object remains `NonMatching`; no compiler byte comparison or dashboard update was performed.
