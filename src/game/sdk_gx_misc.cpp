// Vexx (GJXP51) - Dolphin SDK: graphics synchronization and pixel engine
// Range: 0x8002A5B4 - 0x8002ABAC
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
typedef void (*TokenCallback)(u16 token);
typedef void (*FinishCallback)();
extern TokenCallback lbl_803204A0;
extern FinishCallback lbl_803204A4;
extern volatile u8 lbl_803204A8;        // the chip finished drawing
extern ThreadQueue lbl_803204AC;

// 0x8002A5B4
void GXSetMisc(int token, u32 value) {
    switch (token) {
    case 1:
        gx->vertexCount = (u16)value;
        gx->noVertices = !gx->vertexCount;
        gx->bpSent = 1;
        if (gx->vertexCount)
            gx->dirty |= 8;
        break;
    case 2:
        gx->saveContext = (value != 0);
        break;
    case 0:
        break;
    }
}

// 0x8002A62C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXFlush() {
    if (gx->dirty)
        __GXSetDirtyState();
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    PPCSync();
}

static inline void waitTicks(u32 ticks) {
    s64 start;
    s64 now;
    start = OSGetTime();
    do {
        now = OSGetTime();
    } while (now - start <= ticks);
}

// 0x8002A688
// Name from the official library, identified by use; not in the PS2 symbols.
void GXAbortFrame() {
    __piReg[6] = 1;
    waitTicks(50);
    __piReg[6] = 0;
    waitTicks(5);
    __GXCleanGPFifo();
}

// 0x8002A754
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDrawSync(u16 token) {
    int enabled;
    u32 value;
    enabled = OSDisableInterrupts();
    value = token | 0x48000000;
    SEND_PIXEL_REGISTER(value);
    SET_FIELD(value, 16, 0, token);
    SET_FIELD(value, 8, 24, 0x47);
    SEND_PIXEL_REGISTER(value);
    GXFlush();
    OSRestoreInterrupts(enabled);
    gx->bpSent = 0;
}

// 0x8002A80C
// Name from the official library, identified by use; not in the PS2 symbols.
u16 GXReadDrawSync() { return __peReg[7]; }

static inline void askFinish() {
    int enabled;
    u32 value;
    enabled = OSDisableInterrupts();
    value = 0x45000002;
    SEND_PIXEL_REGISTER(value);
    GXFlush();
    lbl_803204A8 = 0;
    OSRestoreInterrupts(enabled);
}

static inline void waitFinish() {
    int enabled;
    enabled = OSDisableInterrupts();
    while (!lbl_803204A8)
        OSSleepThread(&lbl_803204AC);
    OSRestoreInterrupts(enabled);
}

// 0x8002A818
// Name from the official library, identified by use; not in the PS2 symbols.
void GXDrawDone() {
    askFinish();
    waitFinish();
}

// 0x8002A898
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPixModeSync() {
    SEND_PIXEL_REGISTER(gx->pixelControl);
    gx->bpSent = 0;
}

// 0x8002A8BC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXTexModeSync() {
    SEND_PIXEL_REGISTER(0x63000000);
    gx->bpSent = 0;
}

// 0x8002A8E0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeAlphaMode(int function, u8 threshold) {
    u32 value;
    value = (function << 8) | threshold;
    __peReg[3] = (u16)value;
}

// 0x8002A8F4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeAlphaRead(int mode) {
    u32 value;
    value = 0;
    SET_FIELD(value, 2, 0, mode);
    SET_FIELD(value, 1, 2, 1);
    __peReg[4] = (u16)value;
}

// 0x8002A908
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeAlphaUpdate(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 4, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A924
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeBlendMode(int type, int source, int destination, int operation) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 0, type == 1 || type == 3);
    SET_FIELD(value, 1, 11, type == 3);
    SET_FIELD(value, 1, 1, type == 2);
    SET_FIELD(value, 4, 12, operation);
    SET_FIELD(value, 3, 8, source);
    SET_FIELD(value, 3, 5, destination);
    SET_FIELD(value, 8, 24, 0x41);
    __peReg[1] = (u16)value;
}

// 0x8002A9AC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeColorUpdate(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 3, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A9C8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeDstAlpha(u8 enable, u8 alpha) {
    u32 value;
    value = 0;
    SET_FIELD(value, 8, 0, alpha);
    SET_FIELD(value, 1, 8, enable);
    __peReg[2] = (u16)value;
}

// 0x8002A9DC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeDither(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 2, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A9F8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXPokeZMode(u8 compare, int function, u8 update) {
    u32 value;
    value = 0;
    SET_FIELD(value, 1, 0, compare);
    SET_FIELD(value, 3, 1, function);
    SET_FIELD(value, 1, 4, update);
    __peReg[0] = (u16)value;
}

// 0x8002AA20
// Name from the official library, identified by use; not in the PS2 symbols.
static void GXTokenInterruptHandler(s16, Context* context) {
    u16 token;
    Context callbackContext;
    u32 value;
    token = __peReg[7];
    if (lbl_803204A0) {
        OSClearContext(&callbackContext);
        OSSetCurrentContext(&callbackContext);
        lbl_803204A0(token);
        OSClearContext(&callbackContext);
        OSSetCurrentContext(context);
    }
    value = __peReg[5];
    SET_FIELD(value, 1, 2, 1);
    __peReg[5] = (u16)value;
}

// 0x8002AAA8
// Name from the official library, identified by use; not in the PS2 symbols.
static void GXFinishInterruptHandler(s16, Context* context) {
    Context callbackContext;
    u32 value;
    value = __peReg[5];
    SET_FIELD(value, 1, 3, 1);
    __peReg[5] = (u16)value;
    lbl_803204A8 = 1;
    if (lbl_803204A4) {
        OSClearContext(&callbackContext);
        OSSetCurrentContext(&callbackContext);
        lbl_803204A4();
        OSClearContext(&callbackContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&lbl_803204AC);
}

// 0x8002AB2C
void __GXPEInit() {
    u32 value;
    __OSSetInterruptHandler(18, GXTokenInterruptHandler);
    __OSSetInterruptHandler(19, GXFinishInterruptHandler);
    OSInitThreadQueue(&lbl_803204AC);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    value = __peReg[5];
    SET_FIELD(value, 1, 2, 1);
    SET_FIELD(value, 1, 3, 1);
    SET_FIELD(value, 1, 0, 1);
    SET_FIELD(value, 1, 1, 1);
    __peReg[5] = (u16)value;
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A1338[] = "GXMisc.c";
char lbl_802A1344[] = "GXCompressZ16: Invalid Z format\n";
char lbl_802A1368[] = "GXDecompressZ16: Invalid Z format\n";
}
