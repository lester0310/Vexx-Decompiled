# view_horizontal_look promotion — 2026-12-09

Fourth of five requested promotions. HorizLookAt matches 199/199 instructions with the configured stock ProDG flags, including the existing -mps-float option. This option was preserved; an early generic probe omitted it and was not used for promotion.

The final source uses local rotation helpers so shared view routines are unaffected. Y rotation loads its one literal inside the helper after the sine/cosine call instead of receiving it as an already evaluated const-reference argument. This restores the late constant load and FPR allocation. Reverse the repeated cosine-store source order in both rotations, and place X's matrix[0][0] one store immediately after its matrix[3][3] one store, before the sine/cosine entries. The scheduler then emits the retail order.

With -mps-float, scalar sine/cosine locals already produce the retail 264-byte frame and all trig offsets. No artificial frame reservations are needed. The existing owned .rodata range 0x80258AC8..0x80258AD0 matches the source pool. Strict verifier unchanged.

Gates: configured ninja main.dol build; OK HorizLookAt 199/199; asmcheck0; SHA1 8b48e23a123a4a5509f5ee924bda11bfc780b76e OK; report/dashboard regenerated. Applied candidate /tmp/opencode/cands/view_horizontal_look_mpsstore/view_horizontal_look.cpp.
