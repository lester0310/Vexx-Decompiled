// Vexx (GJXP51) - Dolphin SDK: graphics lights
// Range: 0x8002BCE8 - 0x8002C5F4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"
#include "game/sdk_math.hpp"
#include "game/sdk_leftover_data.hpp"

struct GxLight {
    u32 reserved[3];                    // 0
    u32 color;                          // 12
    f32 angle[3];                       // 16
    f32 distance[3];                    // 28
    f32 position[3];                    // 40
    f32 direction[3];                   // 52
};

extern "C" {
f32 cosf(f32 angle);             // cosine

// 0x8002BCE8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightAttnA(GxLight* light, f32 a0, f32 a1, f32 a2) {
    light->angle[0] = a0;
    light->angle[1] = a1;
    light->angle[2] = a2;
}

// 0x8002BCF8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightAttnK(GxLight* light, f32 k0, f32 k1, f32 k2) {
    light->distance[0] = k0;
    light->distance[1] = k1;
    light->distance[2] = k2;
}

// 0x8002BD08: shape of a spot light
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightSpot(GxLight* light, f32 cutoff, int function) {
    f32 a0;
    f32 a1;
    f32 a2;
    f32 cosine;
    f32 divisor;
    if (cutoff <= 0.0f || cutoff > 90.0f)
        function = 0;
    cosine = cosf(3.1415927f * cutoff / 180.0f);
    switch (function) {
    case 1:
        a0 = -1000.0f * cosine;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2:
        a0 = -cosine / (1.0f - cosine);
        a1 = 1.0f / (1.0f - cosine);
        a2 = 0.0f;
        break;
    case 3:
        a0 = 0.0f;
        a1 = -cosine / (1.0f - cosine);
        a2 = 1.0f / (1.0f - cosine);
        break;
    case 4:
        divisor = (1.0f - cosine) * (1.0f - cosine);
        a0 = cosine * (cosine - 2.0f) / divisor;
        a1 = 2.0f / divisor;
        a2 = -1.0f / divisor;
        break;
    case 5:
        divisor = (1.0f - cosine) * (1.0f - cosine);
        a0 = -4.0f * cosine / divisor;
        a1 = 4.0f * (1.0f + cosine) / divisor;
        a2 = -4.0f / divisor;
        break;
    case 6:
        divisor = (1.0f - cosine) * (1.0f - cosine);
        a0 = 1.0f - 2.0f * cosine * cosine / divisor;
        a1 = 4.0f * cosine / divisor;
        a2 = -2.0f / divisor;
        break;
    case 0:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = 0.0f;
        break;
    }
    light->angle[0] = a0;
    light->angle[1] = a1;
    light->angle[2] = a2;
}

// 0x8002BE88: brightness at a distance
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightDistAttn(GxLight* light, f32 distance, f32 brightness, int function) {
    f32 k0;
    f32 k1;
    f32 k2;
    if (distance < 0.0f)
        function = 0;
    if (brightness <= 0.0f || brightness >= 1.0f)
        function = 0;
    switch (function) {
    case 1:
        k0 = 1.0f;
        k1 = (1.0f - brightness) / (brightness * distance);
        k2 = 0.0f;
        break;
    case 2:
        k0 = 1.0f;
        k1 = 0.5f * (1.0f - brightness) / (brightness * distance);
        k2 = 0.5f * (1.0f - brightness) / (brightness * distance * distance);
        break;
    case 3:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = (1.0f - brightness) / (brightness * distance * distance);
        break;
    case 0:
    default:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = 0.0f;
        break;
    }
    light->distance[0] = k0;
    light->distance[1] = k1;
    light->distance[2] = k2;
}

// 0x8002BF58
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightPos(GxLight* light, f32 x, f32 y, f32 z) {
    light->position[0] = x;
    light->position[1] = y;
    light->position[2] = z;
}

// 0x8002BF68
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightDir(GxLight* light, f32 x, f32 y, f32 z) {
    light->direction[0] = -x;
    light->direction[1] = -y;
    light->direction[2] = -z;
}

// 0x8002BF84
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitLightColor(GxLight* light, GxColor color) {
    light->color = ((u32)color.r << 24) | ((u32)color.g << 16) | ((u32)color.b << 8) | color.a;
}

// 0x8002BFAC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadLightObjImm(const GxLight* light, int id) {
    u32 address;
    u32 index;
    switch (id) {
    case 1:
        index = 0;
        break;
    case 2:
        index = 1;
        break;
    case 4:
        index = 2;
        break;
    case 8:
        index = 3;
        break;
    case 16:
        index = 4;
        break;
    case 32:
        index = 5;
        break;
    case 64:
        index = 6;
        break;
    case 128:
        index = 7;
        break;
    default:
        index = 0;
        break;
    }
    address = index * 16 + 0x600;
    gxPipe.b = 0x10;
    gxPipe.w = address | 0xF0000;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = 0;
    gxPipe.w = light->color;
    gxPipe.f = light->angle[0];
    gxPipe.f = light->angle[1];
    gxPipe.f = light->angle[2];
    gxPipe.f = light->distance[0];
    gxPipe.f = light->distance[1];
    gxPipe.f = light->distance[2];
    gxPipe.f = light->position[0];
    gxPipe.f = light->position[1];
    gxPipe.f = light->position[2];
    gxPipe.f = light->direction[0];
    gxPipe.f = light->direction[1];
    gxPipe.f = light->direction[2];
    gx->bpSent = 1;
}

// 0x8002C0F4: ambient color
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetChanAmbColor(int channel, GxColor color) {
    u32 value;
    u32 index;
    switch (channel) {
    case 0:
        value = gx->ambientColor[0];
        value &= 0xFF;
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 0;
        break;
    case 1:
        value = gx->ambientColor[1];
        value &= 0xFF;
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 1;
        break;
    case 2:
        value = gx->ambientColor[0];
        SET_FIELD(value, 8, 0, color.a);
        index = 0;
        break;
    case 3:
        value = gx->ambientColor[1];
        SET_FIELD(value, 8, 0, color.a);
        index = 1;
        break;
    case 4:
        value = 0;
        SET_FIELD(value, 8, 0, color.a);
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 0;
        break;
    case 5:
        value = 0;
        SET_FIELD(value, 8, 0, color.a);
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 1;
        break;
    default:
        return;
    }
    SEND_TRANSFORM_REGISTER(index + 0x100A, value);
    gx->bpSent = 1;
    gx->ambientColor[index] = value;
}

// 0x8002C25C: material color
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetChanMatColor(int channel, GxColor color) {
    u32 value;
    u32 index;
    switch (channel) {
    case 0:
        value = gx->materialColor[0];
        value &= 0xFF;
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 0;
        break;
    case 1:
        value = gx->materialColor[1];
        value &= 0xFF;
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 1;
        break;
    case 2:
        value = gx->materialColor[0];
        SET_FIELD(value, 8, 0, color.a);
        index = 0;
        break;
    case 3:
        value = gx->materialColor[1];
        SET_FIELD(value, 8, 0, color.a);
        index = 1;
        break;
    case 4:
        value = 0;
        SET_FIELD(value, 8, 0, color.a);
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 0;
        break;
    case 5:
        value = 0;
        SET_FIELD(value, 8, 0, color.a);
        SET_FIELD(value, 8, 8, color.b);
        SET_FIELD(value, 8, 16, color.g);
        SET_FIELD(value, 8, 24, color.r);
        index = 1;
        break;
    default:
        return;
    }
    SEND_TRANSFORM_REGISTER(index + 0x100C, value);
    gx->bpSent = 1;
    gx->materialColor[index] = value;
}

// 0x8002C3C4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetNumChans(u8 count) {
    SET_FIELD(gx->generalMode, 3, 4, count);
    SEND_TRANSFORM_REGISTER(0x1009, count);
    gx->dirty |= 4;
}

// 0x8002C410
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetChanCtrl(int channel, u8 enable, int ambient, int material, u32 lights, int diffuse, int attenuation) {
    u32 value;
    u32 index;
    if (channel == 4)
        index = 0;
    else if (channel == 5)
        index = 1;
    else
        index = channel;
    value = 0;
    SET_FIELD(value, 1, 1, enable);
    SET_FIELD(value, 1, 0, material);
    SET_FIELD(value, 1, 6, ambient);
    SET_FIELD(value, 1, 2, (lights & 1) != 0);
    SET_FIELD(value, 1, 3, (lights & 2) != 0);
    SET_FIELD(value, 1, 4, (lights & 4) != 0);
    SET_FIELD(value, 1, 5, (lights & 8) != 0);
    SET_FIELD(value, 1, 11, (lights & 16) != 0);
    SET_FIELD(value, 1, 12, (lights & 32) != 0);
    SET_FIELD(value, 1, 13, (lights & 64) != 0);
    SET_FIELD(value, 1, 14, (lights & 128) != 0);
    SET_FIELD(value, 2, 7, attenuation == 0 ? 0 : diffuse);
    SET_FIELD(value, 1, 9, attenuation != 2);
    SET_FIELD(value, 1, 10, attenuation != 0);
    SEND_TRANSFORM_REGISTER(index + 0x100E, value);
    gx->bpSent = 1;
    if (channel == 4)
        SEND_TRANSFORM_REGISTER(0x1010, value);
    else if (channel == 5)
        SEND_TRANSFORM_REGISTER(0x1011, value);
}
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
SDK_CONSTANT double lbl_80320910 = 0.5;
SDK_CONSTANT double lbl_80320918 = 3.0;
SDK_CONSTANT float lbl_80320920 = 1048576.0f;
