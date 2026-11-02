#ifndef GAME_GC_VRAM_HPP
#define GAME_GC_VRAM_HPP

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef float f32;
typedef int xbool;

#define VRAM_MAX_TEXTURES            1024
#define VRAM_MAX_STAGES              8
#define VRAM_RENDER_TARGET_SENTINEL  (-666) // 0xFD66

// Forward declarations for SDK and engine types
struct _GXTexObj;
typedef struct _GXTexObj GXTexObj;

struct _GXTlutObj;
typedef struct _GXTlutObj GXTlutObj;

struct x_bitmap;

// Texture slot descriptor (4 bytes)
struct SGCTexture
{
    x_bitmap *m_pBitmap; // offset 0x00
};

// Hardware TEV stage state (12 bytes)
struct SGCTevStage
{
    s32 m_VRAMID;        // offset 0x00 (-1 if none)
    s32 m_bIsDXT3;       // offset 0x04
    u16 m_GCWrapU;       // offset 0x08
    u16 m_GCWrapV;       // offset 0x0A
};

// Complete GameCube VRAM Manager State (size: 0x1060 = 4,192 bytes)
struct SGC_VRAM
{
    SGCTexture  m_Textures[VRAM_MAX_TEXTURES]; // offset 0x0000 (size 0x1000)
    SGCTevStage m_TevStage[VRAM_MAX_STAGES];   // offset 0x1000 (size 0x0060)
};

// Global variables in GC_VRAM subsystem
extern SGC_VRAM *s_pVRAMGameCube; // 0x8029CAE8
extern f32 s_LODBias;             // 0x8029CAEC

// Function prototypes (0x8000CAA4 - 0x8000D37C)
s32 FindEmptyTextureSlot(void);                                                                      // 0x8000CAA4 (0xB4)
void InitTexture(x_bitmap *pBitmap, s32 tevStage, GXTexObj *pTexObj, GXTlutObj *pTlutObj, xbool *pbUseTlut); // 0x8000CB58 (0x414)
void VRAM_GC_Activate(x_bitmap *pBitmap, s32 tevStage, int flags);                                  // 0x8000CF6C (0x13C)
void VRAM_Init(void);                                                                                // 0x8000D0A8 (0x7C)
void VRAM_Kill(void);                                                                                // 0x8000D124 (0x38)
void VRAM_Register(x_bitmap *pBitmap, s32 iContext);                                                // 0x8000D15C (0x3C)
void VRAM_UnRegister(x_bitmap *pBitmap);                                                             // 0x8000D198 (0x3C)
void VRAM_Activate(x_bitmap *pBitmap);                                                               // 0x8000D1D4 (0x28)
void VRAM_Activate(x_bitmap *pBitmap, s32 minMip, s32 maxMip);                                       // 0x8000D1FC (0x24)
void VRAM_ActivateStage(x_bitmap *pBitmap, s32 tevStage);                                            // 0x8000D220 (0x24)
void VRAM_GC_Deactivate(s32 tevStage);                                                              // 0x8000D244 (0x28)
void VRAM_GC_SetWrapMode(s32 uMode, s32 vMode, s32 tevStage);                                       // 0x8000D26C (0x64)
void VRAM_SetWrapMode(s32 uMode, s32 vMode);                                                        // 0x8000D2D0 (0x5C)
void GC_SetMipK(float mipK);                                                                        // 0x8000D32C (0x38)
void VRAM_RegisterRenderTarget(x_bitmap &bitmap, int context);                                       // 0x8000D364 (0xC)
void UNREF(const void *pVector);                                                                     // 0x8000D370 (0x4)
int VRAM_GetRenderTargetBitmapFormat(void);                                                          // 0x8000D374 (0x8)

#endif // GAME_GC_VRAM_HPP
