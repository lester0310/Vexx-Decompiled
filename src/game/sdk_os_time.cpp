// Vexx (GJXP51) - Dolphin OS: time
// Range: 0x8003550C - 0x80035590
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x8003550C (24 bytes): x_GetTimerTicks__Fv
unsigned long long x_GetTimerTicks__Fv() {
    // Stub for the time-base register read.
    return 0;
}
}

extern "C" {
// 0x80035524 (8 bytes): fn_80035524
unsigned fn_80035524() {
    return (unsigned)x_GetTimerTicks__Fv();
}
}

extern "C" {
// 0x8003552C (100 bytes): fn_8003552C
long long fn_8003552C() {
    int enabled = fn_80032A14();
    unsigned long long time = x_GetTimerTicks__Fv() + *(unsigned long long*)0x800030d8;
    fn_80032A3C(enabled);
    return time;
}
}
