// Vexx (GJXP51) - Warning and fatal error messages
// Range: 0x801FC040 - 0x801FC1FC (444 bytes, 2 functions). Owns .rodata 0x80288BA0-0x80288C08.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
void fn_801FC040(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C0AC(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("%s", text);
    fn_800325F4(text);
}

// INFERRED: no code uses this string; the print of the warning was removed.
extern const char lbl_80288BA4[] = "WARNING: %s\n";

void Fatal__FPCce(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C0AC(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("FATAL: %s\n", text);
    fn_800325F4("FATAL : ");
    fn_800325F4(text);
    fn_800325F4("\n");
    fn_80032674("C:/Projects/NewTech/Shared/System/GC/first.cpp", 61, "HALTED");
}
}
