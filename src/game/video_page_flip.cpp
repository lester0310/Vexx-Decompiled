#include "game/GC_Video.hpp"

extern "C" {
    void GXDrawDone(void);
    void GXCopyDisp(void*, int);
    void VISetNextFrameBuffer(void*);
    void VIFlush(void);
    void VIWaitForRetrace(void);
    void VIDEO_UpdateTime(void);
    void GXInvalidateVtxCache(void);
    void GXInvalidateTexAll(void);
}

static void VIDEO_PreRender(void)
{
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

// 0x8000C5B8: VIDEO_PageFlip
void VIDEO_PageFlip(xbool bClearScreen)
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
