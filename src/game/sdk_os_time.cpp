// Vexx (GJXP51) - Dolphin OS: time
// Range: 0x8003550C - 0x80035590
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// ASM EXCEPTION (docs/asm-exceptions.md): reads the time base
// Name from the official library, identified by use; not in the PS2 symbols.
asm s64 OSGetTime() {
    nofralloc
    mftb r3, 269
    mftb r4, 268
    mftb r5, 269
    cmpw r3, r5
    bne OSGetTime
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads the time base
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 OSGetTick() {
    nofralloc
    mftb r3, 268
    blr
}

// 0x8003552C: time since the epoch
// Name from the official library, identified by use; not in the PS2 symbols.
s64 __OSGetSystemTime() {
    int enabled;
    s64 time;
    s64* offset = &systemTime;
    enabled = OSDisableInterrupts();
    time = *offset + OSGetTime();
    OSRestoreInterrupts(enabled);
    return time;
}
}

// Days in front of each month, in a normal year and in a leap year. The function that read them was removed by the original linker; a port can drop them.
extern "C" {
s32 lbl_802A4248[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
s32 lbl_802A4278[12] = {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335};
}
