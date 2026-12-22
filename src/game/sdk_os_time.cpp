// Vexx (GJXP51) - Dolphin OS: time
// Range: 0x8003550C - 0x80035590
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// Hand-written assembly in retail: read the time base register.
s64 x_GetTimerTicks__Fv() { return 0; }
u32 fn_80035524() { return 0; }

// 0x8003552C: time since the epoch
s64 fn_8003552C() {
    int enabled;
    s64 time;
    s64* offset = &systemTime;
    enabled = fn_80032A14();
    time = *offset + x_GetTimerTicks__Fv();
    fn_80032A3C(enabled);
    return time;
}
}
