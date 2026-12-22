// Vexx (GJXP51) - types and functions shared by the Dolphin graphics library files
#pragma once

#include "game/platform_dolphin_sdk_types.hpp"

typedef signed char s8;
typedef float f32;

struct GxFifo {
    void* base;                         // 0
    void* top;                          // 4
    u32 size;                           // 8
    u32 highWatermark;                  // 12
    u32 lowWatermark;                   // 16
    void* read;                         // 20
    void* write;                        // 24
    s32 count;                          // 28
    u32 reserved[24];                   // 32
};
struct GxRegion {
    u32 words[4];
};
// Shadow copies of the graphics registers
struct GxState {
    u16 noVertices;                     // 0
    u16 bpSent;                         // 2
    u16 vertexCount;                    // 4
    u16 vertexSize;                     // 6
    u32 cpEnable;                       // 8
    u32 cpStatus;                       // 12
    u32 cpClear;                        // 16
    u32 descriptorLow;                  // 20
    u32 descriptorHigh;                 // 24
    u32 formatA[8];                     // 28
    u32 formatB[8];                     // 60
    u32 formatC[8];                     // 92
    u32 lineSize;                       // 124
    u32 matrixIndexA;                   // 128
    u32 matrixIndexB;                   // 132
    u32 arrayBase[4];                   // 136
    u32 arrayStride[4];                 // 152
    u32 ambientColor[2];                // 168
    u32 materialColor[2];               // 176
    u32 textureScaleS[8];               // 184
    u32 textureScaleT[8];               // 216
    u32 scissorTopLeft;                 // 248
    u32 scissorBottomRight;             // 252
    u32 textureOrder[8];                // 256
    u32 indirectOrder;                  // 288
    u32 bpMask;                         // 292
    u32 indirectMask;                   // 296
    u32 textureStage;                   // 300
    u32 colorCombiner[16];              // 304
    u32 alphaCombiner[16];              // 368
    u32 combinerSelect[8];              // 432
    u32 depthMode;                      // 464
    u32 blendMode;                      // 468
    u32 destinationAlpha;               // 472
    u32 pixelControl;                   // 476
    u32 copyDisplay[7];                 // 480
    u32 copyControl;                    // 508
    u32 copyTexture;                    // 512
    u32 generalMode;                    // 516
    GxRegion textureRegions[8];         // 520
    GxRegion paletteTextureRegions[4];  // 648
    u32 nextTextureRegion;              // 712
    u32 nextPaletteTextureRegion;       // 716
    GxRegion paletteRegions[20];        // 720
    void* textureRegionCallback;        // 1040
    void* paletteRegionCallback;        // 1044
    u32 normalType;                     // 1048
    u8 hasNormals;                      // 1052
    u8 hasBinormals;                    // 1053
    u8 unknown1054[210];                // 1054
    u8 inDisplayList;                   // 1264
    u8 saveContext;                     // 1265
    u8 flushNeeded;                     // 1266
    u8 unknown1267;                     // 1267
    u32 dirty;                          // 1268
};
union GxPipe {
    volatile u8 b;
    volatile u16 h;
    volatile u32 w;
    volatile f32 f;
};
enum GxBool { GX_FALSE, GX_TRUE };

// Replaces a field of a shadow register
#define SET_FIELD(word, size, shift, value) \
    ((word) = ((u32)(word) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(value) << (shift)))
#define SEND_PIXEL_REGISTER(value) (gxPipe.b = 0x61, gxPipe.w = (value))

extern "C" {
extern GxPipe gxPipe : 0xCC008000;
extern GxState* gx;
extern volatile u32* __piReg;
extern volatile u16* __cpReg;
extern volatile u16* __peReg;
extern volatile u16* __memReg;

// Fifo
void GXInitFifoBase(GxFifo* fifo, void* base, u32 size);
void fn_80028324(GxFifo* fifo, void* read, void* write);
void fn_80028394(GxFifo* fifo, u32 high, u32 low);
void GXSetCPUFifo(GxFifo* fifo);
void GXSetGPFifo(GxFifo* fifo);
void __GXFifoInit();
void fn_800288CC();
GxFifo* GXGetCPUFifo();
GxFifo* fn_800289D0();

// Attributes, commands and geometry
void fn_800294CC();
void fn_80029520();
void fn_80029F1C();
void GXSetMisc(int token, u32 value);
void fn_8002A62C();
void __GXPEInit();
void fn_8002ABAC();
void fn_8002AD3C();
void fn_8002AF68();
void fn_8002D258();
void fn_8002DBF4();

// Other files
void fn_8001A298();
u32 fn_8001A2C4();
void PPCMtwpar(u32);
u32 fn_80030204();
Thread* fn_80034848();
s32 fn_80034F24(Thread*);
s32 fn_800351AC(Thread*);
void fn_80034838(ThreadQueue*);
void fn_8003531C(ThreadQueue*);
void fn_80035408(ThreadQueue*);
}
