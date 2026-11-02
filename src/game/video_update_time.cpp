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
