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
void fn_8002A62C() {
    if (gx->dirty)
        fn_8002ABAC();
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    fn_8001A298();
}

static inline void waitTicks(u32 ticks) {
    s64 start;
    s64 now;
    start = x_GetTimerTicks__Fv();
    do {
        now = x_GetTimerTicks__Fv();
    } while (now - start <= ticks);
}

// 0x8002A688
void fn_8002A688() {
    __piReg[6] = 1;
    waitTicks(50);
    __piReg[6] = 0;
    waitTicks(5);
    fn_800288CC();
}

// 0x8002A754
void fn_8002A754(u16 token) {
    int enabled;
    u32 value;
    enabled = fn_80032A14();
    value = token | 0x48000000;
    SEND_PIXEL_REGISTER(value);
    SET_FIELD(value, 16, 0, token);
    SET_FIELD(value, 8, 24, 0x47);
    SEND_PIXEL_REGISTER(value);
    fn_8002A62C();
    fn_80032A3C(enabled);
    gx->bpSent = 0;
}

// 0x8002A80C
u16 fn_8002A80C() { return __peReg[7]; }

static inline void askFinish() {
    int enabled;
    u32 value;
    enabled = fn_80032A14();
    value = 0x45000002;
    SEND_PIXEL_REGISTER(value);
    fn_8002A62C();
    lbl_803204A8 = 0;
    fn_80032A3C(enabled);
}

static inline void waitFinish() {
    int enabled;
    enabled = fn_80032A14();
    while (!lbl_803204A8)
        fn_8003531C(&lbl_803204AC);
    fn_80032A3C(enabled);
}

// 0x8002A818
void fn_8002A818() {
    askFinish();
    waitFinish();
}

// 0x8002A898
void fn_8002A898() {
    SEND_PIXEL_REGISTER(gx->pixelControl);
    gx->bpSent = 0;
}

// 0x8002A8BC
void fn_8002A8BC() {
    SEND_PIXEL_REGISTER(0x63000000);
    gx->bpSent = 0;
}

// 0x8002A8E0
void fn_8002A8E0(int function, u8 threshold) {
    u32 value;
    value = (function << 8) | threshold;
    __peReg[3] = (u16)value;
}

// 0x8002A8F4
void fn_8002A8F4(int mode) {
    u32 value;
    value = 0;
    SET_FIELD(value, 2, 0, mode);
    SET_FIELD(value, 1, 2, 1);
    __peReg[4] = (u16)value;
}

// 0x8002A908
void fn_8002A908(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 4, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A924
void fn_8002A924(int type, int source, int destination, int operation) {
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
void fn_8002A9AC(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 3, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A9C8
void fn_8002A9C8(u8 enable, u8 alpha) {
    u32 value;
    value = 0;
    SET_FIELD(value, 8, 0, alpha);
    SET_FIELD(value, 1, 8, enable);
    __peReg[2] = (u16)value;
}

// 0x8002A9DC
void fn_8002A9DC(u8 enable) {
    u32 value;
    value = __peReg[1];
    SET_FIELD(value, 1, 2, enable);
    __peReg[1] = (u16)value;
}

// 0x8002A9F8
void fn_8002A9F8(u8 compare, int function, u8 update) {
    u32 value;
    value = 0;
    SET_FIELD(value, 1, 0, compare);
    SET_FIELD(value, 3, 1, function);
    SET_FIELD(value, 1, 4, update);
    __peReg[0] = (u16)value;
}

// 0x8002AA20
static void fn_8002AA20(s16, Context* context) {
    u16 token;
    Context callbackContext;
    u32 value;
    token = __peReg[7];
    if (lbl_803204A0) {
        fn_8003225C(&callbackContext);
        fn_80032094(&callbackContext);
        lbl_803204A0(token);
        fn_8003225C(&callbackContext);
        fn_80032094(context);
    }
    value = __peReg[5];
    SET_FIELD(value, 1, 2, 1);
    __peReg[5] = (u16)value;
}

// 0x8002AAA8
static void fn_8002AAA8(s16, Context* context) {
    Context callbackContext;
    u32 value;
    value = __peReg[5];
    SET_FIELD(value, 1, 3, 1);
    __peReg[5] = (u16)value;
    lbl_803204A8 = 1;
    if (lbl_803204A4) {
        fn_8003225C(&callbackContext);
        fn_80032094(&callbackContext);
        lbl_803204A4();
        fn_8003225C(&callbackContext);
        fn_80032094(context);
    }
    fn_80035408(&lbl_803204AC);
}

// 0x8002AB2C
void __GXPEInit() {
    u32 value;
    fn_80032A60(18, fn_8002AA20);
    fn_80032A60(19, fn_8002AAA8);
    fn_80034838(&lbl_803204AC);
    fn_80032E64(0x2000);
    fn_80032E64(0x1000);
    value = __peReg[5];
    SET_FIELD(value, 1, 2, 1);
    SET_FIELD(value, 1, 3, 1);
    SET_FIELD(value, 1, 0, 1);
    SET_FIELD(value, 1, 1, 1);
    __peReg[5] = (u16)value;
}
}
