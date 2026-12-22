// Vexx (GJXP51) - Dolphin SDK: graphics initialization
// Range: 0x8002708C - 0x8002817C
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

extern "C" {
extern RenderMode lbl_802A1480; // NTSC
extern RenderMode lbl_802A169C; // MPAL
extern RenderMode lbl_802A1840; // PAL
extern RenderMode lbl_802A19E4; // EURGB60
u32 fn_8003A5BC();
u32 Clear__17CRealTimeProfilerFv(); // reads HID2
void GXInitTexCacheRegion(GxTextureRegion* region, u8 wide, u32 evenAddress, int evenSize, u32 oddAddress, int oddSize);
void GXInitTlutRegion(GxPaletteRegion* region, u32 address, int size);
void __GXSetTmemConfig(int layout);
void fn_800297F8();
void fn_8002A200(int attribute, void* base, u8 stride);
void fn_8002A28C();
void fn_8002A29C(int target, int function, int source, u32 matrix, u8 normalizes, u32 postMatrix);
void fn_8002A56C(u8 count);
void fn_8002A8E0(int function, u8 threshold);
void fn_8002A8F4(int mode);
void fn_8002A908(u8 enable);
void fn_8002A924(int type, int source, int destination, int operation);
void fn_8002A9AC(u8 enable);
void fn_8002A9C8(u8 enable, u8 alpha);
void fn_8002A9DC(u8 enable);
void fn_8002A9F8(u8 compare, int function, u8 update);
void fn_8002ADC4(u8 width, int offset);
void fn_8002AE1C(u8 size, int offset);
void fn_8002AE70(int coordinate, u8 lines, u8 points);
void fn_8002AED4(int mode);
void fn_8002AF24(u8 enable);
void fn_8002AF8C(u16 left, u16 top, u16 width, u16 height);
void fn_8002B10C(u16 width, u16);
void fn_8002B2C0(int mode);
void fn_8002B2EC(int clamp);
u32 fn_8002B630(f32 scale);
void fn_8002B704(GxColor color, u32 depth);
void fn_8002B76C(u8 antialias, const u8 samples[12][2], u8 filter, const u8 weights[7]);
void fn_8002B994(int gamma);
void fn_8002BCB0();
void fn_8002C0F4(int channel, GxColor color);
void fn_8002C25C(int channel, GxColor color);
void fn_8002C3C4(u8 count);
void fn_8002C410(int channel, u8 enable, int ambient, int material, u32 lights, int diffuse, int attenuation);
int fn_8002CCCC(GxTexture* texture);
void fn_8002D11C();
GxTextureRegionCallback fn_8002D164(GxTextureRegionCallback callback);
GxPaletteRegionCallback fn_8002D178(GxPaletteRegionCallback callback);
void fn_8002D810(int stage, int scaleS, int scaleT);
void fn_8002DB1C(u8 count);
void fn_8002DB48(int stage);
void fn_8002DCE4(int stage, int mode);
void fn_8002E268(int stage, int selection);
void fn_8002E2D4(int stage, int selection);
void fn_8002E340(int stage, int raster, int texture);
void fn_8002E398(int table, int red, int green, int blue, int alpha);
void fn_8002E438(int compare0, u8 reference0, int operation, int compare1, u8 reference1);
void fn_8002E488(int operation, int format, u32 bias);
void fn_8002E50C(int stage, int coordinate, int map, int color);
void fn_8002E6E8(u8 count);
void fn_8002E71C(int type, f32 start, f32 end, f32 nearest, f32 farthest, GxColor color);
void fn_8002E8CC(u8 enable, u16 center, const u16* table);
void fn_8002E9CC(int type, int source, int destination, int operation);
void fn_8002EAD0(u8 enable);
void fn_8002EB10(u8 enable);
void fn_8002EB50(u8 enable, int compare, u8 update);
void fn_8002EBC8(u8 enable);
void fn_8002EC08(int format, int depthFormat);
void fn_8002ED18(u8 enable);
void fn_8002ED58(u8 enable, u8 alpha);
void fn_8002EDAC(u8 odd, u8 even);
void fn_8002EDE4(u8 fields, u8 halfAspect);
void fn_8002F03C(const f32* matrix, u32 id);
void fn_8002F078(const f32* matrix, u32 id);
void fn_8002F0B8(u32 id);
void fn_8002F0F4(const f32* matrix, u32 id, int type);
void fn_8002F294(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest);
void fn_8002F2B8(u32 left, u32 top, u32 width, u32 height);
void fn_8002F368(int x, int y);
void fn_8002F3AC(int mode);
void fn_8002F458(int source0, int source1);
void fn_8002FE3C();
void __GXInitGX();

static GxState gxData;
static GxFifo mainFifo;
GxState* gx = &gxData;

// CodeWarrior compiled this file without the peephole pass (see the unit notes)
#pragma peephole off
// 0x8002708C: next cache region for a texture
GxTextureRegion* fn_8002708C(GxTexture* texture, int) {
    GxTextureRegion* region;
    int format;
    format = fn_8002CCCC(texture);
    if (format != 8 && format != 9 && format != 10)
        region = &gx->textureRegions[gx->nextTextureRegion++ & 7];
    else
        region = &gx->paletteTextureRegions[gx->nextPaletteTextureRegion++ & 3];
    return region;
}

// 0x80027108
GxPaletteRegion* fn_80027108(u32 index) {
    GxPaletteRegion* region;
    if (index >= 20)
        region = 0;
    else
        region = &gx->paletteRegions[index];
    return region;
}

// 0x8002712C
GxFifo* GXInit(void* base, u32 size) {
    u32 i;
    u32 value;
    u32 frequency;
    u32 color;
    u32 alpha;
    u32 select;
    u32 tag;
    u32 first;
    u32 second;
    u32 hid2;
    gx->inDisplayList = 0;
    gx->saveContext = 1;
    gx->manualScale = 0;
    gx->stageCoordinates = 0;
    GXSetMisc(1, 0);
    __piReg = (u32*)0xCC003000;
    __cpReg = (u16*)0xCC000000;
    __peReg = (u16*)0xCC001000;
    __memReg = (u16*)0xCC004000;
    __GXFifoInit();
    GXInitFifoBase(&mainFifo, base, size);
    GXSetCPUFifo(&mainFifo);
    GXSetGPFifo(&mainFifo);
    __GXPEInit();
    hid2 = Clear__17CRealTimeProfilerFv();
    PPCMtwpar(0x0C008000);
    PPCMthid2(hid2 | 0x40000000);
    gx->generalMode = 0;
    SET_FIELD(gx->generalMode, 8, 24, 0);
    gx->indirectMask = 0xFF;
    SET_FIELD(gx->indirectMask, 8, 24, 0x0F);
    gx->lineSize = 0;
    SET_FIELD(gx->lineSize, 8, 24, 0x22);
    for (i = 0; i < 16; i++) {
        color = 0xC0 + i * 2;
        alpha = 0xC1 + i * 2;
        select = 0xF6 + i / 2;
        gx->colorCombiner[i] = 0;
        gx->alphaCombiner[i] = 0;
        gx->textureOrder[i / 2] = 0;
        gx->stageTexture[i] = 0xFF;
        SET_FIELD(gx->colorCombiner[i], 8, 24, color);
        SET_FIELD(gx->alphaCombiner[i], 8, 24, alpha);
        SET_FIELD(gx->combinerSelect[i / 2], 8, 24, select);
        SET_FIELD(gx->textureOrder[i / 2], 8, 24, 0x28 + i / 2);
    }
    gx->indirectOrder = 0;
    SET_FIELD(gx->indirectOrder, 8, 24, 0x27);
    for (i = 0; i < 8; i++) {
        first = 0x30 + i * 2;
        second = 0x31 + i * 2;
        gx->textureScaleS[i] = 0;
        gx->textureScaleT[i] = 0;
        SET_FIELD(gx->textureScaleS[i], 8, 24, first);
        SET_FIELD(gx->textureScaleT[i], 8, 24, second);
    }
    SET_FIELD(gx->scissorTopLeft, 8, 24, 0x20);
    SET_FIELD(gx->scissorBottomRight, 8, 24, 0x21);
    SET_FIELD(gx->blendMode, 8, 24, 0x41);
    SET_FIELD(gx->destinationAlpha, 8, 24, 0x42);
    SET_FIELD(gx->depthMode, 8, 24, 0x40);
    SET_FIELD(gx->pixelControl, 8, 24, 0x43);
    SET_FIELD(gx->textureCopy, 2, 7, 0);
    gx->dirty = 0;
    gx->dirtyFormats = 0;
    frequency = *(u32*)0x800000F8 / 500;
    __GXFlushTextureState();
    value = (frequency >> 11) | 0x400 | 0x69000000;
    SEND_PIXEL_REGISTER(value);
    __GXFlushTextureState();
    value = (frequency / 4224) | 0x200 | 0x46000000;
    SEND_PIXEL_REGISTER(value);
    for (i = 0; i < 8; i++) {
        SET_FIELD(gx->formatA[i], 1, 30, 1);
        SET_FIELD(gx->formatB[i], 1, 31, 1);
        gxPipe.b = 8;
        tag = i | 0x80;
        gxPipe.b = tag;
        value = gx->formatB[i];
        gxPipe.w = value;
    }
    SEND_TRANSFORM_REGISTER(0x1000, 0x3F);
    SEND_TRANSFORM_REGISTER(0x1012, 1);
    SEND_PIXEL_REGISTER(0x5800000F);
    for (i = 0; i < 8; i++)
        GXInitTexCacheRegion(&gx->textureRegions[i], 0, i * 0x8000, 0, i * 0x8000 + 0x80000, 0);
    for (i = 0; i < 4; i++)
        GXInitTexCacheRegion(&gx->paletteTextureRegions[i], 0, (i * 2 + 8) * 0x8000, 0, (i * 2 + 9) * 0x8000, 0);
    for (i = 0; i < 16; i++)
        GXInitTlutRegion(&gx->paletteRegions[i], i * 0x2000 + 0xC0000, 16);
    for (i = 0; i < 4; i++)
        GXInitTlutRegion(&gx->paletteRegions[i + 16], i * 0x8000 + 0xE0000, 64);
    __cpReg[3] = 0;
    SET_FIELD(gx->perfSelect, 4, 4, 0);
    gxPipe.b = 8;
    gxPipe.b = 0x20;
    gxPipe.w = gx->perfSelect;
    SEND_TRANSFORM_REGISTER(0x1006, 0);
    SEND_PIXEL_REGISTER(0x23000000);
    SEND_PIXEL_REGISTER(0x24000000);
    SEND_PIXEL_REGISTER(0x67000000);
    __GXSetTmemConfig(0);
    __GXInitGX();
    return &mainFifo;
}

// 0x800278F8: default state
void __GXInitGX() {
    RenderMode* mode;
    f32 identity[3][4];
    GxColor clearColor = {64, 64, 64, 255};
    GxColor black = {0, 0, 0, 0};
    GxColor white = {255, 255, 255, 255};
    u32 i;
    switch (fn_8003A5BC()) {
    case 0:
        mode = &lbl_802A1480;
        break;
    case 1:
        mode = &lbl_802A1840;
        break;
    case 5:
        mode = &lbl_802A19E4;
        break;
    case 2:
        mode = &lbl_802A169C;
        break;
    default:
        mode = &lbl_802A1480;
        break;
    }
    fn_8002B704(clearColor, 0xFFFFFF);
    fn_8002A29C(0, 1, 4, 60, 0, 125);
    fn_8002A29C(1, 1, 5, 60, 0, 125);
    fn_8002A29C(2, 1, 6, 60, 0, 125);
    fn_8002A29C(3, 1, 7, 60, 0, 125);
    fn_8002A29C(4, 1, 8, 60, 0, 125);
    fn_8002A29C(5, 1, 9, 60, 0, 125);
    fn_8002A29C(6, 1, 10, 60, 0, 125);
    fn_8002A29C(7, 1, 11, 60, 0, 125);
    fn_8002A56C(1);
    fn_800297F8();
    fn_8002A28C();
    for (i = 9; i <= 24; i++)
        fn_8002A200(i, gx, 0);
    fn_8002ADC4(6, 0);
    fn_8002AE1C(6, 0);
    fn_8002AE70(0, 0, 0);
    fn_8002AE70(1, 0, 0);
    fn_8002AE70(2, 0, 0);
    fn_8002AE70(3, 0, 0);
    fn_8002AE70(4, 0, 0);
    fn_8002AE70(5, 0, 0);
    fn_8002AE70(6, 0, 0);
    fn_8002AE70(7, 0, 0);
    identity[0][0] = 1.0f;
    identity[0][1] = 0.0f;
    identity[0][2] = 0.0f;
    identity[0][3] = 0.0f;
    identity[1][0] = 0.0f;
    identity[1][1] = 1.0f;
    identity[1][2] = 0.0f;
    identity[1][3] = 0.0f;
    identity[2][0] = 0.0f;
    identity[2][1] = 0.0f;
    identity[2][2] = 1.0f;
    identity[2][3] = 0.0f;
    fn_8002F03C(identity[0], 0);
    fn_8002F078(identity[0], 0);
    fn_8002F0B8(0);
    fn_8002F0F4(identity[0], 60, 0);
    fn_8002F0F4(identity[0], 125, 0);
    fn_8002F294(0.0f, 0.0f, (f32)mode->width, (f32)mode->outputHeight, 0.0f, 1.0f);
    fn_8002AF24(0);
    fn_8002AED4(2);
    fn_8002F3AC(0);
    fn_8002F2B8(0, 0, mode->width, mode->height);
    fn_8002F368(0, 0);
    fn_8002C3C4(0);
    fn_8002C410(4, 0, 0, 1, 0, 0, 2);
    fn_8002C0F4(4, black);
    fn_8002C25C(4, white);
    fn_8002C410(5, 0, 0, 1, 0, 0, 2);
    fn_8002C0F4(5, black);
    fn_8002C25C(5, white);
    fn_8002D11C();
    gx->nextTextureRegion = 0;
    gx->nextPaletteTextureRegion = 0;
    fn_8002D164(fn_8002708C);
    fn_8002D178(fn_80027108);
    fn_8002E50C(0, 0, 0, 4);
    fn_8002E50C(1, 1, 1, 4);
    fn_8002E50C(2, 2, 2, 4);
    fn_8002E50C(3, 3, 3, 4);
    fn_8002E50C(4, 4, 4, 4);
    fn_8002E50C(5, 5, 5, 4);
    fn_8002E50C(6, 6, 6, 4);
    fn_8002E50C(7, 7, 7, 4);
    fn_8002E50C(8, 255, 255, 255);
    fn_8002E50C(9, 255, 255, 255);
    fn_8002E50C(10, 255, 255, 255);
    fn_8002E50C(11, 255, 255, 255);
    fn_8002E50C(12, 255, 255, 255);
    fn_8002E50C(13, 255, 255, 255);
    fn_8002E50C(14, 255, 255, 255);
    fn_8002E50C(15, 255, 255, 255);
    fn_8002E6E8(1);
    fn_8002DCE4(0, 3);
    fn_8002E438(7, 0, 0, 7, 0);
    fn_8002E488(0, 17, 0);
    for (i = 0; i < 16; i++) {
        fn_8002E268(i, 6);
        fn_8002E2D4(i, 0);
        fn_8002E340(i, 0, 0);
    }
    fn_8002E398(0, 0, 1, 2, 3);
    fn_8002E398(1, 0, 0, 0, 3);
    fn_8002E398(2, 1, 1, 1, 3);
    fn_8002E398(3, 2, 2, 2, 3);
    for (i = 0; i < 16; i++)
        fn_8002DB48(i);
    fn_8002DB1C(0);
    fn_8002D810(0, 0, 0);
    fn_8002D810(1, 0, 0);
    fn_8002D810(2, 0, 0);
    fn_8002D810(3, 0, 0);
    fn_8002E71C(0, 0.0f, 1.0f, 0.1f, 1.0f, black);
    fn_8002E8CC(0, 0, 0);
    fn_8002E9CC(0, 4, 5, 0);
    fn_8002EAD0(1);
    fn_8002EB10(1);
    fn_8002EB50(1, 3, 1);
    fn_8002EBC8(1);
    fn_8002ED18(1);
    fn_8002ED58(0, 0);
    fn_8002EC08(0, 0);
    fn_8002EDAC(1, 1);
    fn_8002EDE4(mode->rendersFields, mode->screenHeight == 2 * mode->outputHeight ? (u8)1 : (u8)0);
    fn_8002AF8C(0, 0, mode->width, mode->height);
    fn_8002B10C(mode->width, mode->height);
    fn_8002B630((f32)mode->outputHeight / (f32)mode->height);
    fn_8002B2EC(3);
    fn_8002B76C(mode->antialias, mode->samples, 1, mode->weights);
    fn_8002B994(0);
    fn_8002B2C0(0);
    fn_8002BCB0();
    fn_8002A9AC(1);
    fn_8002A908(1);
    fn_8002A9DC(0);
    fn_8002A924(0, 0, 1, 15);
    fn_8002A8E0(7, 0);
    fn_8002A8F4(1);
    fn_8002A9C8(0, 0);
    fn_8002A9F8(1, 7, 1);
    fn_8002F458(35, 22);
    fn_8002FE3C();
}
}
