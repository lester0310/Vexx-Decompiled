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
struct GxPalette {
    u32 format;                         // 0
    u32 address;                        // 4
    u16 count;                          // 8
};
struct GxTextureRegion {
    u32 even;                           // 0
    u32 odd;                            // 4
    u32 unknown;                        // 8
    u8 wide;                            // 12
    u8 cached;                          // 13
};
struct GxPaletteRegion {
    u32 address;                        // 0
    GxPalette palette;                  // 4
};
struct GxTexture {
    u32 mode;                           // 0
    u32 levels;                         // 4
    u32 image;                          // 8
    u32 address;                        // 12
    void* userData;                     // 16
    int format;                         // 20
    u32 palette;                        // 24
    u16 loadCount;                      // 28
    u8 loadFormat;                      // 30
    u8 flags;                           // 31
};
typedef GxTextureRegion* (*GxTextureRegionCallback)(GxTexture* texture, int map);
typedef GxPaletteRegion* (*GxPaletteRegionCallback)(u32 palette);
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
    u32 indirectMask;                         // 292
    u32 indirectScale0;                   // 296
    u32 indirectScale1;                   // 300
    u32 colorCombiner[16];              // 304
    u32 alphaCombiner[16];              // 368
    u32 combinerSelect[8];              // 432
    u32 blendMode;                      // 464
    u32 destinationAlpha;               // 468
    u32 depthMode;                      // 472
    u32 pixelControl;                   // 476
    u32 displaySource;                  // 480
    u32 displaySize;                    // 484
    u32 displayStride;                  // 488
    u32 displayCopy;                    // 492
    u32 textureSource;                  // 496
    u32 textureSize;                    // 500
    u32 textureStride;                  // 504
    u32 textureCopy;                    // 508
    u8 copiesDepth;                     // 512
    u32 generalMode;                    // 516
    GxTextureRegion textureRegions[8];        // 520
    GxTextureRegion paletteTextureRegions[4];  // 648
    u32 nextTextureRegion;              // 712
    u32 nextPaletteTextureRegion;       // 716
    GxPaletteRegion paletteRegions[20];       // 720
    GxTextureRegionCallback textureRegionCallback;       // 1040
    GxPaletteRegionCallback paletteRegionCallback;       // 1044
    u32 normalType;                     // 1048
    u8 hasNormals;                      // 1052
    u8 hasBinormals;                    // 1053
    int projectionType;                 // 1056
    f32 projection[6];                  // 1060
    f32 viewport[6];                    // 1084
    u8 rangeEnabled;                    // 1108
    f32 rangeSide;                      // 1112
    u32 textureImage[8];                // 1116
    u32 textureMode[8];                 // 1148
    u32 stageTexture[16];               // 1180
    u32 manualScale;                    // 1244
    u32 stageCoordinates;               // 1248
    int perfSource0;                    // 1252
    int perfSource1;                    // 1256
    u32 perfSelect;                     // 1260
    u8 inDisplayList;                   // 1264
    u8 saveContext;                     // 1265
    u8 dirtyFormats;                    // 1266
    u8 unknown1267;                     // 1267
    u32 dirty;                          // 1268
};
struct GxColor {
    u8 r, g, b, a;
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
#define SEND_TRANSFORM_REGISTER(address, value) (gxPipe.b = 0x10, gxPipe.w = (address), gxPipe.w = (value))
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
void GXInitFifoPtrs(GxFifo* fifo, void* read, void* write);
void GXInitFifoLimits(GxFifo* fifo, u32 high, u32 low);
void GXSetCPUFifo(GxFifo* fifo);
void GXSetGPFifo(GxFifo* fifo);
void __GXFifoInit();
void __GXCleanGPFifo();
GxFifo* GXGetCPUFifo();
GxFifo* GXGetGPFifo();

// Attributes, commands and geometry
void __GetImageTileCount(int format, u16 width, u16 height, u32* rows, u32* columns, u32* tiles);
void __GXSetVCD();
void __GXCalculateVLim();
void __GXSetVAT();
void GXSetMisc(int token, u32 value);
void GXFlush();
void __GXPEInit();
void __GXSetDirtyState();
void __GXSendFlushPrim();
void __GXSetGenMode();
void __GXSetSUTexRegs();
void __GXUpdateBPMask();

void __GXFlushTextureState();

// Other files
void PPCSync();
u32 PPCMfwpar();
void PPCMtwpar(u32);
u32 OSGetConsoleType();
Thread* OSGetCurrentThread();
s32 OSResumeThread(Thread*);
s32 OSSuspendThread(Thread*);
void OSInitThreadQueue(ThreadQueue*);
void OSSleepThread(ThreadQueue*);
void OSWakeupThread(ThreadQueue*);
}
