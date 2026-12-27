// Vexx (GJXP51) - C runtime: the warnings of SN's default operators new and delete
// Data only: .rodata 0x80259020 - 0x802591A0. INFERRED: the file name. Nothing reads any of it: the game has its own operators, and the original linker removed SN's.

// Of conversions of libgcc
const double lbl_80259020 = 4503601774854144.0;  // the bias of a signed integer
const double lbl_80259028 = 65536.0;
const double lbl_80259030 = 4503599627370496.0;  // the bias of an unsigned integer

const char lbl_80259038[] __attribute__((aligned(4))) = "bad_alloc";
const char lbl_80259044[] __attribute__((aligned(4))) = "\n*** Library warning ***\nYou must define an operator new\nsee Pro-DG documentation\n";
const char lbl_80259098[] __attribute__((aligned(4))) = "\n*** Library warning ***\nYou must define an operator new[]\nsee Pro-DG documentation\n";
const char lbl_802590F0[] __attribute__((aligned(4))) = "\n*** Library warning ***\nYou must define an operator delete\nsee Pro-DG documentation\n";
const char lbl_80259148[] __attribute__((aligned(4))) = "\n*** Library warning ***\nYou must define an operator delete[]\nsee Pro-DG documentation\n";
