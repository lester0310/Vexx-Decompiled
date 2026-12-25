// Vexx (GJXP51) - Warning and fatal error messages
// Range: 0x801FC040 - 0x801FC1FC (444 bytes, 2 functions). Owns .rodata 0x80288BA0-0x80288C08.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
void Log__FPCce(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("%s", text);
    OSReport(text);
}

// INFERRED: no code uses this string; the print of the warning was removed.
extern const char lbl_80288BA4[] = "WARNING: %s\n";

void Fatal__FPCce(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("FATAL: %s\n", text);
    OSReport("FATAL : ");
    OSReport(text);
    OSReport("\n");
    OSPanic("C:/Projects/NewTech/Shared/System/GC/first.cpp", 61, "HALTED");
}
}
