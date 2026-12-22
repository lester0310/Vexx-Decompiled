// Vexx (GJXP51) - Dolphin OS, pad, serial and video libraries
// Range: 0x800317D0 - 0x8003A638 (36456 bytes, 165 functions)
// Dolphin SDK code, built with CodeWarrior GC/1.2.5n.
// This unit merges several SDK source files, so automatic inlining would cross
// what were file boundaries. Functions marked inline are still inlined.
#pragma auto_inline off

#include "game/platform_game_varargs.hpp"
extern "C" int x_vsprintf_pointer(char*, const char*, void*);
extern "C" { extern const unsigned char platform_ctype_offset[]; }
extern "C" { extern void (*lbl_80256F40[])(); }
union RecoveryWordPair { unsigned long long value; struct { unsigned int high, low; } words; };
struct RecoveryFormatBuffer { char* cursor; int unused1; int limit1; unsigned short flags; short descriptor; char* begin; int limit2; char unused3[68]; char** state; };
extern "C" { extern int lbl_8031FF80; }
extern "C" { extern int lbl_8032061C; }
extern "C" { extern char** lbl_8031FFEC; }
extern "C" { extern int lbl_80320508; extern int lbl_8031FF88; extern unsigned lbl_803205C8; extern volatile int lbl_80320578; }
extern "C" { extern const char lbl_802A46E4[]; }
extern "C" { int x_vsprintf__FPcPCcPc(char*, void*, const char*, void*); }
extern "C" { extern char lbl_80258EA0[]; }
extern "C" { void* __nw__FUi(unsigned int); }
extern "C" {
// Register accessors in the platform support unit.
unsigned fn_8001A260();
void fn_8001A268(unsigned);
unsigned fn_8001A270();
void fn_8001A278(unsigned);
unsigned fn_8001A280();
void fn_8001A288(unsigned);
void fn_8001A298();
unsigned Clear__17CRealTimeProfilerFv();
void PPCMthid2(unsigned);
void fn_80031914();
struct SchedulerContext {
    unsigned gpr[32], cr, lr, ctr, xer;
    double fpr[32];
    unsigned fpscrPad, fpscr, srr0, srr1;
    unsigned short mode, state;
    unsigned gqr[8], pairedPad;
    double paired[32];
};

struct SystemAlarm;
typedef void (*AlarmHandler)(SystemAlarm*, SchedulerContext*);
struct SystemAlarm {
    AlarmHandler handler;
    unsigned tag;
    long long fire;
    SystemAlarm* previous;
    SystemAlarm* next;
    long long period;
    long long start;
};
int fn_80032A14();
int fn_80032A3C(int);
long long fn_8003552C();

struct AlarmQueue {
    SystemAlarm* head;
    SystemAlarm* tail;
};
extern AlarmQueue lbl_803204F0;
typedef void (*ExternalExceptionHandler)(unsigned char, SchedulerContext*);
ExternalExceptionHandler fn_800309F0(unsigned char, ExternalExceptionHandler);
ExternalExceptionHandler fn_80030A0C(unsigned char);
void fn_800311BC(unsigned char, SchedulerContext*);

void fn_8003217C(SchedulerContext*);
void fn_8003225C(SchedulerContext*);
void fn_80032094(SchedulerContext*);
int fn_80034854();
int fn_80034894();
void fn_80034D38();
int fn_8003151C();
int fn_80031524();
void fn_8003152C(int);
void fn_80031534(int);
void* fn_8003C258(void*, const void*, unsigned);
void fn_80031814(void*, unsigned);
unsigned fn_80035524();
void fn_80030BAC(SystemAlarm*);
void fn_80030E08(SystemAlarm*, long long, AlarmHandler);
void fn_80030E70(SystemAlarm*);
void fn_800316F8();
extern volatile unsigned discInterface[16] : 0xCC006000;
extern volatile unsigned short dspInterface[32] : 0xCC005000;
extern volatile unsigned dspDma[3] : 0xCC005020;
}

extern "C" {
// 0x800317D0 (20 bytes): fn_800317D0
void fn_800317D0() {
    fn_8001A278(fn_8001A270() | 0x4000);
}
}

extern "C" {
// 0x800317E4 (48 bytes): fn_800317E4
void fn_800317E4(void*, unsigned) {
}
}

extern "C" {
void fn_8003187C(void*, unsigned);

// 0x80031814 (52 bytes): fn_80031814
void fn_80031814(void* address, unsigned length) {
    if (length) {
        fn_8003187C(address, length);
        fn_8001A298();
    }
}
}

extern "C" {
// 0x80031848 (52 bytes): fn_80031848
void fn_80031848() {
}
}

extern "C" {
// 0x8003187C (48 bytes): fn_8003187C
void fn_8003187C(void*, unsigned) {
}
}

extern "C" {
// 0x800318AC (48 bytes): fn_800318AC
void fn_800318AC(void* address, unsigned length) {
    if (!length)
        return;
    // The retail cache-zero loop includes an extra line for an unaligned start.
    unsigned start = (unsigned)address;
    if (start & 31)
        length += 32;
    unsigned lines = (length + 31) / 32;
    unsigned* line = (unsigned*)(start & ~31u);
    while (lines--) {
        for (int i = 0; i < 8; ++i)
            line[i] = 0;
        line += 8;
    }
}
}

extern "C" {
// 0x800318DC (56 bytes): fn_800318DC
void fn_800318DC(void*, unsigned) {
}
}

extern "C" {
// 0x80031914 (16 bytes): fn_80031914
void fn_80031914() {
    fn_8001A278(fn_8001A270() | 0x800);
}
}

extern "C" {
// 0x80031924 (20 bytes): fn_80031924
void fn_80031924() {
    fn_8001A278(fn_8001A270() | 0x8000);
}
}

extern "C" {
// 0x80031938 (204 bytes): fn_80031938
void fn_80031938() {
}
}

extern "C" {
// 0x80031A04 (56 bytes): fn_80031A04
void fn_80031A04() {
    int enabled = fn_80032A14();
    fn_80031938();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80031A3C (40 bytes): fn_80031A3C
void fn_80031A3C() {
    fn_800317E4((void*)0xe0000000, 512 * 32);
    PPCMthid2(Clear__17CRealTimeProfilerFv() & ~0x10000000u);
}
}

extern "C" {
// 0x80031A64 (36 bytes): fn_80031A64
void fn_80031A64(void*, const void*, unsigned) {
}
}

extern "C" {
// 0x80031A88 (172 bytes): fn_80031A88
unsigned fn_80031A88(void* destination, const void* source, unsigned length) {
    unsigned blocks = (length + 31) / 32;
    unsigned transactions = (blocks + 127) / 128;
    unsigned char* output = (unsigned char*)destination;
    const unsigned char* input = (const unsigned char*)source;
    while (blocks) {
        if (blocks < 128) {
            fn_80031A64(output, input, blocks);
            break;
        }
        // Zero encodes a full 128-line DMA transaction.
        fn_80031A64(output, input, 0);
        blocks -= 128;
        output += 4096;
        input += 4096;
    }
    return transactions;
}
}

extern "C" {
// 0x80031B34 (24 bytes): fn_80031B34
void fn_80031B34(int threshold) {
    while ((int)((Clear__17CRealTimeProfilerFv() >> 24) & 15) > threshold)
        continue;
}
}

extern "C" {
extern char lbl_802A2770[];
void fn_800209C8(const char*, ...);
void fn_800325F4(const char*, ...);
void fn_80032280(SchedulerContext*);
void fn_8001A2A0();
typedef void (*SystemErrorHandler)(unsigned short, SchedulerContext*, ...);
extern SystemErrorHandler lbl_80302A10[20];

SystemErrorHandler fn_800327A0(unsigned, SystemErrorHandler);

// 0x80031B4C (152 bytes): fn_80031B4C
void fn_80031B4C() {
    fn_8001A288(fn_8001A280() & 0x7fffffffu);
    fn_8001A288(fn_8001A280() | 0x200000);
    while (fn_8001A280() & 1)
        continue;
    fn_8001A288(fn_8001A280() & ~0x200000u);
    while (fn_8001A280() & 1)
        fn_800209C8(lbl_802A2770);
}
}

extern "C" {
// 0x80031BE4 (352 bytes): fn_80031BE4
void fn_80031BE4(unsigned short, SchedulerContext* context, ...) {
    unsigned hid2 = Clear__17CRealTimeProfilerFv();
    fn_800325F4(lbl_802A2770 + 44);
    fn_800325F4(lbl_802A2770 + 68, hid2, context->srr1);
    if (!(hid2 & 0x00f00000) || !(context->srr1 & 0x00200000)) {
        fn_800325F4(lbl_802A2770 + 96);
        fn_80032280(context);
        fn_8001A2A0();
    }
    fn_800325F4(lbl_802A2770 + 144);
    fn_800325F4(lbl_802A2770 + 204);
    if (hid2 & 0x800000)
        fn_800325F4(lbl_802A2770 + 260);
    if (hid2 & 0x400000)
        fn_800325F4(lbl_802A2770 + 324);
    if (hid2 & 0x200000)
        fn_800325F4(lbl_802A2770 + 368);
    if (hid2 & 0x100000)
        fn_800325F4(lbl_802A2770 + 400);
    PPCMthid2(hid2);
}
}

extern "C" {
// 0x80031D44 (244 bytes): fn_80031D44
void fn_80031D44() {
    if (!(fn_8001A270() & 0x8000)) {
        fn_80031924();
        fn_800209C8(lbl_802A2770 + 428);
    }
    if (!(fn_8001A270() & 0x4000)) {
        fn_800317D0();
        fn_800209C8(lbl_802A2770 + 456);
    }
    if (!(fn_8001A280() & 0x80000000u)) {
        unsigned saved = fn_8001A260();
        fn_8001A268(0x30);
        fn_8001A288(fn_8001A280() & 0x7fffffffu);
        fn_80031B4C();
        fn_8001A268(saved);
        fn_8001A288((fn_8001A280() | 0x80000000u) & ~0x200000u);
        fn_800209C8(lbl_802A2770 + 484);
    }
    fn_800327A0(1, fn_80031BE4);
    fn_800209C8(lbl_802A2770 + 508);
}
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x80031E38 (292 bytes): fn_80031E38
void fn_80031E38(SchedulerContext*, SchedulerContext*) {
}
}

extern "C" {
// 0x80031F5C (296 bytes): fn_80031F5C
void fn_80031F5C(SchedulerContext*, SchedulerContext*, SchedulerContext*) {
}
}

extern "C" {
// 0x80032084 (8 bytes): fn_80032084
void fn_80032084(SchedulerContext* context) {
    fn_80031E38(context, context);
}
}

extern "C" {
// 0x8003208C (8 bytes): fn_8003208C
void fn_8003208C(SchedulerContext* context, SchedulerContext* current) {
    fn_80031F5C(context, current, context);
}
}

extern "C" {
struct SchedulerThread;
struct SchedulerQueue {
    SchedulerThread* head;
    SchedulerThread* tail;
};

struct SchedulerLowMemory {
    unsigned systemWords[53];
    SchedulerContext* currentContext;
    SchedulerContext* floatingPointOwner;
    SchedulerQueue active;
    SchedulerThread* currentThread;
};

inline SchedulerLowMemory* schedulerMemory() {
    return (SchedulerLowMemory*)0x80000000;
}

// 0x80032094 (92 bytes): fn_80032094
void fn_80032094(SchedulerContext* context) {
    SchedulerLowMemory* memory = schedulerMemory();
    memory->currentContext = context;
    memory->systemWords[48] = (unsigned)context & 0x3fffffffu;
    if (memory->floatingPointOwner == context)
        context->srr1 |= 0x2000;
    else
        context->srr1 &= ~0x2000u;
    unsigned msr = fn_8001A260() | 2;
    if (memory->floatingPointOwner != context)
        msr &= ~0x2000u;
    fn_8001A268(msr);
    // The retail non-owner path also synchronizes the instruction stream.
}
}

extern "C" {
// 0x800320F0 (12 bytes): fn_800320F0
SchedulerContext* fn_800320F0() {
    return schedulerMemory()->currentContext;
}
}

extern "C" {
// 0x800320FC (128 bytes): fn_800320FC
int fn_800320FC(SchedulerContext*) {
    // Stub for the register save and resumed return path.
    return 0;
}
}

extern "C" {
// 0x8003217C (216 bytes): fn_8003217C
void fn_8003217C(SchedulerContext* context) {
    // An interrupt inside OSDisableInterrupts restarts the exchange.
    unsigned start = (unsigned)fn_80032A14;
    if (context->srr0 >= start && context->srr0 <= start + 16)
        context->srr0 = start;
    context->state &= ~2;
    // Register restoration and the return-from-interrupt instruction are pending.
}
}

extern "C" {
// 0x80032254 (8 bytes): fn_80032254
unsigned fn_80032254() {
    // Pending: retail returns r1. CodeWarrior has no builtin for it, and the SDK uses asm.
    return 0;
}
}

extern "C" {
// 0x8003225C (36 bytes): fn_8003225C
void fn_8003225C(SchedulerContext* context) {
    context->mode = 0;
    context->state = 0;
    if (schedulerMemory()->floatingPointOwner == context)
        schedulerMemory()->floatingPointOwner = 0;
}
}

extern "C" {
extern char lbl_802A29A0[];
unsigned fn_800048A0(double);
struct StackFrame {
    StackFrame* previous;
    unsigned returnAddress;
};

inline void dumpStackFrames(StackFrame* frame, const char* format) {
    for (unsigned i = 0; frame && frame != (StackFrame*)-1 && i < 16; ++i) {
        fn_800325F4(format, frame, frame->previous, frame->returnAddress);
        frame = frame->previous;
    }
}

// 0x80032280 (680 bytes): fn_80032280
void fn_80032280(SchedulerContext* context) {
    const char* text = lbl_802A29A0;
    fn_800325F4(text, context);
    for (unsigned i = 0; i < 16; ++i) {
        unsigned low = context->gpr[i];
        unsigned high = context->gpr[i + 16];
        fn_800325F4(text + 68, i, low, (int)low, i + 16, high, (int)high);
    }
    fn_800325F4(text + 116, context->lr, context->cr);
    fn_800325F4(text + 164, context->srr0, context->srr1);
    fn_800325F4(text + 212);
    for (unsigned i = 0; i < 4; ++i)
        fn_800325F4(text + 232, i, context->gqr[i], i + 4, context->gqr[i + 4]);
    if (context->state & 1) {
        int enabled = fn_80032A14();
        SchedulerContext* saved = schedulerMemory()->currentContext;
        SchedulerContext temporary;
        fn_8003225C(&temporary);
        fn_80032094(&temporary);
        fn_800325F4(text + 268);
        for (unsigned i = 0; i < 32; i += 2)
            fn_800325F4(text + 288, i, fn_800048A0(context->fpr[i]),
                        i + 1, fn_800048A0(context->fpr[i + 1]));
        fn_800325F4(text + 316);
        for (unsigned i = 0; i < 32; i += 2)
            fn_800325F4(text + 336, i, fn_800048A0(context->paired[i]),
                        i + 1, fn_800048A0(context->paired[i + 1]));
        fn_8003225C(&temporary);
        fn_80032094(saved);
        fn_80032A3C(enabled);
    }
    fn_800325F4(text + 368);
    dumpStackFrames((StackFrame*)context->gpr[1], text + 408);
}
}

extern "C" {
// 0x80032528 (132 bytes): fn_80032528
void fn_80032528(unsigned char, SchedulerContext* context) {
    fn_8001A268(fn_8001A260() | 0x2000);
    SchedulerContext* owner = schedulerMemory()->floatingPointOwner;
    schedulerMemory()->floatingPointOwner = context;
    if (owner != context) {
        if (owner)
            fn_80031F5C(context, context, owner);
        fn_80031E38(context, context);
    }
    context->state &= ~2;
    // The exception epilogue restores the interrupted registers with FP enabled.
}
}

extern "C" {
extern char lbl_802A2B54[];

// 0x800325AC (72 bytes): fn_800325AC
void fn_800325AC() {
    fn_800309F0(7, fn_80032528);
    schedulerMemory()->floatingPointOwner = 0;
    fn_800209C8(lbl_802A2B54);
}
}

#pragma peephole on

extern "C" {
// 0x800325F4 (128 bytes): fn_800325F4
int fn_8003C078(const char*, void*);
void fn_800325F4(const char* format, ...) {
    PlatformVaList args;
    platform_va_start(args, format);
    fn_8003C078(format, args);
    platform_va_end(args);
}
}

extern "C" {
extern char lbl_802A2B78[];

// 0x80032674 (300 bytes): fn_80032674
void fn_80032674(const char* file, int line, const char* format, ...) {
    fn_80032A14();
    PlatformVaList args;
    platform_va_start(args, format);
    fn_8003C078(format, args);
    platform_va_end(args);
    fn_800325F4(lbl_802A2B78, file, line);
    fn_800325F4(lbl_802A2B78 + 24);
    dumpStackFrames((StackFrame*)fn_80032254(), lbl_802A2B78 + 64);
    fn_8001A2A0();
}
}

extern "C" {
// 0x800327A0 (28 bytes): fn_800327A0
SystemErrorHandler fn_800327A0(unsigned number, SystemErrorHandler handler) {
    unsigned short error = number;
    SystemErrorHandler previous = lbl_80302A10[error];
    lbl_80302A10[error] = handler;
    return previous;
}
}

extern "C" {
extern unsigned lbl_80320524;
extern short lbl_80320528;
extern unsigned lbl_80320530;
extern unsigned lbl_80320534;
extern char lbl_8031FF90[];
unsigned long long x_GetTimerTicks__Fv();



// 0x800327BC (512 bytes): fn_800327BC
void fn_800327BC(unsigned char error, SchedulerContext* context, unsigned dsisr, unsigned dar) {
    const char* text = lbl_802A2B78;
    if (!(context->srr1 & 2)) {
        fn_800325F4(text + 92, error);
    } else {
        if (lbl_80302A10[error]) {
            fn_80034854();
            lbl_80302A10[error](error, context, dsisr, dar);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
            return;
        }
        if (error == 8) {
            fn_8003217C(context);
            return;
        }
        fn_800325F4(text + 124, error);
    }
    fn_800325F4(lbl_8031FF90);
    fn_80032280(context);
    fn_800325F4(text + 148, dsisr, dar);
    fn_800325F4(text + 200, x_GetTimerTicks__Fv());
    switch (error) {
    case 2:
        fn_800325F4(text + 216, context->srr0, dar);
        break;
    case 3:
        fn_800325F4(text + 312, context->srr0);
        break;
    case 5:
        fn_800325F4(text + 388, context->srr0, dar);
        break;
    case 6:
        fn_800325F4(text + 488, context->srr0);
        break;
    case 15:
        fn_800325F4(lbl_8031FF90);
        fn_800325F4(text + 584, dspInterface[24], dspInterface[25]);
        fn_800325F4(text + 616, dspInterface[16], dspInterface[17]);
        fn_800325F4(text + 648, discInterface[5]);
        break;
    }
    unsigned long long ticks = ((unsigned long long)lbl_80320530 << 32) | lbl_80320534;
    fn_800325F4(text + 676, lbl_80320528, lbl_80320524, ticks);
    fn_8001A2A0();
}
}

extern "C" {
// 0x800329BC (88 bytes): fn_800329BC
extern unsigned short lbl_8031FF98;
extern volatile unsigned short fontVideoRegisters[59] : 0xCC002000;
unsigned fn_800329BC() {
    if (lbl_8031FF98 <= 1)
        return lbl_8031FF98;
    switch (*(int*)0x800000cc) {
    case 0:
        lbl_8031FF98 = fontVideoRegisters[55] & 2 ? 1 : 0;
        break;
    default:
        lbl_8031FF98 = 0;
        break;
    }
    return lbl_8031FF98;
}
}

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
extern volatile unsigned processorInterface[16] : 0xCC003000;
extern volatile unsigned short memoryInterface[64] : 0xCC004000;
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

#pragma peephole on

extern "C" {
// 0x80033280 (24 bytes): fn_80033280
struct ModuleList {
    void* first;
    void* last;
};
extern ModuleList moduleList : 0x800030C8;
extern void* moduleNames : 0x800030D0;

void fn_80033280() {
    moduleList.first = moduleList.last = 0;
    moduleNames = 0;
}
}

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
struct ResetCallback;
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

#pragma peephole on

extern "C" {
// 0x80033578 (132 bytes): fn_80033578
struct ResetCallback {
    int (*callback)(int);
    unsigned priority;
    ResetCallback* next;
    ResetCallback* previous;
};
struct ResetQueue {
    ResetCallback* head;
    ResetCallback* tail;
};
extern ResetQueue lbl_80320538;

void fn_80033578(ResetCallback* entry) {
    ResetCallback* next = lbl_80320538.head;
    while (next && next->priority <= entry->priority)
        next = next->next;

    if (!next) {
        ResetCallback* tail = lbl_80320538.tail;
        if (!tail)
            lbl_80320538.head = entry;
        else
            tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
        lbl_80320538.tail = entry;
    } else {
        entry->next = next;
        ResetCallback* previous = next->previous;
        next->previous = entry;
        entry->previous = previous;
        if (!previous)
            lbl_80320538.head = entry;
        else
            previous->next = entry;
    }
}
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x800335FC (112 bytes): thunk_FUN_80033600
void thunk_FUN_80033600(unsigned code) {
    fn_8001A278(fn_8001A270() | 8);
    unsigned start = fn_80035524();
    while (fn_80035524() - start < 4388)
        continue;
    processorInterface[9] = 3;
    processorInterface[9] = code;
    // Once reset is asserted, the processor must not return to the caller.
    for (;;)
        continue;
}
}

extern "C" {
// 0x8003366C (72 bytes): fn_8003366C
void fn_8003366C(unsigned code) {
    fn_80032A14();
    *(volatile unsigned short*)0xcc002002 = 0;
    fn_80031914();
    thunk_FUN_80033600(code << 3);
}
}

extern "C" {
struct SchedulerMutex {
    SchedulerQueue waiters;
    SchedulerThread* owner;
    int count;
    SchedulerMutex* next;
    SchedulerMutex* previous;
};
struct SchedulerThread {
    SchedulerContext context;
    unsigned short state, attributes;
    int suspendCount, priority, basePriority;
    void* result;
    SchedulerQueue* queue;
    SchedulerThread* next;
    SchedulerThread* previous;
    SchedulerQueue join;
    SchedulerMutex* waitingFor;
    SchedulerMutex* firstOwned;
    SchedulerMutex* lastOwned;
    SchedulerThread* nextActive;
    SchedulerThread* previousActive;
    unsigned* stackTop;
    unsigned* stackBottom;
    int error;
};


void fn_80034D68(SchedulerThread*);
void fn_800356E0(unsigned, int);
int fn_80037418(int);
unsigned char* fn_80033FB4();
int fn_80034374(int);
int fn_800343BC();

inline void cancelResetThreads() {
    SchedulerThread* thread = schedulerMemory()->active.head;
    while (thread) {
        SchedulerThread* next = thread->nextActive;
        if (thread->state == 1 || thread->state == 4)
            fn_80034D68(thread);
        thread = next;
    }
}

inline int callResetCallbacks(int final) {
    int failed = 0;
    for (ResetCallback* entry = lbl_80320538.head; entry; entry = entry->next)
        failed |= !entry->callback(final);
    failed |= !fn_800343BC();
    return !failed;
}

// 0x800336B4 (632 bytes): fn_800336B4
void fn_800336B4(int mode, unsigned code, int menu) {
    fn_80034854();
    fn_800316F8();
    int previous = 0;
    if (mode == 2)
        previous = fn_80037418(1);
    while (!callResetCallbacks(0))
        continue;
    if (mode == 1 && menu) {
        unsigned char* data = fn_80033FB4();
        data[19] |= 0x40;
        fn_80034374(1);
        while (!fn_800343BC())
            continue;
    }
    fn_80032A14();
    callResetCallbacks(1);
    fn_80031A3C();
    if (mode == 1) {
        fn_8003366C(code);
    } else if (mode == 0) {
        cancelResetThreads();
        fn_80034894();
        fn_800356E0(code, menu);
    }
    cancelResetThreads();
    fn_8003C3E8((void*)0x80000040, 0, 140);
    fn_8003C3E8((void*)0x800000d4, 0, 20);
    fn_8003C3E8((void*)0x800000f4, 0, 4);
    fn_8003C3E8((void*)0x80003000, 0, 192);
    fn_8003C3E8((void*)0x800030c8, 0, 12);
    fn_8003C3E8((void*)0x800030e2, 0, 1);
    fn_80037418(previous);
}
}

extern "C" {
// 0x8003392C (48 bytes): fn_8003392C

unsigned fn_8003392C() {
    if (*(unsigned char*)0x800030e2)
        return 0x80000000u;
    return (processorInterface[9] & 0xfffffff8u) >> 3;
}
}

#pragma peephole on

extern "C" {
typedef void (*ResetSwitchCallback)();
extern ResetSwitchCallback lbl_80320540;
extern int lbl_80320544;
extern int lbl_80320548;
extern unsigned lbl_803204E8;
extern unsigned lbl_803204EC;
extern unsigned lbl_80320550;
extern unsigned lbl_80320554;
extern unsigned lbl_80320558;
extern unsigned lbl_8032055C;

long long fn_8003552C();

inline long long resetTime(unsigned high, unsigned low) {
    return ((unsigned long long)high << 32) | low;
}

inline unsigned timerFrequency() {
    return *(unsigned*)0x800000f8 / 4;
}

inline unsigned resetDebounceTicks() {
    return (timerFrequency() / 125000 * 100) / 8;
}

// 0x8003395C (244 bytes): fn_8003395C
void fn_8003395C(short, SchedulerContext*) {
    long long start = fn_8003552C();
    lbl_8032055C = (unsigned)start;
    lbl_80320558 = start >> 32;
    unsigned delay = resetDebounceTicks();
    while (fn_8003552C() - resetTime(lbl_80320558, lbl_8032055C) < delay) {
        if (processorInterface[0] & 0x10000)
            break;
    }
    if (!(processorInterface[0] & 0x10000)) {
        lbl_80320544 = 1;
        lbl_80320548 = 1;
        fn_80032DDC(0x200);
        ResetSwitchCallback callback = lbl_80320540;
        if (callback) {
            lbl_80320540 = 0;
            callback();
        }
    }
    processorInterface[0] = 2;
}
}

extern "C" {
// 0x80033A50 (664 bytes): fn_80033A50
int fn_80033A50() {
    int enabled = fn_80032A14();
    long long now = fn_8003552C();
    int state;
    if (!(processorInterface[0] & 0x10000)) {
        if (!lbl_80320544) {
            lbl_80320544 = 1;
            state = resetTime(lbl_80320550, lbl_80320554) != 0;
            lbl_8032055C = (unsigned)now;
            lbl_80320558 = now >> 32;
        } else {
            state = resetTime(lbl_80320550, lbl_80320554) != 0 ||
                    now - resetTime(lbl_80320558, lbl_8032055C) > resetDebounceTicks();
        }
    } else if (lbl_80320544) {
        lbl_80320544 = 0;
        state = lbl_80320548;
        lbl_80320554 = state ? (unsigned)now : 0;
        lbl_80320550 = state ? now >> 32 : 0;
    } else {
        long long released = resetTime(lbl_80320550, lbl_80320554);
        if (released && now - released < timerFrequency() / 1000 * 40) {
            state = 1;
        } else {
            state = 0;
            lbl_80320554 = 0;
            lbl_80320550 = 0;
        }
    }
    lbl_80320548 = state;

    // After the configured delay, alternate two seconds on and two off.
    unsigned minutes = *(unsigned char*)0x800030e3 & 63;
    if (minutes) {
        long long deadline = resetTime(lbl_803204E8, lbl_803204EC) +
                             (long long)(minutes * 60) * timerFrequency();
        if (deadline < now)
            state = !(((now - deadline) / timerFrequency() / 2) & 1);
    }
    fn_80032A3C(enabled);
    return state;
}
}

extern "C" {
// 0x80033CE8 (32 bytes): fn_80033CE8
int fn_80033CE8() {
    return fn_80033A50();
}
}

extern "C" {
struct SramControl {
    union {
        unsigned char bytes[64];
        unsigned short words[32];
    };
    unsigned dirtyOffset;
    int interrupts;
    int locked;
    int synced;
};
extern SramControl lbl_80302A60;

typedef void (*SramCallback)(int, SchedulerContext*);
int fn_80026890(unsigned, int, SramCallback);
int fn_80026198(unsigned, int, int);
void fn_80026984(unsigned);
int fn_80025644(unsigned, void*, int, int, SramCallback);
int fn_80025A2C(unsigned);
int fn_800258A0(unsigned, void*, int, int);
int fn_80025940(unsigned, void*, int, int, SramCallback);
int fn_800262C4(unsigned);
int fn_80033D68(void*, unsigned, unsigned);

// 0x80033D08 (96 bytes): fn_80033D08
void fn_80033D08(int, SchedulerContext*) {
    SramControl* control = &lbl_80302A60;
    unsigned offset = control->dirtyOffset;
    control->synced = fn_80033D68(control->bytes + offset, offset, 64 - offset);
    if (control->synced)
        control->dirtyOffset = 64;
}
}

extern "C" {
// 0x80033D68 (280 bytes): fn_80033D68
inline int writeSram(void* data, unsigned offset, unsigned length) {
    if (!fn_80026890(0, 1, fn_80033D08))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    unsigned command = 0xa0000000u | (0x100 + (offset << 6));
    int failed = !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800258A0(0, data, length, 1);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

int fn_80033D68(void* data, unsigned offset, unsigned length) {
    return writeSram(data, offset, length);
}
}

extern "C" {
// 0x80033E80 (308 bytes): fn_80033E80
inline int readSram(void* data) {
    fn_800317E4(data, 64);
    if (!fn_80026890(0, 1, 0))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    unsigned command = 0x20000100;
    int failed = !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_80025940(0, data, 64, 0, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

void fn_80033E80() {
    SramControl* control = &lbl_80302A60;
    control->interrupts = 0;
    control->locked = 0;
    control->synced = readSram(control->bytes);
    control->dirtyOffset = 64;
}
}

extern "C" {
// 0x80033FB4 (92 bytes): fn_80033FB4
inline unsigned short* lockSram(unsigned offset) {
    SramControl* control = &lbl_80302A60;
    int enabled = fn_80032A14();
    if (control->locked) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->interrupts = enabled;
    control->locked = 1;
    return control->words + offset / 2;
}

unsigned char* fn_80033FB4() {
    return (unsigned char*)lockSram(0);
}
}

extern "C" {
// 0x80034010 (92 bytes): fn_80034010
unsigned short* fn_80034010() {
    return lockSram(20);
}
}

extern "C" {
// 0x8003406C (776 bytes): fn_8003406C
int fn_8003406C(int commit, unsigned offset) {
    SramControl* control = &lbl_80302A60;
    if (commit) {
        unsigned short* words = control->words;
        if (!offset) {
            unsigned char& flags = control->bytes[19];
            if ((flags & 3) > 2)
                flags &= ~3;
            // The two checksums cover only the four configuration words.
            words[0] = words[1] = 0;
            for (unsigned short* p = words + 6; p < words + 10; ++p) {
                words[0] += *p;
                words[1] += ~*p;
            }
        }
        // A pending base write also covers any newer extended settings.
        if (offset < control->dirtyOffset)
            control->dirtyOffset = offset;
        unsigned start = control->dirtyOffset;
        control->synced = writeSram(control->bytes + start, start, 64 - start);
        if (control->synced)
            control->dirtyOffset = 64;
    }
    control->locked = 0;
    fn_80032A3C(control->interrupts);
    return control->synced;
}
}

extern "C" {
// 0x80034374 (36 bytes): fn_80034374
int fn_80034374(int commit) {
    return fn_8003406C(commit, 0);
}
}

extern "C" {
// 0x80034398 (36 bytes): fn_80034398
int fn_80034398(int commit) {
    return fn_8003406C(commit, 20);
}
}

extern "C" {
// 0x800343BC (16 bytes): fn_800343BC
int fn_800343BC() {
    return lbl_80302A60.synced;
}
}

extern "C" {
// 0x800343CC (128 bytes): fn_800343CC
unsigned fn_800343CC() {
    unsigned char* data = (unsigned char*)lockSram(0);
    unsigned stereo = (data[19] & 4) != 0;
    fn_8003406C(0, 0);
    return stereo;
}
}

extern "C" {
// 0x8003444C (164 bytes): fn_8003444C
void fn_8003444C(unsigned mode) {
    unsigned stereo = (mode & 1) << 2;
    unsigned char* data = (unsigned char*)lockSram(0);
    if (stereo == (data[19] & 4)) {
        fn_8003406C(0, 0);
    } else {
        data[19] &= ~4;
        data[19] |= stereo;
        fn_8003406C(1, 0);
    }
}
}

extern "C" {
// 0x800344F0 (108 bytes): fn_800344F0
unsigned char fn_800344F0() {
    unsigned char* data = (unsigned char*)lockSram(0);
    unsigned char language = data[18];
    fn_8003406C(0, 0);
    return language;
}
}

extern "C" {
// 0x8003455C (132 bytes): fn_8003455C
unsigned short fn_8003455C(int channel) {
    unsigned short* extended = lockSram(20);
    unsigned short id = extended[14 + channel];
    fn_8003406C(0, 20);
    return id;
}
}

extern "C" {
// 0x800345E0 (172 bytes): fn_800345E0
void fn_800345E0(int channel, unsigned short id) {
    unsigned short* extended = lockSram(20);
    if (extended[14 + channel] != id) {
        extended[14 + channel] = id;
        fn_8003406C(1, 20);
    } else {
        fn_8003406C(0, 20);
    }
}
}

extern "C" {
// 0x8003468C (32 bytes): fn_8003468C
void fn_8003468C() {
}
}

extern "C" {
// 0x800346AC (100 bytes): fn_800346AC
void fn_800346AC() {
}
}

extern "C" {
struct SchedulerStorage {
    SchedulerQueue ready[32];
    SchedulerThread idle;
    SchedulerThread initial;
    SchedulerContext idleContext;
};
extern SchedulerStorage lbl_80302AB8;
extern volatile unsigned lbl_80320560;
extern int lbl_80320564;
extern int lbl_80320568;
void fn_80034838(SchedulerQueue*);

// 0x80034710 (296 bytes): fn_80034710
void fn_80034710() {
    SchedulerThread* thread = &lbl_80302AB8.initial;
    thread->state = 2;
    thread->attributes = 1;
    thread->priority = thread->basePriority = 16;
    thread->suspendCount = 0;
    thread->result = (void*)-1;
    thread->waitingFor = 0;
    fn_80034838(&thread->join);
    thread->firstOwned = thread->lastOwned = 0;
    SchedulerLowMemory* memory = schedulerMemory();
    memory->floatingPointOwner = &thread->context;
    fn_8003225C(&thread->context);
    fn_80032094(&thread->context);
    // Initial stack bounds in the GJXP51 executable.
    thread->stackTop = (unsigned*)0x80331580;
    thread->stackBottom = (unsigned*)0x80321580;
    *thread->stackBottom = 0xdeadbabe;
    lbl_80320560 = 0;
    memory->currentThread = thread;
    lbl_80320564 = 0;
    for (int i = 0; i < 32; ++i)
        fn_80034838(&lbl_80302AB8.ready[i]);
    fn_80034838(&memory->active);
    memory->active.head = memory->active.tail = thread;
    thread->previousActive = thread->nextActive = 0;
    fn_8003225C(&lbl_80302AB8.idleContext);
    lbl_80320568 = 0;
}
}

extern "C" {
// 0x80034838 (16 bytes): fn_80034838
void fn_80034838(SchedulerQueue* q) {
    q->head = q->tail = 0;
}
}

extern "C" {
// 0x80034848 (12 bytes): fn_80034848
SchedulerThread* fn_80034848() {
    return schedulerMemory()->currentThread;
}
}

extern "C" {
// 0x80034854 (64 bytes): fn_80034854
int fn_80034854() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568++;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80034894 (64 bytes): fn_80034894
int fn_80034894() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568--;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x800348D4 (104 bytes): fn_800348D4

inline void unlinkThread(SchedulerThread* thread, SchedulerQueue* queue) {
    SchedulerThread* next = thread->next;
    SchedulerThread* previous = thread->previous;
    if (!next)
        queue->tail = previous;
    else
        next->previous = previous;
    if (!previous)
        queue->head = next;
    else
        previous->next = next;
}

void fn_800348D4(SchedulerThread* thread) {
    SchedulerQueue* queue = thread->queue;
    unlinkThread(thread, queue);
    if (!queue->head)
        lbl_80320560 &= ~(1u << (31 - thread->priority));
    thread->queue = 0;
}
}

extern "C" {
// 0x8003493C (60 bytes): fn_8003493C
int fn_8003493C(SchedulerThread* thread) {
    int priority = thread->basePriority;
    for (SchedulerMutex* mutex = thread->firstOwned; mutex; mutex = mutex->next) {
        SchedulerThread* waiter = mutex->waiters.head;
        if (waiter && waiter->priority < priority)
            priority = waiter->priority;
    }
    return priority;
}
}

extern "C" {
// 0x80034978 (448 bytes): fn_80034978
inline void appendThread(SchedulerThread* thread) {
    SchedulerThread* tail = thread->queue->tail;
    if (!tail)
        thread->queue->head = thread;
    else
        tail->next = thread;
    thread->previous = tail;
    thread->next = 0;
    thread->queue->tail = thread;
}

inline void queueRunnable(SchedulerThread* thread) {
    thread->queue = &lbl_80302AB8.ready[thread->priority];
    appendThread(thread);
    lbl_80320560 |= 1u << (31 - thread->priority);
    lbl_80320564 = 1;
}

inline void queueByPriority(SchedulerThread* thread) {
    SchedulerThread* next = thread->queue->head;
    while (next && next->priority <= thread->priority)
        next = next->next;
    if (!next) {
        appendThread(thread);
    } else {
        thread->next = next;
        SchedulerThread* previous = next->previous;
        next->previous = thread;
        thread->previous = previous;
        if (!previous)
            thread->queue->head = thread;
        else
            previous->next = thread;
    }
}

SchedulerThread* fn_80034978(SchedulerThread* thread, int priority) {
    switch (thread->state) {
    case 1: // Ready
        fn_800348D4(thread);
        thread->priority = priority;
        queueRunnable(thread);
        break;
    case 4: // Waiting
        unlinkThread(thread, thread->queue);
        thread->priority = priority;
        queueByPriority(thread);
        if (thread->waitingFor)
            return thread->waitingFor->owner;
        break;
    case 2: // Running
        lbl_80320564 = 1;
        thread->priority = priority;
        break;
    }
    return 0;
}
}

extern "C" {
// 0x80034B38 (512 bytes): fn_80034B38
inline int firstReadyPriority(unsigned bits) {
    int priority = 0;
    while (bits && !(bits & 0x80000000u)) {
        ++priority;
        bits <<= 1;
    }
    return bits ? priority : 32;
}

inline SchedulerThread* popThread(SchedulerQueue* queue) {
    SchedulerThread* thread = queue->head;
    SchedulerThread* next = thread->next;
    if (next)
        next->previous = 0;
    else
        queue->tail = 0;
    queue->head = next;
    return thread;
}

SchedulerThread* fn_80034B38(int yield) {
    if (lbl_80320568 > 0)
        return 0;
    SchedulerContext* context = fn_800320F0();
    SchedulerLowMemory* memory = schedulerMemory();
    SchedulerThread* current = memory->currentThread;
    if (context != (SchedulerContext*)current)
        return 0;
    if (current) {
        if (current->state == 2) {
            if (!yield && current->priority <= firstReadyPriority(lbl_80320560))
                return 0;
            current->state = 1;
            queueRunnable(current);
        }
        if (!(current->context.state & 2) && fn_800320FC(&current->context))
            return 0;
    }

    memory->currentThread = 0;
    if (!lbl_80320560) {
        SchedulerContext* idle = &lbl_80302AB8.idleContext;
        fn_80032094(idle);
        do {
            fn_80032A28();
            // Interrupt handlers can enqueue a thread while the CPU is idle.
            while (!lbl_80320560)
                continue;
            fn_80032A14();
        } while (!lbl_80320560);
        fn_8003225C(idle);
    }
    lbl_80320564 = 0;
    int priority = firstReadyPriority(lbl_80320560);
    SchedulerQueue* queue = &lbl_80302AB8.ready[priority];
    SchedulerThread* next = popThread(queue);
    if (!queue->head)
        lbl_80320560 &= ~(1u << (31 - priority));
    next->queue = 0;
    next->state = 2;
    memory->currentThread = next;
    fn_80032094(&next->context);
    fn_8003217C(&next->context);
    return next;
}
}

extern "C" {
// 0x80034D38 (48 bytes): fn_80034D38
void fn_80034D38() {
    if (lbl_80320564)
        fn_80034B38(0);
}
}

extern "C" {
// 0x80034D68 (444 bytes): fn_80034D68
void fn_80035624(SchedulerThread*);
void fn_80035408(SchedulerQueue*);

inline void updateOwners(SchedulerThread* waiter) {
    if (!waiter->waitingFor)
        return;
    SchedulerThread* owner = waiter->waitingFor->owner;
    while (owner && owner->suspendCount <= 0) {
        int priority = fn_8003493C(owner);
        if (priority == owner->priority)
            break;
        owner = fn_80034978(owner, priority);
    }
}

void fn_80034D68(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    switch (thread->state) {
    case 1:
        if (thread->suspendCount <= 0)
            fn_800348D4(thread);
        break;
    case 2:
        lbl_80320564 = 1;
        break;
    case 4:
        unlinkThread(thread, thread->queue);
        thread->queue = 0;
        if (thread->suspendCount <= 0)
            updateOwners(thread);
        break;
    default:
        fn_80032A3C(enabled);
        return;
    }
    fn_8003225C(&thread->context);
    if (thread->attributes & 1) {
        SchedulerThread* next = thread->nextActive;
        SchedulerThread* previous = thread->previousActive;
        if (next)
            next->previousActive = previous;
        else
            schedulerMemory()->active.tail = previous;
        if (previous)
            previous->nextActive = next;
        else
            schedulerMemory()->active.head = next;
        thread->state = 0;
    } else {
        thread->state = 8;
    }
    fn_80035624(thread);
    fn_80035408(&thread->join);
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80034F24 (648 bytes): fn_80034F24
int fn_80034F24(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount--;
    if (thread->suspendCount < 0) {
        thread->suspendCount = 0;
    } else if (!thread->suspendCount) {
        switch (thread->state) {
        case 1:
            thread->priority = fn_8003493C(thread);
            queueRunnable(thread);
            break;
        case 4:
            unlinkThread(thread, thread->queue);
            thread->priority = fn_8003493C(thread);
            queueByPriority(thread);
            updateOwners(thread);
            break;
        }
        if (lbl_80320564)
            fn_80034B38(0);
    }
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x800351AC (368 bytes): fn_800351AC
int fn_800351AC(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount++;
    if (!previous) {
        switch (thread->state) {
        case 2:
            lbl_80320564 = 1;
            thread->state = 1;
            break;
        case 1:
            fn_800348D4(thread);
            break;
        case 4:
            unlinkThread(thread, thread->queue);
            thread->priority = 32;
            appendThread(thread);
            updateOwners(thread);
            break;
        }
        if (lbl_80320564)
            fn_80034B38(0);
    }
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x8003531C (236 bytes): fn_8003531C
void fn_8003531C(SchedulerQueue* queue) {
    int enabled = fn_80032A14();
    SchedulerThread* thread = schedulerMemory()->currentThread;
    thread->state = 4;
    thread->queue = queue;
    queueByPriority(thread);
    lbl_80320564 = 1;
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80035408 (260 bytes): fn_80035408
void fn_80035408(SchedulerQueue* queue) {
    int enabled = fn_80032A14();
    while (queue->head) {
        SchedulerThread* thread = popThread(queue);
        thread->state = 1;
        if (thread->suspendCount <= 0)
            queueRunnable(thread);
    }
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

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

extern "C" {
void _Exit();
void fn_8001A2A0();
extern void (*lbl_8028B1D8[])();

// 0x80035590 (32 bytes): fn_80035590
void fn_80035590() {
    _Exit();
}
}

extern "C" {
// 0x800355B0 (84 bytes): Exit
void Exit() {
    for (void (**entry)() = lbl_8028B1D8; *entry; ++entry)
        (*entry)();
    _Exit();
}
}

extern "C" {
// 0x80035604 (32 bytes): _Exit
void _Exit() {
    fn_8001A2A0();
}
}

extern "C" {
// 0x80035624 (112 bytes): fn_80035624
void fn_80035624(SchedulerThread* thread) {
    while (thread->firstOwned) {
        SchedulerMutex* mutex = thread->firstOwned;
        SchedulerMutex* next = mutex->next;
        if (next)
            next->previous = 0;
        else
            thread->lastOwned = 0;
        thread->firstOwned = next;
        mutex->count = 0;
        mutex->owner = 0;
        fn_80035408(&mutex->waiters);
    }
}
}

extern "C" {
// 0x80035694 (44 bytes): fn_80035694
void fn_80035694(void (*entry)()) {
    fn_80032A14();
    fn_80031914();
    // The target synchronizes the instruction stream before the transfer.
    entry();
}
}

extern "C" {
// 0x800356C0 (20 bytes): fn_800356C0
void fn_800356C0() {
}
}

extern "C" {
// 0x800356D4 (12 bytes): fn_800356D4
void fn_800356D4() { lbl_80320578 = 1; }
}

extern "C" {
struct RebootHeader {
    char date[16];
    unsigned entry;
    unsigned loaderSize;
    unsigned rebootSize;
    unsigned reserved;
};
struct RebootCommand {
    RebootCommand* next;
    RebootCommand* previous;
    unsigned command;
    int state;
    unsigned offset, length;
    void* destination;
    unsigned currentTransfer, transferred;
    void* discId;
    void (*callback)(int, RebootCommand*);
    void* userData;
};
extern RebootHeader lbl_803034A0;
extern unsigned lbl_80320570;
extern unsigned lbl_80320574;
void fn_80021CF4();
int fn_80023BD4(int);
void fn_80024010(void (*)());
int fn_80023F2C();
int fn_80023870(RebootCommand*, void*, unsigned, unsigned, void (*)(int, RebootCommand*));

inline void waitForRebootRead(volatile RebootCommand* request) {
    for (;;) {
        int state = request->state;
        if (!state)
            return;
        if (state == -1 || (state >= 2 && state < 12))
            fn_8003366C(*(volatile unsigned*)0x817ffffc);
    }
}

// 0x800356E0 (448 bytes): fn_800356E0
void fn_800356E0(unsigned, int) {
    SchedulerContext context;
    RebootCommand headerRead, codeRead;
    fn_80032A14();
    *(unsigned*)0x817ffffc = 0;
    *(unsigned*)0x817ffff8 = 0;
    *(unsigned char*)0x800030e2 = 1;
    *(unsigned*)0x812fdff0 = lbl_80320570;
    *(unsigned*)0x812fdfec = lbl_80320574;
    fn_8003225C(&context);
    fn_80032094(&context);
    fn_80021CF4();
    fn_80023BD4(1);
    fn_80024010(fn_800356D4);
    if (!fn_80023F2C())
        fn_8003366C(*(unsigned*)0x817ffffc);
    fn_80032DDC(0xffffffe0u);
    fn_80032E64(0x400);
    fn_80032A28();
    while (!lbl_80320578)
        continue;
    fn_80023870(&headerRead, &lbl_803034A0, 32, 0x2440, 0);
    waitForRebootRead(&headerRead);

    unsigned length = (lbl_803034A0.rebootSize + 31) & ~31u;
    unsigned offset = 0x2440 + 32 + lbl_803034A0.loaderSize;
    while (!lbl_80320578)
        continue;
    void* destination = (void*)0x81300000;
    fn_80023870(&codeRead, destination, length, offset, 0);
    waitForRebootRead(&codeRead);
    fn_800318DC(destination, length);
    fn_80035694((void (*)())destination);
}
}

extern "C" {
struct ControllerStatus {
    unsigned short buttons;
    signed char x, y, subX, subY;
    unsigned char left, right, analogA, analogB;
    signed char error;
};
typedef void (*ControllerDecoder)(int, ControllerStatus*, const unsigned*);
extern unsigned lbl_803205A8;
extern unsigned lbl_8031FFB0;
extern unsigned lbl_8031FFB4;
extern ControllerDecoder lbl_8031FFB8;
struct ControllerOrigins {
    ControllerStatus status[4];
    unsigned probe[4];
};
extern ControllerOrigins lbl_803034D0;

void fn_80036A7C(int, ControllerStatus*, const unsigned*);
void fn_80036BF0(int, ControllerStatus*, const unsigned*);
void fn_80036D64(int, ControllerStatus*, const unsigned*);

typedef void (*SerialCallback)(int, unsigned, SchedulerContext*);
typedef void (*TypeCallback)(int, unsigned);

extern int lbl_8031FFA8;
extern unsigned lbl_8031FFAC;
extern unsigned char lbl_8031FFBC[];
extern unsigned char lbl_8031FFC0[];
extern unsigned lbl_803034C0[4];
extern ResetCallback lbl_802A42A8;
extern unsigned lbl_80320580;
extern unsigned lbl_80320584;
extern unsigned lbl_80320588;
extern unsigned lbl_8032058C;
extern unsigned lbl_80320590;
extern unsigned lbl_80320594;
extern unsigned lbl_80320598;
extern unsigned lbl_803205B8;

void fn_80035CA0(int, unsigned);
void fn_80036A1C(unsigned);
int fn_800374B4(int);
unsigned fn_80038038(int);
void fn_800380B4(int, unsigned);
void fn_800380C8();
unsigned fn_80038144(unsigned);
unsigned fn_800381E0(unsigned);
int fn_80038320(int, unsigned*);
int fn_80038470(int, void*, unsigned, void*, unsigned, SerialCallback, long long);
unsigned fn_80038874(int);
unsigned fn_80038A38(int, TypeCallback);
void fn_80038C58();

inline unsigned controllerBit(int channel) {
    return 0x80000000u >> channel;
}

// 0x800358A0 (420 bytes): fn_800358A0
void fn_800358A0(int channel) {
    ControllerStatus& origin = lbl_803034D0.status[channel];
    switch (lbl_8031FFB0 & 0x700) {
    case 0:
    case 0x500:
    case 0x600:
    case 0x700:
        origin.left &= 0xf0;
        origin.right &= 0xf0;
        origin.analogA &= 0xf0;
        origin.analogB &= 0xf0;
        break;
    case 0x100:
        origin.subX &= 0xf0;
        origin.subY &= 0xf0;
        origin.analogA &= 0xf0;
        origin.analogB &= 0xf0;
        break;
    case 0x200:
        origin.subX &= 0xf0;
        origin.subY &= 0xf0;
        origin.left &= 0xf0;
        origin.right &= 0xf0;
        break;
    }
    origin.x -= 128;
    origin.y -= 128;
    origin.subX -= 128;
    origin.subY -= 128;
    if ((lbl_8031FFAC & controllerBit(channel)) && origin.x > 64 &&
        (fn_80038874(channel) & 0xffff0000u) == 0x09000000)
        origin.x = 0;
}
}

extern "C" {
inline void enableController(int channel) {
    unsigned response[2];
    lbl_80320584 |= controllerBit(channel);
    fn_80038320(channel, response);
    fn_800380B4(channel, 0x400000 | lbl_8031FFB0);
    fn_80038144(lbl_80320584);
}

inline void disableController(int channel) {
    unsigned bit = controllerBit(channel);
    int enabled = fn_80032A14();
    fn_800381E0(bit);
    lbl_80320584 &= ~bit;
    lbl_80320590 &= ~bit;
    lbl_80320594 &= ~bit;
    lbl_80320598 &= ~bit;
    fn_800345E0(channel, 0);
    fn_80032A3C(enabled);
}

inline void nextController() {
    int channel = firstReadyPriority(lbl_80320588);
    lbl_8031FFA8 = channel;
    if (channel != 32) {
        lbl_80320588 &= ~controllerBit(channel);
        fn_8003C3E8(&lbl_803034D0.status[channel], 0, sizeof(ControllerStatus));
        fn_80038A38(channel, fn_80035CA0);
    }
}

// 0x80035A44 (196 bytes): fn_80035A44
void fn_80035A44(int, unsigned error, SchedulerContext*) {
    if (!(error & 15)) {
        fn_800358A0(lbl_8031FFA8);
        enableController(lbl_8031FFA8);
    }
    nextController();
}
}

extern "C" {
// 0x80035B08 (192 bytes): fn_80035B08
void fn_80035B08(int channel, unsigned error, SchedulerContext*) {
    if (lbl_80320584 & controllerBit(channel)) {
        if (!(error & 15))
            fn_800358A0(channel);
        if (error & 8)
            disableController(channel);
    }
}
}

extern "C" {
// 0x80035BC8 (216 bytes): fn_80035BC8
void fn_80035BC8(int, unsigned error, SchedulerContext*) {
    if (!(error & 15)) {
        enableController(lbl_8031FFA8);
        lbl_80320590 |= controllerBit(lbl_8031FFA8);
    }
    nextController();
}
}

extern "C" {
// 0x80035CA0 (812 bytes): fn_80035CA0
void fn_80035CA0(int, unsigned type) {
    int channel = lbl_8031FFA8;
    unsigned bit = controllerBit(channel);
    unsigned calibrate = lbl_8032058C & bit;
    lbl_8032058C &= ~bit;
    if (type & 15) {
        nextController();
        return;
    }
    type &= ~255u;
    lbl_803034C0[channel] = type;
    if ((type & 0x18000000) != 0x08000000 || !(type & 0x01000000)) {
        nextController();
        return;
    }
    if (lbl_8031FFB4 < 2) {
        enableController(channel);
        nextController();
        return;
    }

    ControllerStatus* origin = &lbl_803034D0.status[channel];
    int started = 1;
    if (!(type & 0x80000000u) || (type & 0x04000000)) {
        if (calibrate)
            started = fn_80038470(channel, lbl_8031FFC0, 3, origin, 10, fn_80035A44, 0);
        else
            started = fn_80038470(channel, lbl_8031FFBC, 1, origin, 10, fn_80035A44, 0);
    } else if ((type & 0x001c0000) == 0x00100000) {
        if (type & 0x40000000)
            started = fn_80038470(channel, lbl_8031FFBC, 1, origin, 10, fn_80035A44, 0);
        else
            started = fn_80038470(channel, &lbl_803034D0.probe[channel], 3, origin, 8, fn_80035BC8, 0);
    }
    if (!started) {
        lbl_80320598 |= bit;
        nextController();
    }
}
}

extern "C" {
// 0x80035FCC (308 bytes): fn_80035FCC
void fn_80035FCC(int channel, unsigned type) {
    unsigned bit = controllerBit(channel);
    if (!(lbl_80320584 & bit))
        return;
    lbl_80320590 &= ~bit;
    lbl_80320594 &= ~bit;
    if ((type & 0xc41c000fu) == 0xc0100000u)
        fn_80038470(channel, lbl_8031FFBC, 1, &lbl_803034D0.status[channel], 10, fn_80035B08, 0);
    else
        disableController(channel);
}
}

extern "C" {
inline int resetControllers(unsigned mask, int explicitRequest) {
    int enabled = fn_80032A14();
    mask |= lbl_80320598;
    mask &= ~(lbl_80320590 | lbl_80320594);
    lbl_80320598 = 0;
    lbl_80320588 |= mask;
    unsigned active = lbl_80320584 & lbl_80320588;
    lbl_80320584 &= ~mask;
    if (explicitRequest ? !(*(unsigned char*)0x800030e3 & 0x40) : lbl_8031FFB4 == 4)
        lbl_8032058C |= mask;
    fn_800381E0(active);
    if (lbl_8031FFA8 == 32)
        nextController();
    fn_80032A3C(enabled);
    return 1;
}

// 0x80036100 (256 bytes): fn_80036100
int fn_80036100(unsigned mask) {
    return resetControllers(mask, 0);
}
}

extern "C" {
// 0x80036200 (260 bytes): fn_80036200
int fn_80036200(unsigned mask) {
    return resetControllers(mask, 1);
}
}

extern "C" {
// 0x80036304 (528 bytes): fn_80036304
int fn_80036304() {
    if (lbl_80320580)
        return 1;
    if (lbl_803205A8)
        fn_80036A1C(lbl_803205A8);
    lbl_80320580 = 1;
    unsigned short* id = (unsigned short*)0x800030e0;
    if (lbl_803205B8) {
        unsigned long long ticks = x_GetTimerTicks__Fv();
        unsigned sum = (ticks & 0xffff) + ((ticks >> 16) & 0xffff) +
                       ((ticks >> 32) & 0xffff) + (ticks >> 48);
        lbl_8032058C = 0xf0000000u;
        *id = sum & 0x3fff;
    }
    for (int channel = 0; channel < 4; ++channel)
        lbl_803034D0.probe[channel] = 0x4d000000 | (channel << 22) | ((*id & 0x3fff) << 8);
    fn_80038C58();
    fn_80033578(&lbl_802A42A8);
    return fn_80036100(0xf0000000u);
}
}

extern "C" {
// 0x80036514 (940 bytes): fn_80036514
inline void clearController(ControllerStatus* status, int error) {
    status->error = error;
    fn_8003C3E8(status, 0, 10);
}

unsigned fn_80036514(ControllerStatus* status) {
    unsigned motors = 0;
    int enabled = fn_80032A14();
    for (int channel = 0; channel < 4; ++channel, ++status) {
        unsigned bit = controllerBit(channel);
        unsigned response[2];
        if (lbl_80320598 & bit) {
            fn_80036100(0);
            clearController(status, -2);
        } else if ((lbl_80320588 & bit) || channel == lbl_8031FFA8) {
            clearController(status, -2);
        } else if (!(lbl_80320584 & bit)) {
            clearController(status, -1);
        } else if (fn_800374B4(channel)) {
            clearController(status, -3);
        } else if (fn_80038038(channel) & 8) {
            fn_80038320(channel, response);
            if (lbl_80320590 & bit) {
                clearController(status, 0);
                if (!(lbl_80320594 & bit)) {
                    lbl_80320594 |= bit;
                    fn_80038A38(channel, fn_80035FCC);
                }
            } else {
                disableController(channel);
                clearController(status, -1);
            }
        } else {
            if (!(fn_80038874(channel) & 0x20000000))
                motors |= bit;
            if (!fn_80038320(channel, response) || (response[0] & 0x80000000u)) {
                clearController(status, -3);
                continue;
            }
            lbl_8031FFB8(channel, status, response);
            if (status->buttons & 0x2000) {
                clearController(status, -3);
                fn_80038470(channel, lbl_8031FFBC, 1, &lbl_803034D0.status[channel], 10, fn_80035B08, 0);
            } else {
                status->error = 0;
                status->buttons &= ~0x80;
            }
        }
    }
    fn_80032A3C(enabled);
    return motors;
}
}

extern "C" {
inline int setMotorCommand(int channel, unsigned command) {
    if (!(lbl_80320584 & controllerBit(channel)) || (fn_80038874(channel) & 0x20000000))
        return 0;
    if (lbl_8031FFB4 < 2 && command == 2)
        command = 0;
    fn_800380B4(channel, 0x400000 | lbl_8031FFB0 | (command & 3));
    return 1;
}

// 0x800368C0 (184 bytes): fn_800368C0
void fn_800368C0(const unsigned* commands) {
    int enabled = fn_80032A14();
    int changed = 0;
    for (int channel = 0; channel < 4; ++channel)
        changed |= setMotorCommand(channel, commands[channel]);
    if (changed)
        fn_800380C8();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80036978 (164 bytes): fn_80036978
void fn_80036978(int channel, unsigned command) {
    int enabled = fn_80032A14();
    if (setMotorCommand(channel, command))
        fn_800380C8();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80036A1C (96 bytes): fn_80036A1C
void fn_80036A1C(unsigned spec) {
    lbl_803205A8 = 0;
    switch (spec) {
    case 0:
        lbl_8031FFB8 = fn_80036A7C;
        break;
    case 1:
        lbl_8031FFB8 = fn_80036BF0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_8031FFB8 = fn_80036D64;
        break;
    }
    lbl_8031FFB4 = spec;
}
}

extern "C" {
// 0x80036A7C (372 bytes): fn_80036A7C
inline void centerControllerSticks(ControllerStatus* status) {
    status->x -= 128;
    status->y -= 128;
    status->subX -= 128;
    status->subY -= 128;
}

inline void decodeLegacyAxes(ControllerStatus* status, const unsigned* packet) {
    status->x = packet[1] >> 16;
    status->y = packet[1] >> 24;
    status->subX = packet[1];
    status->subY = packet[1] >> 8;
    status->left = packet[0] >> 8;
    status->right = packet[0];
    status->analogA = 0;
    status->analogB = 0;
    if (status->left >= 170)
        status->buttons |= 0x40;
    if (status->right >= 170)
        status->buttons |= 0x20;
    centerControllerSticks(status);
}

void fn_80036A7C(int, ControllerStatus* status, const unsigned* packet) {
    status->buttons = 0;
    status->buttons |= (packet[0] >> 16) & 0x0008 ? 0x0100 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0020 ? 0x0200 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0100 ? 0x0400 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0001 ? 0x0800 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0010 ? 0x1000 : 0;
    decodeLegacyAxes(status, packet);
}
}

extern "C" {
// 0x80036BF0 (372 bytes): fn_80036BF0
void fn_80036BF0(int, ControllerStatus* status, const unsigned* packet) {
    status->buttons = 0;
    status->buttons |= (packet[0] >> 16) & 0x0080 ? 0x0100 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0100 ? 0x0200 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0020 ? 0x0400 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0010 ? 0x0800 : 0;
    status->buttons |= (packet[0] >> 16) & 0x0200 ? 0x1000 : 0;
    decodeLegacyAxes(status, packet);
}
}

extern "C" {
// 0x80036D64 (1016 bytes): fn_80036D64
inline signed char calibratedAxis(signed char value, signed char origin) {
    if (origin > 0) {
        signed char minimum = origin - 128;
        if (value < minimum)
            value = minimum;
    } else if (origin < 0) {
        signed char maximum = origin + 127;
        if (value > maximum)
            value = maximum;
    }
    return value - origin;
}

inline unsigned char calibratedTrigger(unsigned char value, unsigned char origin) {
    if (value < origin)
        value = origin;
    return value - origin;
}

void fn_80036D64(int channel, ControllerStatus* status, const unsigned* packet) {
    status->buttons = (packet[0] >> 16) & 0x3fff;
    status->x = packet[0] >> 8;
    status->y = packet[0];

    // Each mode allocates the second word differently. Four-bit samples
    // occupy the upper nibble of the corresponding output byte.
    switch (lbl_8031FFB0 & 0x700) {
    case 0:
    case 0x500:
    case 0x600:
    case 0x700:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = (packet[1] >> 8) & 0xf0;
        status->right = (packet[1] >> 4) & 0xf0;
        status->analogA = packet[1] & 0xf0;
        status->analogB = packet[1] << 4;
        break;
    case 0x100:
        status->subX = (packet[1] >> 24) & 0xf0;
        status->subY = (packet[1] >> 20) & 0xf0;
        status->left = packet[1] >> 16;
        status->right = packet[1] >> 8;
        status->analogA = packet[1] & 0xf0;
        status->analogB = packet[1] << 4;
        break;
    case 0x200:
        status->subX = (packet[1] >> 24) & 0xf0;
        status->subY = (packet[1] >> 20) & 0xf0;
        status->left = (packet[1] >> 16) & 0xf0;
        status->right = (packet[1] >> 12) & 0xf0;
        status->analogA = packet[1] >> 8;
        status->analogB = packet[1];
        break;
    case 0x300:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = packet[1] >> 8;
        status->right = packet[1];
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = 0;
        status->right = 0;
        status->analogA = packet[1] >> 8;
        status->analogB = packet[1];
        break;
    }
    centerControllerSticks(status);
    const ControllerStatus& origin = lbl_803034D0.status[channel];
    status->x = calibratedAxis(status->x, origin.x);
    status->y = calibratedAxis(status->y, origin.y);
    status->subX = calibratedAxis(status->subX, origin.subX);
    status->subY = calibratedAxis(status->subY, origin.subY);
    status->left = calibratedTrigger(status->left, origin.left);
    status->right = calibratedTrigger(status->right, origin.right);
}
}

extern "C" {
// 0x8003715C (116 bytes): fn_8003715C
void fn_8003715C(unsigned mode) {
    int enabled = fn_80032A14();
    unsigned channels = lbl_80320584;
    lbl_8031FFB0 = mode << 8;
    lbl_80320584 &= ~channels;
    lbl_80320590 &= ~channels;
    lbl_80320594 &= ~channels;
    fn_800381E0(channels);
    fn_80032A3C(enabled);
}
}

extern "C" {
typedef void (*SamplingCallback)();
extern SamplingCallback lbl_803205A0;
extern int lbl_803205A4;
SamplingCallback fn_800373C4(SamplingCallback);
int fn_80037494();
int fn_80037BC8(SystemInterruptHandler);
int fn_80037C94(SystemInterruptHandler);

// 0x800371D0 (404 bytes): fn_800371D0
int fn_800371D0(int final) {
    if (lbl_803205A0)
        fn_800373C4(0);
    if (final) {
        lbl_803205A4 = 0;
        return 1;
    }
    int ready = !lbl_80320588 && lbl_8031FFA8 == 32 && !fn_80037494();
    if (!lbl_803205A4 && ready) {
        fn_80036200(0xf0000000u);
        lbl_803205A4 = 1;
        return 0;
    }
    return ready;
}
}

extern "C" {
// 0x80037364 (96 bytes): fn_80037364
void fn_80037364(short, SchedulerContext* interrupted) {
    SchedulerContext temporary;
    if (lbl_803205A0) {
        fn_8003225C(&temporary);
        fn_80032094(&temporary);
        lbl_803205A0();
        fn_8003225C(&temporary);
        fn_80032094(interrupted);
    }
}
}

extern "C" {
// 0x800373C4 (84 bytes): fn_800373C4
SamplingCallback fn_800373C4(SamplingCallback callback) {
    SamplingCallback previous = lbl_803205A0;
    lbl_803205A0 = callback;
    if (callback)
        fn_80037BC8(fn_80037364);
    else
        fn_80037C94(fn_80037364);
    return previous;
}
}

extern "C" {
// 0x80037418 (124 bytes): fn_80037418
int fn_80037418(int disable) {
    int enabled = fn_80032A14();
    unsigned char* flags = (unsigned char*)0x800030e3;
    int previous = (*flags & 0x40) != 0;
    *flags &= ~0x40;
    if (disable)
        *flags |= 0x40;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80037494 (32 bytes): fn_80037494
struct SerialTransfer {
    int channel;
    unsigned polling, inputLength;
    void* input;
    void (*callback)(int, unsigned, SchedulerContext*);
};
struct SerialPacket {
    int channel;
    void* output;
    unsigned outputLength;
    void* input;
    unsigned inputLength;
    void (*callback)(int, unsigned, SchedulerContext*);
    long long fireTime;
};
extern SerialTransfer lbl_802A42B8;
extern SerialPacket lbl_80303510[4];

int fn_80037494() {
    return lbl_802A42B8.channel != -1 ? 1 : 0;
}
}

extern "C" {
// 0x800374B4 (60 bytes): fn_800374B4
int fn_800374B4(int channel) {
    return lbl_80303510[channel].channel != -1 || lbl_802A42B8.channel == channel;
}
}

extern "C" {
struct SerialRegisters {
    struct Channel {
        unsigned command, responseHigh, responseLow;
    } channels[4];
    unsigned polling, control, status;
};
extern volatile SerialRegisters serialRegisterBlock : 0xCC006400;
#define serialRegisters (&serialRegisterBlock)

extern unsigned lbl_802A42CC[4];
extern SystemAlarm lbl_80303590[4];
extern long long lbl_80303630[4];
extern long long lbl_80303650[4];
extern TypeCallback lbl_80303670[4][4];
struct SerialResponseCache {
    SystemInterruptHandler pollingHandlers[4];
    int valid[4];
    unsigned data[4][2];
    unsigned scanline[4];
    unsigned pairing[4];
};
extern SerialResponseCache lbl_803036B0;

extern volatile unsigned serialBuffer[32] : 0xCC006480;

extern unsigned lbl_803205B0;
unsigned fn_8003A524();
unsigned fn_8003A5BC();
void fn_80038B74(unsigned);
int fn_8003824C(int);
void fn_800385DC(int, unsigned, SchedulerContext*);
int fn_80037E2C(int, void*, unsigned, void*, unsigned, SerialCallback);

// 0x800374F0 (764 bytes): fn_800374F0
unsigned fn_800374F0() {
    unsigned control = serialRegisters->control;
    unsigned status = serialRegisters->status;
    serialRegisters->control = (control | 0x80000000u) & ~1u;
    int channel = lbl_802A42B8.channel;
    if (channel == -1)
        return status;
    lbl_80303650[channel] = fn_8003552C();
    unsigned length = lbl_802A42B8.inputLength;
    unsigned char* destination = (unsigned char*)lbl_802A42B8.input;
    for (unsigned i = 0; i < length; i += 4) {
        unsigned word = serialBuffer[i / 4];
        for (unsigned j = 0; j < 4 && i + j < length; ++j)
            destination[i + j] = word >> (24 - 8 * j);
    }
    if (serialRegisters->control & 0x20000000) {
        status = (status >> (8 * (3 - channel))) & 15;
        if ((status & 8) && !(lbl_802A42CC[channel] & 0x80))
            lbl_802A42CC[channel] = 8;
        if (!status)
            status = 4;
    } else {
        lbl_80303630[channel] = fn_8003552C();
        status = 0;
    }
    lbl_802A42B8.channel = -1;
    return status;
}
}

extern "C" {
// 0x800377EC (836 bytes): fn_800377EC
void fn_800377EC(short interrupt, SchedulerContext* context) {
    unsigned control = serialRegisters->control;
    if ((control & 0xc0000000u) == 0xc0000000u) {
        int channel = lbl_802A42B8.channel;
        unsigned error = fn_800374F0();
        SerialCallback callback = lbl_802A42B8.callback;
        lbl_802A42B8.callback = 0;
        for (int i = 1; i <= 4; ++i) {
            int index = (channel + i) % 4;
            SerialPacket* packet = &lbl_80303510[index];
            if (packet->channel == -1 || fn_8003552C() < packet->fireTime)
                continue;
            if (fn_80037E2C(packet->channel, packet->output, packet->outputLength,
                            packet->input, packet->inputLength, packet->callback)) {
                fn_80030E70(&lbl_80303590[index]);
                packet->channel = -1;
            }
            break;
        }
        if (callback)
            callback(channel, error, context);
        serialRegisters->status &= 0x0f000000u >> (8 * channel);
        if (lbl_802A42CC[channel] == 0x80 && !fn_800374B4(channel))
            fn_80038470(channel, &lbl_803205B0, 1, &lbl_802A42CC[channel], 3,
                        fn_800385DC, timerFrequency() / 125000 * 65 / 8);
    }
    if ((control & 0x18000000) == 0x18000000) {
        unsigned line = fn_8003A524() + 1;
        unsigned interval = (lbl_802A42B8.polling >> 16) & 0x3ff;
        for (int i = 0; i < 4; ++i) {
            if (fn_8003824C(i))
                lbl_803036B0.scanline[i] = line;
        }
        // Wait for all enabled channels to report in the same polling window.
        for (int i = 0; i < 4; ++i) {
            unsigned last = lbl_803036B0.scanline[i];
            if ((lbl_802A42B8.polling & (0x80 >> i)) && (!last || last + interval / 2 < line))
                return;
        }
        for (int i = 0; i < 4; ++i)
            lbl_803036B0.scanline[i] = 0;
        for (int i = 0; i < 4; ++i) {
            SystemInterruptHandler handler = lbl_803036B0.pollingHandlers[i];
            if (handler)
                handler(interrupt, context);
        }
    }
}
}

extern "C" {
// 0x80037B30 (152 bytes): fn_80037B30
int fn_80037B30(int enable) {
    int enabled = fn_80032A14();
    unsigned control = serialRegisters->control;
    int previous = (control & 0x08000000) != 0;
    if (enable) {
        for (int i = 0; i < 4; ++i)
            lbl_803036B0.scanline[i] = 0;
        control |= 0x08000000;
    } else {
        control &= ~0x08000000;
    }
    serialRegisters->control = control & 0x7ffffffe;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80037BC8 (204 bytes): fn_80037BC8
int fn_80037BC8(SystemInterruptHandler handler) {
    int enabled = fn_80032A14();
    SystemInterruptHandler* handlers = lbl_803036B0.pollingHandlers;
    for (int i = 0; i < 4; ++i) {
        if (handlers[i] == handler) {
            fn_80032A3C(enabled);
            return 1;
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (!handlers[i]) {
            handlers[i] = handler;
            fn_80037B30(1);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}
}

extern "C" {
// 0x80037C94 (244 bytes): fn_80037C94
int fn_80037C94(SystemInterruptHandler handler) {
    int enabled = fn_80032A14();
    SystemInterruptHandler* handlers = lbl_803036B0.pollingHandlers;
    for (int i = 0; i < 4; ++i) {
        if (handlers[i] == handler) {
            handlers[i] = 0;
            int j = 0;
            while (j < 4 && !handlers[j])
                ++j;
            if (j == 4)
                fn_80037B30(0);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}
}

extern "C" {
// 0x80037D88 (164 bytes): fn_80037D88
void fn_80037D88() {
    for (int i = 0; i < 4; ++i)
        lbl_80303510[i].channel = -1;
    lbl_802A42B8.polling = 0;
    fn_80038B74(0);
    while (serialRegisters->control & 1)
        continue;
    serialRegisters->control = 0x80000000u;
    fn_80032A60(20, fn_800377EC);
    fn_80032E64(0x800);
    for (int i = 0; i < 4; ++i)
        fn_80038874(i);
}
}

extern "C" {
// 0x80037E2C (524 bytes): fn_80037E2C
int fn_80037E2C(int channel, void* output, unsigned outputLength, void* input,
                unsigned inputLength, SerialCallback callback) {
    int enabled = fn_80032A14();
    if (lbl_802A42B8.channel != -1) {
        fn_80032A3C(enabled);
        return 0;
    }
    serialRegisters->status &= 0x0f000000u >> (channel * 8);
    lbl_802A42B8.channel = channel;
    lbl_802A42B8.callback = callback;
    lbl_802A42B8.inputLength = inputLength;
    lbl_802A42B8.input = input;

    const unsigned char* bytes = (const unsigned char*)output;
    for (unsigned i = 0; i < outputLength; i += 4) {
        unsigned word = 0;
        for (unsigned j = 0; j < 4 && i + j < outputLength; ++j)
            word |= (unsigned)bytes[i + j] << (24 - j * 8);
        serialBuffer[i / 4] = word;
    }

    // Both seven-bit length fields encode a full 128-byte transfer as zero.
    unsigned control = serialRegisters->control & ~0xc07f7f07u;
    control |= 0x80000001u | (channel << 1);
    if (callback)
        control |= 0x40000000;
    control |= (outputLength & 127) << 16;
    control |= (inputLength & 127) << 8;
    serialRegisters->control = control;
    fn_80032A3C(enabled);
    return 1;
}
}

extern "C" {
// 0x80038038 (124 bytes): fn_80038038
unsigned fn_80038038(int channel) {
    int enabled = fn_80032A14();
    unsigned status = serialRegisters->status >> ((3 - channel) * 8);
    if ((status & 8) && !(lbl_802A42CC[channel] & 0x80))
        lbl_802A42CC[channel] = 8;
    fn_80032A3C(enabled);
    return status;
}
}

extern "C" {
// 0x800380B4 (20 bytes): fn_800380B4
void fn_800380B4(int channel, unsigned command) {
    serialRegisters->channels[channel].command = command;
}
}

extern "C" {
// 0x800380C8 (16 bytes): fn_800380C8
void fn_800380C8() {
    serialRegisters->status = 0x80000000u;
}
}

extern "C" {
// 0x800380D8 (108 bytes): fn_800380D8
unsigned fn_800380D8(unsigned lines, unsigned count) {
    unsigned timing = (lines << 16) | (count << 8);
    int enabled = fn_80032A14();
    lbl_802A42B8.polling &= ~0x03ffff00u;
    lbl_802A42B8.polling |= timing;
    unsigned value = lbl_802A42B8.polling;
    serialRegisters->polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x80038144 (156 bytes): fn_80038144
unsigned fn_80038144(unsigned mask) {
    if (!mask)
        return lbl_802A42B8.polling;
    int enabled = fn_80032A14();
    unsigned channels = mask >> 24;
    unsigned selected = channels >> 4;
    lbl_802A42B8.polling &= ~selected;
    lbl_802A42B8.polling |= channels & (0xf0 | selected);
    unsigned value = lbl_802A42B8.polling;
    serialRegisters->status = 0x80000000u;
    serialRegisters->polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x800381E0 (108 bytes): fn_800381E0
unsigned fn_800381E0(unsigned mask) {
    if (!mask)
        return lbl_802A42B8.polling;
    int enabled = fn_80032A14();
    unsigned value = lbl_802A42B8.polling & ~((mask >> 24) & 0xf0);
    serialRegisters->polling = value;
    lbl_802A42B8.polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x8003824C (212 bytes): fn_8003824C
inline int cacheSerialResponse(int channel) {
    if (!(fn_80038038(channel) & 0x20))
        return 0;
    unsigned* data = lbl_803036B0.data[channel];
    data[0] = serialRegisters->channels[channel].responseHigh;
    data[1] = serialRegisters->channels[channel].responseLow;
    lbl_803036B0.valid[channel] = 1;
    return 1;
}

int fn_8003824C(int channel) {
    return cacheSerialResponse(channel);
}
}

extern "C" {
// 0x80038320 (196 bytes): fn_80038320
int fn_80038320(int channel, unsigned* response) {
    int enabled = fn_80032A14();
    cacheSerialResponse(channel);
    int valid = lbl_803036B0.valid[channel];
    lbl_803036B0.valid[channel] = 0;
    if (valid) {
        response[0] = lbl_803036B0.data[channel][0];
        response[1] = lbl_803036B0.data[channel][1];
    }
    fn_80032A3C(enabled);
    return valid;
}
}

extern "C" {
// 0x800383E4 (140 bytes): fn_800383E4
void fn_800383E4(SystemAlarm* alarm, SchedulerContext*) {
    SerialPacket* packet = &lbl_80303510[alarm - lbl_80303590];
    if (packet->channel != -1 &&
        fn_80037E2C(packet->channel, packet->output, packet->outputLength,
                    packet->input, packet->inputLength, packet->callback))
        packet->channel = -1;
}
}

extern "C" {
// 0x80038470 (364 bytes): fn_80038470
int fn_80038470(int channel, void* output, unsigned outputLength, void* input,
                unsigned inputLength, SerialCallback callback, long long delay) {
    SerialPacket* packet = &lbl_80303510[channel];
    int enabled = fn_80032A14();
    if (packet->channel != -1 || lbl_802A42B8.channel == channel) {
        fn_80032A3C(enabled);
        return 0;
    }
    long long now = fn_8003552C();
    long long fire = delay ? lbl_80303650[channel] + delay : now;
    if (now < fire) {
        fn_80030E08(&lbl_80303590[channel], fire - now, fn_800383E4);
    } else if (fn_80037E2C(channel, output, outputLength, input, inputLength, callback)) {
        fn_80032A3C(enabled);
        return 1;
    }
    packet->channel = channel;
    packet->output = output;
    packet->outputLength = outputLength;
    packet->input = input;
    packet->inputLength = inputLength;
    packet->callback = callback;
    packet->fireTime = fire;
    fn_80032A3C(enabled);
    return 1;
}
}

extern "C" {
// 0x800385DC (664 bytes): fn_800385DC
void fn_800385DC(int channel, unsigned error, SchedulerContext*) {
    unsigned* type = &lbl_802A42CC[channel];
    *type = (*type & ~0x80u) | error;
    lbl_80303630[channel] = fn_8003552C();
    unsigned bit = controllerBit(channel);
    unsigned fix = lbl_803205B8 & bit;
    lbl_803205B8 &= ~bit;
    unsigned device = *type;
    if ((error & 15) || (device & 0x9c000000u) != 0x88000000u) {
        fn_800345E0(channel, 0);
    } else {
        unsigned saved = (unsigned)fn_8003455C(channel) << 8;
        unsigned id = device & 0x00cfff00;
        unsigned command = 0;
        if (fix && (saved & 0x100000)) {
            command = 0x4e100000 | (saved & 0x00cfff00);
        } else if (device & 0x100000) {
            if ((saved & 0x00cfff00) != id) {
                if (!(saved & 0x100000)) {
                    saved = id | 0x100000;
                    fn_800345E0(channel, saved >> 8);
                }
                command = 0x4e000000 | saved;
            }
        } else if (device & 0x40000000) {
            saved = id | 0x100000;
            fn_800345E0(channel, saved >> 8);
            command = 0x4e000000 | saved;
        } else {
            fn_800345E0(channel, 0);
        }
        if (command) {
            lbl_803036B0.pairing[channel] = command;
            *type = 0x80;
            fn_80038470(channel, &lbl_803036B0.pairing[channel], 3, type, 3, fn_800385DC, 0);
            return;
        }
    }
    unsigned result = *type;
    for (int i = 0; i < 4; ++i) {
        TypeCallback callback = lbl_80303670[channel][i];
        if (callback) {
            lbl_80303670[channel][i] = 0;
            callback(channel, result);
        }
    }
}
}

extern "C" {
extern unsigned lbl_803205B4;

// 0x80038874 (452 bytes): fn_80038874
unsigned fn_80038874(int channel) {
    int enabled = fn_80032A14();
    unsigned* type = &lbl_802A42CC[channel];
    unsigned result = *type;
    long long elapsed = fn_8003552C() - lbl_80303630[channel];
    if (lbl_802A42B8.polling & (0x80 >> channel)) {
        if (result != 8) {
            lbl_80303630[channel] = fn_8003552C();
            fn_80032A3C(enabled);
            return result;
        }
        result = 0x80;
    } else if (elapsed <= timerFrequency() / 1000 * 50 && result != 8) {
        fn_80032A3C(enabled);
        return result;
    } else if (elapsed > timerFrequency() / 1000 * 75) {
        result = 0x80;
    }
    *type = 0x80;
    lbl_80303630[channel] = fn_8003552C();
    fn_80038470(channel, &lbl_803205B4, 1, type, 3, fn_800385DC,
                timerFrequency() / 125000 * 65 / 8);
    fn_80032A3C(enabled);
    return result;
}
}

extern "C" {
// 0x80038A38 (316 bytes): fn_80038A38
unsigned fn_80038A38(int channel, TypeCallback callback) {
    int enabled = fn_80032A14();
    unsigned type = fn_80038874(channel);
    if (lbl_802A42CC[channel] & 0x80) {
        TypeCallback* list = lbl_80303670[channel];
        for (int i = 0; i < 4; ++i) {
            if (list[i] == callback)
                break;
            if (!list[i]) {
                list[i] = callback;
                break;
            }
        }
    } else {
        callback(channel, type);
    }
    fn_80032A3C(enabled);
    return type;
}
}

extern "C" {
struct PollingRate {
    unsigned short lines;
    unsigned char count;
    unsigned char reserved;
};
struct PollingTables {
    PollingRate ntsc[12];
    PollingRate pal[12];
    char warning[56];
};
extern PollingTables lbl_802A4388;
extern unsigned lbl_803205C0;

// 0x80038B74 (228 bytes): fn_80038B74
void fn_80038B74(unsigned rate) {
    if (rate > 11)
        rate = 11;
    int enabled = fn_80032A14();
    lbl_803205C0 = rate;
    PollingRate* table;
    switch (fn_8003A5BC()) {
    case 0:
    case 2:
    case 5:
        table = lbl_802A4388.ntsc;
        break;
    case 1:
        table = lbl_802A4388.pal;
        break;
    default:
        fn_800325F4(lbl_802A4388.warning);
        rate = 0;
        table = lbl_802A4388.ntsc;
        break;
    }
    unsigned scale = (*(volatile unsigned short*)0xcc00206c & 1) ? 2 : 1;
    fn_800380D8(scale * table[rate].lines, table[rate].count);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80038C58 (36 bytes): fn_80038C58
void fn_80038C58() {
    fn_80038B74(lbl_803205C0);
}
}

extern "C" {
struct VideoTiming {
    unsigned char equalization;
    unsigned short active, preOdd, preEven, postOdd, postEven;
    unsigned char burstStart[4];
    unsigned short burstEnd[4];
    unsigned short halfLines, halfLineWidth;
    unsigned char sync, colorStart, colorEnd, blankEnd;
    unsigned short blankStart;
    unsigned char digitalBlankEnd;
    unsigned short digitalBlankStart;
};
struct VideoTables {
    VideoTiming timings[8];
    unsigned short filter[26];
};
extern VideoTables lbl_802A4420;

struct VideoDisplay {
    unsigned short x, y, width, height;
    unsigned short adjustedX, adjustedY, adjustedHeight, adjustedPanY, adjustedPanHeight;
    unsigned short bufferWidth, bufferHeight, panX, panY, panWidth, panHeight;
    unsigned fieldMode, nonInterlaced, tv;
    unsigned char wordsPerLine, stride, visibleWords;
    unsigned buffer, top, bottom;
    unsigned char xOffset;
    int black, stereo;
    unsigned rightBuffer, rightTop, rightBottom;
    VideoTiming* timing;
};

extern unsigned short lbl_80303710[60];
extern volatile unsigned lbl_803205F0;
extern volatile unsigned lbl_803205F4;

extern VideoTiming* lbl_80320608;

// The video interface exposes live vertical and horizontal counters.
extern volatile unsigned short videoRegisters[59] : 0xCC002000;

typedef void (*RetraceCallback)(unsigned);
extern unsigned short lbl_80303788[60];
extern VideoDisplay lbl_80303800;
extern char lbl_802A45DC[6][44];
extern int lbl_803205CC;
extern SchedulerQueue lbl_803205D0;
extern RetraceCallback lbl_803205D8;
extern RetraceCallback lbl_803205DC;
extern unsigned lbl_803205E0;
extern short lbl_803205E4;
extern short lbl_803205E6;
extern unsigned lbl_803205E8;
extern unsigned lbl_803205F8;
extern unsigned lbl_80320600;
extern unsigned lbl_80320604;
extern unsigned lbl_8032060C;
extern int lbl_80320610;
extern int lbl_80320614;
unsigned fn_8003A414();

inline unsigned nextVideoRegister(unsigned high, unsigned low) {
    return high ? firstReadyPriority(high) : 32 + firstReadyPriority(low);
}

// 0x80038C7C (552 bytes): fn_80038C7C
void fn_80038C7C(short, SchedulerContext* interrupted) {
    unsigned pending = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned index = 24 + 2 * i;
        unsigned short value = videoRegisters[index];
        if (value & 0x8000) {
            videoRegisters[index] = value & ~0x8000;
            pending |= 1u << i;
        }
    }
    if (pending & 12) {
        fn_80032094(interrupted);
        return;
    }

    ++lbl_803205C8;
    SchedulerContext temporary;
    fn_8003225C(&temporary);
    fn_80032094(&temporary);
    if (lbl_803205D8)
        lbl_803205D8(lbl_803205C8);

    // A scan-mode change must wait for the first field.
    if (lbl_803205CC && (lbl_803205F8 != 1 || fn_8003A414())) {
        while (lbl_80320600 || lbl_80320604) {
            unsigned index = nextVideoRegister(lbl_80320600, lbl_80320604);
            videoRegisters[index] = lbl_80303788[index];
            if (index < 32)
                lbl_80320600 &= ~(0x80000000u >> index);
            else
                lbl_80320604 &= ~(0x80000000u >> (index - 32));
        }
        lbl_803205F8 = 0;
        lbl_80320608 = lbl_80303800.timing;
        lbl_8032060C = lbl_80303800.tv;
        lbl_803205CC = 0;
        fn_80038C58();
    }
    if (lbl_803205DC) {
        fn_8003225C(&temporary);
        lbl_803205DC(lbl_803205C8);
    }
    fn_80035408(&lbl_803205D0);
    fn_8003225C(&temporary);
    fn_80032094(interrupted);
}
}

extern "C" {
// 0x80038EA4 (144 bytes): fn_80038EA4
VideoTiming* fn_80038EA4(unsigned mode) {
    VideoTiming* timings = lbl_802A4420.timings;
    switch (mode) {
    case 0:  return &timings[0];
    case 1:  return &timings[1];
    case 4:  return &timings[2];
    case 5:  return &timings[3];
    case 20: return &timings[0];
    case 21: return &timings[1];
    case 8:  return &timings[4];
    case 9:  return &timings[5];
    case 2:  return &timings[6];
    case 3:  return &timings[7];
    case 16: return &timings[2];
    case 17: return &timings[3];
    default: return 0;
    }
}
}

extern "C" {
// 0x80038F34 (504 bytes): fn_80038F34
inline unsigned videoBurst(const VideoTiming* timing, unsigned index) {
    return timing->burstStart[index] | (timing->burstEnd[index] << 5);
}

void fn_80038F34(unsigned mode) {
    unsigned tv = mode >> 2;
    *(unsigned*)0x800000cc = tv;
    VideoTiming* timing = fn_80038EA4(mode);
    videoRegisters[1] = 2;
    // The VI reset needs a settling delay before the next hardware write.
    for (volatile unsigned delay = 0; delay < 1000; delay += 8)
        continue;
    videoRegisters[1] = 0;
    videoRegisters[3] = timing->halfLineWidth;
    videoRegisters[2] = timing->colorEnd | (timing->colorStart << 8);
    videoRegisters[5] = timing->sync | (timing->blankEnd << 7);
    videoRegisters[4] = timing->blankStart << 1;
    videoRegisters[0] = timing->equalization;
    videoRegisters[7] = timing->preOdd + 2 * timing->active - 2;
    videoRegisters[6] = timing->postOdd + 2;
    videoRegisters[9] = timing->preEven + 2 * timing->active - 2;
    videoRegisters[8] = timing->postEven + 2;
    videoRegisters[11] = videoBurst(timing, 0);
    videoRegisters[10] = videoBurst(timing, 2);
    videoRegisters[13] = videoBurst(timing, 1);
    videoRegisters[12] = videoBurst(timing, 3);
    videoRegisters[36] = 0x2828;
    videoRegisters[27] = 1;
    videoRegisters[26] = 0x1001;
    videoRegisters[25] = timing->halfLineWidth + 1;
    videoRegisters[24] = 0x1000 | (timing->halfLines / 2 + 1);
    if (mode == 2 || mode == 3) {
        videoRegisters[1] = (tv << 8) | 5;
        videoRegisters[54] = 1;
    } else {
        videoRegisters[1] = (tv << 8) | ((mode & 2) << 2) | 1;
        videoRegisters[54] = 0;
    }
}
}

extern "C" {
// 0x8003912C (1144 bytes): fn_8003912C
inline void adjustVideoPosition(VideoDisplay* display) {
    int x = (short)display->x + lbl_803205E4;
    int limit = 720 - display->width;
    display->adjustedX = x > limit ? limit : x < 0 ? 0 : x;
    int scale = display->fieldMode ? 1 : 2;
    int parity = display->y & 1;
    int y = (short)display->y + lbl_803205E6;
    int top = y < parity ? parity - y : 0;
    int bottom = y + (short)display->height - (2 * (short)display->timing->active - parity);
    if (bottom < 0)
        bottom = 0;
    display->adjustedY = y + top;
    display->adjustedHeight = display->height - top - bottom;
    display->adjustedPanY = display->panY + top / scale;
    display->adjustedPanHeight = display->panHeight - top / scale - bottom / scale;
}

void fn_8003912C() {
    lbl_803205E0 = 1;
    if (!(videoRegisters[1] & 1))
        fn_80038F34(0);
    lbl_803205C8 = 0;
    lbl_803205F4 = 0;
    lbl_803205F0 = 0;
    lbl_80320604 = lbl_80320600 = 0;
    lbl_803205E8 = lbl_803205F8 = 0;
    lbl_803205CC = 0;

    // The first nine filter taps use ten bits each. The rest use eight.
    const unsigned short* filter = lbl_802A4420.filter;
    for (int i = 0; i < 3; ++i, filter += 3) {
        videoRegisters[39 + 2 * i] = filter[0] | (filter[1] << 10);
        videoRegisters[38 + 2 * i] = (filter[1] >> 6) | (filter[2] << 4);
    }
    for (int i = 0; i < 4; ++i, filter += 4) {
        videoRegisters[45 + 2 * i] = filter[0] | (filter[1] << 8);
        videoRegisters[44 + 2 * i] = filter[2] | (filter[3] << 8);
    }
    videoRegisters[56] = 640;
    unsigned char* settings = fn_80033FB4();
    lbl_803205E4 = (signed char)settings[16];
    lbl_803205E6 = 0;
    fn_80034374(0);

    unsigned control = videoRegisters[1];
    VideoDisplay* display = &lbl_80303800;
    display->nonInterlaced = (control >> 2) & 1;
    display->tv = (control >> 8) & 3;
    unsigned format = display->tv == 3 ? 0 : display->tv;
    display->timing = fn_80038EA4(format * 4 + display->nonInterlaced);
    lbl_80303710[1] = control;
    lbl_80320608 = display->timing;
    lbl_8032060C = display->tv;
    display->width = 640;
    display->height = 2 * display->timing->active;
    display->x = (720 - display->width) / 2;
    display->y = 0;
    adjustVideoPosition(display);
    display->bufferWidth = 640;
    display->bufferHeight = 2 * display->timing->active;
    display->panX = display->panY = 0;
    display->panWidth = 640;
    display->panHeight = display->bufferHeight;
    display->fieldMode = 0;
    display->wordsPerLine = display->stride = display->visibleWords = 40;
    display->xOffset = 0;
    display->black = 1;
    display->stereo = 0;
    fn_80034838(&lbl_803205D0);
    videoRegisters[24] &= 0x7fff;
    videoRegisters[26] &= 0x7fff;
    lbl_803205D8 = lbl_803205DC = 0;
    fn_80032A60(24, fn_80038C7C);
    fn_80032E64(0x80);
}
}

extern "C" {
// 0x800395A4 (84 bytes): fn_800395A4
void fn_800395A4() {
    int enabled = fn_80032A14();
    unsigned count = lbl_803205C8;
    do {
        fn_8003531C(&lbl_803205D0);
    } while (count == lbl_803205C8);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x800395F8 (724 bytes): fn_800395F8
inline void setVideoRegister(unsigned index, unsigned value) {
    lbl_80303710[index] = value;
    // The first register occupies the most significant bit of the dirty mask.
    unsigned high = lbl_803205F0;
    unsigned low = lbl_803205F4;
    if (index < 32)
        high |= 0x80000000u >> index;
    else
        low |= 0x80000000u >> (index - 32);
    lbl_803205F4 = low;
    lbl_803205F0 = high;
}

inline void videoFieldAddresses(const VideoDisplay* display, unsigned base,
                                unsigned* top, unsigned* bottom) {
    unsigned pitch = display->wordsPerLine * 32;
    unsigned row = display->adjustedPanY * pitch;
    unsigned column = (display->panX & ~15u) * 2;
    unsigned y = display->adjustedY;
    unsigned mode = display->fieldMode;
    *top = base + row + column;
    *bottom = mode ? *top + pitch : *top;
    if (y & 1) {
        unsigned first = *top;
        *top = *bottom;
        *bottom = first;
    }
    *top &= 0x3fffffff;
    *bottom &= 0x3fffffff;
}

void fn_800395F8(VideoDisplay* display, unsigned* top, unsigned* bottom,
                 unsigned* rightTop, unsigned* rightBottom) {
    videoFieldAddresses(display, display->buffer, top, bottom);
    if (display->stereo)
        videoFieldAddresses(display, display->rightBuffer, rightTop, rightBottom);

    // All four addresses use the same unit, either bytes or 32-byte blocks.
    unsigned blocks = *top >= 0x1000000 || *bottom >= 0x1000000 ||
                      *rightTop >= 0x1000000 || *rightBottom >= 0x1000000;
    if (blocks) {
        *top >>= 5;
        *bottom >>= 5;
        *rightTop >>= 5;
        *rightBottom >>= 5;
    }
    setVideoRegister(15, *top);
    setVideoRegister(14, (blocks << 12) | (display->xOffset << 8) | (*top >> 16));
    setVideoRegister(19, *bottom);
    setVideoRegister(18, *bottom >> 16);
    if (display->stereo) {
        setVideoRegister(17, *rightTop);
        setVideoRegister(16, *rightTop >> 16);
        setVideoRegister(21, *rightBottom);
        setVideoRegister(20, *rightBottom >> 16);
    }
}
}

extern "C" {
// 0x800398CC (416 bytes): fn_800398CC
void fn_800398CC(unsigned short y, unsigned short height, unsigned char equalization,
                 unsigned short active, unsigned short preOdd, unsigned short preEven,
                 unsigned short postOdd, unsigned short postEven, int black) {
    unsigned short fields = equalization >= 10 ? 1 : 2;
    unsigned short scale = equalization >= 10 ? 2 : 1;
    unsigned before = scale * y;
    unsigned after = scale * (fields * active - height - y);
    unsigned short oddStart = (y & 1 ? preEven : preOdd) + before;
    unsigned short evenStart = (y & 1 ? preOdd : preEven) + before;
    unsigned short oddEnd = (y & 1 ? postEven : postOdd) + after;
    unsigned short evenEnd = (y & 1 ? postOdd : postEven) + after;
    unsigned short lines = height / fields;
    if (black) {
        oddStart += 2 * lines - 2;
        evenStart += 2 * lines - 2;
        oddEnd += 2;
        evenEnd += 2;
        lines = 0;
    }
    setVideoRegister(0, equalization | (lines << 4));
    setVideoRegister(7, oddStart);
    setVideoRegister(6, oddEnd);
    setVideoRegister(9, evenStart);
    setVideoRegister(8, evenEnd);
}
}

extern "C" {
// 0x80039A6C (1948 bytes): fn_80039A6C
struct VideoRenderMode {
    unsigned mode;
    unsigned short bufferWidth, embeddedHeight, bufferHeight;
    unsigned short x, y, width, height;
    unsigned fieldMode;
};

void fn_80039A6C(const VideoRenderMode* mode) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    unsigned scan = mode->mode & 3;
    if (display->nonInterlaced != scan)
        lbl_803205E8 = 1;
    display->nonInterlaced = scan;
    unsigned format = mode->mode >> 2;
    unsigned bootFormat = *(unsigned*)0x800000cc;
    if (format == 4 && !lbl_80320614) {
        lbl_80320614 = 1;
        for (unsigned i = 0; i < 6; ++i)
            fn_800325F4(lbl_802A45DC[i]);
        fn_800325F4(lbl_802A45DC[0]);
    }
    display->tv = (format == 0 || format == 2) ? bootFormat : format;
    display->x = mode->x;
    display->y = scan == 1 ? mode->y * 2 : mode->y;
    display->width = mode->width;
    display->bufferWidth = mode->bufferWidth;
    display->bufferHeight = mode->bufferHeight;
    display->fieldMode = mode->fieldMode;
    display->panWidth = display->bufferWidth;
    display->panHeight = display->bufferHeight;
    display->panX = display->panY = 0;
    display->height = scan >= 2 || display->fieldMode ? display->panHeight : display->panHeight * 2;
    display->stereo = scan == 3;
    VideoTiming* timing = fn_80038EA4(display->tv * 4 + scan);
    display->timing = timing;
    adjustVideoPosition(display);
    if (!lbl_803205E0)
        display->tv = 3;

    setVideoRegister(25, (timing->halfLines & 1 ? timing->halfLineWidth : 0) + 1);
    setVideoRegister(24, 0x1000 | (timing->halfLines / 2 + 1));
    unsigned control = lbl_80303710[1] & ~0x30c;
    if (scan)
        control |= 4;
    if (display->stereo)
        control |= 8;
    if (display->tv != 4 && display->tv != 5)
        control |= display->tv << 8;
    setVideoRegister(1, control);
    unsigned progressive = mode->mode == 2 || mode->mode == 3;
    setVideoRegister(54, (lbl_80303710[54] & ~1) | progressive);

    unsigned width = display->width;
    unsigned short source = display->stereo ? display->panWidth * 2 : display->panWidth;
    if (source < width) {
        setVideoRegister(37, 0x1000 | ((source * 256u + width - 1) / width));
        setVideoRegister(56, source);
    } else {
        setVideoRegister(37, 256);
    }
    unsigned end = timing->blankEnd + display->adjustedX - 40;
    unsigned start = timing->blankStart + 40 + display->adjustedX - (720 - width);
    setVideoRegister(3, timing->halfLineWidth);
    setVideoRegister(2, timing->colorEnd | (timing->colorStart << 8));
    setVideoRegister(5, timing->sync | ((end & 0x1ff) << 7));
    setVideoRegister(4, (end >> 9) | (start << 1));
    setVideoRegister(11, videoBurst(timing, 0));
    setVideoRegister(10, videoBurst(timing, 2));
    setVideoRegister(13, videoBurst(timing, 1));
    setVideoRegister(12, videoBurst(timing, 3));

    display->wordsPerLine = (display->bufferWidth + 15) / 16;
    display->stride = display->fieldMode ? 2 * display->wordsPerLine : display->wordsPerLine;
    display->xOffset = display->panX % 16;
    display->visibleWords = (display->xOffset + display->panWidth + 15) / 16;
    setVideoRegister(36, display->stride | (display->visibleWords << 8));
    if (lbl_80320610)
        fn_800395F8(display, &display->top, &display->bottom, &display->rightTop, &display->rightBottom);
    fn_800398CC(display->adjustedY, display->adjustedHeight, timing->equalization,
                timing->active, timing->preOdd, timing->preEven,
                timing->postOdd, timing->postEven, display->black);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A208 (284 bytes): fn_8003A208
void fn_8003A208() {
    int enabled = fn_80032A14();
    lbl_803205F8 |= lbl_803205E8;
    lbl_803205E8 = 0;
    lbl_80320600 |= lbl_803205F0;
    lbl_80320604 |= lbl_803205F4;
    while (lbl_803205F0 || lbl_803205F4) {
        unsigned index = nextVideoRegister(lbl_803205F0, lbl_803205F4);
        lbl_80303788[index] = lbl_80303710[index];
        if (index < 32)
            lbl_803205F0 &= ~(0x80000000u >> index);
        else
            lbl_803205F4 &= ~(0x80000000u >> (index - 32));
    }
    lbl_803205CC = 1;
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A324 (108 bytes): fn_8003A324
void fn_8003A324(void* buffer) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    display->buffer = (unsigned)buffer;
    lbl_80320610 = 1;
    fn_800395F8(display, &display->top, &display->bottom, &display->rightTop, &display->rightBottom);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A390 (124 bytes): fn_8003A390
void fn_8003A390(int black) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    display->black = black;
    VideoTiming* timing = display->timing;
    fn_800398CC(display->adjustedY, display->height, timing->equalization,
                timing->active, timing->preOdd, timing->preEven,
                timing->postOdd, timing->postEven, display->black);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A40C (8 bytes): fn_8003A40C
int fn_8003A40C() { return lbl_803205C8; }
}

extern "C" {
// 0x8003A414 (104 bytes): fn_8003A414
inline unsigned videoHalfLine() {
    unsigned vertical = videoRegisters[22] & 0x7ff;
    unsigned previous, horizontal;
    do {
        previous = vertical;
        vertical = videoRegisters[22] & 0x7ff;
        horizontal = videoRegisters[23] & 0x7ff;
    } while (previous != vertical);
    return 2 * (vertical - 1) + (horizontal - 1) / lbl_80320608->halfLineWidth;
}

unsigned fn_8003A414() {
    return videoHalfLine() < lbl_80320608->halfLines ? 1 : 0;
}
}

extern "C" {
// 0x8003A47C (168 bytes): fn_8003A47C
unsigned fn_8003A47C() {
    int enabled = fn_80032A14();
    unsigned first = videoHalfLine() < lbl_80320608->halfLines;
    fn_80032A3C(enabled);
    return (first ^ 1) ^ (lbl_80303800.adjustedY & 1);
}
}

extern "C" {
// 0x8003A524 (152 bytes): fn_8003A524
unsigned fn_8003A524() {
    VideoTiming* timing = lbl_80320608;
    int enabled = fn_80032A14();
    unsigned line = videoHalfLine();
    fn_80032A3C(enabled);
    if (line >= timing->halfLines)
        line -= timing->halfLines;
    return line / 2;
}
}

extern "C" {

// 0x8003A5BC (124 bytes): fn_8003A5BC
unsigned fn_8003A5BC() {
    int enabled = fn_80032A14();
    unsigned format = lbl_8032060C;
    switch (format) {
    case 0:
    case 3:
        format = 0;
        break;
    case 1:
    case 4:
        format = 1;
        break;
    }
    fn_80032A3C(enabled);
    return format;
}
}
