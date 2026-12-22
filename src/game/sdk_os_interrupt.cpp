// Vexx (GJXP51) - Dolphin OS: interrupts
// Range: 0x80032A14 - 0x80033280
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

extern InterruptHandler* lbl_80320520;          // handler table
extern volatile u32 lbl_80320524;               // address the last interrupt stopped
extern volatile s16 lbl_80320528;               // last interrupt
extern volatile s64 lbl_80320530;               // time of the last interrupt
extern u32 lbl_802A39A8[];                      // interrupt masks by priority

#define BIT(n) (0x80000000ul >> (n))

// These return the previous state of the interrupt bit.
// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
asm int fn_80032A14() {
    nofralloc
    mfmsr r3
    rlwinm r4, r3, 0, 17, 15
    mtmsr r4
    extrwi r3, r3, 1, 16
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
asm int fn_80032A28() {
    nofralloc
    mfmsr r3
    ori r4, r3, 0x8000
    mtmsr r4
    extrwi r3, r3, 1, 16
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): changes the interrupt bit of MSR
asm int fn_80032A3C(int enabled) {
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
InterruptHandler fn_80032A60(s16 interrupt, InterruptHandler handler) {
    InterruptHandler previous = lbl_80320520[interrupt];
    lbl_80320520[interrupt] = handler;
    return previous;
}

static inline InterruptHandler getHandler(s16 interrupt) { return lbl_80320520[interrupt]; }

// 0x80032A7C
InterruptHandler fn_80032A7C(s16 interrupt) { return lbl_80320520[interrupt]; }

// 0x80032A90
void fn_80032A90() {
    lbl_80320520 = (InterruptHandler*)0x80003040;
    fn_8003C3E8(lbl_80320520, 0, 128);
    ((u32*)0x80000000)[49] = 0;                 // interruptMask
    ((u32*)0x80000000)[50] = 0;                 // interruptUserMask
    processorInterface[1] = 0xF0;
    fn_80032DDC(0xFFFFFFE0);
    fn_800309F0(4, fn_80033230);
}

// 0x80032B04: writes the mask of the first pending device, returns the bits left to do
u32 fn_80032B04(u32 pending, u32 mask) {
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
u32 fn_80032DDC(u32 mask) {
    u32 user;
    u32 current;
    int enabled;
    u32 previous;
    u32 pending;
    enabled = fn_80032A14();
    previous = interruptMask;
    user = interruptUserMask;
    pending = mask & ~(previous | user);
    mask |= previous;
    interruptMask = mask;
    current = mask | user;
    while (pending)
        pending = fn_80032B04(pending, current);
    fn_80032A3C(enabled);
    return previous;
}

// 0x80032E64: unmasks interrupts
u32 fn_80032E64(u32 mask) {
    u32 user;
    u32 current;
    int enabled;
    u32 previous;
    u32 pending;
    enabled = fn_80032A14();
    previous = interruptMask;
    user = interruptUserMask;
    pending = mask & (previous | user);
    mask = previous & ~mask;
    interruptMask = mask;
    current = mask | user;
    while (pending)
        pending = fn_80032B04(pending, current);
    fn_80032A3C(enabled);
    return previous;
}

// 0x80032EEC: finds the cause and calls its handler
void fn_80032EEC(u8, Context* context) {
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
        fn_8003217C(context);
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
        for (priority = lbl_802A39A8;; priority++) {
            if (unmasked & *priority) {
                interrupt = (s16)__cntlzw(unmasked & *priority);
                break;
            }
        }
        handler = getHandler(interrupt);
        if (handler) {
            if (interrupt > 4) {
                lbl_80320528 = interrupt;
                lbl_80320530 = x_GetTimerTicks__Fv();
                lbl_80320524 = context->srr0;
            }
            fn_80034854();
            handler(interrupt, context);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
        }
    }
    fn_8003217C(context);
}

// ASM EXCEPTION (docs/asm-exceptions.md): exception entry, saves all registers and GQRs
asm void fn_80033230(u8 exception, Context* context) {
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
    b fn_80032EEC
}
}
