// Vexx (GJXP51) - Dolphin SDK: audio RAM (AR)
// Range: 0x8014ED48 - 0x8014F8D4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

typedef void (*TransferCallback)();

extern "C" {
TransferCallback __AR_Callback;   // called when a transfer ends
u32 __AR_Size;                // size
u32 __AR_InternalSize;                // size of the internal memory
u32 __AR_ExpansionSize;                // size of the expansion
u32 __AR_StackPointer;                // next free address
u32 __AR_FreeBlocks;                // free blocks
u32* __AR_BlockLength;               // block lengths
int __AR_init_flag;                // initialized

void PPCSync();
void* memset(void* destination, int value, u32 length);
void __ARHandler(s16 interrupt, Context* context);
void __ARChecksize();

// 0x8014ED48: set the transfer callback
// Name from the official library, identified by use; not in the PS2 symbols.
TransferCallback ARRegisterDMACallback(TransferCallback callback) {
    TransferCallback previous = __AR_Callback;
    int enabled = OSDisableInterrupts();
    __AR_Callback = callback;
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x8014ED8C: start a transfer
// Name from the official library, identified by use; not in the PS2 symbols.
void ARStartDMA(u32 type, u32 mainAddress, u32 audioAddress, u32 length) {
    int enabled = OSDisableInterrupts();
    dspInterface[16] = (dspInterface[16] & ~0x3FF) | (mainAddress >> 16);
    dspInterface[17] = (dspInterface[17] & ~0xFFE0) | (mainAddress & 0xFFFF);
    dspInterface[18] = (dspInterface[18] & ~0x3FF) | (audioAddress >> 16);
    dspInterface[19] = (dspInterface[19] & ~0xFFE0) | (audioAddress & 0xFFFF);
    dspInterface[20] = (dspInterface[20] & ~0x8000) | (type << 15);
    dspInterface[20] = (dspInterface[20] & ~0x3FF) | (length >> 16);
    dspInterface[21] = (dspInterface[21] & ~0xFFE0) | (length & 0xFFFF);
    OSRestoreInterrupts(enabled);
}

// 0x8014EE7C: start the audio RAM and its allocator
// Name from the official library, identified by use; not in the PS2 symbols.
u32 ARInit(u32* lengths, u32 count) {
    if (__AR_init_flag == 1)
        return 0x4000;
    int enabled = OSDisableInterrupts();
    __AR_Callback = 0;
    __OSSetInterruptHandler(6, __ARHandler);
    __OSUnmaskInterrupts(0x02000000);
    __AR_StackPointer = 0x4000;
    __AR_FreeBlocks = count;
    __AR_BlockLength = lengths;
    dspInterface[13] = (dspInterface[13] & 0xFF) | (dspInterface[13] & ~0xFF);
    __ARChecksize();
    __AR_init_flag = 1;
    OSRestoreInterrupts(enabled);
    return __AR_StackPointer;
}

// 0x8014EF38: first usable address
// Name from the official library, identified by use; not in the PS2 symbols.
u32 ARGetBaseAddress() { return 0x4000; }

// 0x8014EF40: size of the audio RAM
// Name from the official library, identified by use; not in the PS2 symbols.
u32 ARGetSize() { return __AR_Size; }

// 0x8014EF48: a transfer ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARHandler(s16, Context* context) {
    Context exceptionContext;
    u16 control = dspInterface[5];
    dspInterface[5] = (control & ~0x88) | 0x20;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AR_Callback)
        __AR_Callback();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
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
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARChecksize() {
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
    size = __AR_InternalSize = 0x01000000;
    dspInterface[9] = (dspInterface[9] & ~0x3F) | 0x23;
    mode = 3;
    test = (u32*)(((u32)testSpace + 31) & ~31);
    dummy = (u32*)(((u32)dummySpace + 31) & ~31);
    buffer = (u32*)(((u32)bufferSpace + 31) & ~31);
    for (i = 0; i < 8; i++) {
        test[i] = 0xDEADBEEF;
        dummy[i] = 0xBAD0BAD0;
    }
    DCFlushRange(test, 32);
    DCFlushRange(dummy, 32);
    __AR_ExpansionSize = 0;
    WriteBlock((u32)dummy, size, 32);
    WriteBlock((u32)dummy, size + 0x200000, 32);
    WriteBlock((u32)dummy, size + 0x1000000, 32);
    WriteBlock((u32)dummy, size + 0x200, 32);
    WriteBlock((u32)dummy, size + 0x400000, 32);
    memset(buffer, 0, 32);
    DCFlushRange(buffer, 32);
    WriteBlock((u32)test, size, 32);
    DCInvalidateRange(buffer, 32);
    ReadBlock((u32)buffer, size, 32);
    PPCSync();
    if (buffer[0] == test[0]) {
        memset(buffer, 0, 32);
        DCFlushRange(buffer, 32);
        ReadBlock((u32)buffer, size + 0x200000, 32);
        PPCSync();
        if (buffer[0] == test[0]) {
            __AR_ExpansionSize = 0x200000;
            size += 0x200000;
        } else {
            memset(buffer, 0, 32);
            DCFlushRange(buffer, 32);
            ReadBlock((u32)buffer, size + 0x1000000, 32);
            PPCSync();
            if (buffer[0] == test[0]) {
                __AR_ExpansionSize = 0x400000;
                mode |= 8;
                size += 0x400000;
            } else {
                memset(buffer, 0, 32);
                DCFlushRange(buffer, 32);
                ReadBlock((u32)buffer, size + 0x200, 32);
                PPCSync();
                if (buffer[0] == test[0]) {
                    __AR_ExpansionSize = 0x800000;
                    mode |= 0x10;
                    size += 0x800000;
                } else {
                    memset(buffer, 0, 32);
                    DCFlushRange(buffer, 32);
                    ReadBlock((u32)buffer, size + 0x400000, 32);
                    PPCSync();
                    if (buffer[0] == test[0]) {
                        __AR_ExpansionSize = 0x1000000;
                        mode |= 0x18;
                        size += 0x1000000;
                    } else {
                        __AR_ExpansionSize = 0x2000000;
                        mode |= 0x20;
                        size += 0x2000000;
                    }
                }
            }
        }
        dspInterface[9] = (dspInterface[9] & ~0x3F) | mode;
    }
    *(u32*)0xC00000D0 = size;           // low memory, uncached
    __AR_Size = size;
}
}
