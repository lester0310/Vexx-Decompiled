// Vexx (GJXP51) - Dolphin SDK: audio RAM (AR)
// Range: 0x8014ED48 - 0x8014F8D4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

typedef void (*TransferCallback)();

extern "C" {
extern TransferCallback lbl_80320670;   // called when a transfer ends
extern u32 lbl_80320674;                // size
extern u32 lbl_80320678;                // size of the internal memory
extern u32 lbl_8032067C;                // size of the expansion
extern u32 lbl_80320680;                // next free address
extern u32 lbl_80320684;                // free blocks
extern u32* lbl_80320688;               // block lengths
extern int lbl_8032068C;                // initialized

void fn_8001A298();
void* fn_8003C3E8(void* destination, int value, u32 length);
void fn_8014EF48(s16 interrupt, Context* context);
void fn_8014EFC0();

// 0x8014ED48: set the transfer callback
TransferCallback fn_8014ED48(TransferCallback callback) {
    TransferCallback previous = lbl_80320670;
    int enabled = fn_80032A14();
    lbl_80320670 = callback;
    fn_80032A3C(enabled);
    return previous;
}

// 0x8014ED8C: start a transfer
void fn_8014ED8C(u32 type, u32 mainAddress, u32 audioAddress, u32 length) {
    int enabled = fn_80032A14();
    dspInterface[16] = (dspInterface[16] & ~0x3FF) | (mainAddress >> 16);
    dspInterface[17] = (dspInterface[17] & ~0xFFE0) | (mainAddress & 0xFFFF);
    dspInterface[18] = (dspInterface[18] & ~0x3FF) | (audioAddress >> 16);
    dspInterface[19] = (dspInterface[19] & ~0xFFE0) | (audioAddress & 0xFFFF);
    dspInterface[20] = (dspInterface[20] & ~0x8000) | (type << 15);
    dspInterface[20] = (dspInterface[20] & ~0x3FF) | (length >> 16);
    dspInterface[21] = (dspInterface[21] & ~0xFFE0) | (length & 0xFFFF);
    fn_80032A3C(enabled);
}

// 0x8014EE7C: start the audio RAM and its allocator
u32 fn_8014EE7C(u32* lengths, u32 count) {
    if (lbl_8032068C == 1)
        return 0x4000;
    int enabled = fn_80032A14();
    lbl_80320670 = 0;
    fn_80032A60(6, fn_8014EF48);
    fn_80032E64(0x02000000);
    lbl_80320680 = 0x4000;
    lbl_80320684 = count;
    lbl_80320688 = lengths;
    dspInterface[13] = (dspInterface[13] & 0xFF) | (dspInterface[13] & ~0xFF);
    fn_8014EFC0();
    lbl_8032068C = 1;
    fn_80032A3C(enabled);
    return lbl_80320680;
}

// 0x8014EF38: first usable address
u32 fn_8014EF38() { return 0x4000; }

// 0x8014EF40: size of the audio RAM
u32 fn_8014EF40() { return lbl_80320674; }

// 0x8014EF48: a transfer ended
void fn_8014EF48(s16, Context* context) {
    Context exceptionContext;
    u16 control = dspInterface[5];
    dspInterface[5] = (control & ~0x88) | 0x20;
    fn_8003225C(&exceptionContext);
    fn_80032094(&exceptionContext);
    if (lbl_80320670)
        lbl_80320670();
    fn_8003225C(&exceptionContext);
    fn_80032094(context);
}

static inline void WaitForTransfer() {
    while (dspInterface[5] & 0x200)
        ;
}

static inline void ClearInterrupt() {
    u16 control = dspInterface[5];
    dspInterface[5] = (control & ~0x88) | 0x20;
}

static inline void WriteBlock(u32 mainAddress, u32 audioAddress, u32 length) {
    dspInterface[16] = (dspInterface[16] & ~0x3FF) | (u16)(mainAddress >> 16);
    dspInterface[17] = (dspInterface[17] & ~0xFFE0) | (u16)(mainAddress & 0xFFFF);
    dspInterface[18] = (dspInterface[18] & ~0x3FF) | (u16)(audioAddress >> 16);
    dspInterface[19] = (dspInterface[19] & ~0xFFE0) | (u16)(audioAddress & 0xFFFF);
    dspInterface[20] &= ~0x8000;
    dspInterface[20] = (dspInterface[20] & ~0x3FF) | (u16)(length >> 16);
    dspInterface[21] = (dspInterface[21] & ~0xFFE0) | (u16)(length & 0xFFFF);
    WaitForTransfer();
    ClearInterrupt();
}

static inline void ReadBlock(u32 mainAddress, u32 audioAddress, u32 length) {
    dspInterface[16] = (dspInterface[16] & ~0x3FF) | (u16)(mainAddress >> 16);
    dspInterface[17] = (dspInterface[17] & ~0xFFE0) | (u16)(mainAddress & 0xFFFF);
    dspInterface[18] = (dspInterface[18] & ~0x3FF) | (u16)(audioAddress >> 16);
    dspInterface[19] = (dspInterface[19] & ~0xFFE0) | (u16)(audioAddress & 0xFFFF);
    dspInterface[20] |= 0x8000;
    dspInterface[20] = (dspInterface[20] & ~0x3FF) | (u16)(length >> 16);
    dspInterface[21] = (dspInterface[21] & ~0xFFE0) | (u16)(length & 0xFFFF);
    WaitForTransfer();
    ClearInterrupt();
}

// 0x8014EFC0: find the size of the audio RAM and its expansion
void fn_8014EFC0() {
    u8 testSpace[64];
    u8 dummySpace[64];
    u8 bufferSpace[64];
    u32* test;
    u32* dummy;
    u32* buffer;
    u16 mode;
    u32 size;
    u32 i;

    while (!(dspInterface[11] & 1))
        ;
    size = lbl_80320678 = 0x01000000;
    dspInterface[9] = (dspInterface[9] & ~0x3F) | 0x23;
    mode = 3;
    test = (u32*)(((u32)testSpace + 31) & ~31);
    dummy = (u32*)(((u32)dummySpace + 31) & ~31);
    buffer = (u32*)(((u32)bufferSpace + 31) & ~31);
    for (i = 0; i < 8; i++) {
        test[i] = 0xDEADBEEF;
        dummy[i] = 0xBAD0BAD0;
    }
    fn_80031814(test, 32);
    fn_80031814(dummy, 32);
    lbl_8032067C = 0;
    WriteBlock((u32)dummy, size, 32);
    WriteBlock((u32)dummy, size + 0x200000, 32);
    WriteBlock((u32)dummy, size + 0x1000000, 32);
    WriteBlock((u32)dummy, size + 0x200, 32);
    WriteBlock((u32)dummy, size + 0x400000, 32);
    fn_8003C3E8(buffer, 0, 32);
    fn_80031814(buffer, 32);
    WriteBlock((u32)test, size, 32);
    fn_800317E4(buffer, 32);
    ReadBlock((u32)buffer, size, 32);
    fn_8001A298();
    if (buffer[0] == test[0]) {
        fn_8003C3E8(buffer, 0, 32);
        fn_80031814(buffer, 32);
        ReadBlock((u32)buffer, size + 0x200000, 32);
        fn_8001A298();
        if (buffer[0] == test[0]) {
            lbl_8032067C = 0x200000;
            size += 0x200000;
        } else {
            fn_8003C3E8(buffer, 0, 32);
            fn_80031814(buffer, 32);
            ReadBlock((u32)buffer, size + 0x1000000, 32);
            fn_8001A298();
            if (buffer[0] == test[0]) {
                lbl_8032067C = 0x400000;
                mode |= 8;
                size += 0x400000;
            } else {
                fn_8003C3E8(buffer, 0, 32);
                fn_80031814(buffer, 32);
                ReadBlock((u32)buffer, size + 0x200, 32);
                fn_8001A298();
                if (buffer[0] == test[0]) {
                    lbl_8032067C = 0x800000;
                    mode |= 0x10;
                    size += 0x800000;
                } else {
                    fn_8003C3E8(buffer, 0, 32);
                    fn_80031814(buffer, 32);
                    ReadBlock((u32)buffer, size + 0x400000, 32);
                    fn_8001A298();
                    if (buffer[0] == test[0]) {
                        lbl_8032067C = 0x1000000;
                        mode |= 0x18;
                        size += 0x1000000;
                    } else {
                        lbl_8032067C = 0x2000000;
                        mode |= 0x20;
                        size += 0x2000000;
                    }
                }
            }
        }
        dspInterface[9] = (dspInterface[9] & ~0x3F) | mode;
    }
    *(u32*)0xC00000D0 = size;           // low memory, uncached
    lbl_80320674 = size;
}
}
