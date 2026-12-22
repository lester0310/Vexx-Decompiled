// Vexx (GJXP51) - Dolphin OS: contexts
// Range: 0x80031E38 - 0x800325F4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// The register save, load and switch functions are hand-written assembly in retail,
// so the compiler could not inline them.
#pragma auto_inline off
void fn_80031E38(Context*, Context*) {}
void fn_80031F5C(Context*, Context*, Context*) {}
void fn_80032084(Context* context) { fn_80031E38(context, context); }
void fn_8003208C(Context* context) { fn_80031F5C(context, context, context); }
void fn_80032094(Context* context) {
    currentContext = context;
    physicalContext = (u32)context & 0x3FFFFFFF;
    if (fpuContext == context)
        context->srr1 |= 0x2000;
    else
        context->srr1 &= ~0x2000;
}

#pragma auto_inline reset

// 0x800320F0
Context* fn_800320F0() { return currentContext; }

#pragma auto_inline off
int fn_800320FC(Context*) { return 0; }
void fn_8003217C(Context*) {}
u32 fn_80032254() { return 0; }
#pragma auto_inline reset

// 0x8003225C
void fn_8003225C(Context* context) {
    context->mode = 0;
    context->state = 0;
    if (context == fpuContext)
        fpuContext = 0;
}

// 0x80032280: prints a context and its stack
void fn_80032280(Context* context) {
    u32 i;
    u32* frame;
    fn_800325F4("------------------------- Context 0x%08x -------------------------\n", context);
    for (i = 0; i < 16; ++i)
        fn_800325F4("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n", i, context->gpr[i], context->gpr[i], i + 16,
                    context->gpr[i + 16], context->gpr[i + 16]);
    fn_800325F4("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    fn_800325F4("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);
    fn_800325F4("\nGQRs----------\n");
    for (i = 0; i < 4; ++i)
        fn_800325F4("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4, context->gqr[i + 4]);
    if ((u32)context->state & 1) {
        Context* current;
        int enabled;
        Context temporary;
        enabled = fn_80032A14();
        current = fn_800320F0();
        fn_8003225C(&temporary);
        fn_80032094(&temporary);
        fn_800325F4("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2)
            fn_800325F4("fr%d \t= %d \t fr%d \t= %d\n", i, (u32)context->fpr[i], i + 1, (u32)context->fpr[i + 1]);
        fn_800325F4("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2)
            fn_800325F4("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i, (u32)context->paired[i], i + 1, (u32)context->paired[i + 1]);
        fn_8003225C(&temporary);
        fn_80032094(current);
        fn_80032A3C(enabled);
    }
    fn_800325F4("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, frame = (u32*)context->gpr[1]; frame && (u32)frame != 0xFFFFFFFF && i++ < 16; frame = (u32*)*frame)
        fn_800325F4("0x%08x:   0x%08x    0x%08x\n", frame, frame[0], frame[1]);
}

void fn_80032528(u8, Context* context) {
    Context* owner = fpuContext;
    fpuContext = context;
    if (owner != context) {
        if (owner)
            fn_80031F5C(context, context, owner);
        fn_80031E38(context, context);
    }
}

// 0x800325AC
void fn_800325AC() {
    fn_800309F0(7, fn_80032528);
    fpuContext = 0;
    fn_800209C8("FPU-unavailable handler installed\n");
}
}
