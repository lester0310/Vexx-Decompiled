// Vexx (GJXP51) - x_init
// Range: 0x801347B0 - 0x80134800, 2 functions. Owns .rodata 0x80270FE0-0x80271028. A source file of its own in the original: it has its own block of strings.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80270FE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027100C[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
extern void x_InitSTDIO();
extern void x_InitTime();
// 0x801347B0 (40 bytes): x_Init — x_MemoryInit, x_InitSTDIO, x_InitTime.
extern void x_MemoryInit();

void x_Init() {
    x_MemoryInit();
    x_InitSTDIO();
    x_InitTime();
}
extern void x_KillSTDIO();
extern void x_KillTime__Fv();
extern void x_MemoryKill__Fv();

// 0x801347D8 (40 bytes): x_Kill — x_KillSTDIO, x_MemoryKill, x_KillTime__Fv.
void x_Kill() {
    x_KillSTDIO();
    x_MemoryKill__Fv();
    x_KillTime__Fv();
}
}
