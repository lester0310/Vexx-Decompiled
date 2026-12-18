# Particle formulas matched on 2026-12-12

Commit `b17d3f3` promotes `fn_801A389C` and `fn_801A3994`. The former
multiplies both time terms by a constant. The latter adds a constant.
Both use the same ordered comparisons, including the unordered fallbacks.

In the first formula, the empty loop before the last particle read restored
the missing address load, following `fn_801A3A8C`. That left 56/62 instructions
matching. The flow dump showed three references each for remaining time and
the threshold, with live lengths of 29 and 14 instructions respectively.
Putting only the final sum return in a single-pass loop moved remaining time
to f29 and the threshold to f28. Applying the same structure to the second
formula also matched.

Stock ProDG verified 62/62 for each unit. Both passed asmcheck with zero
instructions and the linked main.dol passed the retail SHA-1 check.
