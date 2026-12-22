// Vexx (GJXP51) - Dolphin OS: memory protection
// Range: 0x80033298 - 0x80033578
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// 0x80033298: reset function
int fn_80033298(int final) {
    if (final) {
        memoryInterface[8] = 0xFF;
        fn_80032DDC(0xF0000000);
    }
    return 1;
}

// 0x800332D4: memory protection interrupt
void fn_800332D4(s16, Context* context) {
    u32 address;
    u32 cause;
    cause = memoryInterface[15];
    address = ((u32)memoryInterface[18] & 0x3FF) << 16 | memoryInterface[17];
    memoryInterface[16] = 0;
    if (lbl_80302A10[15]) {
        lbl_80302A10[15](15, context, cause, address);
        return;
    }
    fn_800327BC(15, context, cause, address);
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// Hand-written assembly in retail: set the BAT registers for 24 MB and 48 MB.
void fn_80033340() {}
void fn_800333C0() {}
void fn_80033440(void (*)()) {}

extern ResetFunction lbl_802A3A28;

void fn_80033458() {
    u32 size;
    int enabled;
    size = simulatedMemory;
    enabled = fn_80032A14();
    if (size <= 0x1800000)
        fn_80033440(fn_80033340);
    else if (size <= 0x3000000)
        fn_80033440(fn_800333C0);
    memoryInterface[16] = 0;
    memoryInterface[8] = 0xFF;
    fn_80032DDC(0xF0000000);
    fn_80032A60(0, fn_800332D4);
    fn_80032A60(1, fn_800332D4);
    fn_80032A60(2, fn_800332D4);
    fn_80032A60(3, fn_800332D4);
    fn_80032A60(4, fn_800332D4);
    fn_80033578(&lbl_802A3A28);
    size = simulatedMemory;
    if (size < physicalMemory && size == 0x1800000)
        memoryInterface[20] = 2;
    fn_80032E64(0x08000000);
    fn_80032A3C(enabled);
}
}
