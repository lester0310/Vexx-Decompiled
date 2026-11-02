// Vexx (GJXP51) - Span 10: platform_gc_video_vram_suite
// 0x8000C14C - 0x8000D37C

#include "game/GC_Video.hpp"

#define FIFO_SIZE (256 * 1024)
#define ALIGN_32(x) (((x) + 31) & ~31)

extern "C" {
    void VIInit(void);
    void VIConfigure(GXRenderModeObj*);
    u32 VIPadFrameBufferWidth(u16);
    GXFifoObj* GXInit(void*, u32);
    void GXSetViewport(float, float, float, float, float, float);
    void GXSetScissor(u32, u32, u32, u32);
    void GXSetDispCopySrc(u16, u16, u16, u16);
    void GXSetDispCopyDst(u16, u16);
    void GXSetDispCopyYScale(float);
    void GXSetCullMode(int);
    void VISetNextFrameBuffer(void*);
    void VIFlush(void);
    void VISetBlack(int);
    void VIWaitForRetrace(void);
    void GXSetCopyClear(int, u32);
    void GXCopyDisp(void*, int);
    void GXDrawDone(void);
    void ENG_GetResolution(int&, int&);
    int VRAM_GetRenderTargetBitmapFormat(void);
}

// 0x8000C14C: VIDEO_InitModule
extern "C" err fn_8000C14C(void)
{
    VIInit();

    s_pEngineRenderMode = &s_EngineRenderMode;
    VIConfigure(s_pEngineRenderMode);

    u32 fbWidth = VIPadFrameBufferWidth(s_pEngineRenderMode->fbWidth);
    u32 fbSize = ALIGN_32(fbWidth * s_pEngineRenderMode->xfbHeight * 2);

    s_pVideoAllocation = operator new[]((fbSize * 2) + FIFO_SIZE);

    s_pEngineFrameBuffer1 = s_pVideoAllocation;
    s_pEngineFrameBuffer2 = (void*)((char*)s_pVideoAllocation + fbSize);
    s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;

    s_pDefaultFifo = (void*)((char*)s_pVideoAllocation + (fbSize * 2));
    s_pDefaultFifoObj = GXInit(s_pDefaultFifo, FIFO_SIZE);

    GXSetViewport(0.0f, 0.0f, (float)s_pEngineRenderMode->fbWidth, (float)s_pEngineRenderMode->xfbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, (u32)s_pEngineRenderMode->fbWidth, (u32)s_pEngineRenderMode->efbHeight);
    GXSetDispCopySrc(0, 0, s_pEngineRenderMode->fbWidth, s_pEngineRenderMode->efbHeight);
    GXSetDispCopyDst(s_pEngineRenderMode->fbWidth, s_pEngineRenderMode->xfbHeight);
    GXSetDispCopyYScale((float)s_pEngineRenderMode->xfbHeight / (float)s_pEngineRenderMode->efbHeight);

    VIDEO_GC_EnableTextureCopyFiltering(1);
    GXSetCullMode(0);

    VISetNextFrameBuffer(s_pEngineFrameBuffer1);
    s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;

    VIFlush();
    VISetBlack(0);
    VIFlush();

    VIWaitForRetrace();

    GXSetCopyClear(0, 0x00FFFFFF);
    GXCopyDisp(s_pEngineFrameBuffer1, 1);
    GXDrawDone();
    GXCopyDisp(s_pEngineFrameBuffer2, 1);
    GXDrawDone();
    GXCopyDisp(s_pEngineFrameBuffer1, 1);
    GXDrawDone();

    s_bClearEFB = 1;
    return ERR_SUCCESS;
}

#include "game/GC_Video.hpp"

extern "C" {
    f64 x_GetTime(void);
    u32 VIGetRetraceCount(void);
}

// 0x8000C498: VIDEO_UpdateTime
extern "C" void fn_8000C498(void)
{
    f64 currentTime = x_GetTime();
    f64 deltaTime = currentTime - s_LastFlipTime;
    s_LastFlipTime = currentTime;

    if (deltaTime > 0.0)
    {
        f64 fps = 1.0 / deltaTime;
        s_FrameTiming.frameInterval = deltaTime;
        s_FrameTiming.lastAdjustmentTime = fps;
    }
}

#include "game/GC_Video.hpp"

extern "C" {
    void GXDrawDone(void);
    void GXCopyDisp(void*, int);
    void VISetNextFrameBuffer(void*);
    void VIFlush(void);
    void VIWaitForRetrace(void);
    void GXInvalidateVtxCache(void);
    void GXInvalidateTexAll(void);
}

static void VIDEO_PreRender(void)
{
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

// 0x8000C5B8: VIDEO_PageFlip
extern "C" void fn_8000C5B8(xbool bClearScreen)
{
    GXDrawDone();

    if (bClearScreen)
    {
        GXCopyDisp(s_pEngineCurrentBuffer, s_bClearEFB);
    }

    GXDrawDone();

    VISetNextFrameBuffer(s_pEngineCurrentBuffer);
    VIFlush();
    VIWaitForRetrace();

    if (s_pEngineCurrentBuffer == s_pEngineFrameBuffer1)
    {
        s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;
    }
    else
    {
        s_pEngineCurrentBuffer = s_pEngineFrameBuffer1;
    }

    VIDEO_UpdateTime();
    VIDEO_PreRender();
}

#include "game/GC_Video.hpp"

extern "C" {
extern const f64 s_TimingResetValue __asm__("lbl_802586F0");
void VideoFreeAllocation(void *) __asm__("__dt__8CPosTypeFv");
void GXSetDrawSync(u16 token) __asm__("fn_8002A754");
u16 GXReadDrawSync(void) __asm__("fn_8002A80C");
void GXFlush(void) __asm__("fn_8002A62C");
GXFifoObj *GXGetCPUFifo(void);
void GXGetFifoPtrs(GXFifoObj *, void **, void **) __asm__("fn_80028628");
void GXSetBreakPt(void *) __asm__("fn_800286C0");
void GXInvalidateVtxCache(void) __asm__("fn_8002A28C");
void GXInvalidateTexAll(void) __asm__("fn_8002D11C");
void GXSetCopyClamp(int mode) __asm__("fn_8002B994");
}

// 0x8000C860: only the (nonzero, 0xFFFF) initialization path has effects.
// The historical ENG_SetFPS name is provisional; no rate is assigned here.
void ENG_SetFPS(int mode, int param)
{
    if (param == 0xFFFF && mode != 0)
    {
        s_FrameTiming.frameInterval = s_TimingResetValue;
        s_FrameTiming.lastAdjustmentTime = s_TimingResetValue;
    }
}

GXRenderModeObj *VIDEO_GetRenderMode(void)
{
    return s_pEngineRenderMode;
}

void ENG_SetAlphaBlendEnable(int bEnable)
{
    _g_GCN_ENG_SetAlphaBlendEnable = bEnable;
}

int ENG_GetAlphaBlendEnable(void)
{
    return _g_GCN_ENG_SetAlphaBlendEnable;
}

void VIDEO_KillModule(void)
{
    VideoFreeAllocation(s_pVideoAllocation);
    s_pVideoAllocation = 0;
    s_pEngineFrameBuffer1 = 0;
    s_pEngineFrameBuffer2 = 0;
    s_pEngineCurrentBuffer = 0;
    s_pDefaultFifo = 0;
}

xbool VIDEO_IsFieldMode(void)
{
    return s_pEngineRenderMode->field_rendering == 1;
}

void VIDEO_GC_EnableTextureCopyFiltering(xbool bEnable)
{
    s_bTextureCopyFiltering = bEnable;
    if (bEnable)
        s_bClearEFB = 1;
}

void ENG_BeginRenderMode(void)
{
    void *readPtr;
    void *writePtr;
    GXSetDrawSync(0xBEEF);
    while (GXReadDrawSync() != 0xBEEF) {}
    GXFlush();
    GXSetDrawSync(0xD00F);
    GXFlush();
    GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
    GXSetBreakPt(writePtr);
    while (GXReadDrawSync() != 0xD00F) {}
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    GXFlush();
    GXSetDrawSync(0xBEEF);
    GXFlush();
    GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
    GXSetBreakPt(writePtr);
}

void GC_DRAW_Clear(int clearMode)
{
    switch (clearMode)
    {
    case 0: GXSetCopyClamp(0); break;
    case 1: GXSetCopyClamp(1); break;
    case 2: GXSetCopyClamp(2); break;
    }
}

void ENG_SetGlobalAlpha(float alpha)
{
    s_GlobalAlpha = alpha;
}

void ENG_InitDefaultFrameRate(void)
{
    ENG_SetFPS(1, 0xFFFF);
}

#include "game/GC_VRAM.hpp"

extern "C" {
    void x_memset(void* dst, int val, int len);
    void GXInitTexObj(void*, void*, u16, u16, int, int, int, int);
    void GXInitTexObjCI(void*, void*, u16, u16, int, int, int, int, int);
    void GXInitTlutObj(void*, void*, int, int);
    void GXInitTexObjLOD(void*, int, int, float, float, float, int, int, int);
    void GXLoadTexObj(void*, int);
    void GXLoadTlut(void*, int);
    int ENG_GetAlphaBlendEnable(void);
}

struct x_bitmap {
    char pad0[0x18];
    s16 m_VRAMID;
    s16 pad1A;
    void* m_pData;
    void* m_pClut;
    s32 m_Width;
    s32 m_Height;
    s32 m_Format;
    s32 m_BPP;
    s32 m_NMips;
};

// 0x8000CAA4: FindEmptyTextureSlot
s32 FindEmptyTextureSlot(void)
{
    if (!s_pVRAMGameCube) return -1;

    for (s32 i = 0; i < VRAM_MAX_TEXTURES; i++)
    {
        if (s_pVRAMGameCube->m_Textures[i].m_pBitmap == 0)
        {
            return i;
        }
    }
    return -1;
}

// 0x8000CB58: InitTexture
void InitTexture(x_bitmap *pBitmap, s32 tevStage, GXTexObj *pTexObj, GXTlutObj *pTlutObj, xbool *pbUseTlut)
{
    if (!pBitmap || !pTexObj) return;

    int uWrap = s_pVRAMGameCube->m_TevStage[tevStage].m_GCWrapU;
    int vWrap = s_pVRAMGameCube->m_TevStage[tevStage].m_GCWrapV;
    int hasMips = (pBitmap->m_NMips > 1) ? 1 : 0;

    if (pBitmap->m_pClut != 0)
    {
        *pbUseTlut = 1;
        int ciFmt = (pBitmap->m_BPP == 4) ? 1 : 2;
        GXInitTexObjCI(pTexObj, pBitmap->m_pData, (u16)pBitmap->m_Width, (u16)pBitmap->m_Height,
                       ciFmt, uWrap, vWrap, hasMips, tevStage);
        if (pTlutObj)
        {
            GXInitTlutObj(pTlutObj, pBitmap->m_pClut, 2, 256);
        }
    }
    else
    {
        *pbUseTlut = 0;
        int texFmt = 0;
        switch (pBitmap->m_BPP)
        {
        case 4: texFmt = 0; break;
        case 8: texFmt = 1; break;
        case 16: texFmt = 2; break;
        default: texFmt = 4; break;
        }

        GXInitTexObj(pTexObj, pBitmap->m_pData, (u16)pBitmap->m_Width, (u16)pBitmap->m_Height,
                     texFmt, uWrap, vWrap, hasMips);
    }
}

// 0x8000CF6C: VRAM_GC_Activate
void VRAM_GC_Activate(x_bitmap *pBitmap, s32 tevStage, int flags)
{
    if (!pBitmap || !s_pVRAMGameCube) return;
    if (tevStage < 0 || tevStage >= VRAM_MAX_STAGES) return;

    s_pVRAMGameCube->m_TevStage[tevStage].m_VRAMID = pBitmap->m_VRAMID;
}

// 0x8000D0A8: VRAM_Init
void VRAM_Init(void)
{
    s_pVRAMGameCube = (SGC_VRAM*)operator new(sizeof(SGC_VRAM));
    if (s_pVRAMGameCube)
    {
        x_memset(s_pVRAMGameCube, 0, sizeof(SGC_VRAM));
        for (s32 i = 0; i < VRAM_MAX_STAGES; i++)
        {
            s_pVRAMGameCube->m_TevStage[i].m_VRAMID = -1;
            s_pVRAMGameCube->m_TevStage[i].m_bIsDXT3 = 0;
            s_pVRAMGameCube->m_TevStage[i].m_GCWrapU = 1;
            s_pVRAMGameCube->m_TevStage[i].m_GCWrapV = 1;
        }
    }
}

// 0x8000D124: VRAM_Kill
void VRAM_Kill(void)
{
    if (s_pVRAMGameCube)
    {
        operator delete(s_pVRAMGameCube);
        s_pVRAMGameCube = 0;
    }
}

// 0x8000D15C: VRAM_Register
void VRAM_Register(x_bitmap *pBitmap, s32 iContext)
{
    if (!pBitmap) return;

    s32 slot = FindEmptyTextureSlot();
    if (slot >= 0)
    {
        s_pVRAMGameCube->m_Textures[slot].m_pBitmap = pBitmap;
        pBitmap->m_VRAMID = (s16)slot;
    }
}

// 0x8000D198: VRAM_UnRegister
void VRAM_UnRegister(x_bitmap *pBitmap)
{
    if (!pBitmap || !s_pVRAMGameCube) return;

    s32 id = pBitmap->m_VRAMID;
    if (id >= 0 && id < VRAM_MAX_TEXTURES)
    {
        s_pVRAMGameCube->m_Textures[id].m_pBitmap = 0;
        pBitmap->m_VRAMID = -1;
    }
}

// 0x8000D1D4: VRAM_Activate
void VRAM_Activate(x_bitmap *pBitmap)
{
    VRAM_GC_Activate(pBitmap, 0, 0);
}

// 0x8000D1FC: VRAM_Activate (mip overload)
void VRAM_Activate(x_bitmap *pBitmap, s32 minMip, s32 maxMip)
{
    VRAM_GC_Activate(pBitmap, 0, 0);
}

// 0x8000D220: VRAM_ActivateStage
void VRAM_ActivateStage(x_bitmap *pBitmap, s32 tevStage)
{
    VRAM_GC_Activate(pBitmap, tevStage, 1);
}

// 0x8000D244: VRAM_GC_Deactivate
void VRAM_GC_Deactivate(s32 tevStage)
{
    if (s_pVRAMGameCube && tevStage >= 0 && tevStage < VRAM_MAX_STAGES)
    {
        s_pVRAMGameCube->m_TevStage[tevStage].m_VRAMID = -1;
    }
}

// 0x8000D26C: VRAM_GC_SetWrapMode
void VRAM_GC_SetWrapMode(s32 uMode, s32 vMode, s32 tevStage)
{
    if (s_pVRAMGameCube && tevStage >= 0 && tevStage < VRAM_MAX_STAGES)
    {
        s_pVRAMGameCube->m_TevStage[tevStage].m_GCWrapU = (u16)uMode;
        s_pVRAMGameCube->m_TevStage[tevStage].m_GCWrapV = (u16)vMode;
    }
}

// 0x8000D2D0: VRAM_SetWrapMode
void VRAM_SetWrapMode(s32 uMode, s32 vMode)
{
    VRAM_GC_SetWrapMode(uMode, vMode, 0);
}

// 0x8000D32C: GC_SetMipK
void GC_SetMipK(float mipK)
{
    if (mipK < -3.95f) mipK = -3.95f;
    if (mipK > 3.95f) mipK = 3.95f;
    s_LODBias = mipK;
}

// 0x8000D364: VRAM_RegisterRenderTarget
void VRAM_RegisterRenderTarget(x_bitmap &bitmap, int context)
{
    bitmap.m_VRAMID = VRAM_RENDER_TARGET_SENTINEL;
}

// 0x8000D370: UNREF
void UNREF(const void *pVector)
{
}

// 0x8000D374: VRAM_GetRenderTargetBitmapFormat
int VRAM_GetRenderTargetBitmapFormat(void)
{
    return 0x2A;
}
