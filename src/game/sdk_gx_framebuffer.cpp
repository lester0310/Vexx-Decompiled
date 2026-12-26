// Vexx (GJXP51) - Dolphin SDK: graphics frame buffer copies
// Range: 0x8002AF8C - 0x8002BCE8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

struct RenderMode {
    u32 television;                     // 0
    u16 width;                          // 4
    u16 height;                         // 6
    u16 outputHeight;                   // 8
    u16 screenX;                        // 10
    u16 screenY;                        // 12
    u16 screenWidth;                    // 14
    u16 screenHeight;                   // 16
    int fieldMode;                      // 20
    u8 rendersFields;                   // 24
    u8 antialias;                       // 25
    u8 samples[12][2];                  // 26
    u8 weights[7];                      // 50
};

// The standard video modes. The code of the game reads the first one of each group but the first.
extern "C" {
// 240 lines, NTSC
RenderMode lbl_802A1390[4] = {
    {1, 640, 240, 240, 40, 0, 640, 480, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {1, 640, 240, 240, 40, 0, 640, 480, 0, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
    {0, 640, 240, 240, 40, 0, 640, 480, 0, 1, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {0, 640, 240, 240, 40, 0, 640, 480, 0, 1, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
};

// 480 lines, NTSC
RenderMode GXNtsc480IntDf[9] = {
    {0, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {8, 8, 10, 12, 10, 8, 8}},
    {0, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {0, 640, 242, 480, 40, 0, 640, 480, 1, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {4, 8, 12, 16, 12, 8, 4}},
    {2, 640, 480, 480, 40, 0, 640, 480, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {2, 640, 242, 480, 40, 0, 640, 480, 0, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {4, 8, 12, 16, 12, 8, 4}},
    {9, 640, 240, 240, 40, 0, 640, 480, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {9, 640, 240, 240, 40, 0, 640, 480, 0, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
    {8, 640, 240, 240, 40, 0, 640, 480, 0, 1, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {8, 640, 240, 240, 40, 0, 640, 480, 0, 1, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
};

// MPAL
RenderMode GXMpal480IntDf[7] = {
    {8, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {8, 8, 10, 12, 10, 8, 8}},
    {8, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {8, 640, 242, 480, 40, 0, 640, 480, 1, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {4, 8, 12, 16, 12, 8, 4}},
    {5, 640, 264, 264, 40, 11, 640, 528, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {5, 640, 264, 264, 40, 11, 640, 528, 0, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
    {4, 640, 264, 264, 40, 23, 640, 528, 0, 1, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {4, 640, 264, 264, 40, 23, 640, 528, 0, 1, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
};

// PAL
RenderMode GXPal528IntDf[7] = {
    {4, 640, 528, 528, 40, 23, 640, 528, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {8, 8, 10, 12, 10, 8, 8}},
    {4, 640, 528, 528, 40, 23, 640, 528, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {4, 640, 264, 524, 40, 23, 640, 524, 1, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {4, 8, 12, 16, 12, 8, 4}},
    {21, 640, 240, 240, 40, 0, 640, 480, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {21, 640, 240, 240, 40, 0, 640, 480, 0, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
    {20, 640, 240, 240, 40, 0, 640, 480, 0, 1, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {20, 640, 240, 240, 40, 0, 640, 480, 0, 1, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {0, 0, 21, 22, 21, 0, 0}},
};

// EURGB60
RenderMode GXEurgb60Hz480IntDf[4] = {
    {20, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {8, 8, 10, 12, 10, 8, 8}},
    {20, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
    {20, 640, 242, 480, 40, 0, 640, 480, 1, 0, 1,
     {{3, 2}, {9, 6}, {3, 10}, {3, 2}, {9, 6}, {3, 10}, {9, 2}, {3, 6}, {9, 10}, {9, 2}, {3, 6}, {9, 10}},
     {4, 8, 12, 16, 12, 8, 4}},
    {1, 320, 240, 240, 40, 0, 640, 480, 0, 0, 0,
     {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
     {0, 0, 21, 22, 21, 0, 0}},
};
}

extern "C" {
// 0x8002AF8C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height) {
    gx->displaySource = 0;
    SET_FIELD(gx->displaySource, 10, 0, left);
    SET_FIELD(gx->displaySource, 10, 10, top);
    SET_FIELD(gx->displaySource, 8, 24, 0x49);
    gx->displaySize = 0;
    SET_FIELD(gx->displaySize, 10, 0, width - 1);
    SET_FIELD(gx->displaySize, 10, 10, height - 1);
    SET_FIELD(gx->displaySize, 8, 24, 0x4A);
}

// 0x8002B04C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height) {
    gx->textureSource = 0;
    SET_FIELD(gx->textureSource, 10, 0, left);
    SET_FIELD(gx->textureSource, 10, 10, top);
    SET_FIELD(gx->textureSource, 8, 24, 0x49);
    gx->textureSize = 0;
    SET_FIELD(gx->textureSize, 10, 0, width - 1);
    SET_FIELD(gx->textureSize, 10, 10, height - 1);
    SET_FIELD(gx->textureSize, 8, 24, 0x4A);
}

// 0x8002B10C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDispCopyDst(u16 width, u16) {
    s32 stride;
    stride = (u16)(width * 2) >> 5;
    gx->displayStride = 0;
    SET_FIELD(gx->displayStride, 10, 0, stride);
    SET_FIELD(gx->displayStride, 8, 24, 0x4D);
}

// 0x8002B150
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTexCopyDst(u16 width, u16 height, int format, u8 half) {
    u32 rows;
    u32 columns;
    u32 tiles;
    u32 pixelFormat;
    int depth;
    gx->copiesDepth = 0;
    pixelFormat = format & 0xF;
    if (format == 19)
        pixelFormat = 11;
    switch (format) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 38:
        SET_FIELD(gx->textureCopy, 2, 15, 3);
        break;
    default:
        SET_FIELD(gx->textureCopy, 2, 15, 2);
        break;
    }
    depth = format & 0x10;
    gx->copiesDepth = (depth == 0x10);
    SET_FIELD(gx->textureCopy, 1, 3, (pixelFormat & 8) >> 3);
    pixelFormat = pixelFormat & 7;
    __GetImageTileCount(format, width, height, &rows, &columns, &tiles);
    gx->textureStride = 0;
    SET_FIELD(gx->textureStride, 10, 0, rows * tiles);
    SET_FIELD(gx->textureStride, 8, 24, 0x4D);
    SET_FIELD(gx->textureCopy, 1, 9, half);
    SET_FIELD(gx->textureCopy, 3, 4, pixelFormat);
}

// 0x8002B2C0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDispCopyFrame2Field(int mode) {
    SET_FIELD(gx->displayCopy, 2, 12, mode);
    SET_FIELD(gx->textureCopy, 2, 12, 0);
}

// 0x8002B2EC
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetCopyClamp(int clamp) {
    u8 top;
    u8 bottom;
    top = ((clamp & 1) == 1);
    bottom = ((clamp & 2) == 2);
    SET_FIELD(gx->displayCopy, 1, 0, top);
    SET_FIELD(gx->displayCopy, 1, 1, bottom);
    SET_FIELD(gx->textureCopy, 1, 0, top);
    SET_FIELD(gx->textureCopy, 1, 1, bottom);
}

static inline u32 scaledLines(u32 height, u32 scale) {
    u32 count;
    u32 lines;
    u32 divisor;
    count = (height - 1) * 256;
    lines = count / scale + 1;
    divisor = scale;
    if (divisor > 128 && divisor < 256) {
        while (divisor % 2 == 0)
            divisor /= 2;
        if (height % divisor == 0)
            lines++;
    }
    if (lines > 1024)
        lines = 1024;
    return lines;
}

// 0x8002B368
// Name from the official library, identified by use; not in the PS2 symbols.
u16 GXGetNumXfbLines(u16 height, f32 scale) {
    u32 step;
    step = (u32)(256.0f / scale) & 0x1FF;
    return (u16)scaledLines(height, step);
}

// 0x8002B3F8
// Name from the official library, identified by use; not in the PS2 symbols.
f32 GXGetYScaleFactor(u16 drawn, u16 shown) {
    f32 result;
    f32 scale;
    u32 step;
    u32 target;
    u32 lines;
    target = shown;
    scale = (f32)shown / (f32)drawn;
    step = (u32)(256.0f / scale) & 0x1FF;
    lines = scaledLines(drawn, step);
    while (lines > shown) {
        target--;
        scale = (f32)target / (f32)drawn;
        step = (u32)(256.0f / scale) & 0x1FF;
        lines = scaledLines(drawn, step);
    }
    result = scale;
    while (lines < shown) {
        result = scale;
        target++;
        scale = (f32)target / (f32)drawn;
        step = (u32)(256.0f / scale) & 0x1FF;
        lines = scaledLines(drawn, step);
    }
    return result;
}

// 0x8002B630
// Name from the official library, identified by use; not in the PS2 symbols.
u32 GXSetDispCopyYScale(f32 scale) {
    u8 scaled;
    u32 step;
    u32 height;
    u32 value;
    step = (u32)(256.0f / scale) & 0x1FF;
    scaled = step != 256;
    value = 0;
    SET_FIELD(value, 9, 0, step);
    SET_FIELD(value, 8, 24, 0x4E);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
    SET_FIELD(gx->displayCopy, 1, 10, scaled);
    height = ((gx->displaySize >> 10) & 0x3FF) + 1;
    return scaledLines(height, step);
}

// 0x8002B704
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetCopyClear(GxColor color, u32 depth) {
    u32 value;
    value = 0;
    SET_FIELD(value, 8, 0, color.r);
    SET_FIELD(value, 8, 8, color.a);
    SET_FIELD(value, 8, 24, 0x4F);
    SEND_PIXEL_REGISTER(value);
    value = 0;
    SET_FIELD(value, 8, 0, color.b);
    SET_FIELD(value, 8, 8, color.g);
    SET_FIELD(value, 8, 24, 0x50);
    SEND_PIXEL_REGISTER(value);
    value = 0;
    SET_FIELD(value, 24, 0, depth);
    SET_FIELD(value, 8, 24, 0x51);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002B76C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetCopyFilter(u8 antialias, const u8 samples[12][2], u8 filter, const u8 weights[7]) {
    u32 locations[4];
    u32 first;
    u32 second;
    if (antialias) {
        locations[0] = 0;
        SET_FIELD(locations[0], 4, 0, samples[0][0]);
        SET_FIELD(locations[0], 4, 4, samples[0][1]);
        SET_FIELD(locations[0], 4, 8, samples[1][0]);
        SET_FIELD(locations[0], 4, 12, samples[1][1]);
        SET_FIELD(locations[0], 4, 16, samples[2][0]);
        SET_FIELD(locations[0], 4, 20, samples[2][1]);
        SET_FIELD(locations[0], 8, 24, 1);
        locations[1] = 0;
        SET_FIELD(locations[1], 4, 0, samples[3][0]);
        SET_FIELD(locations[1], 4, 4, samples[3][1]);
        SET_FIELD(locations[1], 4, 8, samples[4][0]);
        SET_FIELD(locations[1], 4, 12, samples[4][1]);
        SET_FIELD(locations[1], 4, 16, samples[5][0]);
        SET_FIELD(locations[1], 4, 20, samples[5][1]);
        SET_FIELD(locations[1], 8, 24, 2);
        locations[2] = 0;
        SET_FIELD(locations[2], 4, 0, samples[6][0]);
        SET_FIELD(locations[2], 4, 4, samples[6][1]);
        SET_FIELD(locations[2], 4, 8, samples[7][0]);
        SET_FIELD(locations[2], 4, 12, samples[7][1]);
        SET_FIELD(locations[2], 4, 16, samples[8][0]);
        SET_FIELD(locations[2], 4, 20, samples[8][1]);
        SET_FIELD(locations[2], 8, 24, 3);
        locations[3] = 0;
        SET_FIELD(locations[3], 4, 0, samples[9][0]);
        SET_FIELD(locations[3], 4, 4, samples[9][1]);
        SET_FIELD(locations[3], 4, 8, samples[10][0]);
        SET_FIELD(locations[3], 4, 12, samples[10][1]);
        SET_FIELD(locations[3], 4, 16, samples[11][0]);
        SET_FIELD(locations[3], 4, 20, samples[11][1]);
        SET_FIELD(locations[3], 8, 24, 4);
    } else {
        locations[0] = 0x01666666;
        locations[1] = 0x02666666;
        locations[2] = 0x03666666;
        locations[3] = 0x04666666;
    }
    SEND_PIXEL_REGISTER(locations[0]);
    SEND_PIXEL_REGISTER(locations[1]);
    SEND_PIXEL_REGISTER(locations[2]);
    SEND_PIXEL_REGISTER(locations[3]);
    first = 0;
    SET_FIELD(first, 8, 24, 0x53);
    second = 0;
    SET_FIELD(second, 8, 24, 0x54);
    if (filter) {
        SET_FIELD(first, 6, 0, weights[0]);
        SET_FIELD(first, 6, 6, weights[1]);
        SET_FIELD(first, 6, 12, weights[2]);
        SET_FIELD(first, 6, 18, weights[3]);
        SET_FIELD(second, 6, 0, weights[4]);
        SET_FIELD(second, 6, 6, weights[5]);
        SET_FIELD(second, 6, 12, weights[6]);
    } else {
        SET_FIELD(first, 6, 0, 0);
        SET_FIELD(first, 6, 6, 0);
        SET_FIELD(first, 6, 12, 21);
        SET_FIELD(first, 6, 18, 22);
        SET_FIELD(second, 6, 0, 21);
        SET_FIELD(second, 6, 6, 0);
        SET_FIELD(second, 6, 12, 0);
    }
    SEND_PIXEL_REGISTER(first);
    SEND_PIXEL_REGISTER(second);
    gx->bpSent = 0;
}

// 0x8002B994
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetDispCopyGamma(int gamma) { SET_FIELD(gx->displayCopy, 2, 7, gamma); }

// 0x8002B9B0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXCopyDisp(void* destination, u8 clear) {
    u32 value;
    u32 address;
    u8 changed;
    if (clear) {
        value = gx->depthMode;
        SET_FIELD(value, 1, 0, 1);
        SET_FIELD(value, 3, 1, 7);
        SEND_PIXEL_REGISTER(value);
        value = gx->blendMode;
        SET_FIELD(value, 1, 0, 0);
        SET_FIELD(value, 1, 1, 0);
        SEND_PIXEL_REGISTER(value);
    }
    changed = 0;
    if ((clear || (gx->pixelControl & 7) == 3) && ((gx->pixelControl >> 6) & 1) == 1) {
        changed = 1;
        value = gx->pixelControl;
        SET_FIELD(value, 1, 6, 0);
        SEND_PIXEL_REGISTER(value);
    }
    SEND_PIXEL_REGISTER(gx->displaySource);
    SEND_PIXEL_REGISTER(gx->displaySize);
    SEND_PIXEL_REGISTER(gx->displayStride);
    address = (u32)destination & 0x3FFFFFFF;
    value = 0;
    SET_FIELD(value, 21, 0, address >> 5);
    SET_FIELD(value, 8, 24, 0x4B);
    SEND_PIXEL_REGISTER(value);
    SET_FIELD(gx->displayCopy, 1, 11, clear);
    SET_FIELD(gx->displayCopy, 1, 14, 1);
    SET_FIELD(gx->displayCopy, 8, 24, 0x52);
    SEND_PIXEL_REGISTER(gx->displayCopy);
    if (clear) {
        SEND_PIXEL_REGISTER(gx->depthMode);
        SEND_PIXEL_REGISTER(gx->blendMode);
    }
    if (changed) {
        SEND_PIXEL_REGISTER(gx->pixelControl);
    }
    gx->bpSent = 0;
}

// 0x8002BB20
// Name from the official library, identified by use; not in the PS2 symbols.
void GXCopyTex(void* destination, u8 clear) {
    u32 value;
    u32 address;
    u8 changed;
    if (clear) {
        value = gx->depthMode;
        SET_FIELD(value, 1, 0, 1);
        SET_FIELD(value, 3, 1, 7);
        SEND_PIXEL_REGISTER(value);
        value = gx->blendMode;
        SET_FIELD(value, 1, 0, 0);
        SET_FIELD(value, 1, 1, 0);
        SEND_PIXEL_REGISTER(value);
    }
    changed = 0;
    value = gx->pixelControl;
    if (gx->copiesDepth && (value & 7) != 3) {
        SET_FIELD(value, 3, 0, 3);
        changed = 1;
    }
    if ((clear || (value & 7) == 3) && ((value >> 6) & 1) == 1) {
        changed = 1;
        SET_FIELD(value, 1, 6, 0);
    }
    if (changed) {
        SEND_PIXEL_REGISTER(value);
    }
    SEND_PIXEL_REGISTER(gx->textureSource);
    SEND_PIXEL_REGISTER(gx->textureSize);
    SEND_PIXEL_REGISTER(gx->textureStride);
    address = (u32)destination & 0x3FFFFFFF;
    value = 0;
    SET_FIELD(value, 21, 0, address >> 5);
    SET_FIELD(value, 8, 24, 0x4B);
    SEND_PIXEL_REGISTER(value);
    SET_FIELD(gx->textureCopy, 1, 11, clear);
    SET_FIELD(gx->textureCopy, 1, 14, 0);
    SET_FIELD(gx->textureCopy, 8, 24, 0x52);
    SEND_PIXEL_REGISTER(gx->textureCopy);
    if (clear) {
        SEND_PIXEL_REGISTER(gx->depthMode);
        SEND_PIXEL_REGISTER(gx->blendMode);
    }
    if (changed) {
        SEND_PIXEL_REGISTER(gx->pixelControl);
    }
    gx->bpSent = 0;
}

// 0x8002BCB0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXClearBoundingBox() {
    SEND_PIXEL_REGISTER(0x550003FF);
    SEND_PIXEL_REGISTER(0x560003FF);
    gx->bpSent = 0;
}
}
