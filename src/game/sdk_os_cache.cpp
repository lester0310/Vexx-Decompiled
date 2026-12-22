// Vexx (GJXP51) - Dolphin OS: caches
// Range: 0x800317D0 - 0x80031E38
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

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
