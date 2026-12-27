// Vexx (GJXP51) - The names of the forms and chunks of animation files
// Owns .rodata 0x8026AA58-0x8026AAA0. In retail they stand between the constants of AnimationCompressor.cpp and AnimTimer.cpp, away from those of
// Anim.cpp, which reads them. So they are a file of their own, without code. INFERRED: the file name. The names are from the PS2 build.

extern "C" {
extern const char g_kAnimId__4Anim[] = "ANIM";  // the form of a stream
extern const char g_kTypeId__4Anim[] = "TYPE";
extern const char g_kVersionId__4Anim[] = "VERS";
extern const char g_kDateId__4Anim[] = "DATE";
extern const char g_kHdrId__4Anim[] = "HDR";
extern const char g_kSkelId__4Anim[] = "SKEL";  // the form of a skeleton
extern const char g_kBonesId__4Anim[] = "BONE";
extern const char g_kStreamId__4Anim[] = "STRM";
extern const char g_kBlockByteIndex__4Anim[] = "BKBY";
extern const char g_kDofId__4Anim[] = "DOF";
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
extern const float lbl_8026AAA0 = 2.0f;
extern const int lbl_8026AAA4 = 3;
