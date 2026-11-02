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
