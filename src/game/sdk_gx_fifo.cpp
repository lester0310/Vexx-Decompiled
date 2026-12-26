// Vexx (GJXP51) - Dolphin SDK: graphics fifo
// Range: 0x8002817C - 0x80028C90
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
typedef void (*BreakpointCallback)();
GxFifo* CPUFifo;            // the CPU writes here
GxFifo* GPFifo;            // the graphics chip reads here
Thread* __GXCurrentThread;            // the thread that draws
u8 CPGPLinked;                 // both are the same fifo
int GXOverflowSuspendInProgress;                // the drawing thread sleeps
BreakpointCallback BreakPointCB;
u32 __GXOverflowCount;                // times the fifo filled up
void* __GXCurrentBP;              // breakpoint

static void __GXFifoReadEnable();
static void __GXFifoReadDisable();
static void __GXFifoLink(u8 link);
static void __GXWriteFifoIntEnable(u8 high, u8 low);
static void __GXWriteFifoIntReset(u8 high, u8 low);

#define UPDATE_CP_ENABLE() (__cpReg[1] = (u16)gx->cpEnable)
#define PHYSICAL(address) ((u32)(address) & 0x3FFFFFFF)

// 0x8002817C
// Name from the official library, identified by use; not in the PS2 symbols.
static void GXCPInterruptHandler(s16, Context* context) {
    Context callbackContext;
    gx->cpStatus = __cpReg[0];
    if (((gx->cpEnable >> 3) & 1) && ((gx->cpStatus >> 1) & 1)) {
        OSResumeThread(__GXCurrentThread);
        GXOverflowSuspendInProgress = 0;
        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
    }
    if (((gx->cpEnable >> 2) & 1) && (gx->cpStatus & 1)) {
        ++__GXOverflowCount;
        __GXWriteFifoIntEnable(0, 1);
        __GXWriteFifoIntReset(1, 0);
        GXOverflowSuspendInProgress = 1;
        OSSuspendThread(__GXCurrentThread);
    }
    if (((gx->cpEnable >> 5) & 1) && ((gx->cpStatus >> 4) & 1)) {
        SET_FIELD(gx->cpEnable, 1, 5, 0);
        UPDATE_CP_ENABLE();
        if (BreakPointCB) {
            OSClearContext(&callbackContext);
            OSSetCurrentContext(&callbackContext);
            BreakPointCB();
            OSClearContext(&callbackContext);
            OSSetCurrentContext(context);
        }
    }
}

// 0x800282B8
void GXInitFifoBase(GxFifo* fifo, void* base, u32 size) {
    fifo->base = base;
    fifo->top = (u8*)base + size - 4;
    fifo->size = size;
    fifo->count = 0;
    GXInitFifoLimits(fifo, size - 0x4000, (size >> 1) & ~31);
    GXInitFifoPtrs(fifo, base, base);
}

// 0x80028324
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitFifoPtrs(GxFifo* fifo, void* read, void* write) {
    int enabled;
    s32 count;
    enabled = OSDisableInterrupts();
    fifo->read = read;
    fifo->write = write;
    count = (u8*)write - (u8*)read;
    fifo->count = count;
    if (fifo->count < 0)
        fifo->count += fifo->size;
    OSRestoreInterrupts(enabled);
}

// 0x80028394
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitFifoLimits(GxFifo* fifo, u32 high, u32 low) {
    fifo->highWatermark = high;
    fifo->lowWatermark = low;
}

// 0x800283A0
void GXSetCPUFifo(GxFifo* fifo) {
    int enabled;
    u32 value;
    enabled = OSDisableInterrupts();
    CPUFifo = fifo;
    if (fifo == GPFifo) {
        __piReg[3] = PHYSICAL(fifo->base);
        __piReg[4] = PHYSICAL(fifo->top);
        value = (u32)fifo->write & 0x3FFFFFE0;
        SET_FIELD(value, 1, 26, 0);
        __piReg[5] = value;
        CPGPLinked = 1;
        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        if (CPGPLinked) {
            __GXFifoLink(0);
            CPGPLinked = 0;
        }
        __GXWriteFifoIntEnable(0, 0);
        __piReg[3] = PHYSICAL(fifo->base);
        __piReg[4] = PHYSICAL(fifo->top);
        value = (u32)fifo->write & 0x3FFFFFE0;
        SET_FIELD(value, 1, 26, 0);
        __piReg[5] = value;
    }
    __sync();
    OSRestoreInterrupts(enabled);
}

// 0x800284B0
void GXSetGPFifo(GxFifo* fifo) {
    int enabled;
    enabled = OSDisableInterrupts();
    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);
    GPFifo = fifo;
    __cpReg[16] = (u16)(u32)fifo->base;
    __cpReg[18] = (u16)(u32)fifo->top;
    __cpReg[24] = (u16)fifo->count;
    __cpReg[26] = (u16)(u32)fifo->write;
    __cpReg[28] = (u16)(u32)fifo->read;
    __cpReg[20] = (u16)fifo->highWatermark;
    __cpReg[22] = (u16)fifo->lowWatermark;
    __cpReg[17] = (u16)(PHYSICAL(fifo->base) >> 16);
    __cpReg[19] = (u16)(PHYSICAL(fifo->top) >> 16);
    __cpReg[25] = (u16)(fifo->count >> 16);
    __cpReg[27] = (u16)(PHYSICAL(fifo->write) >> 16);
    __cpReg[29] = (u16)(PHYSICAL(fifo->read) >> 16);
    __cpReg[21] = (u16)(fifo->highWatermark >> 16);
    __cpReg[23] = (u16)(fifo->lowWatermark >> 16);
    __sync();
    if (CPUFifo == GPFifo) {
        CPGPLinked = 1;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        CPGPLinked = 0;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }
    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

// 0x80028628
// Name from the official library, identified by use; not in the PS2 symbols.
void GXGetFifoPtrs(GxFifo* fifo, void** read, void** write) {
    u32 address;
    if (fifo == CPUFifo)
        fifo->write = (void*)((__piReg[5] & ~0x04000000) + 0x80000000);
    if (fifo == GPFifo) {
        address = ((u32)__cpReg[29] << 16) | __cpReg[28];
        fifo->read = (void*)(address + 0x80000000);
        fifo->count = (s32)(((u32)__cpReg[25] << 16) | __cpReg[24]);
    } else {
        fifo->count = (u8*)fifo->write - (u8*)fifo->read;
        if (fifo->count < 0)
            fifo->count += fifo->size;
    }
    *read = fifo->read;
    *write = fifo->write;
}

// 0x800286C0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXEnableBreakPt(void* breakpoint) {
    int enabled;
    enabled = OSDisableInterrupts();
    __GXFifoReadDisable();
    __cpReg[30] = (u16)(u32)breakpoint;
    __cpReg[31] = (u16)(PHYSICAL(breakpoint) >> 16);
    SET_FIELD(gx->cpEnable, 1, 1, 1);
    SET_FIELD(gx->cpEnable, 1, 5, 1);
    UPDATE_CP_ENABLE();
    __GXCurrentBP = breakpoint;
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

// 0x80028758
void __GXFifoInit() {
    __OSSetInterruptHandler(17, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    GXOverflowSuspendInProgress = 0;
    CPUFifo = 0;
    GPFifo = 0;
}

// 0x800287A4
// Name from the official library, identified by use; not in the PS2 symbols.
static void __GXFifoReadEnable() {
    SET_FIELD(gx->cpEnable, 1, 0, 1);
    UPDATE_CP_ENABLE();
}

// 0x800287CC
// Name from the official library, identified by use; not in the PS2 symbols.
static void __GXFifoReadDisable() {
    SET_FIELD(gx->cpEnable, 1, 0, 0);
    UPDATE_CP_ENABLE();
}

// 0x800287F0
// Name from the official library, identified by use; not in the PS2 symbols.
static void __GXFifoLink(u8 link) {
    SET_FIELD(gx->cpEnable, 1, 4, link ? 1 : 0);
    UPDATE_CP_ENABLE();
}

// 0x80028834
// Name from the official library, identified by use; not in the PS2 symbols.
static void __GXWriteFifoIntEnable(u8 high, u8 low) {
    SET_FIELD(gx->cpEnable, 1, 2, high);
    SET_FIELD(gx->cpEnable, 1, 3, low);
    UPDATE_CP_ENABLE();
}

// 0x80028880
// Name from the official library, identified by use; not in the PS2 symbols.
static void __GXWriteFifoIntReset(u8 high, u8 low) {
    SET_FIELD(gx->cpClear, 1, 0, high);
    SET_FIELD(gx->cpClear, 1, 1, low);
    __cpReg[2] = (u16)gx->cpClear;
}

static inline void* fifoBase(GxFifo* fifo) { return fifo->base; }

// 0x800288CC: empties the fifo after an abort
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXCleanGPFifo() {
    GxFifo* gp;
    GxFifo* cpu;
    GxFifo empty;
    void* base;
    gp = GXGetGPFifo();
    cpu = GXGetCPUFifo();
    base = fifoBase(gp);
    empty = *gp;
    GXInitFifoPtrs(&empty, base, base);
    GXSetGPFifo(&empty);
    if (cpu == gp)
        GXSetCPUFifo(&empty);
    GXInitFifoPtrs(gp, base, base);
    GXSetGPFifo(gp);
    if (cpu == gp)
        GXSetCPUFifo(cpu);
}

// 0x800289C8
GxFifo* GXGetCPUFifo() { return CPUFifo; }

// 0x800289D0
// Name from the official library, identified by use; not in the PS2 symbols.
GxFifo* GXGetGPFifo() { return GPFifo; }

// 0x800289D8: sends the write pipe to another address
// Name from the official library, identified by use; not in the PS2 symbols.
volatile void* GXRedirectWriteGatherPipe(void* address) {
    int enabled;
    u32 value;
    enabled = OSDisableInterrupts();
    GXFlush();
    while (PPCMfwpar() & 1)
        ;
    PPCMtwpar(0x0C008000);
    if (CPGPLinked) {
        __GXFifoLink(0);
        __GXWriteFifoIntEnable(0, 0);
    }
    CPUFifo->write = (void*)((__piReg[5] & ~0x04000000) + 0x80000000);
    __piReg[3] = 0;
    __piReg[4] = 0x04000000;
    value = 0;
    SET_FIELD(value, 21, 5, PHYSICAL(address) >> 5);
    SET_FIELD(value, 1, 26, 0);
    __piReg[5] = value;
    __sync();
    OSRestoreInterrupts(enabled);
    return (volatile void*)0xCC008000;
}

// 0x80028ADC: sends the write pipe to the fifo again
// Name from the official library, identified by use; not in the PS2 symbols.
void GXRestoreWriteGatherPipe() {
    int enabled;
    u32 value;
    u32 i;
    enabled = OSDisableInterrupts();
    for (i = 0; i < 31; i++)
        gxPipe.b = 0;
    PPCSync();
    while (PPCMfwpar() & 1)
        ;
    PPCMtwpar(0x0C008000);
    __piReg[3] = PHYSICAL(CPUFifo->base);
    __piReg[4] = PHYSICAL(CPUFifo->top);
    value = (u32)CPUFifo->write & 0x3FFFFFE0;
    SET_FIELD(value, 1, 26, 0);
    __piReg[5] = value;
    if (CPGPLinked) {
        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    }
    __sync();
    OSRestoreInterrupts(enabled);
}
}
