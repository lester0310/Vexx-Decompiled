// Vexx (GJXP51) - Dolphin SDK: graphics textures
// Range: 0x8002C5F4 - 0x8002D614
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"
#include "game/sdk_leftover_data.hpp"

extern "C" {
u8 GXTexMode0Ids[8] = {0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3};
u8 GXTexMode1Ids[8] = {0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7};
u8 GXTexImage0Ids[8] = {0x88, 0x89, 0x8A, 0x8B, 0xA8, 0xA9, 0xAA, 0xAB};
u8 GXTexImage1Ids[8] = {0x8C, 0x8D, 0x8E, 0x8F, 0xAC, 0xAD, 0xAE, 0xAF};
u8 GXTexImage2Ids[8] = {0x90, 0x91, 0x92, 0x93, 0xB0, 0xB1, 0xB2, 0xB3};
u8 GXTexImage3Ids[8] = {0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7};
u8 GXTexTlutIds[8] = {0x98, 0x99, 0x9A, 0x9B, 0xB8, 0xB9, 0xBA, 0xBB};
u8 GX2HWFiltConv[6] = {0, 4, 1, 5, 2, 6}; // filter numbers of the chip
#define PHYSICAL(address) ((u32)(address) & 0x3FFFFFFF)

// 0x8002C5F4: tile size of a format, as shifts
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXGetTexTileShift(int format, u32* rowShift, u32* columnShift) {
    switch (format) {
    case 0:
    case 8:
    case 14:
    case 32:
    case 48:
        *rowShift = 3;
        *columnShift = 3;
        break;
    case 1:
    case 2:
    case 9:
    case 17:
    case 34:
    case 39:
    case 40:
    case 41:
    case 42:
    case 57:
    case 58:
        *rowShift = 3;
        *columnShift = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
    case 19:
    case 22:
    case 35:
    case 43:
    case 44:
    case 60:
        *rowShift = 2;
        *columnShift = 2;
        break;
    default:
        *columnShift = 0;
        *rowShift = 0;
        break;
    }
}

// 0x8002C658
// Name from the official library, identified by use; not in the PS2 symbols.
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmaps, u8 levels) {
    u32 rowShift;
    u32 columnShift;
    u32 tileSize;
    u32 size;
    u32 level;
    u32 rows;
    u32 columns;
    __GXGetTexTileShift(format, &rowShift, &columnShift);
    if (format == 6 || format == 22)
        tileSize = 64;
    else
        tileSize = 32;
    if (mipmaps == 1) {
        size = 0;
        for (level = 0; level < levels; level++) {
            rows = (width + (1 << rowShift) - 1) >> rowShift;
            columns = (height + (1 << columnShift) - 1) >> columnShift;
            size += tileSize * (rows * columns);
            if (width == 1 && height == 1)
                break;
            width = (width > 1) ? width >> 1 : 1;
            height = (height > 1) ? height >> 1 : 1;
        }
    } else {
        rows = (width + (1 << rowShift) - 1) >> rowShift;
        columns = (height + (1 << columnShift) - 1) >> columnShift;
        size = tileSize * (rows * columns);
    }
    return size;
}

// 0x8002C7B4
// Name from the official library, identified by use; not in the PS2 symbols.
void __GetImageTileCount(int format, u16 width, u16 height, u32* rows, u32* columns, u32* tiles) {
    u32 rowShift;
    u32 columnShift;
    __GXGetTexTileShift(format, &rowShift, &columnShift);
    if (width == 0)
        width = 1;
    if (height == 0)
        height = 1;
    *rows = (width + (1 << rowShift) - 1) >> rowShift;
    *columns = (height + (1 << columnShift) - 1) >> columnShift;
    *tiles = (format == 6 || format == 22) ? 2 : 1;
}

// 0x8002C87C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitTexObj(void* object, void* data, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmaps) {
    GxTexture* texture;
    u32 address;
    u32 largest;
    u16 rowShift;
    u16 columnShift;
    u32 rows;
    u32 columns;
    u8 level;
    texture = (GxTexture*)object;
    memset(texture, 0, sizeof(GxTexture));
    SET_FIELD(texture->mode, 2, 0, wrapS);
    SET_FIELD(texture->mode, 2, 2, wrapT);
    SET_FIELD(texture->mode, 1, 4, 1);
    if (mipmaps) {
        texture->flags |= 1;
        if (format == 8 || format == 9 || format == 10)
            SET_FIELD(texture->mode, 3, 5, 5);
        else
            SET_FIELD(texture->mode, 3, 5, 6);
        if (width > height)
            largest = 31 - __cntlzw(width);
        else
            largest = 31 - __cntlzw(height);
        level = (u8)(16.0f * largest);
        SET_FIELD(texture->levels, 8, 8, level);
    } else {
        SET_FIELD(texture->mode, 3, 5, 4);
    }
    texture->format = format;
    SET_FIELD(texture->image, 10, 0, width - 1);
    SET_FIELD(texture->image, 10, 10, height - 1);
    SET_FIELD(texture->image, 4, 20, format & 0xF);
    address = PHYSICAL(data) >> 5;
    SET_FIELD(texture->address, 21, 0, address);
    switch (format & 0xF) {
    case 0:
    case 8:
        texture->loadFormat = 1;
        rowShift = 3;
        columnShift = 3;
        break;
    case 1:
    case 2:
    case 9:
        texture->loadFormat = 2;
        rowShift = 3;
        columnShift = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        texture->loadFormat = 2;
        rowShift = 2;
        columnShift = 2;
        break;
    case 6:
        texture->loadFormat = 3;
        rowShift = 2;
        columnShift = 2;
        break;
    case 14:
        texture->loadFormat = 0;
        rowShift = 3;
        columnShift = 3;
        break;
    default:
        texture->loadFormat = 2;
        rowShift = 2;
        columnShift = 2;
        break;
    }
    rows = ((width + (1 << rowShift) - 1) >> rowShift);
    columns = ((height + (1 << columnShift) - 1) >> columnShift);
    texture->loadCount = (u16)((rows * columns) & 0x7FFF);
    texture->flags |= 2;
}

// 0x8002CAF0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitTexObjCI(GxTexture* texture, void* data, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmaps, u32 palette) {
    GXInitTexObj(texture, data, width, height, format, wrapS, wrapT, mipmaps);
    texture->flags &= ~2;
    texture->palette = palette;
}

// 0x8002CB38
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitTexObjLOD(GxTexture* texture, int shrink, int grow, f32 lowest, f32 highest, f32 bias, u8 clampBias, u8 edges, int anisotropy) {
    u8 lowestLevel;
    u8 highestLevel;
    u8 levelBias;
    if (bias < -4.0f)
        bias = -4.0f;
    else if (bias >= 4.0f)
        bias = 3.99f;
    levelBias = (u8)(32.0f * bias);
    SET_FIELD(texture->mode, 8, 9, levelBias);
    SET_FIELD(texture->mode, 1, 4, (grow == 1) ? 1 : 0);
    SET_FIELD(texture->mode, 3, 5, GX2HWFiltConv[shrink]);
    SET_FIELD(texture->mode, 1, 8, edges ? 0 : 1);
    SET_FIELD(texture->mode, 1, 17, 0);
    SET_FIELD(texture->mode, 1, 18, 0);
    SET_FIELD(texture->mode, 2, 19, anisotropy);
    SET_FIELD(texture->mode, 1, 21, clampBias);
    if (lowest < 0.0f)
        lowest = 0.0f;
    else if (lowest > 10.0f)
        lowest = 10.0f;
    lowestLevel = (u8)(16.0f * lowest);
    if (highest < 0.0f)
        highest = 0.0f;
    else if (highest > 10.0f)
        highest = 10.0f;
    highestLevel = (u8)(16.0f * highest);
    SET_FIELD(texture->levels, 8, 0, lowestLevel);
    SET_FIELD(texture->levels, 8, 8, highestLevel);
}

// 0x8002CCCC
// Name from the official library, identified by use; not in the PS2 symbols.
int GXGetTexObjFmt(GxTexture* texture) { return texture->format; }

// 0x8002CCD4
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadTexObjPreLoaded(GxTexture* texture, GxTextureRegion* region, int map) {
    GxPaletteRegion* palette;
    SET_FIELD(texture->mode, 8, 24, GXTexMode0Ids[map]);
    SET_FIELD(texture->levels, 8, 24, GXTexMode1Ids[map]);
    SET_FIELD(texture->image, 8, 24, GXTexImage0Ids[map]);
    SET_FIELD(region->even, 8, 24, GXTexImage1Ids[map]);
    SET_FIELD(region->odd, 8, 24, GXTexImage2Ids[map]);
    SET_FIELD(texture->address, 8, 24, GXTexImage3Ids[map]);
    SEND_PIXEL_REGISTER(texture->mode);
    SEND_PIXEL_REGISTER(texture->levels);
    SEND_PIXEL_REGISTER(texture->image);
    SEND_PIXEL_REGISTER(region->even);
    SEND_PIXEL_REGISTER(region->odd);
    SEND_PIXEL_REGISTER(texture->address);
    if ((texture->flags & 2) == 0) {
        palette = gx->paletteRegionCallback(texture->palette);
        SET_FIELD(palette->palette.format, 8, 24, GXTexTlutIds[map]);
        SEND_PIXEL_REGISTER(palette->palette.format);
    }
    gx->textureImage[map] = texture->image;
    gx->textureMode[map] = texture->mode;
    gx->dirty |= 1;
    gx->bpSent = 0;
}

// 0x8002CE7C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadTexObj(GxTexture* texture, int map) {
    GxTextureRegion* region;
    region = gx->textureRegionCallback(texture, map);
    GXLoadTexObjPreLoaded(texture, region, map);
}

// 0x8002CED0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInitTlutObj(GxPalette* palette, void* colors, int format, u16 count) {
    palette->format = 0;
    SET_FIELD(palette->format, 2, 10, format);
    SET_FIELD(palette->address, 21, 0, PHYSICAL(colors) >> 5);
    SET_FIELD(palette->address, 8, 24, 0x64);
    palette->count = count;
}

// 0x8002CF18
// Name from the official library, identified by use; not in the PS2 symbols.
void GXLoadTlut(GxPalette* palette, u32 index) {
    GxPaletteRegion* region;
    u32 offset;
    region = gx->paletteRegionCallback(index);
    __GXFlushTextureState();
    SEND_PIXEL_REGISTER(palette->address);
    SEND_PIXEL_REGISTER(region->address);
    __GXFlushTextureState();
    offset = region->address & 0x3FF;
    SET_FIELD(palette->format, 10, 0, offset);
    region->palette = *palette;
}

// 0x8002CFB4
void GXInitTexCacheRegion(GxTextureRegion* region, u8 wide, u32 evenAddress, int evenSize, u32 oddAddress, int oddSize) {
    u32 width;
    switch (evenSize) {
    case 0:
        width = 3;
        break;
    case 1:
        width = 4;
        break;
    case 2:
        width = 5;
        break;
    }
    region->even = 0;
    SET_FIELD(region->even, 15, 0, evenAddress >> 5);
    SET_FIELD(region->even, 3, 15, width);
    SET_FIELD(region->even, 3, 18, width);
    SET_FIELD(region->even, 1, 21, 0);
    switch (oddSize) {
    case 0:
        width = 3;
        break;
    case 1:
        width = 4;
        break;
    case 2:
        width = 5;
        break;
    case 3:
        width = 0;
        break;
    }
    region->odd = 0;
    SET_FIELD(region->odd, 15, 0, oddAddress >> 5);
    SET_FIELD(region->odd, 3, 15, width);
    SET_FIELD(region->odd, 3, 18, width);
    region->wide = wide;
    region->cached = 1;
}

// 0x8002D0D4
void GXInitTlutRegion(GxPaletteRegion* region, u32 address, int size) {
    region->address = 0;
    address -= 0x80000;
    SET_FIELD(region->address, 10, 0, address >> 9);
    SET_FIELD(region->address, 11, 10, size);
    SET_FIELD(region->address, 8, 24, 0x65);
}

// 0x8002D11C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInvalidateTexAll() {
    __GXFlushTextureState();
    SEND_PIXEL_REGISTER(0x66001000);
    SEND_PIXEL_REGISTER(0x66001100);
    __GXFlushTextureState();
}

// 0x8002D164
// Name from the official library, identified by use; not in the PS2 symbols.
GxTextureRegionCallback GXSetTexRegionCallback(GxTextureRegionCallback callback) {
    GxTextureRegionCallback previous;
    previous = gx->textureRegionCallback;
    gx->textureRegionCallback = callback;
    return previous;
}

// 0x8002D178
// Name from the official library, identified by use; not in the PS2 symbols.
GxPaletteRegionCallback GXSetTlutRegionCallback(GxPaletteRegionCallback callback) {
    GxPaletteRegionCallback previous;
    previous = gx->paletteRegionCallback;
    gx->paletteRegionCallback = callback;
    return previous;
}

// 0x8002D18C
#pragma dont_inline on
// Name from the official library, identified by use; not in the PS2 symbols.
static void __SetSURegs(int map, int coordinate) {
    u32 width;
    u32 height;
    u8 repeatsS;
    u8 repeatsT;
    width = gx->textureImage[map] & 0x3FF;
    height = (gx->textureImage[map] >> 10) & 0x3FF;
    SET_FIELD(gx->textureScaleS[coordinate], 16, 0, width);
    SET_FIELD(gx->textureScaleT[coordinate], 16, 0, height);
    repeatsS = ((gx->textureMode[map] & 3) == 1);
    repeatsT = (((gx->textureMode[map] >> 2) & 3) == 1);
    SET_FIELD(gx->textureScaleS[coordinate], 1, 16, repeatsS);
    SET_FIELD(gx->textureScaleT[coordinate], 1, 16, repeatsT);
    SEND_PIXEL_REGISTER(gx->textureScaleS[coordinate]);
    SEND_PIXEL_REGISTER(gx->textureScaleT[coordinate]);
    gx->bpSent = 0;
}

#pragma dont_inline reset

// 0x8002D258
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXSetSUTexRegs() {
    u32 stages;
    u32 indirectStages;
    u32 i;
    u32 map;
    u32 coordinate;
    u32* order;
    u32 id;
    if (gx->manualScale == 0xFF)
        return;
    stages = ((gx->generalMode >> 10) & 0xF) + 1;
    indirectStages = (gx->generalMode >> 16) & 7;
    for (i = 0; i < indirectStages; i++) {
        switch (i) {
        case 0:
            map = gx->indirectOrder & 7;
            coordinate = (gx->indirectOrder >> 3) & 7;
            break;
        case 1:
            map = (gx->indirectOrder >> 6) & 7;
            coordinate = (gx->indirectOrder >> 9) & 7;
            break;
        case 2:
            map = (gx->indirectOrder >> 12) & 7;
            coordinate = (gx->indirectOrder >> 15) & 7;
            break;
        case 3:
            map = (gx->indirectOrder >> 18) & 7;
            coordinate = (gx->indirectOrder >> 21) & 7;
            break;
        }
        if ((gx->manualScale & (1 << coordinate)) == 0)
            __SetSURegs(map, coordinate);
    }
    for (i = 0; i < stages; i++) {
        order = &gx->textureOrder[i / 2];
        id = gx->stageTexture[i];
        map = id & ~0x100;
        if (i & 1)
            coordinate = (*order >> 15) & 7;
        else
            coordinate = (*order >> 3) & 7;
        if (map != 0xFF && (gx->manualScale & (1 << coordinate)) == 0 && (gx->stageCoordinates & (1 << i)))
            __SetSURegs(map, coordinate);
    }
}

// 0x8002D3D4: divides the texture memory
void __GXSetTmemConfig(int layout) {
    switch (layout) {
    case 1:
        SEND_PIXEL_REGISTER(0x8C0D8000);
        SEND_PIXEL_REGISTER(0x900DC000);
        SEND_PIXEL_REGISTER(0x8D0D8800);
        SEND_PIXEL_REGISTER(0x910DC800);
        SEND_PIXEL_REGISTER(0x8E0D9000);
        SEND_PIXEL_REGISTER(0x920DD000);
        SEND_PIXEL_REGISTER(0x8F0D9800);
        SEND_PIXEL_REGISTER(0x930DD800);
        SEND_PIXEL_REGISTER(0xAC0DA000);
        SEND_PIXEL_REGISTER(0xB00DE000);
        SEND_PIXEL_REGISTER(0xAD0DA800);
        SEND_PIXEL_REGISTER(0xB10DE800);
        SEND_PIXEL_REGISTER(0xAE0DB000);
        SEND_PIXEL_REGISTER(0xB20DF000);
        SEND_PIXEL_REGISTER(0xAF0DB800);
        SEND_PIXEL_REGISTER(0xB30DF800);
        break;
    case 0:
    default:
        SEND_PIXEL_REGISTER(0x8C0D8000);
        SEND_PIXEL_REGISTER(0x900DC000);
        SEND_PIXEL_REGISTER(0x8D0D8400);
        SEND_PIXEL_REGISTER(0x910DC400);
        SEND_PIXEL_REGISTER(0x8E0D8800);
        SEND_PIXEL_REGISTER(0x920DC800);
        SEND_PIXEL_REGISTER(0x8F0D8C00);
        SEND_PIXEL_REGISTER(0x930DCC00);
        SEND_PIXEL_REGISTER(0xAC0D9000);
        SEND_PIXEL_REGISTER(0xB00DD000);
        SEND_PIXEL_REGISTER(0xAD0D9400);
        SEND_PIXEL_REGISTER(0xB10DD400);
        SEND_PIXEL_REGISTER(0xAE0D9800);
        SEND_PIXEL_REGISTER(0xB20DD800);
        SEND_PIXEL_REGISTER(0xAF0D9C00);
        SEND_PIXEL_REGISTER(0xB30DDC00);
        break;
    }
}
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
SDK_CONSTANT float lbl_80320950 = 0.0625f;
SDK_CONSTANT float lbl_80320954 = 0.03125f;
SDK_CONSTANT double lbl_80320958 = 4503601774854144.0;             // the bias of a signed integer

// INFERRED: nothing reads this. The original linker removed the functions that used it, but not the data.
u8 lbl_8031FF70[8] = {0, 2, 4, 0, 1, 3, 5, 0};
