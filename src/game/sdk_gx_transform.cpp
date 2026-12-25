// Vexx (GJXP51) - Dolphin SDK: graphics transforms
// Range: 0x8002EE64 - 0x8002F458
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
void WriteMTXPS4x3(const f32* matrix, volatile GxPipe* pipe);
void WriteMTXPS3x3from3x4(const f32* matrix, volatile GxPipe* pipe);
void WriteMTXPS4x2(const f32* matrix, volatile GxPipe* pipe);
void __GXSetMatrixIndex(int attribute);
void __GXSetRange(f32 nearest, f32 side);

// 0.5, shared with a function that the linker removed
extern const f32 lbl_803209F8;

// 0x8002EE64
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetProjection(const f32 matrix[4][4], int type) {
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
// Name from the official library, identified by use; not in the PS2 symbols.
void GXGetProjectionv(f32* values) {
    values[0] = (f32)(u32)gx->projectionType;
    values[1] = gx->projection[0];
    values[2] = gx->projection[1];
    values[3] = gx->projection[2];
    values[4] = gx->projection[3];
    values[5] = gx->projection[4];
    values[6] = gx->projection[5];
}

// ASM EXCEPTION (docs/asm-exceptions.md): copies a matrix to the pipe with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void WriteMTXPS4x3(const f32* matrix, volatile GxPipe* pipe) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_st f1, 0x0(r4), 0, 0
    psq_st f2, 0x0(r4), 0, 0
    psq_st f3, 0x0(r4), 0, 0
    psq_st f4, 0x0(r4), 0, 0
    psq_st f5, 0x0(r4), 0, 0
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): copies a matrix to the pipe with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void WriteMTXPS3x3from3x4(const f32* matrix, volatile GxPipe* pipe) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    lfs f1, 0x8(r3)
    psq_l f2, 0x10(r3), 0, 0
    lfs f3, 0x18(r3)
    psq_l f4, 0x20(r3), 0, 0
    lfs f5, 0x28(r3)
    psq_st f0, 0x0(r4), 0, 0
    stfs f1, 0x0(r4)
    psq_st f2, 0x0(r4), 0, 0
    stfs f3, 0x0(r4)
    psq_st f4, 0x0(r4), 0, 0
    stfs f5, 0x0(r4)
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): copies a matrix to the pipe with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void WriteMTXPS4x2(const f32* matrix, volatile GxPipe* pipe) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_st f1, 0x0(r4), 0, 0
    psq_st f2, 0x0(r4), 0, 0
    psq_st f3, 0x0(r4), 0, 0
    blr
}

#pragma peephole off // CodeWarrior leaves it off after an assembly function
// 0x8002F03C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadPosMtxImm(const f32* matrix, u32 id) {
    u32 address;
    address = id * 4;
    gxPipe.b = 0x10;
    gxPipe.w = address | 0xB0000;
    WriteMTXPS4x3(matrix, &gxPipe);
}

// 0x8002F078
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadNrmMtxImm(const f32* matrix, u32 id) {
    u32 address;
    address = id * 3 + 0x400;
    gxPipe.b = 0x10;
    gxPipe.w = address | 0x80000;
    WriteMTXPS3x3from3x4(matrix, &gxPipe);
}

// 0x8002F0B8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetCurrentMtx(u32 id) {
    SET_FIELD(gx->matrixIndexA, 6, 0, id);
    __GXSetMatrixIndex(0);
}

// 0x8002F0F4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadTexMtxImm(const f32* matrix, u32 id, int type) {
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
        WriteMTXPS4x3(matrix, &gxPipe);
    else
        WriteMTXPS4x2(matrix, &gxPipe);
}

// 0x8002F178: viewport
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest, u32 field) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 lowest;
    f32 highest;
    if (field == 0)
        top -= lbl_803209F8;
    sx = width * lbl_803209F8;
    sy = -height * lbl_803209F8;
    ox = 342.0f + (left + width * lbl_803209F8);
    oy = 342.0f + (top + height * lbl_803209F8);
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
        __GXSetRange(nearest, gx->rangeSide);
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
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest) {
    GXSetViewportJitter(left, top, width, height, nearest, farthest, 1);
}

// 0x8002F2B8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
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
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetScissorBoxOffset(int x, int y) {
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
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetClipMode(int mode) {
    SEND_TRANSFORM_REGISTER(0x1005, mode);
    gx->bpSent = 1;
}

// 0x8002F3D4
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXSetMatrixIndex(int attribute) {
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
