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
