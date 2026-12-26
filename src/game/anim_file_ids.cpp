// Vexx (GJXP51) - The names of the forms and chunks of animation files
// Owns .rodata 0x8026AA58-0x8026AAA0. In retail they stand between the constants of AnimationCompressor.cpp and AnimTimer.cpp, away from those of
// Anim.cpp, which reads them. So they are a file of their own, without code. INFERRED: the file name. The names are from the PS2 build.

extern "C" {
extern const char lbl_8026AA58[] = "ANIM";  // the form of a stream
extern const char lbl_8026AA60[] = "TYPE";
extern const char lbl_8026AA68[] = "VERS";
extern const char lbl_8026AA70[] = "DATE";
extern const char lbl_8026AA78[] = "HDR";
extern const char g_kSkelId__4Anim[] = "SKEL";  // the form of a skeleton
extern const char g_kBonesId__4Anim[] = "BONE";
extern const char lbl_8026AA8C[] = "STRM";
extern const char g_kBlockByteIndex__4Anim[] = "BKBY";
extern const char lbl_8026AA9C[] = "DOF";
}
