// Vexx (GJXP51) - Dolphin OS: contexts
// Range: 0x80031E38 - 0x800325F4
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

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
