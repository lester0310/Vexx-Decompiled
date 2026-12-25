// Vexx (GJXP51) - Dolphin SDK: graphics texture combiner stages
// Range: 0x8002DCE4 - 0x8002E71C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

struct GxColor16 {
    s16 r, g, b, a;
};

extern "C" {
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int operation, int bias, int scale, u8 clamps, int target);
void GXSetTevAlphaOp(int stage, int operation, int bias, int scale, u8 clamps, int target);

u32 lbl_802A1E10[10] = {0, 1, 0, 1, 0, 1, 7, 5, 6, 0}; // color channel numbers of the chip

// 0x8002DCE4: modulate, decal, blend, replace or pass
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevOp(int stage, int mode) {
    int color;
    int alpha;
    color = 10;
    alpha = 5;
    if (stage != 0) {
        color = 0;
        alpha = 0;
    }
    switch (mode) {
    case 0:
        GXSetTevColorIn(stage, 15, 8, color, 15);
        GXSetTevAlphaIn(stage, 7, 4, alpha, 7);
        break;
    case 1:
        GXSetTevColorIn(stage, color, 8, 9, 15);
        GXSetTevAlphaIn(stage, 7, 7, 7, alpha);
        break;
    case 2:
        GXSetTevColorIn(stage, color, 12, 8, 15);
        GXSetTevAlphaIn(stage, 7, 4, alpha, 7);
        break;
    case 3:
        GXSetTevColorIn(stage, 15, 15, 15, 8);
        GXSetTevAlphaIn(stage, 7, 7, 7, 4);
        break;
    case 4:
        GXSetTevColorIn(stage, 15, 15, 15, color);
        GXSetTevAlphaIn(stage, 7, 7, 7, alpha);
        break;
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
}

// 0x8002DE88
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevColorIn(int stage, int a, int b, int c, int d) {
    u32* word;
    word = &gx->colorCombiner[stage];
    SET_FIELD(*word, 4, 12, a);
    SET_FIELD(*word, 4, 8, b);
    SET_FIELD(*word, 4, 4, c);
    SET_FIELD(*word, 4, 0, d);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002DF08
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d) {
    u32* word;
    word = &gx->alphaCombiner[stage];
    SET_FIELD(*word, 3, 13, a);
    SET_FIELD(*word, 3, 10, b);
    SET_FIELD(*word, 3, 7, c);
    SET_FIELD(*word, 3, 4, d);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002DF8C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevColorOp(int stage, int operation, int bias, int scale, u8 clamps, int target) {
    u32* word;
    word = &gx->colorCombiner[stage];
    SET_FIELD(*word, 1, 18, operation & 1);
    if (operation <= 1) {
        SET_FIELD(*word, 2, 20, scale);
        SET_FIELD(*word, 2, 16, bias);
    } else {
        SET_FIELD(*word, 2, 20, (operation >> 1) & 3);
        SET_FIELD(*word, 2, 16, 3);
    }
    SET_FIELD(*word, 1, 19, clamps);
    SET_FIELD(*word, 2, 22, target);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E04C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevAlphaOp(int stage, int operation, int bias, int scale, u8 clamps, int target) {
    u32* word;
    word = &gx->alphaCombiner[stage];
    SET_FIELD(*word, 1, 18, operation & 1);
    if (operation <= 1) {
        SET_FIELD(*word, 2, 20, scale);
        SET_FIELD(*word, 2, 16, bias);
    } else {
        SET_FIELD(*word, 2, 20, (operation >> 1) & 3);
        SET_FIELD(*word, 2, 16, 3);
    }
    SET_FIELD(*word, 1, 19, clamps);
    SET_FIELD(*word, 2, 22, target);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E10C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevColor(int id, GxColor color) {
    u32 redAlpha;
    u32 blueGreen;
    redAlpha = 0;
    SET_FIELD(redAlpha, 8, 0, color.r);
    SET_FIELD(redAlpha, 8, 12, color.a);
    SET_FIELD(redAlpha, 8, 24, id * 2 + 0xE0);
    blueGreen = 0;
    SET_FIELD(blueGreen, 8, 0, color.b);
    SET_FIELD(blueGreen, 8, 12, color.g);
    SET_FIELD(blueGreen, 8, 24, id * 2 + 0xE1);
    SEND_PIXEL_REGISTER(redAlpha);
    SEND_PIXEL_REGISTER(blueGreen);
    SEND_PIXEL_REGISTER(blueGreen);
    SEND_PIXEL_REGISTER(blueGreen);
    gx->bpSent = 0;
}

// 0x8002E180
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevColorS10(int id, GxColor16 color) {
    u32 redAlpha;
    u32 blueGreen;
    redAlpha = 0;
    SET_FIELD(redAlpha, 11, 0, color.r & 0x7FF);
    SET_FIELD(redAlpha, 11, 12, color.a & 0x7FF);
    SET_FIELD(redAlpha, 8, 24, id * 2 + 0xE0);
    blueGreen = 0;
    SET_FIELD(blueGreen, 11, 0, color.b & 0x7FF);
    SET_FIELD(blueGreen, 11, 12, color.g & 0x7FF);
    SET_FIELD(blueGreen, 8, 24, id * 2 + 0xE1);
    SEND_PIXEL_REGISTER(redAlpha);
    SEND_PIXEL_REGISTER(blueGreen);
    SEND_PIXEL_REGISTER(blueGreen);
    SEND_PIXEL_REGISTER(blueGreen);
    gx->bpSent = 0;
}

// 0x8002E1F4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevKColor(int id, GxColor color) {
    u32 redAlpha;
    u32 blueGreen;
    redAlpha = 0;
    SET_FIELD(redAlpha, 8, 0, color.r);
    SET_FIELD(redAlpha, 8, 12, color.a);
    SET_FIELD(redAlpha, 4, 20, 8);
    SET_FIELD(redAlpha, 8, 24, id * 2 + 0xE0);
    blueGreen = 0;
    SET_FIELD(blueGreen, 8, 0, color.b);
    SET_FIELD(blueGreen, 8, 12, color.g);
    SET_FIELD(blueGreen, 4, 20, 8);
    SET_FIELD(blueGreen, 8, 24, id * 2 + 0xE1);
    SEND_PIXEL_REGISTER(redAlpha);
    SEND_PIXEL_REGISTER(blueGreen);
    gx->bpSent = 0;
}

// 0x8002E268
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevKColorSel(int stage, int selection) {
    u32* word;
    word = &gx->combinerSelect[stage >> 1];
    if (stage & 1)
        SET_FIELD(*word, 5, 14, selection);
    else
        SET_FIELD(*word, 5, 4, selection);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E2D4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevKAlphaSel(int stage, int selection) {
    u32* word;
    word = &gx->combinerSelect[stage >> 1];
    if (stage & 1)
        SET_FIELD(*word, 5, 19, selection);
    else
        SET_FIELD(*word, 5, 9, selection);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E340
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevSwapMode(int stage, int raster, int texture) {
    u32* word;
    word = &gx->alphaCombiner[stage];
    SET_FIELD(*word, 2, 0, raster);
    SET_FIELD(*word, 2, 2, texture);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E398
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha) {
    u32* word;
    int index;
    index = table * 2;
    word = &gx->combinerSelect[index];
    SET_FIELD(*word, 2, 0, red);
    SET_FIELD(*word, 2, 2, green);
    SEND_PIXEL_REGISTER(*word);
    word = &gx->combinerSelect[index + 1];
    SET_FIELD(*word, 2, 0, blue);
    SET_FIELD(*word, 2, 2, alpha);
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
}

// 0x8002E438: alpha test
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetAlphaCompare(int compare0, u8 reference0, int operation, int compare1, u8 reference1) {
    u32 value;
    value = 0;
    SET_FIELD(value, 8, 0, reference0);
    SET_FIELD(value, 8, 8, reference1);
    SET_FIELD(value, 3, 16, compare0);
    SET_FIELD(value, 3, 19, compare1);
    SET_FIELD(value, 2, 22, operation);
    SET_FIELD(value, 8, 24, 0xF3);
    SEND_PIXEL_REGISTER(value);
    gx->bpSent = 0;
}

// 0x8002E488: depth texture
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetZTexture(int operation, int format, u32 bias) {
    u32 value0;
    u32 value1;
    u32 type;
    value0 = 0;
    SET_FIELD(value0, 24, 0, bias);
    SET_FIELD(value0, 8, 24, 0xF4);
    switch (format) {
    case 17:
        type = 0;
        break;
    case 19:
        type = 1;
        break;
    case 22:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }
    value1 = 0;
    SET_FIELD(value1, 2, 0, type);
    SET_FIELD(value1, 2, 2, operation);
    SET_FIELD(value1, 8, 24, 0xF5);
    SEND_PIXEL_REGISTER(value0);
    SEND_PIXEL_REGISTER(value1);
    gx->bpSent = 0;
}

// 0x8002E50C: inputs of a stage
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTevOrder(int stage, int coordinate, int map, int color) {
    u32* word;
    u32 index;
    word = &gx->textureOrder[stage / 2];
    gx->stageTexture[stage] = map;
    index = map & ~0x100;
    index = (index >= 8) ? 0 : index;
    if (coordinate >= 8) {
        coordinate = 0;
        gx->stageCoordinates = gx->stageCoordinates & ~(1 << stage);
    } else {
        gx->stageCoordinates = gx->stageCoordinates | (1 << stage);
    }
    if (stage & 1) {
        SET_FIELD(*word, 3, 12, index);
        SET_FIELD(*word, 3, 15, coordinate);
        SET_FIELD(*word, 3, 19, color == 0xFF ? 7 : lbl_802A1E10[color]);
        SET_FIELD(*word, 1, 18, map != 0xFF && (map & 0x100) == 0);
    } else {
        SET_FIELD(*word, 3, 0, index);
        SET_FIELD(*word, 3, 3, coordinate);
        SET_FIELD(*word, 3, 7, color == 0xFF ? 7 : lbl_802A1E10[color]);
        SET_FIELD(*word, 1, 6, map != 0xFF && (map & 0x100) == 0);
    }
    SEND_PIXEL_REGISTER(*word);
    gx->bpSent = 0;
    gx->dirty |= 1;
}

// 0x8002E6E8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetNumTevStages(u8 count) {
    SET_FIELD(gx->generalMode, 4, 10, count - 1);
    gx->dirty |= 4;
}
}
