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
extern RenderMode GXNtsc480IntDf; // NTSC
extern RenderMode GXMpal480IntDf; // MPAL
extern RenderMode GXPal528IntDf; // PAL
extern RenderMode GXEurgb60Hz480IntDf; // EURGB60
u32 VIGetTvFormat();
u32 PPCMfhid2(); // reads HID2
void GXInitTexCacheRegion(GxTextureRegion* region, u8 wide, u32 evenAddress, int evenSize, u32 oddAddress, int oddSize);
void GXInitTlutRegion(GxPaletteRegion* region, u32 address, int size);
void __GXSetTmemConfig(int layout);
void GXClearVtxDesc();
void GXSetArray(int attribute, void* base, u8 stride);
void GXInvalidateVtxCache();
void GXSetTexCoordGen2(int target, int function, int source, u32 matrix, u8 normalizes, u32 postMatrix);
void GXSetNumTexGens(u8 count);
void GXPokeAlphaMode(int function, u8 threshold);
void GXPokeAlphaRead(int mode);
void GXPokeAlphaUpdate(u8 enable);
void GXPokeBlendMode(int type, int source, int destination, int operation);
void GXPokeColorUpdate(u8 enable);
void GXPokeDstAlpha(u8 enable, u8 alpha);
void GXPokeDither(u8 enable);
void GXPokeZMode(u8 compare, int function, u8 update);
void GXSetLineWidth(u8 width, int offset);
void GXSetPointSize(u8 size, int offset);
void GXEnableTexOffsets(int coordinate, u8 lines, u8 points);
void GXSetCullMode(int mode);
void GXSetCoPlanar(u8 enable);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetDispCopyDst(u16 width, u16);
void GXSetDispCopyFrame2Field(int mode);
void GXSetCopyClamp(int clamp);
u32 GXSetDispCopyYScale(f32 scale);
void GXSetCopyClear(GxColor color, u32 depth);
void GXSetCopyFilter(u8 antialias, const u8 samples[12][2], u8 filter, const u8 weights[7]);
void GXSetDispCopyGamma(int gamma);
void GXClearBoundingBox();
void GXSetChanAmbColor(int channel, GxColor color);
void GXSetChanMatColor(int channel, GxColor color);
void GXSetNumChans(u8 count);
void GXSetChanCtrl(int channel, u8 enable, int ambient, int material, u32 lights, int diffuse, int attenuation);
int GXGetTexObjFmt(GxTexture* texture);
void GXInvalidateTexAll();
GxTextureRegionCallback GXSetTexRegionCallback(GxTextureRegionCallback callback);
GxPaletteRegionCallback GXSetTlutRegionCallback(GxPaletteRegionCallback callback);
void GXSetIndTexCoordScale(int stage, int scaleS, int scaleT);
void GXSetNumIndStages(u8 count);
void GXSetTevDirect(int stage);
void GXSetTevOp(int stage, int mode);
void GXSetTevKColorSel(int stage, int selection);
void GXSetTevKAlphaSel(int stage, int selection);
void GXSetTevSwapMode(int stage, int raster, int texture);
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha);
void GXSetAlphaCompare(int compare0, u8 reference0, int operation, int compare1, u8 reference1);
void GXSetZTexture(int operation, int format, u32 bias);
void GXSetTevOrder(int stage, int coordinate, int map, int color);
void GXSetNumTevStages(u8 count);
void GXSetFog(int type, f32 start, f32 end, f32 nearest, f32 farthest, GxColor color);
void GXSetFogRangeAdj(u8 enable, u16 center, const u16* table);
void GXSetBlendMode(int type, int source, int destination, int operation);
void GXSetColorUpdate(u8 enable);
void GXSetAlphaUpdate(u8 enable);
void GXSetZMode(u8 enable, int compare, u8 update);
void GXSetZCompLoc(u8 enable);
void GXSetPixelFmt(int format, int depthFormat);
void GXSetDither(u8 enable);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetFieldMask(u8 odd, u8 even);
void GXSetFieldMode(u8 fields, u8 halfAspect);
void GXLoadPosMtxImm(const f32* matrix, u32 id);
void GXLoadNrmMtxImm(const f32* matrix, u32 id);
void GXSetCurrentMtx(u32 id);
void GXLoadTexMtxImm(const f32* matrix, u32 id, int type);
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearest, f32 farthest);
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void GXSetScissorBoxOffset(int x, int y);
void GXSetClipMode(int mode);
void GXSetGPMetric(int source0, int source1);
void GXClearGPMetric();
void __GXInitGX();

static GxState gxData;
static GxFifo mainFifo;
GxState* gx = &gxData;

// CodeWarrior compiled this file without the peephole pass (see the unit notes)
#pragma peephole off
// 0x8002708C: next cache region for a texture
// Name from the official library, identified by use; not in the PS2 symbols.
GxTextureRegion* __GXDefaultTexRegionCallback(GxTexture* texture, int) {
    GxTextureRegion* region;
    int format;
    format = GXGetTexObjFmt(texture);
    if (format != 8 && format != 9 && format != 10)
        region = &gx->textureRegions[gx->nextTextureRegion++ & 7];
    else
        region = &gx->paletteTextureRegions[gx->nextPaletteTextureRegion++ & 3];
    return region;
}

// 0x80027108
// Name from the official library, identified by use; not in the PS2 symbols.
GxPaletteRegion* __GXDefaultTlutRegionCallback(u32 index) {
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
    hid2 = PPCMfhid2();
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
    switch (VIGetTvFormat()) {
    case 0:
        mode = &GXNtsc480IntDf;
        break;
    case 1:
        mode = &GXPal528IntDf;
        break;
    case 5:
        mode = &GXEurgb60Hz480IntDf;
        break;
    case 2:
        mode = &GXMpal480IntDf;
        break;
    default:
        mode = &GXNtsc480IntDf;
        break;
    }
    GXSetCopyClear(clearColor, 0xFFFFFF);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTexCoordGen2(1, 1, 5, 60, 0, 125);
    GXSetTexCoordGen2(2, 1, 6, 60, 0, 125);
    GXSetTexCoordGen2(3, 1, 7, 60, 0, 125);
    GXSetTexCoordGen2(4, 1, 8, 60, 0, 125);
    GXSetTexCoordGen2(5, 1, 9, 60, 0, 125);
    GXSetTexCoordGen2(6, 1, 10, 60, 0, 125);
    GXSetTexCoordGen2(7, 1, 11, 60, 0, 125);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    for (i = 9; i <= 24; i++)
        GXSetArray(i, gx, 0);
    GXSetLineWidth(6, 0);
    GXSetPointSize(6, 0);
    GXEnableTexOffsets(0, 0, 0);
    GXEnableTexOffsets(1, 0, 0);
    GXEnableTexOffsets(2, 0, 0);
    GXEnableTexOffsets(3, 0, 0);
    GXEnableTexOffsets(4, 0, 0);
    GXEnableTexOffsets(5, 0, 0);
    GXEnableTexOffsets(6, 0, 0);
    GXEnableTexOffsets(7, 0, 0);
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
    GXLoadPosMtxImm(identity[0], 0);
    GXLoadNrmMtxImm(identity[0], 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm(identity[0], 60, 0);
    GXLoadTexMtxImm(identity[0], 125, 0);
    GXSetViewport(0.0f, 0.0f, (f32)mode->width, (f32)mode->outputHeight, 0.0f, 1.0f);
    GXSetCoPlanar(0);
    GXSetCullMode(2);
    GXSetClipMode(0);
    GXSetScissor(0, 0, mode->width, mode->height);
    GXSetScissorBoxOffset(0, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanAmbColor(4, black);
    GXSetChanMatColor(4, white);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetChanAmbColor(5, black);
    GXSetChanMatColor(5, white);
    GXInvalidateTexAll();
    gx->nextTextureRegion = 0;
    gx->nextPaletteTextureRegion = 0;
    GXSetTexRegionCallback(__GXDefaultTexRegionCallback);
    GXSetTlutRegionCallback(__GXDefaultTlutRegionCallback);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    GXSetTevOrder(3, 3, 3, 4);
    GXSetTevOrder(4, 4, 4, 4);
    GXSetTevOrder(5, 5, 5, 4);
    GXSetTevOrder(6, 6, 6, 4);
    GXSetTevOrder(7, 7, 7, 4);
    GXSetTevOrder(8, 255, 255, 255);
    GXSetTevOrder(9, 255, 255, 255);
    GXSetTevOrder(10, 255, 255, 255);
    GXSetTevOrder(11, 255, 255, 255);
    GXSetTevOrder(12, 255, 255, 255);
    GXSetTevOrder(13, 255, 255, 255);
    GXSetTevOrder(14, 255, 255, 255);
    GXSetTevOrder(15, 255, 255, 255);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZTexture(0, 17, 0);
    for (i = 0; i < 16; i++) {
        GXSetTevKColorSel(i, 6);
        GXSetTevKAlphaSel(i, 0);
        GXSetTevSwapMode(i, 0, 0);
    }
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    for (i = 0; i < 16; i++)
        GXSetTevDirect(i);
    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexCoordScale(1, 0, 0);
    GXSetIndTexCoordScale(2, 0, 0);
    GXSetIndTexCoordScale(3, 0, 0);
    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, black);
    GXSetFogRangeAdj(0, 0, 0);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0);
    GXSetFieldMask(1, 1);
    GXSetFieldMode(mode->rendersFields, mode->screenHeight == 2 * mode->outputHeight ? (u8)1 : (u8)0);
    GXSetDispCopySrc(0, 0, mode->width, mode->height);
    GXSetDispCopyDst(mode->width, mode->height);
    GXSetDispCopyYScale((f32)mode->outputHeight / (f32)mode->height);
    GXSetCopyClamp(3);
    GXSetCopyFilter(mode->antialias, mode->samples, 1, mode->weights);
    GXSetDispCopyGamma(0);
    GXSetDispCopyFrame2Field(0);
    GXClearBoundingBox();
    GXPokeColorUpdate(1);
    GXPokeAlphaUpdate(1);
    GXPokeDither(0);
    GXPokeBlendMode(0, 0, 1, 15);
    GXPokeAlphaMode(7, 0);
    GXPokeAlphaRead(1);
    GXPokeDstAlpha(0, 0);
    GXPokeZMode(1, 7, 1);
    GXSetGPMetric(35, 22);
    GXClearGPMetric();
}
}

extern "C" {
volatile u32* __piReg;
volatile u16* __cpReg;
volatile u16* __peReg;
volatile u16* __memReg;
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_803029B0[4];
