// Vexx (GJXP51) - Dolphin SDK: graphics indirect textures
// Range: 0x8002D614 - 0x8002DCE4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"
#include "game/sdk_leftover_data.hpp"

extern "C" {

// 0x8002D614: indirect lookup of a stage
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevIndirect(int stage, int source, int format, int bias, int matrix, int wrapS, int wrapT, u8 addPrevious, u8 plainLevel, int alpha) {
    u32 value;
    value = 0;
    SET_FIELD(value, 2, 0, source);
    SET_FIELD(value, 2, 2, format);
    SET_FIELD(value, 3, 4, bias);
    SET_FIELD(value, 2, 7, alpha);
    SET_FIELD(value, 4, 9, matrix);
    SET_FIELD(value, 3, 13, wrapS);
    SET_FIELD(value, 3, 16, wrapT);
    SET_FIELD(value, 1, 19, plainLevel);
    SET_FIELD(value, 1, 20, addPrevious);
    SET_FIELD(value, 8, 24, stage + 16);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002D6B0: indirect texture matrix
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetIndTexMtx(int id, const f32 matrix[2][3], s8 scale) {
    u32 value;
    u32 index;
    int fixed[6];
    switch (id) {
    case 1:
    case 2:
    case 3:
        index = id - 1;
        break;
    case 5:
    case 6:
    case 7:
        index = id - 5;
        break;
    case 9:
    case 10:
    case 11:
        index = id - 9;
        break;
    default:
        index = 0;
        break;
    }
    scale += 17;
    fixed[0] = (int)(1024.0f * matrix[0][0]);
    fixed[1] = (int)(1024.0f * matrix[1][0]);
    value = 0;
    SET_FIELD(value, 11, 0, fixed[0] & 0x7FF);
    SET_FIELD(value, 11, 11, fixed[1] & 0x7FF);
    SET_FIELD(value, 2, 22, scale & 3);
    SET_FIELD(value, 8, 24, index * 3 + 6);
    SEND_PIXEL_REGISTER(value);
    fixed[2] = (int)(1024.0f * matrix[0][1]);
    fixed[3] = (int)(1024.0f * matrix[1][1]);
    value = 0;
    SET_FIELD(value, 11, 0, fixed[2] & 0x7FF);
    SET_FIELD(value, 11, 11, fixed[3] & 0x7FF);
    SET_FIELD(value, 2, 22, (scale >> 2) & 3);
    SET_FIELD(value, 8, 24, index * 3 + 7);
    SEND_PIXEL_REGISTER(value);
    fixed[4] = (int)(1024.0f * matrix[0][2]);
    fixed[5] = (int)(1024.0f * matrix[1][2]);
    value = 0;
    SET_FIELD(value, 11, 0, fixed[4] & 0x7FF);
    SET_FIELD(value, 11, 11, fixed[5] & 0x7FF);
    SET_FIELD(value, 2, 22, (scale >> 4) & 3);
    SET_FIELD(value, 8, 24, index * 3 + 8);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002D810
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetIndTexCoordScale(int stage, int scaleS, int scaleT) {
    switch (stage) {
    case 0:
        SET_FIELD(gx->indirectScale0, 4, 0, scaleS);
        SET_FIELD(gx->indirectScale0, 4, 4, scaleT);
        SET_FIELD(gx->indirectScale0, 8, 24, 0x25);
        SEND_PIXEL_REGISTER(gx->indirectScale0);
        break;
    case 1:
        SET_FIELD(gx->indirectScale0, 4, 8, scaleS);
        SET_FIELD(gx->indirectScale0, 4, 12, scaleT);
        SET_FIELD(gx->indirectScale0, 8, 24, 0x25);
        SEND_PIXEL_REGISTER(gx->indirectScale0);
        break;
    case 2:
        SET_FIELD(gx->indirectScale1, 4, 0, scaleS);
        SET_FIELD(gx->indirectScale1, 4, 4, scaleT);
        SET_FIELD(gx->indirectScale1, 8, 24, 0x26);
        SEND_PIXEL_REGISTER(gx->indirectScale1);
        break;
    case 3:
        SET_FIELD(gx->indirectScale1, 4, 8, scaleS);
        SET_FIELD(gx->indirectScale1, 4, 12, scaleT);
        SET_FIELD(gx->indirectScale1, 8, 24, 0x26);
        SEND_PIXEL_REGISTER(gx->indirectScale1);
        break;
    }
    gx->bpSent = 0;
}

// 0x8002D9E4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetIndTexOrder(int stage, int coordinate, int map) {
    switch (stage) {
    case 0:
        SET_FIELD(gx->indirectOrder, 3, 0, map);
        SET_FIELD(gx->indirectOrder, 3, 3, coordinate);
        break;
    case 1:
        SET_FIELD(gx->indirectOrder, 3, 6, map);
        SET_FIELD(gx->indirectOrder, 3, 9, coordinate);
        break;
    case 2:
        SET_FIELD(gx->indirectOrder, 3, 12, map);
        SET_FIELD(gx->indirectOrder, 3, 15, coordinate);
        break;
    case 3:
        SET_FIELD(gx->indirectOrder, 3, 18, map);
        SET_FIELD(gx->indirectOrder, 3, 21, coordinate);
        break;
    }
    SEND_PIXEL_REGISTER(gx->indirectOrder);
    gx->dirty |= 3;
    gx->bpSent = 0;
}

// 0x8002DB1C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetNumIndStages(u8 count) {
    SET_FIELD(gx->generalMode, 3, 16, count);
    gx->dirty |= 6;
}

#pragma dont_inline on
// 0x8002DB48
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevDirect(int stage) {
    GXSetTevIndirect(stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// 0x8002DB90
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevIndWarp(int stage, int source, u8 isSigned, u8 replaces, int matrix) {
    int wrap;
    wrap = replaces ? 6 : 0;
    GXSetTevIndirect(stage, source, 0, isSigned ? 7 : 0, matrix, wrap, wrap, 0, 0, 0);
}

#pragma dont_inline reset

// 0x8002DBF4
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXUpdateBPMask() {
    u32 i;
    u32 map;
    u32 maps;
    u32 count;
    maps = 0;
    count = (gx->generalMode >> 16) & 7;
    for (i = 0; i < count; i++) {
        switch (i) {
        case 0:
            map = gx->indirectOrder & 7;
            break;
        case 1:
            map = (gx->indirectOrder >> 6) & 7;
            break;
        case 2:
            map = (gx->indirectOrder >> 12) & 7;
            break;
        case 3:
            map = (gx->indirectOrder >> 18) & 7;
            break;
        }
        maps |= 1 << map;
    }
    if ((gx->indirectMask & 0xFF) != maps) {
        SET_FIELD(gx->indirectMask, 8, 0, maps);
        SEND_PIXEL_REGISTER(gx->indirectMask);
        gx->bpSent = 0;
    }
}

// 0x8002DCC0
void __GXFlushTextureState() {
    SEND_PIXEL_REGISTER(gx->indirectMask);
    gx->bpSent = 0;
}
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
SDK_CONSTANT float lbl_80320964 = 0.0009765625f;
SDK_CONSTANT float lbl_80320968 = 0.0f;
SDK_CONSTANT double lbl_80320970 = 4503599627370496.0;             // the bias of an unsigned integer
