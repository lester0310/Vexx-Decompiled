// Vexx (GJXP51) - Dolphin SDK: primitives
// Range: 0x8002ABAC - 0x8002AF8C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
// 0x8002ABAC
void fn_8002ABAC() {
    if (gx->dirty & 1)
        fn_8002D258();
    if (gx->dirty & 2)
        fn_8002DBF4();
    if (gx->dirty & 4)
        fn_8002AF68();
    if (gx->dirty & 8)
        fn_800294CC();
    if (gx->dirty & 0x10)
        fn_80029F1C();
    if (gx->dirty & 0x18)
        fn_80029520();
    gx->dirty = 0;
}

// 0x8002AC4C
void fn_8002AC4C(int primitive, int format, u16 count) {
    if (gx->dirty)
        fn_8002ABAC();
    if (*(u32*)&gx->noVertices == 0)
        fn_8002AD3C();
    gxPipe.b = (u8)(format | primitive);
    gxPipe.h = count;
}

// 0x8002AD3C
void fn_8002AD3C() {
    u32 i;
    u32 size;
    size = (u32)gx->vertexCount * gx->vertexSize;
    gxPipe.b = 0x98;
    gxPipe.h = gx->vertexCount;
    for (i = 0; i < size; i += 4)
        gxPipe.w = 0;
    gx->bpSent = 1;
}

// 0x8002ADC4
void fn_8002ADC4(u8 width, int offset) {
    SET_FIELD(gx->lineSize, 8, 0, width);
    SET_FIELD(gx->lineSize, 3, 16, offset);
    SEND_PIXEL_REGISTER(gx->lineSize);
    gx->bpSent = 0;
}

// 0x8002AE1C
void fn_8002AE1C(u8 size, int offset) {
    SET_FIELD(gx->lineSize, 8, 8, size);
    SET_FIELD(gx->lineSize, 3, 19, offset);
    SEND_PIXEL_REGISTER(gx->lineSize);
    gx->bpSent = 0;
}

// 0x8002AE70
void fn_8002AE70(int coordinate, u8 lines, u8 points) {
    SET_FIELD(gx->textureScaleS[coordinate], 1, 18, lines);
    SET_FIELD(gx->textureScaleS[coordinate], 1, 19, points);
    SEND_PIXEL_REGISTER(gx->textureScaleS[coordinate]);
    gx->bpSent = 0;
}

// 0x8002AED4
void fn_8002AED4(int mode) {
    int cull;
    switch (mode) {
    case 1:
        cull = 2;
        break;
    case 2:
        cull = 1;
        break;
    default:
        cull = mode;
        break;
    }
    SET_FIELD(gx->generalMode, 2, 14, cull);
    gx->dirty |= 4;
}

// 0x8002AF24
void fn_8002AF24(u8 enable) {
    SET_FIELD(gx->generalMode, 1, 19, enable);
    SEND_PIXEL_REGISTER(0xFE080000);
    SEND_PIXEL_REGISTER(gx->generalMode);
}

// 0x8002AF68
void fn_8002AF68() {
    SEND_PIXEL_REGISTER(gx->generalMode);
    gx->bpSent = 0;
}
}
