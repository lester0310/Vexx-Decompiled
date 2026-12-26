// Vexx (GJXP51) - Dolphin OS: interrupts
// Range: 0x80032A14 - 0x80033280
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

InterruptHandler* InterruptHandlerTable;          // handler table
volatile u32 __OSLastInterruptSrr0;               // address the last interrupt stopped
volatile s16 __OSLastInterrupt;               // last interrupt
volatile s64 __OSLastInterruptTime;               // time of the last interrupt
// interrupt masks by priority
u32 InterruptPrioTable[] = {
    0x00000100, 0x00000040, 0xF8000000, 0x00000200, 0x00000080, 0x00003000,
    0x00000020, 0x03FF8C00, 0x04000000, 0x00004000, 0xFFFFFFFF
};

#define BIT(n) (0x80000000ul >> (n))

// These return the previous state of the interrupt bit.
// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm int OSDisableInterrupts() {
    nofralloc
    mfmsr r3
    rlwinm r4, r3, 0, 17, 15
    mtmsr r4
    extrwi r3, r3, 1, 16
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm int OSEnableInterrupts() {
    nofralloc
    mfmsr r3
    ori r4, r3, 0x8000
    mtmsr r4
    extrwi r3, r3, 1, 16
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm int OSRestoreInterrupts(int enabled) {
    nofralloc
    cmpwi r3, 0x0
    mfmsr r4
    beq at_80032A50
    ori r5, r4, 0x8000
    b at_80032A54
at_80032A50:
    rlwinm r5, r4, 0, 17, 15
at_80032A54:
    mtmsr r5
    extrwi r3, r4, 1, 16
    blr
}

// 0x80032A60
// Name from the official library, identified by use; not in the PS2 symbols.
InterruptHandler __OSSetInterruptHandler(s16 interrupt, InterruptHandler handler) {
    InterruptHandler previous = InterruptHandlerTable[interrupt];
    InterruptHandlerTable[interrupt] = handler;
    return previous;
}

static inline InterruptHandler getHandler(s16 interrupt) { return InterruptHandlerTable[interrupt]; }

// 0x80032A7C
// Name from the official library, identified by use; not in the PS2 symbols.
InterruptHandler __OSGetInterruptHandler(s16 interrupt) { return InterruptHandlerTable[interrupt]; }

// 0x80032A90
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSInterruptInit() {
    InterruptHandlerTable = (InterruptHandler*)0x80003040;
    memset(InterruptHandlerTable, 0, 128);
    ((u32*)0x80000000)[49] = 0;                 // interruptMask
    ((u32*)0x80000000)[50] = 0;                 // interruptUserMask
    processorInterface[1] = 0xF0;
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSSetExceptionHandler(4, ExternalInterruptHandler);
}

// 0x80032B04: writes the mask of the first pending device, returns the bits left to do
// Name from the official library, identified by use; not in the PS2 symbols.
u32 SetInterruptMask(u32 pending, u32 mask) {
    u32 enables;
    switch (__cntlzw(pending)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        enables = 0;
        if (!(mask & BIT(0))) enables |= 1;
        if (!(mask & BIT(1))) enables |= 2;
        if (!(mask & BIT(2))) enables |= 4;
        if (!(mask & BIT(3))) enables |= 8;
        if (!(mask & BIT(4))) enables |= 16;
        memoryInterface[14] = (u16)enables;
        pending &= ~0xF8000000;
        break;
    case 5:
    case 6:
    case 7:
        enables = dspInterface[5];
        enables &= ~0x1F8;
        if (!(mask & BIT(5))) enables |= 0x10;
        if (!(mask & BIT(6))) enables |= 0x40;
        if (!(mask & BIT(7))) enables |= 0x100;
        dspInterface[5] = (u16)enables;
        pending &= ~0x07000000;
        break;
    case 8:
        enables = audioInterface[0];
        enables &= ~0x2C;
        if (!(mask & BIT(8))) enables |= 4;
        audioInterface[0] = enables;
        pending &= ~0x00800000;
        break;
    case 9:
    case 10:
    case 11:
        enables = externalInterface[0];
        enables &= ~0x2C0F;
        if (!(mask & BIT(9))) enables |= 1;
        if (!(mask & BIT(10))) enables |= 4;
        if (!(mask & BIT(11))) enables |= 0x400;
        externalInterface[0] = enables;
        pending &= ~0x00700000;
        break;
    case 12:
    case 13:
    case 14:
        enables = externalInterface[5];
        enables &= ~0xC0F;
        if (!(mask & BIT(12))) enables |= 1;
        if (!(mask & BIT(13))) enables |= 4;
        if (!(mask & BIT(14))) enables |= 0x400;
        externalInterface[5] = enables;
        pending &= ~0x000E0000;
        break;
    case 15:
    case 16:
        enables = externalInterface[10];
        enables &= ~0xF;
        if (!(mask & BIT(15))) enables |= 1;
        if (!(mask & BIT(16))) enables |= 4;
        externalInterface[10] = enables;
        pending &= ~0x00018000;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        enables = 0xF0;
        if (!(mask & BIT(17))) enables |= 0x800;
        if (!(mask & BIT(20))) enables |= 8;
        if (!(mask & BIT(21))) enables |= 4;
        if (!(mask & BIT(22))) enables |= 2;
        if (!(mask & BIT(23))) enables |= 1;
        if (!(mask & BIT(24))) enables |= 0x100;
        if (!(mask & BIT(25))) enables |= 0x1000;
        if (!(mask & BIT(18))) enables |= 0x200;
        if (!(mask & BIT(19))) enables |= 0x400;
        if (!(mask & BIT(26))) enables |= 0x2000;
        processorInterface[1] = enables;
        pending &= ~0x00007FE0;
        break;
    default:
        break;
    }
    return pending;
}

// 0x80032DDC: masks interrupts
// Name from the official library, identified by use; not in the PS2 symbols.
u32 __OSMaskInterrupts(u32 mask) {
    u32 user;
    u32 current;
    int enabled;
    u32 previous;
    u32 pending;
    enabled = OSDisableInterrupts();
    previous = interruptMask;
    user = interruptUserMask;
    pending = mask & ~(previous | user);
    mask |= previous;
    interruptMask = mask;
    current = mask | user;
    while (pending)
        pending = SetInterruptMask(pending, current);
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x80032E64: unmasks interrupts
// Name from the official library, identified by use; not in the PS2 symbols.
u32 __OSUnmaskInterrupts(u32 mask) {
    u32 user;
    u32 current;
    int enabled;
    u32 previous;
    u32 pending;
    enabled = OSDisableInterrupts();
    previous = interruptMask;
    user = interruptUserMask;
    pending = mask & (previous | user);
    mask = previous & ~mask;
    interruptMask = mask;
    current = mask | user;
    while (pending)
        pending = SetInterruptMask(pending, current);
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x80032EEC: finds the cause and calls its handler
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSDispatchInterrupt(u8, Context* context) {
    InterruptHandler handler;
    s16 interrupt;
    u32 source;
    u32 cause;
    u32 unmasked;
    u32* priority;
    u32 status;
    source = processorInterface[0];
    source &= ~0x00010000;
    if (source == 0 || (source & processorInterface[1]) == 0)
        OSLoadContext(context);
    cause = 0;
    if (source & 0x80) {
        status = memoryInterface[15];
        if (status & 1) cause |= BIT(0);
        if (status & 2) cause |= BIT(1);
        if (status & 4) cause |= BIT(2);
        if (status & 8) cause |= BIT(3);
        if (status & 16) cause |= BIT(4);
    }
    if (source & 0x40) {
        status = dspInterface[5];
        if (status & 8) cause |= BIT(5);
        if (status & 0x20) cause |= BIT(6);
        if (status & 0x80) cause |= BIT(7);
    }
    if (source & 0x20) {
        status = audioInterface[0];
        if (status & 8) cause |= BIT(8);
    }
    if (source & 0x10) {
        status = externalInterface[0];
        if (status & 2) cause |= BIT(9);
        if (status & 8) cause |= BIT(10);
        if (status & 0x800) cause |= BIT(11);
        status = externalInterface[5];
        if (status & 2) cause |= BIT(12);
        if (status & 8) cause |= BIT(13);
        if (status & 0x800) cause |= BIT(14);
        status = externalInterface[10];
        if (status & 2) cause |= BIT(15);
        if (status & 8) cause |= BIT(16);
    }
    if (source & 0x2000) cause |= BIT(26);
    if (source & 0x1000) cause |= BIT(25);
    if (source & 0x400) cause |= BIT(19);
    if (source & 0x200) cause |= BIT(18);
    if (source & 0x100) cause |= BIT(24);
    if (source & 8) cause |= BIT(20);
    if (source & 4) cause |= BIT(21);
    if (source & 2) cause |= BIT(22);
    if (source & 0x800) cause |= BIT(17);
    if (source & 1) cause |= BIT(23);
    unmasked = cause & ~(interruptMask | interruptUserMask);
    if (unmasked) {
        for (priority = InterruptPrioTable;; priority++) {
            if (unmasked & *priority) {
                interrupt = (s16)__cntlzw(unmasked & *priority);
                break;
            }
        }
        handler = getHandler(interrupt);
        if (handler) {
            if (interrupt > 4) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = context->srr0;
            }
            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }
    OSLoadContext(context);
}

// ASM EXCEPTION (docs/asm-exceptions.md): exception entry, saves all registers and GQRs
// Name from the official library, identified by use; not in the PS2 symbols.
asm void ExternalInterruptHandler(u8 exception, Context* context) {
    nofralloc
    stw r0, 0x0(r4)
    stw r1, 0x4(r4)
    stw r2, 0x8(r4)
    stmw r6, 0x18(r4)
    mfspr r0, GQR1
    stw r0, 0x1a8(r4)
    mfspr r0, GQR2
    stw r0, 0x1ac(r4)
    mfspr r0, GQR3
    stw r0, 0x1b0(r4)
    mfspr r0, GQR4
    stw r0, 0x1b4(r4)
    mfspr r0, GQR5
    stw r0, 0x1b8(r4)
    mfspr r0, GQR6
    stw r0, 0x1bc(r4)
    mfspr r0, GQR7
    stw r0, 0x1c0(r4)
    stwu r1, -0x8(r1)
    b __OSDispatchInterrupt
}
}
