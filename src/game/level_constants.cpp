// Vexx (GJXP51) - The last constants of Level.cpp, and the strings of a file that has no code in this build
// Range: .rodata 0x8025A48C - 0x8025A530 (164 bytes), no code.
//
// The original linker removed functions that nothing calls, but it kept their constants. Level.cpp cannot make the first two
// itself, so it reads the third one here by its label.
extern "C" {
extern const float lbl_8025A48C = 1e30f;  // not read
extern const float lbl_8025A490 = 0.0f;  // not read
extern const float lbl_8025A494 = 0.0f;  // read by DoNotUpdate__6CLevelFv

// Strings of the inline functions in the shared headers. Nothing reads this set. It stands between the constants of Level.cpp and
// those of LevelFragments.cpp, which both begin with a set of their own; the name of the file that left it is not known.
extern const char lbl_8025A498[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025A4C4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025A4E0[] = "Filename not saved in release builds.";
extern const char lbl_8025A508[] = "Blocking on an async load for CRC=%x.\n";
}
