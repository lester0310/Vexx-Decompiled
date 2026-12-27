// Vexx (GJXP51) - Dolphin SDK: graphics pixel output and fog
// Range: 0x8002E71C - 0x8002EE64
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"
#include "game/sdk_math.hpp"
#include "game/sdk_leftover_data.hpp"

extern "C" {
u32 lbl_802A1E38[8] = {0, 1, 2, 3, 4, 4, 4, 5}; // pixel format numbers of the chip

// 0x8002E71C: fog
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetFog(int type, f32 start, f32 end, f32 nearest, f32 farthest, GxColor color) {
    u32 fog0;
    u32 fog1;
    u32 fog2;
    u32 fog3;
    u32 fogColor;
    f32 a;
    f32 b;
    f32 c;
    f32 mantissa;
    f32 scaled;
    f32 scaledC;
    u32 number;
    int exponent;
    int shift;
    int divisor;
    u32 bitsA;
    u32 bitsC;
    if (farthest == nearest || end == start) {
        a = 0.0f;
        b = 0.5f;
        c = 0.0f;
    } else {
        a = farthest * nearest / ((farthest - nearest) * (end - start));
        b = farthest / (farthest - nearest);
        c = start / (end - start);
    }
    mantissa = b;
    exponent = 0;
    while (mantissa > 1.0) {
        mantissa *= 0.5f;
        exponent++;
    }
    while (mantissa > 0.0f && mantissa < 0.5) {
        mantissa *= 2.0f;
        exponent--;
    }
    shift = exponent + 1;
    number = (u32)(8388638.0f * mantissa);
    divisor = 1 << shift;
    scaled = a / divisor;
    scaledC = c;
    fog1 = 0;
    SET_FIELD(fog1, 24, 0, number);
    SET_FIELD(fog1, 8, 24, 0xEF);
    fog2 = 0;
    SET_FIELD(fog2, 5, 0, shift);
    SET_FIELD(fog2, 8, 24, 0xF0);
    bitsC = *(u32*)&scaledC;
    fog3 = 0;
    SET_FIELD(fog3, 11, 0, (bitsC >> 12) & 0x7FF);
    SET_FIELD(fog3, 8, 11, (bitsC >> 23) & 0xFF);
    SET_FIELD(fog3, 1, 19, (bitsC >> 31) & 1);
    SET_FIELD(fog3, 3, 21, type);
    SET_FIELD(fog3, 8, 24, 0xF1);
    bitsA = *(u32*)&scaled;
    fog0 = 0;
    SET_FIELD(fog0, 11, 0, (bitsA >> 12) & 0x7FF);
    SET_FIELD(fog0, 8, 11, (bitsA >> 23) & 0xFF);
    SET_FIELD(fog0, 1, 19, (bitsA >> 31) & 1);
    SET_FIELD(fog0, 8, 24, 0xEE);
    fogColor = 0;
    SET_FIELD(fogColor, 8, 0, color.b);
    SET_FIELD(fogColor, 8, 8, color.g);
    SET_FIELD(fogColor, 8, 16, color.r);
    SET_FIELD(fogColor, 8, 24, 0xF2);
    SEND_PIXEL_REGISTER(fog0);
    SEND_PIXEL_REGISTER(fog1);
    SEND_PIXEL_REGISTER(fog2);
    SEND_PIXEL_REGISTER(fog3);
    SEND_PIXEL_REGISTER(fogColor);
    gx->bpSent = 0;
}

// 0x8002E8CC: fog correction toward the screen edges
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetFogRangeAdj(u8 enable, u16 center, const u16* table) {
    u32 i;
    u32 value;
    if (enable) {
        for (i = 0; i < 10; i += 2) {
            value = 0;
            SET_FIELD(value, 12, 0, table[i]);
            SET_FIELD(value, 12, 12, table[i + 1]);
            SET_FIELD(value, 8, 24, i / 2 + 0xE9);
            SEND_PIXEL_REGISTER(value);
        }
    }
    value = 0;
    SET_FIELD(value, 10, 0, center + 342);
    SET_FIELD(value, 1, 10, enable);
    SET_FIELD(value, 8, 24, 0xE8);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002E9CC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetBlendMode(int type, int source, int destination, int operation) {
    SET_FIELD(gx->blendMode, 1, 0, type == 1 || type == 3);
    SET_FIELD(gx->blendMode, 1, 11, type == 3);
    SET_FIELD(gx->blendMode, 1, 1, type == 2);
    SET_FIELD(gx->blendMode, 4, 12, operation);
    SET_FIELD(gx->blendMode, 3, 8, source);
    SET_FIELD(gx->blendMode, 3, 5, destination);
    SET_FIELD(gx->blendMode, 8, 24, 0x41);
    SEND_PIXEL_REGISTER(gx->blendMode);
    gx->bpSent = 0;
}

// 0x8002EAD0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetColorUpdate(u8 enable) {
    SET_FIELD(gx->blendMode, 1, 3, enable);
    SEND_PIXEL_REGISTER(gx->blendMode);
    gx->bpSent = 0;
}

// 0x8002EB10
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetAlphaUpdate(u8 enable) {
    SET_FIELD(gx->blendMode, 1, 4, enable);
    SEND_PIXEL_REGISTER(gx->blendMode);
    gx->bpSent = 0;
}

// 0x8002EB50
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetZMode(u8 enable, int compare, u8 update) {
    SET_FIELD(gx->depthMode, 1, 0, enable);
    SET_FIELD(gx->depthMode, 3, 1, compare);
    SET_FIELD(gx->depthMode, 1, 4, update);
    SEND_PIXEL_REGISTER(gx->depthMode);
    gx->bpSent = 0;
}

// 0x8002EBC8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetZCompLoc(u8 enable) {
    SET_FIELD(gx->pixelControl, 1, 6, enable);
    SEND_PIXEL_REGISTER(gx->pixelControl);
    gx->bpSent = 0;
}

// 0x8002EC08
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetPixelFmt(int format, int depthFormat) {
    u32 previous;
    previous = gx->pixelControl;
    SET_FIELD(gx->pixelControl, 3, 0, lbl_802A1E38[format]);
    SET_FIELD(gx->pixelControl, 3, 3, depthFormat);
    if (previous != gx->pixelControl) {
        SEND_PIXEL_REGISTER(gx->pixelControl);
        SET_FIELD(gx->generalMode, 1, 9, (u8)(format == 2 ? 1 : 0));
        gx->dirty |= 4;
    }
    if (lbl_802A1E38[format] == 4) {
        SET_FIELD(gx->destinationAlpha, 2, 9, (format - 4) & 3);
        SET_FIELD(gx->destinationAlpha, 8, 24, 0x42);
        SEND_PIXEL_REGISTER(gx->destinationAlpha);
    }
    gx->bpSent = 0;
}

// 0x8002ED18
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDither(u8 enable) {
    SET_FIELD(gx->blendMode, 1, 2, enable);
    SEND_PIXEL_REGISTER(gx->blendMode);
    gx->bpSent = 0;
}

// 0x8002ED58
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDstAlpha(u8 enable, u8 alpha) {
    SET_FIELD(gx->destinationAlpha, 8, 0, alpha);
    SET_FIELD(gx->destinationAlpha, 1, 8, enable);
    SEND_PIXEL_REGISTER(gx->destinationAlpha);
    gx->bpSent = 0;
}

// 0x8002EDAC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetFieldMask(u8 odd, u8 even) {
    u32 value;
    value = 0;
    SET_FIELD(value, 1, 0, even);
    SET_FIELD(value, 1, 1, odd);
    SET_FIELD(value, 8, 24, 0x44);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002EDE4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetFieldMode(u8 fields, u8 halfAspect) {
    u32 value;
    SET_FIELD(gx->lineSize, 1, 22, halfAspect);
    SEND_PIXEL_REGISTER(gx->lineSize);
    __GXFlushTextureState();
    value = fields | 0x68000000;
    SEND_PIXEL_REGISTER(value);
    __GXFlushTextureState();
}
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
SDK_CONSTANT double lbl_803209C8 = 0.0;
SDK_CONSTANT float lbl_803209D0 = 1.0f;
SDK_CONSTANT double lbl_803209D8 = 3.0;
SDK_CONSTANT float lbl_803209E0 = 256.0f;
SDK_CONSTANT double lbl_803209E8 = 4503599627370496.0;             // the bias of an unsigned integer
SDK_CONSTANT float lbl_803209F0 = 0.0f;
SDK_CONSTANT float lbl_803209F4 = 1.0f;
SDK_CONSTANT float lbl_803209F8 = 0.5f;  // GXSetViewportJitter in sdk_gx_transform reads this one
