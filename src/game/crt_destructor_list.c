// Vexx (GJXP51) - C runtime: the state of the list of destructors
// Data only: .sdata 0x803201A8 - 0x803201B8. INFERRED: the file name and the purpose, from GCC's crtstuff.c. Nothing reads it.

#define SMALL_DATA __attribute__((section(".sdata")))

extern void (*lbl_802570A0[])(void);  // the list of the destructors; the first entry is -1
extern int lbl_803201B0[2];

void* lbl_803201A8[2] SMALL_DATA = {lbl_802570A0 + 1, lbl_803201B0};
int lbl_803201B0[2] SMALL_DATA = {0, 0};
