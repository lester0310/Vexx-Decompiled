// Vexx (GJXP51) - Dolphin OS: contexts
// Range: 0x80031E38 - 0x800325F4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// ASM EXCEPTION (docs/asm-exceptions.md): loads all floating point registers
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __OSLoadFPUContext(Context*, Context* context) {
    nofralloc
    lhz r5, 0x1a2(r4)
    clrlwi. r5, r5, 31
    beq at_80031F58
    lfd f0, 0x190(r4)
    mtfsf 255, f0
    mfspr r5, 920
    extrwi. r5, r5, 1, 2
    beq at_80031ED8
    psq_l f0, 0x1c8(r4), 0, 0
    psq_l f1, 0x1d0(r4), 0, 0
    psq_l f2, 0x1d8(r4), 0, 0
    psq_l f3, 0x1e0(r4), 0, 0
    psq_l f4, 0x1e8(r4), 0, 0
    psq_l f5, 0x1f0(r4), 0, 0
    psq_l f6, 0x1f8(r4), 0, 0
    psq_l f7, 0x200(r4), 0, 0
    psq_l f8, 0x208(r4), 0, 0
    psq_l f9, 0x210(r4), 0, 0
    psq_l f10, 0x218(r4), 0, 0
    psq_l f11, 0x220(r4), 0, 0
    psq_l f12, 0x228(r4), 0, 0
    psq_l f13, 0x230(r4), 0, 0
    psq_l f14, 0x238(r4), 0, 0
    psq_l f15, 0x240(r4), 0, 0
    psq_l f16, 0x248(r4), 0, 0
    psq_l f17, 0x250(r4), 0, 0
    psq_l f18, 0x258(r4), 0, 0
    psq_l f19, 0x260(r4), 0, 0
    psq_l f20, 0x268(r4), 0, 0
    psq_l f21, 0x270(r4), 0, 0
    psq_l f22, 0x278(r4), 0, 0
    psq_l f23, 0x280(r4), 0, 0
    psq_l f24, 0x288(r4), 0, 0
    psq_l f25, 0x290(r4), 0, 0
    psq_l f26, 0x298(r4), 0, 0
    psq_l f27, 0x2a0(r4), 0, 0
    psq_l f28, 0x2a8(r4), 0, 0
    psq_l f29, 0x2b0(r4), 0, 0
    psq_l f30, 0x2b8(r4), 0, 0
    psq_l f31, 0x2c0(r4), 0, 0
at_80031ED8:
    lfd f0, 0x90(r4)
    lfd f1, 0x98(r4)
    lfd f2, 0xa0(r4)
    lfd f3, 0xa8(r4)
    lfd f4, 0xb0(r4)
    lfd f5, 0xb8(r4)
    lfd f6, 0xc0(r4)
    lfd f7, 0xc8(r4)
    lfd f8, 0xd0(r4)
    lfd f9, 0xd8(r4)
    lfd f10, 0xe0(r4)
    lfd f11, 0xe8(r4)
    lfd f12, 0xf0(r4)
    lfd f13, 0xf8(r4)
    lfd f14, 0x100(r4)
    lfd f15, 0x108(r4)
    lfd f16, 0x110(r4)
    lfd f17, 0x118(r4)
    lfd f18, 0x120(r4)
    lfd f19, 0x128(r4)
    lfd f20, 0x130(r4)
    lfd f21, 0x138(r4)
    lfd f22, 0x140(r4)
    lfd f23, 0x148(r4)
    lfd f24, 0x150(r4)
    lfd f25, 0x158(r4)
    lfd f26, 0x160(r4)
    lfd f27, 0x168(r4)
    lfd f28, 0x170(r4)
    lfd f29, 0x178(r4)
    lfd f30, 0x180(r4)
    lfd f31, 0x188(r4)
at_80031F58:
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): saves all floating point registers
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __OSSaveFPUContext(Context*, Context*, Context* context) {
    nofralloc
    lhz r3, 0x1a2(r5)
    ori r3, r3, 0x1
    sth r3, 0x1a2(r5)
    stfd f0, 0x90(r5)
    stfd f1, 0x98(r5)
    stfd f2, 0xa0(r5)
    stfd f3, 0xa8(r5)
    stfd f4, 0xb0(r5)
    stfd f5, 0xb8(r5)
    stfd f6, 0xc0(r5)
    stfd f7, 0xc8(r5)
    stfd f8, 0xd0(r5)
    stfd f9, 0xd8(r5)
    stfd f10, 0xe0(r5)
    stfd f11, 0xe8(r5)
    stfd f12, 0xf0(r5)
    stfd f13, 0xf8(r5)
    stfd f14, 0x100(r5)
    stfd f15, 0x108(r5)
    stfd f16, 0x110(r5)
    stfd f17, 0x118(r5)
    stfd f18, 0x120(r5)
    stfd f19, 0x128(r5)
    stfd f20, 0x130(r5)
    stfd f21, 0x138(r5)
    stfd f22, 0x140(r5)
    stfd f23, 0x148(r5)
    stfd f24, 0x150(r5)
    stfd f25, 0x158(r5)
    stfd f26, 0x160(r5)
    stfd f27, 0x168(r5)
    stfd f28, 0x170(r5)
    stfd f29, 0x178(r5)
    stfd f30, 0x180(r5)
    stfd f31, 0x188(r5)
    mffs f0
    stfd f0, 0x190(r5)
    lfd f0, 0x90(r5)
    mfspr r3, 920
    extrwi. r3, r3, 1, 2
    beq at_80032080
    psq_st f0, 0x1c8(r5), 0, 0
    psq_st f1, 0x1d0(r5), 0, 0
    psq_st f2, 0x1d8(r5), 0, 0
    psq_st f3, 0x1e0(r5), 0, 0
    psq_st f4, 0x1e8(r5), 0, 0
    psq_st f5, 0x1f0(r5), 0, 0
    psq_st f6, 0x1f8(r5), 0, 0
    psq_st f7, 0x200(r5), 0, 0
    psq_st f8, 0x208(r5), 0, 0
    psq_st f9, 0x210(r5), 0, 0
    psq_st f10, 0x218(r5), 0, 0
    psq_st f11, 0x220(r5), 0, 0
    psq_st f12, 0x228(r5), 0, 0
    psq_st f13, 0x230(r5), 0, 0
    psq_st f14, 0x238(r5), 0, 0
    psq_st f15, 0x240(r5), 0, 0
    psq_st f16, 0x248(r5), 0, 0
    psq_st f17, 0x250(r5), 0, 0
    psq_st f18, 0x258(r5), 0, 0
    psq_st f19, 0x260(r5), 0, 0
    psq_st f20, 0x268(r5), 0, 0
    psq_st f21, 0x270(r5), 0, 0
    psq_st f22, 0x278(r5), 0, 0
    psq_st f23, 0x280(r5), 0, 0
    psq_st f24, 0x288(r5), 0, 0
    psq_st f25, 0x290(r5), 0, 0
    psq_st f26, 0x298(r5), 0, 0
    psq_st f27, 0x2a0(r5), 0, 0
    psq_st f28, 0x2a8(r5), 0, 0
    psq_st f29, 0x2b0(r5), 0, 0
    psq_st f30, 0x2b8(r5), 0, 0
    psq_st f31, 0x2c0(r5), 0, 0
at_80032080:
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): jumps to __OSLoadFPUContext without a frame
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSLoadFPUContext(Context* context) {
    nofralloc
    addi r4, r3, 0x0
    b __OSLoadFPUContext
}

// ASM EXCEPTION (docs/asm-exceptions.md): jumps to __OSSaveFPUContext without a frame
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSSaveFPUContext(Context* context) {
    nofralloc
    addi r5, r3, 0x0
    b __OSSaveFPUContext
}

// ASM EXCEPTION (docs/asm-exceptions.md): changes the floating point bit of MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSSetCurrentContext(Context* context) {
    nofralloc
    lis r4, 0x8000
    stw r3, 0xd4(r4)
    clrlwi r5, r3, 2
    stw r5, 0xc0(r4)
    lwz r5, 0xd8(r4)
    cmpw r5, r3
    bne at_800320CC
    lwz r6, 0x19c(r3)
    ori r6, r6, 0x2000
    stw r6, 0x19c(r3)
    mfmsr r6
    ori r6, r6, 0x2
    mtmsr r6
    blr
at_800320CC:
    lwz r6, 0x19c(r3)
    rlwinm r6, r6, 0, 19, 17
    stw r6, 0x19c(r3)
    mfmsr r6
    rlwinm r6, r6, 0, 19, 17
    ori r6, r6, 0x2
    mtmsr r6
    isync
    blr
}

// 0x800320F0
// Name from the official library, identified by use; not in the PS2 symbols.
Context* OSGetCurrentContext() { return currentContext; }

// ASM EXCEPTION (docs/asm-exceptions.md): saves the processor registers
// Name from the official library, identified by use; not in the PS2 symbols.
asm int OSSaveContext(Context* context) {
    nofralloc
    stmw r13, 0x34(r3)
    mfspr r0, GQR1
    stw r0, 0x1a8(r3)
    mfspr r0, GQR2
    stw r0, 0x1ac(r3)
    mfspr r0, GQR3
    stw r0, 0x1b0(r3)
    mfspr r0, GQR4
    stw r0, 0x1b4(r3)
    mfspr r0, GQR5
    stw r0, 0x1b8(r3)
    mfspr r0, GQR6
    stw r0, 0x1bc(r3)
    mfspr r0, GQR7
    stw r0, 0x1c0(r3)
    mfcr r0
    stw r0, 0x80(r3)
    mflr r0
    stw r0, 0x84(r3)
    stw r0, 0x198(r3)
    mfmsr r0
    stw r0, 0x19c(r3)
    mfctr r0
    stw r0, 0x88(r3)
    mfxer r0
    stw r0, 0x8c(r3)
    stw r1, 0x4(r3)
    stw r2, 0x8(r3)
    li r0, 0x1
    stw r0, 0xc(r3)
    li r3, 0x0
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): loads the processor registers and returns from the exception
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSLoadContext(Context* context) {
    nofralloc
    lis r4, OSDisableInterrupts@ha
    lwz r6, 0x198(r3)
    addi r5, r4, OSDisableInterrupts@l
    cmplw r6, r5
    blt at_800321A4
    lis r4, OSDisableInterrupts+0x10@ha
    addi r0, r4, OSDisableInterrupts+0x10@l
    cmplw r6, r0
    bgt at_800321A4
    stw r5, 0x198(r3)
at_800321A4:
    lwz r0, 0x0(r3)
    lwz r1, 0x4(r3)
    lwz r2, 0x8(r3)
    lhz r4, 0x1a2(r3)
    rlwinm. r5, r4, 0, 30, 30
    beq at_800321CC
    rlwinm r4, r4, 0, 31, 29
    sth r4, 0x1a2(r3)
    lmw r5, 0x14(r3)
    b at_800321D0
at_800321CC:
    lmw r13, 0x34(r3)
at_800321D0:
    lwz r4, 0x1a8(r3)
    mtspr GQR1, r4
    lwz r4, 0x1ac(r3)
    mtspr GQR2, r4
    lwz r4, 0x1b0(r3)
    mtspr GQR3, r4
    lwz r4, 0x1b4(r3)
    mtspr GQR4, r4
    lwz r4, 0x1b8(r3)
    mtspr GQR5, r4
    lwz r4, 0x1bc(r3)
    mtspr GQR6, r4
    lwz r4, 0x1c0(r3)
    mtspr GQR7, r4
    lwz r4, 0x80(r3)
    mtcrf 255, r4
    lwz r4, 0x84(r3)
    mtlr r4
    lwz r4, 0x88(r3)
    mtctr r4
    lwz r4, 0x8c(r3)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4
    lwz r4, 0x198(r3)
    mtsrr0 r4
    lwz r4, 0x19c(r3)
    mtsrr1 r4
    lwz r4, 0x10(r3)
    lwz r3, 0xc(r3)
    rfi
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads the stack pointer
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 OSGetStackPointer() {
    nofralloc
    mr r3, r1
    blr
}

// 0x8003225C
// Name from the official library, identified by use; not in the PS2 symbols.
void OSClearContext(Context* context) {
    context->mode = 0;
    context->state = 0;
    if (context == fpuContext)
        fpuContext = 0;
}

// 0x80032280: prints a context and its stack
// Name from the official library, identified by use; not in the PS2 symbols.
void OSDumpContext(Context* context) {
    u32 i;
    u32* frame;
    OSReport("------------------------- Context 0x%08x -------------------------\n", context);
    for (i = 0; i < 16; ++i)
        OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n", i, context->gpr[i], context->gpr[i], i + 16,
                    context->gpr[i + 16], context->gpr[i + 16]);
    OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);
    OSReport("\nGQRs----------\n");
    for (i = 0; i < 4; ++i)
        OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4, context->gqr[i + 4]);
    if ((u32)context->state & 1) {
        Context* current;
        int enabled;
        Context temporary;
        enabled = OSDisableInterrupts();
        current = OSGetCurrentContext();
        OSClearContext(&temporary);
        OSSetCurrentContext(&temporary);
        OSReport("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2)
            OSReport("fr%d \t= %d \t fr%d \t= %d\n", i, (u32)context->fpr[i], i + 1, (u32)context->fpr[i + 1]);
        OSReport("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2)
            OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i, (u32)context->paired[i], i + 1, (u32)context->paired[i + 1]);
        OSClearContext(&temporary);
        OSSetCurrentContext(current);
        OSRestoreInterrupts(enabled);
    }
    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, frame = (u32*)context->gpr[1]; frame && (u32)frame != 0xFFFFFFFF && i++ < 16; frame = (u32*)*frame)
        OSReport("0x%08x:   0x%08x    0x%08x\n", frame, frame[0], frame[1]);
}

// ASM EXCEPTION (docs/asm-exceptions.md): exception handler that switches the floating point owner
// Name from the official library, identified by use; not in the PS2 symbols.
asm void OSSwitchFPUContext(u8 exception, Context* context) {
    nofralloc
    mfmsr r5
    ori r5, r5, 0x2000
    mtmsr r5
    isync
    lwz r5, 0x19c(r4)
    ori r5, r5, 0x2000
    mtsrr1 r5
    lis r3, 0x8000
    lwz r5, 0xd8(r3)
    stw r4, 0xd8(r3)
    cmpw r5, r4
    beq at_80032568
    cmpwi r5, 0x0
    beq at_80032564
    bl __OSSaveFPUContext
at_80032564:
    bl __OSLoadFPUContext
at_80032568:
    lwz r3, 0x80(r4)
    mtcrf 255, r3
    lwz r3, 0x84(r4)
    mtlr r3
    lwz r3, 0x198(r4)
    mtsrr0 r3
    lwz r3, 0x88(r4)
    mtctr r3
    lwz r3, 0x8c(r4)
    mtxer r3
    lhz r3, 0x1a2(r4)
    rlwinm r3, r3, 0, 31, 29
    sth r3, 0x1a2(r4)
    lwz r5, 0x14(r4)
    lwz r3, 0xc(r4)
    lwz r4, 0x10(r4)
    rfi
}

// 0x800325AC
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSContextInit() {
    __OSSetExceptionHandler(7, OSSwitchFPUContext);
    fpuContext = 0;
    DBPrintf("FPU-unavailable handler installed\n");
}
}
