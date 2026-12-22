// Vexx (GJXP51) - Dolphin SDK: graphics fifo
// Range: 0x8002817C - 0x80028C90
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
typedef void (*BreakpointCallback)();
extern GxFifo* lbl_80320480;            // the CPU writes here
extern GxFifo* lbl_80320484;            // the graphics chip reads here
extern Thread* lbl_80320488;            // the thread that draws
extern u8 lbl_8032048C;                 // both are the same fifo
extern int lbl_80320490;                // the drawing thread sleeps
extern BreakpointCallback lbl_80320494;
extern u32 lbl_80320498;                // times the fifo filled up
extern void* lbl_8032049C;              // breakpoint

static void fn_800287A4();
static void fn_800287CC();
static void fn_800287F0(u8 link);
static void fn_80028834(u8 high, u8 low);
static void fn_80028880(u8 high, u8 low);

#define UPDATE_CP_ENABLE() (__cpReg[1] = (u16)gx->cpEnable)
#define PHYSICAL(address) ((u32)(address) & 0x3FFFFFFF)

// 0x8002817C
static void fn_8002817C(s16, Context* context) {
    Context callbackContext;
    gx->cpStatus = __cpReg[0];
    if (((gx->cpEnable >> 3) & 1) && ((gx->cpStatus >> 1) & 1)) {
        fn_80034F24(lbl_80320488);
        lbl_80320490 = 0;
        fn_80028880(1, 1);
        fn_80028834(1, 0);
    }
    if (((gx->cpEnable >> 2) & 1) && (gx->cpStatus & 1)) {
        ++lbl_80320498;
        fn_80028834(0, 1);
        fn_80028880(1, 0);
        lbl_80320490 = 1;
        fn_800351AC(lbl_80320488);
    }
    if (((gx->cpEnable >> 5) & 1) && ((gx->cpStatus >> 4) & 1)) {
        SET_FIELD(gx->cpEnable, 1, 5, 0);
        UPDATE_CP_ENABLE();
        if (lbl_80320494) {
            fn_8003225C(&callbackContext);
            fn_80032094(&callbackContext);
            lbl_80320494();
            fn_8003225C(&callbackContext);
            fn_80032094(context);
        }
    }
}

// 0x800282B8
void GXInitFifoBase(GxFifo* fifo, void* base, u32 size) {
    fifo->base = base;
    fifo->top = (u8*)base + size - 4;
    fifo->size = size;
    fifo->count = 0;
    fn_80028394(fifo, size - 0x4000, (size >> 1) & ~31);
    fn_80028324(fifo, base, base);
}

// 0x80028324
void fn_80028324(GxFifo* fifo, void* read, void* write) {
    int enabled;
    s32 count;
    enabled = fn_80032A14();
    fifo->read = read;
    fifo->write = write;
    count = (u8*)write - (u8*)read;
    fifo->count = count;
    if (fifo->count < 0)
        fifo->count += fifo->size;
    fn_80032A3C(enabled);
}

// 0x80028394
void fn_80028394(GxFifo* fifo, u32 high, u32 low) {
    fifo->highWatermark = high;
    fifo->lowWatermark = low;
}

// 0x800283A0
void GXSetCPUFifo(GxFifo* fifo) {
    int enabled;
    u32 value;
    enabled = fn_80032A14();
    lbl_80320480 = fifo;
    if (fifo == lbl_80320484) {
        __piReg[3] = PHYSICAL(fifo->base);
        __piReg[4] = PHYSICAL(fifo->top);
        value = (u32)fifo->write & 0x3FFFFFE0;
        SET_FIELD(value, 1, 26, 0);
        __piReg[5] = value;
        lbl_8032048C = 1;
        fn_80028880(1, 1);
        fn_80028834(1, 0);
        fn_800287F0(1);
    } else {
        if (lbl_8032048C) {
            fn_800287F0(0);
            lbl_8032048C = 0;
        }
        fn_80028834(0, 0);
        __piReg[3] = PHYSICAL(fifo->base);
        __piReg[4] = PHYSICAL(fifo->top);
        value = (u32)fifo->write & 0x3FFFFFE0;
        SET_FIELD(value, 1, 26, 0);
        __piReg[5] = value;
    }
    __sync();
    fn_80032A3C(enabled);
}

// 0x800284B0
void GXSetGPFifo(GxFifo* fifo) {
    int enabled;
    enabled = fn_80032A14();
    fn_800287CC();
    fn_80028834(0, 0);
    lbl_80320484 = fifo;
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
    if (lbl_80320480 == lbl_80320484) {
        lbl_8032048C = 1;
        fn_80028834(1, 0);
        fn_800287F0(1);
    } else {
        lbl_8032048C = 0;
        fn_80028834(0, 0);
        fn_800287F0(0);
    }
    fn_80028880(1, 1);
    fn_800287A4();
    fn_80032A3C(enabled);
}

// 0x80028628
void fn_80028628(GxFifo* fifo, void** read, void** write) {
    u32 address;
    if (fifo == lbl_80320480)
        fifo->write = (void*)((__piReg[5] & ~0x04000000) + 0x80000000);
    if (fifo == lbl_80320484) {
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
void fn_800286C0(void* breakpoint) {
    int enabled;
    enabled = fn_80032A14();
    fn_800287CC();
    __cpReg[30] = (u16)(u32)breakpoint;
    __cpReg[31] = (u16)(PHYSICAL(breakpoint) >> 16);
    SET_FIELD(gx->cpEnable, 1, 1, 1);
    SET_FIELD(gx->cpEnable, 1, 5, 1);
    UPDATE_CP_ENABLE();
    lbl_8032049C = breakpoint;
    fn_800287A4();
    fn_80032A3C(enabled);
}

// 0x80028758
void __GXFifoInit() {
    fn_80032A60(17, fn_8002817C);
    fn_80032E64(0x4000);
    lbl_80320488 = fn_80034848();
    lbl_80320490 = 0;
    lbl_80320480 = 0;
    lbl_80320484 = 0;
}

// 0x800287A4
static void fn_800287A4() {
    SET_FIELD(gx->cpEnable, 1, 0, 1);
    UPDATE_CP_ENABLE();
}

// 0x800287CC
static void fn_800287CC() {
    SET_FIELD(gx->cpEnable, 1, 0, 0);
    UPDATE_CP_ENABLE();
}

// 0x800287F0
static void fn_800287F0(u8 link) {
    SET_FIELD(gx->cpEnable, 1, 4, link ? 1 : 0);
    UPDATE_CP_ENABLE();
}

// 0x80028834
static void fn_80028834(u8 high, u8 low) {
    SET_FIELD(gx->cpEnable, 1, 2, high);
    SET_FIELD(gx->cpEnable, 1, 3, low);
    UPDATE_CP_ENABLE();
}

// 0x80028880
static void fn_80028880(u8 high, u8 low) {
    SET_FIELD(gx->cpClear, 1, 0, high);
    SET_FIELD(gx->cpClear, 1, 1, low);
    __cpReg[2] = (u16)gx->cpClear;
}

static inline void* fifoBase(GxFifo* fifo) { return fifo->base; }

// 0x800288CC: empties the fifo after an abort
void fn_800288CC() {
    GxFifo* gp;
    GxFifo* cpu;
    GxFifo empty;
    void* base;
    gp = fn_800289D0();
    cpu = GXGetCPUFifo();
    base = fifoBase(gp);
    empty = *gp;
    fn_80028324(&empty, base, base);
    GXSetGPFifo(&empty);
    if (cpu == gp)
        GXSetCPUFifo(&empty);
    fn_80028324(gp, base, base);
    GXSetGPFifo(gp);
    if (cpu == gp)
        GXSetCPUFifo(cpu);
}

// 0x800289C8
GxFifo* GXGetCPUFifo() { return lbl_80320480; }

// 0x800289D0
GxFifo* fn_800289D0() { return lbl_80320484; }

// 0x800289D8: sends the write pipe to another address
volatile void* fn_800289D8(void* address) {
    int enabled;
    u32 value;
    enabled = fn_80032A14();
    fn_8002A62C();
    while (fn_8001A2C4() & 1)
        ;
    PPCMtwpar(0x0C008000);
    if (lbl_8032048C) {
        fn_800287F0(0);
        fn_80028834(0, 0);
    }
    lbl_80320480->write = (void*)((__piReg[5] & ~0x04000000) + 0x80000000);
    __piReg[3] = 0;
    __piReg[4] = 0x04000000;
    value = 0;
    SET_FIELD(value, 21, 5, PHYSICAL(address) >> 5);
    SET_FIELD(value, 1, 26, 0);
    __piReg[5] = value;
    __sync();
    fn_80032A3C(enabled);
    return (volatile void*)0xCC008000;
}

// 0x80028ADC: sends the write pipe to the fifo again
void fn_80028ADC() {
    int enabled;
    u32 value;
    u32 i;
    enabled = fn_80032A14();
    for (i = 0; i < 31; i++)
        gxPipe.b = 0;
    fn_8001A298();
    while (fn_8001A2C4() & 1)
        ;
    PPCMtwpar(0x0C008000);
    __piReg[3] = PHYSICAL(lbl_80320480->base);
    __piReg[4] = PHYSICAL(lbl_80320480->top);
    value = (u32)lbl_80320480->write & 0x3FFFFFE0;
    SET_FIELD(value, 1, 26, 0);
    __piReg[5] = value;
    if (lbl_8032048C) {
        fn_80028880(1, 1);
        fn_80028834(1, 0);
        fn_800287F0(1);
    }
    __sync();
    fn_80032A3C(enabled);
}
}
