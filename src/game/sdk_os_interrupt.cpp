// Vexx (GJXP51) - Dolphin OS: interrupts
// Range: 0x80032A14 - 0x80033280
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x80032A14 (20 bytes): fn_80032A14
int fn_80032A14() {
    unsigned msr = fn_8001A260();
    fn_8001A268(msr & ~0x8000u);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A28 (20 bytes): fn_80032A28
int fn_80032A28() {
    unsigned msr = fn_8001A260();
    fn_8001A268(msr | 0x8000);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A3C (36 bytes): fn_80032A3C
int fn_80032A3C(int enabled) {
    unsigned msr = fn_8001A260();
    fn_8001A268(enabled ? msr | 0x8000 : msr & ~0x8000u);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A60 (28 bytes): fn_80032A60
typedef void (*SystemInterruptHandler)(short, SchedulerContext*);
extern SystemInterruptHandler* lbl_80320520;

SystemInterruptHandler fn_80032A60(int number, SystemInterruptHandler handler) {
    short interrupt = number;
    SystemInterruptHandler previous = lbl_80320520[interrupt];
    lbl_80320520[interrupt] = handler;
    return previous;
}
}

extern "C" {
// 0x80032A7C (20 bytes): fn_80032A7C
SystemInterruptHandler fn_80032A7C(int number) {
    short interrupt = number;
    return lbl_80320520[interrupt];
}
}

extern "C" {
extern volatile unsigned externalInterface[16] : 0xCC006800;
extern volatile unsigned audioInterface[8] : 0xCC006C00;

void fn_80033230(unsigned char, SchedulerContext*);
void* fn_8003C3E8(void*, int, unsigned);
unsigned fn_80032DDC(unsigned);

// 0x80032A90 (116 bytes): fn_80032A90
void fn_80032A90() {
    lbl_80320520 = (SystemInterruptHandler*)0x80003040;
    fn_8003C3E8(lbl_80320520, 0, 128);
    schedulerMemory()->systemWords[49] = 0;
    schedulerMemory()->systemWords[50] = 0;
    processorInterface[1] = 0xf0;
    fn_80032DDC(0xffffffe0u);
    fn_800309F0(4, fn_80033230);
}
}

extern "C" {
// 0x80032B04 (728 bytes): fn_80032B04
unsigned fn_80032B04(unsigned pending, unsigned mask) {
    // Service the highest-priority pending group and retire all its bits.
    if (pending & 0xf8000000u) {
        unsigned enables = 0x0;
        if (!(mask & (0x80000000u >> 0))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 1))) enables |= 0x2;
        if (!(mask & (0x80000000u >> 2))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 3))) enables |= 0x8;
        if (!(mask & (0x80000000u >> 4))) enables |= 0x10;
        memoryInterface[14] = enables;
        return pending & ~0xf8000000u;
    }
    if (pending & 0x07000000u) {
        unsigned enables = dspInterface[5] & ~0x1f8u;
        if (!(mask & (0x80000000u >> 5))) enables |= 0x10;
        if (!(mask & (0x80000000u >> 6))) enables |= 0x40;
        if (!(mask & (0x80000000u >> 7))) enables |= 0x100;
        dspInterface[5] = enables;
        return pending & ~0x07000000u;
    }
    if (pending & 0x00800000u) {
        unsigned enables = audioInterface[0] & ~0x2cu;
        if (!(mask & (0x80000000u >> 8))) enables |= 0x4;
        audioInterface[0] = enables;
        return pending & ~0x00800000u;
    }
    if (pending & 0x00700000u) {
        unsigned enables = externalInterface[0] & ~0x2c0fu;
        if (!(mask & (0x80000000u >> 9))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 10))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 11))) enables |= 0x400;
        externalInterface[0] = enables;
        return pending & ~0x00700000u;
    }
    if (pending & 0x000e0000u) {
        unsigned enables = externalInterface[5] & ~0xc0fu;
        if (!(mask & (0x80000000u >> 12))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 13))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 14))) enables |= 0x400;
        externalInterface[5] = enables;
        return pending & ~0x000e0000u;
    }
    if (pending & 0x00018000u) {
        unsigned enables = externalInterface[10] & ~0xfu;
        if (!(mask & (0x80000000u >> 15))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 16))) enables |= 0x4;
        externalInterface[10] = enables;
        return pending & ~0x00018000u;
    }
    if (pending & 0x00007fe0u) {
        unsigned enables = 0xf0;
        if (!(mask & (0x80000000u >> 17))) enables |= 0x800;
        if (!(mask & (0x80000000u >> 20))) enables |= 0x8;
        if (!(mask & (0x80000000u >> 21))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 22))) enables |= 0x2;
        if (!(mask & (0x80000000u >> 23))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 24))) enables |= 0x100;
        if (!(mask & (0x80000000u >> 25))) enables |= 0x1000;
        if (!(mask & (0x80000000u >> 18))) enables |= 0x200;
        if (!(mask & (0x80000000u >> 19))) enables |= 0x400;
        if (!(mask & (0x80000000u >> 26))) enables |= 0x2000;
        processorInterface[1] = enables;
        return pending & ~0x00007fe0u;
    }
    return pending;
}
}

extern "C" {
// 0x80032DDC (136 bytes): fn_80032DDC
unsigned fn_80032DDC(unsigned bits) {
    int enabled = fn_80032A14();
    unsigned* masks = &schedulerMemory()->systemWords[49];
    unsigned old = masks[0];
    unsigned local = masks[1];
    unsigned pending = bits & ~(old | local);
    masks[0] = old | bits;
    unsigned effective = masks[0] | local;
    while (pending)
        pending = fn_80032B04(pending, effective);
    fn_80032A3C(enabled);
    return old;
}
}

extern "C" {
// 0x80032E64 (136 bytes): fn_80032E64
unsigned fn_80032E64(unsigned bits) {
    int enabled = fn_80032A14();
    unsigned* masks = &schedulerMemory()->systemWords[49];
    unsigned old = masks[0];
    unsigned local = masks[1];
    unsigned pending = bits & (old | local);
    masks[0] = old & ~bits;
    unsigned effective = masks[0] | local;
    while (pending)
        pending = fn_80032B04(pending, effective);
    fn_80032A3C(enabled);
    return old;
}
}

extern "C" {
extern unsigned lbl_802A39A8[32];
int fn_80034854();
int fn_80034894();
void fn_80034D38();
unsigned long long x_GetTimerTicks__Fv();

// 0x80032EEC (836 bytes): fn_80032EEC
void fn_80032EEC(unsigned char, SchedulerContext* context) {
    unsigned cause = processorInterface[0] & ~0x10000u;
    if (!cause || !(cause & processorInterface[1])) {
        fn_8003217C(context);
        return;
    }

    unsigned pending = 0;
    if (cause & 0x80) {
        unsigned status = memoryInterface[15];
        if (status & 0x1) pending |= 0x80000000u >> 0;
        if (status & 0x2) pending |= 0x80000000u >> 1;
        if (status & 0x4) pending |= 0x80000000u >> 2;
        if (status & 0x8) pending |= 0x80000000u >> 3;
        if (status & 0x10) pending |= 0x80000000u >> 4;
    }
    if (cause & 0x40) {
        unsigned status = dspInterface[5];
        if (status & 0x8) pending |= 0x80000000u >> 5;
        if (status & 0x20) pending |= 0x80000000u >> 6;
        if (status & 0x80) pending |= 0x80000000u >> 7;
    }
    if (cause & 0x20) {
        unsigned status = audioInterface[0];
        if (status & 0x8) pending |= 0x80000000u >> 8;
    }
    if (cause & 0x10) {
        unsigned status = externalInterface[0];
        if (status & 0x2) pending |= 0x80000000u >> 9;
        if (status & 0x8) pending |= 0x80000000u >> 10;
        if (status & 0x800) pending |= 0x80000000u >> 11;
        status = externalInterface[5];
        if (status & 0x2) pending |= 0x80000000u >> 12;
        if (status & 0x8) pending |= 0x80000000u >> 13;
        if (status & 0x800) pending |= 0x80000000u >> 14;
        status = externalInterface[10];
        if (status & 0x2) pending |= 0x80000000u >> 15;
        if (status & 0x8) pending |= 0x80000000u >> 16;
    }
    if (cause & 0x2000) pending |= 0x80000000u >> 26;
    if (cause & 0x1000) pending |= 0x80000000u >> 25;
    if (cause & 0x400) pending |= 0x80000000u >> 19;
    if (cause & 0x200) pending |= 0x80000000u >> 18;
    if (cause & 0x100) pending |= 0x80000000u >> 24;
    if (cause & 0x8) pending |= 0x80000000u >> 20;
    if (cause & 0x4) pending |= 0x80000000u >> 21;
    if (cause & 0x2) pending |= 0x80000000u >> 22;
    if (cause & 0x800) pending |= 0x80000000u >> 17;
    if (cause & 0x1) pending |= 0x80000000u >> 23;

    unsigned* masks = &schedulerMemory()->systemWords[49];
    pending &= ~(masks[0] | masks[1]);
    if (pending) {
        const unsigned* priority = lbl_802A39A8;
        while (!(pending & *priority))
            ++priority;
        unsigned selected = pending & *priority;
        short number = 0;
        while (!(selected & (0x80000000u >> number)))
            ++number;
        SystemInterruptHandler handler = lbl_80320520[number];
        if (handler) {
            if (number > 4) {
                lbl_80320528 = number;
                unsigned long long ticks = x_GetTimerTicks__Fv();
                lbl_80320534 = (unsigned)ticks;
                lbl_80320530 = ticks >> 32;
                lbl_80320524 = context->srr0;
            }
            fn_80034854();
            handler(number, context);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
            return;
        }
    }
    fn_8003217C(context);
}
}

extern "C" {
// 0x80033230 (80 bytes): fn_80033230
void fn_80033230(unsigned char exception, SchedulerContext* context) {
    // The exception entry still needs to save GPRs and GQRs before dispatch.
    fn_80032EEC(exception, context);
}
}
