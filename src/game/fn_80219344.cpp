// Vexx (GJXP51) - C library printf
// Range: 0x80219344 - 0x802193F0
#include "game/platform_game_varargs.hpp"

struct File {
    int unknown0[23];
    struct Reent* reent;            // 92
};
struct Reent {
    int unknown0[2];
    File* output;                   // 8
};

extern "C" {
extern Reent* _impure_ptr __attribute__((section(".sdata")));
int x_vsprintf_pointer(File* file, const char* format, PlatformVaList arguments);

int fn_80219344(const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    _impure_ptr->output->reent = _impure_ptr;
    return x_vsprintf_pointer(_impure_ptr->output, format, arguments);
}
}
