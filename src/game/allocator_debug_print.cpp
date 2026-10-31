#include "allocator_lifecycle.hpp"
extern char lbl_80274F14[];
extern int recovered_printf(const char *, ...) __asm__("x_printf__FPCce");
extern "C" void debug_print(const char *text)
{
    recovered_printf(lbl_80274F14, text);
}
