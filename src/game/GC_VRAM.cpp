// GameCube texture memory: registers bitmaps and loads them as GX textures (0x8000CAA4 - 0x8000D390)

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802586F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258724[] = "OS HALTED in DebugHalt()\n";
}

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
typedef int xbool;

#define VRAM_MAX_TEXTURES 1024
#define VRAM_MAX_STAGES 8
#define VRAM_RENDER_TARGET (-666)

struct x_bitmap {
    struct mip {
        s32 Offset;
        s16 Width;
        s16 Height;
    };
    enum format { FMT_1 = 1, FMT_15 = 15, FMT_16_565 = 29, FMT_47 = 47, FMT_53 = 53 };

    u8* m_pClut;        // 0x00
    u8* m_pPixel;       // 0x04
    s32 m_DataSize;     // 0x08
    s32 m_ClutSize;     // 0x0C
    s16 m_Width;        // 0x10
    s16 m_Height;       // 0x12
    s32 unknown14;
    s16 m_VRAMID;       // 0x18
    s16 unknown1A;
    u8 m_LastColor;     // 0x1C
    s8 m_Format;        // 0x1D
    u8 unknown1E;
    s8 m_NMips;         // 0x1F

    xbool IsClutBased() const { return m_pClut != 0; }
    s32 GetNMips() const { return m_NMips; }
    s32 GetNColors() const { return m_pClut ? m_LastColor + 1 : 0; }
    u8* GetPixelData() const 
    {
        if (m_NMips)
            return m_pPixel + ((mip*)m_pPixel)->Offset;
        return m_pPixel;
    }
    s32 GetWidth() const { return m_NMips ? ((mip*)m_pPixel)->Width : m_Width; }
    s32 GetHeight() const { return m_NMips ? ((mip*)m_pPixel)->Height : m_Height; }
};

struct BitmapFormatInfo {
    s32 unknown0[2];
    s32 BPP;            // 0x08
    s32 unknownC[10];
};

struct GXTexObj {
    u32 data[8];
};

struct GXTlutObj {
    u32 data[4];
};

struct TextureStage {
    s32 VRAMID;
    s32 WrapU;
    s32 WrapV;
};

struct TextureMemory {
    x_bitmap* Textures[VRAM_MAX_TEXTURES];
    TextureStage Stages[VRAM_MAX_STAGES];
};

extern "C" {
extern TextureMemory* s_pVRAM __asm__("lbl_8029CAE8");
extern f32 s_LODBias __asm__("lbl_8029CAEC");
extern const BitmapFormatInfo s_FormatInfo[] __asm__("s_Format__8x_bitmap");

int ENG_GetAlphaBlendEnable(void);
void DCFlushRange(void*, u32) __asm__("DCFlushRange");

void GXSetNumChans(u8) __asm__("GXSetNumChans");
void GXSetNumTexGens(u8) __asm__("GXSetNumTexGens");
void GXSetNumTevStages(u8) __asm__("GXSetNumTevStages");
void GXSetTevOp(int stage, int mode) __asm__("GXSetTevOp");
void GXSetTevOrder(int stage, int coordinate, int map, int color) __asm__("GXSetTevOrder");
void GXSetTexCoordGen2(int, int, int, u32, u8, u32) __asm__("GXSetTexCoordGen2");
void GXInitTexObj(GXTexObj*, void*, u16, u16, int, int, int, u8) __asm__("GXInitTexObj");
void GXInitTexObjCI(GXTexObj*, void*, u16, u16, int, int, int, u8, u32) __asm__("GXInitTexObjCI");
void GXInitTexObjLOD(GXTexObj*, int, int, f32, f32, f32, u8, u8, int) __asm__("GXInitTexObjLOD");
void GXInitTlutObj(GXTlutObj*, void*, int, u16) __asm__("GXInitTlutObj");
void GXLoadTlut(GXTlutObj*, u32) __asm__("GXLoadTlut");
void GXLoadTexObj(GXTexObj*, int) __asm__("GXLoadTexObj");
}

void* operator new(unsigned int, const char* file, int line) __asm__("fn_801386E4");
extern "C" void x_free(void*) __asm__("__dt__8CPosTypeFv");
void* x_memset(void*, int, int);

static const int s_TevStages[VRAM_MAX_STAGES] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static const int s_TexMaps[VRAM_MAX_STAGES] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static const u32 s_Tluts[VRAM_MAX_STAGES] = { 0, 1, 2, 3, 4, 5, 6, 7 };

extern "C" {
s32 VRAM_AddTexture__FP8x_bitmap(x_bitmap*);                                                       // AddTexture
void VRAM_InitTextureObject__FP8x_bitmapiP8GXTexObjP9GXTlutObjPi(x_bitmap*, s32 stage, GXTexObj*, GXTlutObj*, xbool* pUseTlut);   // InitTexture
void VRAM_LoadTexture__FP8x_bitmapii(x_bitmap*, s32 stage, xbool textureOnly);                        // VRAM_GC_Activate
void VRAM_Init__Fv(void);                                                           // VRAM_Init
void VRAM_KillModule__Fv(void);                                                           // VRAM_Kill
void VRAM_Register__FR8x_bitmap(x_bitmap*);                                                      // VRAM_Register
void VRAM_UnRegister__FR8x_bitmap(x_bitmap*);                                                      // VRAM_UnRegister
void VRAM_Activate__FRC8x_bitmap(x_bitmap*);                                                      // VRAM_Activate
void VRAM_ActivateStage__FRC8x_bitmapi(x_bitmap*, s32 stage);                                           // VRAM_Activate, with a stage
void VRAM_ActivateTextureOnly__FP8x_bitmapi(x_bitmap*, s32 stage);                                           // VRAM_Activate, texture only
void VRAM_DeactivateStage__Fi(s32 stage);                                                      // VRAM_Deactivate
void VRAM_SetStageWrapMode__Fiii(s32 u, s32 v, s32 stage);                                        // VRAM_SetWrapMode, with a stage
void VRAM_SetWrapMode__Fii(s32 u, s32 v);                                                   // VRAM_SetWrapMode
void VRAM_SetLODBias__Ff(f32 bias);                                                       // GC_SetMipK
}

static inline s32 FindFreeTexture()
{
    for (s32 i = 0; i < VRAM_MAX_TEXTURES; i++)
    {
        if (!s_pVRAM->Textures[i])
            return i;
    }
    return -1;
}

// 0x8000CAA4: give the bitmap a texture slot and write its data out of the cache
// Name INFERRED (not recovered): describes what the code does.
s32 VRAM_AddTexture__FP8x_bitmap(x_bitmap* pBitmap)
{
    s32 id = FindFreeTexture();
    if (id == -1)
        return -1;
    s_pVRAM->Textures[id] = pBitmap;
    if (pBitmap->IsClutBased())
        DCFlushRange(pBitmap->m_pClut, pBitmap->m_ClutSize);
    DCFlushRange(pBitmap->m_pPixel, pBitmap->m_DataSize);
    return id;
}

// 0x8000CB58: fill in the GX texture and palette objects of a bitmap
//
// The two do { } while (0) blocks below are inferred, and the project owner approved them on 2026-12-22. They do not
// change what the code does. They are here because retail's register order needs them:
// - The compiler counts each use of a variable inside a loop twice when it decides which variable gets a register
//   first, and a do { } while (0) is a loop to it, although it runs once.
// - Retail has pTexture in r29, colors in r28, format in r27 and pTlut in r26. Without the blocks, colors comes last and
//   the last three registers rotate. The first block moves colors up, the second keeps pTexture ahead of it.
// The original most likely had macros here. Their names and exact extent are not in the binary: the second block could
// also hold only the last GXInitTexObj or GXInitTexObjLOD call. Replace the blocks if the real macros are found.
// Name INFERRED (not recovered): describes what the code does.
void VRAM_InitTextureObject__FP8x_bitmapiP8GXTexObjP9GXTlutObjPi(x_bitmap* pBitmap, s32 stage, GXTexObj* pTexture, GXTlutObj* pTlut, xbool* pUseTlut)
{
    int minFilter;
    xbool sharp;

    if (pBitmap->IsClutBased())
    {
        int format = 9;
        int colors = 1;
        if (s_FormatInfo[pBitmap->m_Format].BPP == 4)
            format = 8;
        // First inferred wrapper: see the comment above this function.
        do
        {
            if (pBitmap->m_Format != x_bitmap::FMT_1 && pBitmap->m_Format != x_bitmap::FMT_15)
                colors = 2;
        } while (0);
        *pUseTlut = 1;
        GXInitTexObjCI(pTexture, pBitmap->GetPixelData(), pBitmap->GetWidth(), pBitmap->GetHeight(), format,
                       s_pVRAM->Stages[stage].WrapU, s_pVRAM->Stages[stage].WrapV, pBitmap->GetNMips() > 1,
                       s_Tluts[stage]);
        GXInitTlutObj(pTlut, pBitmap->m_pClut, colors, pBitmap->GetNColors());
        minFilter = 2;
        sharp = 0;
    }
    else
    {
        int format = 6;
        switch (s_FormatInfo[pBitmap->m_Format].BPP)
        {
        case 4:
            format = 0;
            break;
        case 8:
            if (pBitmap->m_Format == x_bitmap::FMT_47)
                format = 1;
            else
                format = 14;
            break;
        case 16:
            if (pBitmap->m_Format == x_bitmap::FMT_16_565)
                format = 4;
            else if (pBitmap->m_Format == x_bitmap::FMT_53)
                format = 3;
            else
                format = 5;
            break;
        case 32:
            break;
        default:
            format = 6;
            break;
        }
        *pUseTlut = 0;
        if (pBitmap->m_Format == x_bitmap::FMT_53)
        {
            GXInitTexObj(pTexture, pBitmap->GetPixelData(), pBitmap->GetWidth(), pBitmap->GetHeight(), format,
                         s_pVRAM->Stages[stage].WrapU, s_pVRAM->Stages[stage].WrapV, 0);
            GXInitTexObjLOD(pTexture, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            return;
        }
        GXInitTexObj(pTexture, pBitmap->GetPixelData(), pBitmap->GetWidth(), pBitmap->GetHeight(), format,
                     s_pVRAM->Stages[stage].WrapU, s_pVRAM->Stages[stage].WrapV, pBitmap->GetNMips() > 1);
        minFilter = 5;
        sharp = 0;
    }

    // Second inferred wrapper: see the comment above this function.
    do
    {
        if (pBitmap->GetNMips() > 1)
        {
            u8 clampBias;
            u8 edgeLOD;
            if (!sharp)
            {
                clampBias = s_LODBias != 0.0f;
                edgeLOD = 0;
            }
            else
            {
                clampBias = 1;
                edgeLOD = 1;
            }
            GXInitTexObjLOD(pTexture, minFilter, 1, 0.0f, pBitmap->GetNMips() - 1, s_LODBias, clampBias, edgeLOD, 0);
        }
    } while (0);
}

// 0x8000CF6C: load a registered bitmap as the texture of a stage
// Name INFERRED (not recovered): describes what the code does.
void VRAM_LoadTexture__FP8x_bitmapii(x_bitmap* pBitmap, s32 stage, xbool textureOnly)
{
    if (ENG_GetAlphaBlendEnable() == 1)
        return;
    s32 id = pBitmap->m_VRAMID;
    if (id < 0 || id >= VRAM_MAX_TEXTURES)
        return;

    if (!textureOnly)
    {
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(stage + 1);
        if (stage > 0)
            GXSetTevOp(s_TevStages[0], 0);
        GXSetTevOp(s_TevStages[stage], 0);
        GXSetTevOrder(s_TevStages[stage], 0, s_TexMaps[stage], 4);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    }

    s_pVRAM->Stages[stage].VRAMID = id;
    GXTexObj texture;
    GXTlutObj tlut;
    xbool useTlut;
    VRAM_InitTextureObject__FP8x_bitmapiP8GXTexObjP9GXTlutObjPi(pBitmap, stage, &texture, &tlut, &useTlut);
    if (useTlut)
        GXLoadTlut(&tlut, s_Tluts[stage]);
    GXLoadTexObj(&texture, s_TexMaps[stage]);
}

// 0x8000D0A8
void VRAM_Init__Fv(void)
{
    s_pVRAM = new ("", 0) TextureMemory;
    x_memset(s_pVRAM, 0, sizeof(TextureMemory));
    for (s32 i = 0; i < VRAM_MAX_STAGES; i++)
    {
        s_pVRAM->Stages[i].VRAMID = -1;
        s_pVRAM->Stages[i].WrapU = 1;
        s_pVRAM->Stages[i].WrapV = 1;
    }
}

// 0x8000D124
// Name INFERRED (not recovered): describes what the code does.
void VRAM_KillModule__Fv(void)
{
    x_free(s_pVRAM);
    s_pVRAM = 0;
}

// 0x8000D15C
void VRAM_Register__FR8x_bitmap(x_bitmap* pBitmap)
{
    if (pBitmap->m_VRAMID == -1)
        pBitmap->m_VRAMID = VRAM_AddTexture__FP8x_bitmap(pBitmap);
}

// 0x8000D198
void VRAM_UnRegister__FR8x_bitmap(x_bitmap* pBitmap)
{
    s32 id = pBitmap->m_VRAMID;
    if (id == -1)
        return;
    if (id >= 0 && id < VRAM_MAX_TEXTURES && s_pVRAM)
        s_pVRAM->Textures[id] = 0;
    pBitmap->m_VRAMID = -1;
}

// 0x8000D1D4
void VRAM_Activate__FRC8x_bitmap(x_bitmap* pBitmap)
{
    VRAM_LoadTexture__FP8x_bitmapii(pBitmap, 0, 0);
}

// 0x8000D1FC
void VRAM_ActivateStage__FRC8x_bitmapi(x_bitmap* pBitmap, s32 stage)
{
    VRAM_LoadTexture__FP8x_bitmapii(pBitmap, stage, 0);
}

// 0x8000D220
// Name INFERRED (not recovered): describes what the code does.
void VRAM_ActivateTextureOnly__FP8x_bitmapi(x_bitmap* pBitmap, s32 stage)
{
    VRAM_LoadTexture__FP8x_bitmapii(pBitmap, stage, 1);
}

// 0x8000D244
void VRAM_DeactivateStage__Fi(s32 stage)
{
    if (s_pVRAM->Stages[stage].VRAMID != -1)
        s_pVRAM->Stages[stage].VRAMID = -1;
}

// 0x8000D26C: 0 clamps, 1 repeats, 2 mirrors; other values leave the mode unchanged
// Name INFERRED (not recovered): describes what the code does.
void VRAM_SetStageWrapMode__Fiii(s32 u, s32 v, s32 stage)
{
    TextureStage* pStage = &s_pVRAM->Stages[stage];
    switch (u)
    {
    case 0: pStage->WrapU = 0; break;
    case 1: pStage->WrapU = 1; break;
    case 2: pStage->WrapU = 2; break;
    }
    switch (v)
    {
    case 0: pStage->WrapV = 0; break;
    case 1: pStage->WrapV = 1; break;
    case 2: pStage->WrapV = 2; break;
    }
}

// 0x8000D2D0
void VRAM_SetWrapMode__Fii(s32 u, s32 v)
{
    TextureStage* pStage = &s_pVRAM->Stages[0];
    switch (u)
    {
    case 0: pStage->WrapU = 0; break;
    case 1: pStage->WrapU = 1; break;
    case 2: pStage->WrapU = 2; break;
    }
    switch (v)
    {
    case 0: pStage->WrapV = 0; break;
    case 1: pStage->WrapV = 1; break;
    case 2: pStage->WrapV = 2; break;
    }
}

// 0x8000D32C
// Name INFERRED (not recovered): describes what the code does.
void VRAM_SetLODBias__Ff(f32 bias)
{
    s_LODBias = bias;
    if (s_LODBias < -3.95f)
        s_LODBias = -3.95f;
    if (s_LODBias > 3.95f)
        s_LODBias = 3.95f;
}

// 0x8000D364
void VRAM_RegisterRenderTarget(x_bitmap& bitmap, int)
{
    bitmap.m_VRAMID = VRAM_RENDER_TARGET;
}

// 0x8000D370
extern "C" void UNREF__FRCQ25x_std84vector_(void)
{
}

// 0x8000D374
int VRAM_GetRenderTargetBitmapFormat(void)
{
    return 42;
}

// 0x8000D37C
int VRAM_GetRenderTargetSuggestedHeight()
{
    return 256;
}

// 0x8000D384
int VRAM_GetRenderTargetSuggestedWidth()
{
    return 256;
}

// 0x8000D38C
void VRAM_UnRegisterRenderTarget(x_bitmap& bitmap)
{
}
