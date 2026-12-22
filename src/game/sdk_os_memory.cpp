// Vexx (GJXP51) - Dolphin OS: memory protection
// Range: 0x80033298 - 0x80033578
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x80033298 (60 bytes): fn_80033298
int fn_80033298(int final) {
    if (final) {
        memoryInterface[8] = 0xff;
        fn_80032DDC(0xf0000000u);
    }
    return 1;
}
}

extern "C" {
// 0x800332D4 (108 bytes): fn_800332D4
void fn_800332D4(short, SchedulerContext* context) {
    unsigned high = memoryInterface[18];
    unsigned address = memoryInterface[17] | ((high & 0x3ff) << 16);
    unsigned cause = memoryInterface[15];
    memoryInterface[16] = 0;
    SystemErrorHandler handler = lbl_80302A10[15];
    if (handler)
        handler(15, context, cause, address);
    else
        fn_800327BC(15, context, cause, address);
}
}

extern "C" {
// 0x80033340 (128 bytes): fn_80033340
void fn_80033340() {
}
}

extern "C" {
// 0x800333C0 (128 bytes): fn_800333C0
void fn_800333C0() {
}
}

extern "C" {
// 0x80033440 (24 bytes): fn_80033440
void fn_80033440(void (*)()) {
}
}

extern "C" {
extern ResetCallback lbl_802A3A28;
void fn_80033578(ResetCallback*);

// 0x80033458 (288 bytes): fn_80033458
void fn_80033458() {
    unsigned* boot = (unsigned*)0x80000000;
    unsigned size = boot[0xf0 / 4];
    int enabled = fn_80032A14();
    if (size <= 0x01800000)
        fn_80033440(fn_80033340);
    else if (size <= 0x03000000)
        fn_80033440(fn_800333C0);

    memoryInterface[16] = 0;
    memoryInterface[8] = 0xff;
    fn_80032DDC(0xf0000000u);
    fn_80032A60(0, fn_800332D4);
    fn_80032A60(1, fn_800332D4);
    fn_80032A60(2, fn_800332D4);
    fn_80032A60(3, fn_800332D4);
    fn_80032A60(4, fn_800332D4);
    fn_80033578(&lbl_802A3A28);

    unsigned simulated = boot[0xf0 / 4];
    if (simulated < boot[0x28 / 4] && simulated == 0x01800000)
        memoryInterface[20] = 2;
    fn_80032E64(0x08000000);
    fn_80032A3C(enabled);
}
}
