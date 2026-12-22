// Vexx (GJXP51) - Dolphin OS: caches
// Range: 0x800317D0 - 0x80031E38
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// ASM EXCEPTION (docs/asm-exceptions.md): turns the data cache on
asm void fn_800317D0() {
    nofralloc
    sync
    mfspr r3, HID0
    ori r3, r3, 0x4000
    mtspr HID0, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): invalidates data cache blocks
asm void fn_800317E4(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_800317F8
    addi r4, r4, 0x20
at_800317F8:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_80031804:
    dcbi r0, r3
    addi r3, r3, 0x20
    bdnz at_80031804
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): flushes data cache blocks
asm void fn_80031814(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_80031828
    addi r4, r4, 0x20
at_80031828:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_80031834:
    dcbf r0, r3
    addi r3, r3, 0x20
    bdnz at_80031834
    sc
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): stores data cache blocks
asm void fn_80031848(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_8003185C
    addi r4, r4, 0x20
at_8003185C:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_80031868:
    dcbst r0, r3
    addi r3, r3, 0x20
    bdnz at_80031868
    sc
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): flushes data cache blocks without waiting
asm void fn_8003187C(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_80031890
    addi r4, r4, 0x20
at_80031890:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_8003189C:
    dcbf r0, r3
    addi r3, r3, 0x20
    bdnz at_8003189C
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): clears data cache blocks
asm void fn_800318AC(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_800318C0
    addi r4, r4, 0x20
at_800318C0:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_800318CC:
    dcbz r0, r3
    addi r3, r3, 0x20
    bdnz at_800318CC
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): invalidates instruction cache blocks
asm void fn_800318DC(void* address, u32 size) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi. r5, r3, 27
    beq at_800318F0
    addi r4, r4, 0x20
at_800318F0:
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
at_800318FC:
    icbi r0, r3
    addi r3, r3, 0x20
    bdnz at_800318FC
    sync
    isync
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): freezes the instruction cache (HID0)
asm void fn_80031914() {
    nofralloc
    mfspr r3, HID0
    ori r3, r3, 0x800
    mtspr HID0, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): turns the instruction cache on
asm void fn_80031924() {
    nofralloc
    isync
    mfspr r3, HID0
    ori r3, r3, 0x8000
    mtspr HID0, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): sets the locked cache up
asm void fn_80031938() {
    nofralloc
    mfmsr r5
    ori r5, r5, 0x1000
    mtmsr r5
    lis r3, 0x8000
    li r4, 0x400
    mtctr r4
at_80031950:
    dcbt r0, r3
    dcbst r0, r3
    addi r3, r3, 0x20
    bdnz at_80031950
    mfspr r4, 920
    oris r4, r4, 0x100f
    mtspr 920, r4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    lis r3, 0xe000
    ori r3, r3, 0x2
    mtdbatl 3, r3
    ori r3, r3, 0x1fe
    mtdbatu 3, r3
    isync
    lis r3, 0xe000
    li r6, 0x200
    mtctr r6
    li r6, 0x0
at_800319C4:
    dcbz_l r6, r3
    addi r3, r3, 0x20
    bdnz at_800319C4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    blr
}

// 0x80031A04: enables the locked cache
void fn_80031A04() {
    int enabled = fn_80032A14();
    fn_80031938();
    fn_80032A3C(enabled);
}

// ASM EXCEPTION (docs/asm-exceptions.md): turns the locked cache off
asm void fn_80031A3C() {
    nofralloc
    lis r3, 0xe000
    li r4, 0x200
    mtctr r4
at_80031A48:
    dcbi r0, r3
    addi r3, r3, 0x20
    bdnz at_80031A48
    mfspr r4, 920
    rlwinm r4, r4, 0, 4, 2
    mtspr 920, r4
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): starts a locked cache transfer
asm void fn_80031A64(void* to, void* from, u32 blocks) {
    nofralloc
    extrwi r6, r5, 5, 25
    clrlwi r3, r3, 4
    or r6, r6, r3
    mtspr DMA_U, r6
    clrlslwi r6, r5, 30, 2
    or r6, r6, r4
    ori r6, r6, 0x2
    mtspr DMA_L, r6
    blr
}

// 0x80031A88: queues transfers of up to 128 cache blocks each and returns their number
u32 fn_80031A88(u8* to, u8* from, u32 size) {
    u32 blocks;
    u32 transactions;
    blocks = (size + 31) / 32;
    transactions = (blocks + 127) / 128;
    while (blocks) {
        if (blocks < 128) {
            fn_80031A64(to, from, blocks);
            blocks = 0;
        } else {
            fn_80031A64(to, from, 0);
            blocks -= 128;
            to += 4096;
            from += 4096;
        }
    }
    return transactions;
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads HID2 until the transfer queue is short enough
asm void fn_80031B34(u32 length) {
    nofralloc
    addi r3, r3, 0x1
at_80031B38:
    mfspr r4, 920
    extrwi r4, r4, 4, 4
    cmpw cr2, r4, r3
    bge cr2, at_80031B38
    blr
}

// 0x80031B4C: invalidates the L2 cache
void fn_80031B4C() {
    __sync();
    fn_8001A288(fn_8001A280() & 0x7FFFFFFF);
    __sync();
    fn_8001A288(fn_8001A280() | 0x200000);
    while (fn_8001A280() & 1)
        ;
    fn_8001A288(fn_8001A280() & ~0x200000);
    while (fn_8001A280() & 1)
        fn_800209C8(">>> L2 INVALIDATE : SHOULD NEVER HAPPEN\n");
}

// 0x80031BE4: machine check handler for the locked cache DMA
void fn_80031BE4(u16, Context* context, ...) {
    u32 hid2 = Clear__17CRealTimeProfilerFv();
    fn_800325F4("Machine check received\n");
    fn_800325F4("HID2 = 0x%x   SRR1 = 0x%x\n", hid2, context->srr1);
    if (!(hid2 & 0x00F00000) || !(context->srr1 & 0x00200000)) {
        fn_800325F4("Machine check was not DMA/locked cache related\n");
        fn_80032280(context);
        fn_8001A2A0();
    }
    fn_800325F4("DMAErrorHandler(): An error occurred while processing DMA.\n");
    fn_800325F4("The following errors have been detected and cleared :\n");
    if (hid2 & 0x00800000)
        fn_800325F4("\t- Requested a locked cache tag that was already in the cache\n");
    if (hid2 & 0x00400000)
        fn_800325F4("\t- DMA attempted to access normal cache\n");
    if (hid2 & 0x00200000)
        fn_800325F4("\t- DMA missed in data cache\n");
    if (hid2 & 0x00100000)
        fn_800325F4("\t- DMA queue overflowed\n");
    PPCMthid2(hid2);
}

// 0x80031D44: turns the caches on
void fn_80031D44() {
    if (!(fn_8001A270() & 0x8000)) {
        fn_80031924();
        fn_800209C8("L1 i-caches initialized\n");
    }
    if (!(fn_8001A270() & 0x4000)) {
        fn_800317D0();
        fn_800209C8("L1 d-caches initialized\n");
    }
    if (!(fn_8001A280() & 0x80000000)) {
        u32 state = fn_8001A260();
        __sync();
        fn_8001A268(0x30);
        __sync();
        __sync();
        fn_8001A288(fn_8001A280() & 0x7FFFFFFF);
        __sync();
        fn_80031B4C();
        fn_8001A268(state);
        fn_8001A288((fn_8001A280() | 0x80000000) & ~0x200000);
        fn_800209C8("L2 cache initialized\n");
    }
    fn_800327A0(1, fn_80031BE4);
    fn_800209C8("Locked cache machine check handler installed\n");
}
}
