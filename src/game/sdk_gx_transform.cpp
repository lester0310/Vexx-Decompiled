// Vexx (GJXP51) - Dolphin SDK: graphics transforms
// Range: 0x8002EE64 - 0x8002F458
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
void fn_8002EFB0(const f32* matrix, volatile GxPipe* pipe);
void fn_8002EFE4(const f32* matrix, volatile GxPipe* pipe);
void fn_8002F018(const f32* matrix, volatile GxPipe* pipe);
void fn_8002F3D4(int attribute);
void fn_8002FE4C(f32 nearest, f32 side);

// 0x8002EE64
void fn_8002EE64(const f32 matrix[4][4], int type) {
    gx->projectionType = type;
    gx->projection[0] = matrix[0][0];
    gx->projection[2] = matrix[1][1];
    gx->projection[4] = matrix[2][2];
    gx->projection[5] = matrix[2][3];
    if (type == 1) {
        gx->projection[1] = matrix[0][3];
        gx->projection[3] = matrix[1][3];
    } else {
        gx->projection[1] = matrix[0][2];
        gx->projection[3] = matrix[1][2];
    }
    gxPipe.b = 0x10;
    gxPipe.w = 0x61020;
    gxPipe.f = gx->projection[0];
    gxPipe.f = gx->projection[1];
    gxPipe.f = gx->projection[2];
    gxPipe.f = gx->projection[3];
    gxPipe.f = gx->projection[4];
    gxPipe.f = gx->projection[5];
    gxPipe.w = gx->projectionType;
    gx->bpSent = 1;
}

// 0x8002EF38
void fn_8002EF38(f32* values) {
    values[0] = (f32)(u32)gx->projectionType;
    values[1] = gx->projection[0];
    values[2] = gx->projection[1];
    values[3] = gx->projection[2];
    values[4] = gx->projection[3];
    values[5] = gx->projection[4];
    values[6] = gx->projection[5];
}

// 0x8002EFB0: assembly in retail (paired singles)

// 0x8002EFE4: assembly in retail (paired singles)

// 0x8002F018: assembly in retail (paired singles)

#pragma peephole off // CodeWarrior leaves it off after an assembly function
// 0x8002F03C
void fn_8002F03C(const f32* matrix, u32 id) {
    u32 address;
    address = id * 4;
    gxPipe.b = 0x10;
    gxPipe.w = address | 0xB0000;
    fn_8002EFB0(matrix, &gxPipe);
}

// 0x8002F078
void fn_8002F078(const f32* matrix, u32 id) {
    u32 address;
    address = id * 3 + 0x400;
    gxPipe.b = 0x10;
    gxPipe.w = address | 0x80000;
    fn_8002EFE4(matrix, &gxPipe);
}

// 0x8002F0B8
void fn_8002F0B8(u32 id) {
    SET_FIELD(gx->matrixIndexA, 6, 0, id);
    fn_8002F3D4(0);
}

// 0x8002F0F4
void fn_8002F0F4(const f32* matrix, u32 id, int type) {
    u32 address;
    u32 count;
    if (id >= 64)
        address = (id - 64) * 4 + 0x500;
    else
        address = id * 4;
    count = (type == 1) ? 8 : 12;
    gxPipe.b = 0x10;
    gxPipe.w = address | ((count - 1) << 16);
    if (type == 0)
        fn_8002EFB0(matrix, &gxPipe);
    else
        fn_8002F018(matrix, &gxPipe);
}

// 0x8002F178: viewport
void fn_8002F178(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest, u32 field) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 lowest;
    f32 highest;
    if (field == 0)
        top -= 0.5f;
    sx = width / 2.0f;
    sy = -height / 2.0f;
    ox = 342.0f + (left + width / 2.0f);
    oy = 342.0f + (top + height / 2.0f);
    lowest = 16777215.0f * nearest;
    highest = 16777215.0f * farthest;
    sz = highest - lowest;
    oz = highest;
    gx->viewport[0] = left;
    gx->viewport[1] = top;
    gx->viewport[2] = width;
    gx->viewport[3] = height;
    gx->viewport[4] = nearest;
    gx->viewport[5] = farthest;
    if (gx->rangeEnabled)
        fn_8002FE4C(nearest, gx->rangeSide);
    gxPipe.b = 0x10;
    gxPipe.w = 0x5101A;
    gxPipe.f = sx;
    gxPipe.f = sy;
    gxPipe.f = sz;
    gxPipe.f = ox;
    gxPipe.f = oy;
    gxPipe.f = oz;
    gx->bpSent = 1;
}

// 0x8002F294
void fn_8002F294(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest) {
    fn_8002F178(left, top, width, height, nearest, farthest, 1);
}

// 0x8002F2B8
void fn_8002F2B8(u32 left, u32 top, u32 width, u32 height) {
    u32 y0;
    u32 x0;
    u32 y1;
    u32 x1;
    y0 = top + 342;
    x0 = left + 342;
    y1 = y0 + height - 1;
    x1 = x0 + width - 1;
    SET_FIELD(gx->scissorTopLeft, 11, 0, y0);
    SET_FIELD(gx->scissorTopLeft, 11, 12, x0);
    SET_FIELD(gx->scissorBottomRight, 11, 0, y1);
    SET_FIELD(gx->scissorBottomRight, 11, 12, x1);
    SEND_PIXEL_REGISTER(gx->scissorTopLeft);
    SEND_PIXEL_REGISTER(gx->scissorBottomRight);
    gx->bpSent = 0;
}

// 0x8002F368
void fn_8002F368(int x, int y) {
    u32 value;
    u32 halfX;
    u32 halfY;
    value = 0;
    halfX = (u32)(x + 342) >> 1;
    halfY = (u32)(y + 342) >> 1;
    SET_FIELD(value, 10, 0, halfX);
    SET_FIELD(value, 10, 10, halfY);
    SET_FIELD(value, 8, 24, 0x59);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002F3AC
void fn_8002F3AC(int mode) {
    SEND_TRANSFORM_REGISTER(0x1005, mode);
    gx->bpSent = 1;
}

// 0x8002F3D4
void fn_8002F3D4(int attribute) {
    if (attribute < 5) {
        gxPipe.b = 8;
        gxPipe.b = 0x30;
        gxPipe.w = gx->matrixIndexA;
        SEND_TRANSFORM_REGISTER(0x1018, gx->matrixIndexA);
    } else {
        gxPipe.b = 8;
        gxPipe.b = 0x40;
        gxPipe.w = gx->matrixIndexB;
        SEND_TRANSFORM_REGISTER(0x1019, gx->matrixIndexB);
    }
    gx->bpSent = 1;
}
}
