// Vexx (GJXP51) - Dolphin OS: caches
// Range: 0x800317D0 - 0x80031E38
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// Everything up to fn_80031A64, and fn_80031B34, is hand-written assembly in retail.
void fn_800317D0() { fn_8001A278(fn_8001A270() | 0x4000); }
void fn_800317E4(void*, u32) {}
void fn_80031814(void* address, u32 size) { fn_8003187C(address, size); }
void fn_80031848(void*, u32) {}
void fn_8003187C(void*, u32) {}
void fn_800318AC(void*, u32) {}
void fn_800318DC(void*, u32) {}
void fn_80031914() { fn_8001A278(fn_8001A270() | 0x800); }
void fn_80031924() { fn_8001A278(fn_8001A270() | 0x8000); }
void fn_80031938() {}

// 0x80031A04: enables the locked cache
void fn_80031A04() {
    int enabled = fn_80032A14();
    fn_80031938();
    fn_80032A3C(enabled);
}

void fn_80031A3C() {
    fn_800317E4((void*)0xE0000000, 512 * 32);
    PPCMthid2(Clear__17CRealTimeProfilerFv() & ~0x10000000);
}
void fn_80031A64(void*, void*, u32) {}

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

void fn_80031B34(u32 length) {
    while ((Clear__17CRealTimeProfilerFv() >> 24 & 15) > length)
        ;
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
