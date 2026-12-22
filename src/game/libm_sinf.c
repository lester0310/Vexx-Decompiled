/* What retail keeps of sinf (newlib 1.8.2, libm/math/sf_sin.c). Nothing in the game calls sinf, so the linker dropped its
   code, but the 0.0f it passes to __kernel_sinf is still between the constants of cosf and tanf. That it belongs to sinf
   is an inference: compiled, sf_sin.c has exactly this one constant. */

const float lbl_8032003C __attribute__ ((section (".sdata"))) = 0.0f;
