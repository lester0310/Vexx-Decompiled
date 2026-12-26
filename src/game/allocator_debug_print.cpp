#include "allocator_lifecycle.hpp"
extern int recovered_printf(const char *, ...) __asm__("x_printf__FPCce");
// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80274ECC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80274EF8[] = "OS HALTED in DebugHalt()\n";
}

extern "C" void debug_print(const char *text)
{
    recovered_printf("%s\n", text);
}

// No code of the game reads these
extern "C" {
extern const float lbl_80274F18 = 0.0f;
}
