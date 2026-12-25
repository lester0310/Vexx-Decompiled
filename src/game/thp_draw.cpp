// Vexx (GJXP51): draws the frames of the THP movie player
// Range: 0x80207100 - 0x80207978. Owns .rodata 0x802896B8-0x802896E0.
// A source file of its own in the original: its constants begin at a multiple of 8, after padding. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned short u16;
    short s16;
    float f32;
    unsigned char u8;
};
extern volatile PPCWGPipe GXWGFifo;

extern "C" {
extern const GXColorS10 lbl_802896B8 = { 255, 255, 255, 255 };
extern const GXColorS10 lbl_802896C0 = { -90, 0, -114, 135 };  // the offsets of the YUV conversion
}

// 0x80207100 (432 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPDrawEnd() {
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(0, 1, 0, 15);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    GXSetTevColorS10(1, lbl_802896B8);
    GXSetTevKColor(0, (GXColor){ 255, 255, 255, 255 });
    GXSetTevKColor(1, (GXColor){ 255, 255, 255, 255 });
    GXSetTevKColor(2, (GXColor){ 255, 255, 255, 255 });
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetCullMode(1);
}

// 0x802072B0 (1260 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPDrawBegin(const GXRenderModeObj* mode) {
    int width = mode->fbWidth;
    int height = mode->efbHeight;
    float projection[4][4];
    Mtx34 position;
    GXSetPixelFmt(0, 0);
    C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, -1.0f);
    GXSetProjection(projection, 1);
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    GXSetScissor(0, 0, width, height);
    PSMTXIdentity(position);
    GXLoadPosMtxImm(position, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(0, 1, 0, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetNumIndStages(0);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTexCoordGen2(1, 1, 4, 60, 0, 125);
    GXInvalidateTexAll();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 3, 0);
    GXSetVtxAttrFmt(7, 13, 1, 2, 0);
    GXSetNumTevStages(4);
    GXSetTevOrder(0, 1, 1, 255);
    GXSetTevColorIn(0, 15, 8, 14, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 1);
    GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 12);
    GXSetTevKAlphaSel(0, 28);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevOrder(1, 1, 2, 255);
    GXSetTevColorIn(1, 15, 8, 14, 0);
    GXSetTevColorOp(1, 0, 0, 1, 0, 0);
    GXSetTevAlphaIn(1, 7, 4, 6, 0);
    GXSetTevAlphaOp(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 13);
    GXSetTevKAlphaSel(1, 29);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevOrder(2, 0, 0, 255);
    GXSetTevColorIn(2, 15, 8, 12, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 4, 7, 7, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevOrder(3, 255, 255, 255);
    GXSetTevColorIn(3, 1, 0, 14, 15);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 7);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevKColorSel(3, 14);
    GXSetTevColorS10(1, lbl_802896C0);
    GXSetTevKColor(0, (GXColor){ 0, 0, 226, 88 });
    GXSetTevKColor(1, (GXColor){ 179, 0, 0, 182 });
    GXSetTevKColor(2, (GXColor){ 255, 0, 255, 128 });
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetCullMode(0);
}

static inline void GXPosition(short x, short y, short z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}
static inline void GXTexCoord(u16 u, u16 v) {
    GXWGFifo.u16 = u;
    GXWGFifo.u16 = v;
}

// 0x8020779C (476 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPDrawFrame(void* y, void* u, void* v, short left, short top, short textureWidth, short textureHeight, short width,
                  short height) {
    GXTexObj textureY, textureU, textureV;
    GXInitTexObj(&textureY, y, textureWidth, textureHeight, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureY, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureY, 0);
    GXInitTexObj(&textureU, u, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureU, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureU, 1);
    GXInitTexObj(&textureV, v, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureV, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureV, 2);
    GXBegin(128, 7, 4);
    GXPosition(left, top, 0);
    GXTexCoord(0, 0);
    GXPosition(left + width, top, 0);
    GXTexCoord(1, 0);
    GXPosition(left + width, top + height, 0);
    GXTexCoord(1, 1);
    GXPosition(left, top + height, 0);
    GXTexCoord(0, 1);
}
