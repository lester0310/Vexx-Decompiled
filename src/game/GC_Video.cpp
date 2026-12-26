// GameCube video: display setup, page flip and frame timing (0x8000C14C - 0x8000CAA4)

#include "game/GC_Video.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80258620[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025864C[] = "OS HALTED in DebugHalt()\n";

extern "C" {
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
f32 s_GlobalAlpha __attribute__((aligned(8))) = 1.3f;
s32 s_MaxRasterTime = 0;
s32 _g_GCN_ENG_SetAlphaBlendEnable = 0;
void* s_pVideoAllocation = 0;
void* s_pEngineFrameBuffer1 = 0;
void* s_pEngineFrameBuffer2 = 0;
void* s_pEngineCurrentBuffer = 0;
void* s_pDefaultFifo = 0;
GXFifoObj* s_pDefaultFifoObj = 0;
GXRenderModeObj* s_pEngineRenderMode = 0;
// PAL, 640 by 480, interlaced
GXRenderModeObj s_EngineRenderMode = {
    4, 640, 480, 480, 40, 47, 640, 480, 0, 1, 0, 0,
    {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
    {4, 8, 12, 16, 12, 8, 4}
};
xbool s_bTextureCopyFiltering = 1;
xbool s_bClearEFB = 0;
}

extern "C" { VideoFrameTiming s_FrameTiming; }

struct GXColor {
    u8 r, g, b, a;
};

struct x_bitmap {
    char unknown0[0x18];
    s16 m_VRAMID;       // 0x18

    enum format { FMT_NULL };
    void SetupRenderTargetBitmap(format type, int width, int height)
        __asm__("SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii");
};

extern s64 s_TicksPerSecond __asm__("g_sTimerTicksPerSecond");

void* operator new[](unsigned int size, const char* file, int line) __asm__("x_fn_malloc__FiPCci");
void ENG_GetResolution(int& width, int& height) __asm__("ENG_GetResolution__FRiRi");
int VRAM_GetRenderTargetBitmapFormat(void);
void VRAM_UnRegisterRenderTarget(x_bitmap& bitmap);
double x_GetTime(void);
int x_printf(const char* format, ...);

extern "C" {
x_bitmap* ENG_GetRenderTarget(void) __asm__("ENG_GetRenderTarget__Fv");
s64 GetTicks(void) __asm__("x_GetTimerTicks__Fv");
void VideoFreeAllocation(void *) __asm__("x_free__FPv");

void VIInit(void) __asm__("VIInit");
void VIConfigure(GXRenderModeObj*) __asm__("VIConfigure");
void VISetNextFrameBuffer(void*) __asm__("VISetNextFrameBuffer");
void VIFlush(void) __asm__("VIFlush");
void VISetBlack(int) __asm__("VISetBlack");
void VIWaitForRetrace(void) __asm__("VIWaitForRetrace");

GXFifoObj* GXInit(void*, u32);
f32 GXGetYScaleFactor(u16 drawn, u16 shown) __asm__("GXGetYScaleFactor");
u32 GXGetNumXfbLines(u16 drawn, f32 scale) __asm__("GXGetNumXfbLines");
void GXSetViewport(f32, f32, f32, f32, f32, f32) __asm__("GXSetViewport");
void GXSetScissor(u32, u32, u32, u32) __asm__("GXSetScissor");
void GXSetDispCopySrc(u16, u16, u16, u16) __asm__("GXSetDispCopySrc");
void GXSetDispCopyDst(u16, u16) __asm__("GXSetDispCopyDst");
u32 GXSetDispCopyYScale(f32) __asm__("GXSetDispCopyYScale");
void GXSetCopyFilter(u8 aa, u8 samples[12][2], u8 filter, u8 weights[7]) __asm__("GXSetCopyFilter");
void GXSetCopyClamp(int mode) __asm__("GXSetCullMode");
void GXSetPixelFmt(int pixel, int depth) __asm__("GXSetPixelFmt");
void GXSetDispCopyGamma(int gamma) __asm__("GXSetDispCopyGamma");
void GXSetColorUpdate(u8 enable) __asm__("GXSetColorUpdate");
void GXSetCopyClear(GXColor color, u32 depth) __asm__("GXSetCopyClear");
void GXCopyDisp(void*, u8 clear) __asm__("GXCopyDisp");
void GXDrawDone(void) __asm__("GXDrawDone");
void GXSetDrawSync(u16 token) __asm__("GXSetDrawSync");
u16 GXReadDrawSync(void) __asm__("GXReadDrawSync");
void GXFlush(void) __asm__("GXFlush");
GXFifoObj *GXGetCPUFifo(void);
void GXGetFifoPtrs(GXFifoObj *, void **, void **) __asm__("GXGetFifoPtrs");
void GXSetBreakPt(void *) __asm__("GXEnableBreakPt");
void GXInvalidateVtxCache(void) __asm__("GXInvalidateVtxCache");
void GXInvalidateTexAll(void) __asm__("GXInvalidateTexAll");
}

#define FIFO_SIZE 0x100000

// 0x8000C14C: allocate two frame buffers and the command FIFO, and set the display up
// Name INFERRED (not recovered): describes what the code does.
err VIDEO_InitModule__Fv(void)
{
    int width;
    int height;

    VIInit();
    s_pEngineRenderMode = &s_EngineRenderMode;
    ENG_GetResolution(width, height);
    s_EngineRenderMode.fbWidth = width;
    s_EngineRenderMode.efbHeight = height;
    VIConfigure(s_pEngineRenderMode);

    f32 yScale = GXGetYScaleFactor(s_pEngineRenderMode->efbHeight, s_pEngineRenderMode->xfbHeight);
    u32 lines = GXGetNumXfbLines(s_pEngineRenderMode->efbHeight, yScale);
    u32 size = (u16)((s_pEngineRenderMode->fbWidth + 15) & ~15) * lines << 1;

    char* pBuffer = new ("", 0) char[size * 2 + FIFO_SIZE];
    s_pVideoAllocation = pBuffer;
    s_pEngineFrameBuffer1 = pBuffer;
    s_pEngineFrameBuffer2 = pBuffer + size;
    s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;
    s_pDefaultFifo = pBuffer + size * 2;
    s_pDefaultFifoObj = GXInit(s_pDefaultFifo, FIFO_SIZE);

    GXSetViewport(0.0f, 0.0f, s_pEngineRenderMode->fbWidth, s_pEngineRenderMode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, s_pEngineRenderMode->fbWidth, s_pEngineRenderMode->efbHeight);
    GXSetDispCopySrc(0, 0, s_pEngineRenderMode->fbWidth, s_pEngineRenderMode->efbHeight);
    GXSetDispCopyDst(s_pEngineRenderMode->fbWidth, lines);
    GXSetDispCopyYScale(yScale);
    GXSetCopyFilter(s_pEngineRenderMode->aa, s_pEngineRenderMode->sample_pattern, 1, s_pEngineRenderMode->vfilter);
    GXSetCopyClamp(0);
    if (s_pEngineRenderMode->aa)
        GXSetPixelFmt(2, 0);
    else
        GXSetPixelFmt(0, 0);

    x_bitmap* target = ENG_GetRenderTarget();
    target->SetupRenderTargetBitmap((x_bitmap::format)VRAM_GetRenderTargetBitmapFormat(),
                                    (int)(f32)s_pEngineRenderMode->fbWidth, (int)(f32)s_pEngineRenderMode->xfbHeight);
    target->m_VRAMID = -1;
    VRAM_UnRegisterRenderTarget(*target);

    VISetNextFrameBuffer(s_pEngineFrameBuffer1);
    s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;
    VIFlush();
    VISetBlack(0);
    VIFlush();
    VIWaitForRetrace();
    if (s_pEngineRenderMode->viTVmode & 1)
        VIWaitForRetrace();

    GXSetDispCopyGamma(0);
    GXColor black = { 0, 0, 0, 255 };
    GXSetColorUpdate(1);
    GXSetCopyClear(black, 0xFFFFFF);
    GXCopyDisp(s_pEngineFrameBuffer1, 1);
    GXDrawDone();
    GXCopyDisp(s_pEngineFrameBuffer2, 1);
    GXDrawDone();
    GXCopyDisp(s_pEngineFrameBuffer1, 1);
    GXDrawDone();
    return 1;
}

// Retail keeps this text although no code uses it, so its function was never called.
static inline void ShowSkipText(void)
{
    x_printf("Press DPAD RIGHT + Z Trigger to skip...");
}

// 0x8000C498: follow the frame time. A frame that is a little longer sets a new interval; a shorter one
// waits for the interval, unless frames have been short for three seconds.
void VIDEO_DampenFrameRate__Fv(void)
{
    static f64 s_FrameBeginTime = -1.0;
    if (s_FrameBeginTime != -1.0)
    {
        f64 now = x_GetTime();
        f64 elapsed = now - s_FrameBeginTime;
        if (elapsed > s_FrameTiming.frameInterval + 0.008 && elapsed < 0.042)
        {
            s_FrameTiming.frameInterval = elapsed;
            s_FrameTiming.lastAdjustmentTime = s_FrameBeginTime;
        }
        else if (elapsed < s_FrameTiming.frameInterval - 0.008)
        {
            if (now - s_FrameTiming.lastAdjustmentTime >= 3.0)
            {
                s_FrameTiming.frameInterval = elapsed;
                s_FrameTiming.lastAdjustmentTime = s_FrameBeginTime;
            }
            else
            {
                while (x_GetTime() - s_FrameBeginTime < s_FrameTiming.frameInterval - 0.008)
                    VIWaitForRetrace();
            }
        }
        else
        {
            s_FrameTiming.lastAdjustmentTime = s_FrameBeginTime;
        }
    }
    s_FrameBeginTime = x_GetTime();
}

// 0x8000C5B8: copy the frame out, show it and start the next one
// Name INFERRED (not recovered): describes what the code does.
void VIDEO_PageFlip__Fi(xbool)
{
    u8 weights[7];
    void* readPtr;
    void* writePtr;

    if (s_bTextureCopyFiltering && !s_bClearEFB)
    {
        for (int i = 0; i < 7; i++)
            weights[i] = (int)(s_pEngineRenderMode->vfilter[i] * s_GlobalAlpha);
        GXSetCopyFilter(s_pEngineRenderMode->aa, s_pEngineRenderMode->sample_pattern, 1, weights);
    }
    else
    {
        if (s_bTextureCopyFiltering)
            s_bClearEFB = 0;
        GXSetCopyFilter(s_pEngineRenderMode->aa, s_pEngineRenderMode->sample_pattern, 0, weights);
    }

    if (s_pEngineCurrentBuffer == s_pEngineFrameBuffer1)
        GXCopyDisp(s_pEngineFrameBuffer2, 1);
    else
        GXCopyDisp(s_pEngineFrameBuffer1, 1);

    GXSetDrawSync(0xBEEF);
    s64 timeout = GetTicks() + s_TicksPerSecond * 2;
    while (GXReadDrawSync() != 0xBEEF)
    {
        if (GetTicks() >= timeout)
        {
            timeout += s_TicksPerSecond;
            x_printf("*** GRAPHICS TIMEOUT!! ***\n");
        }
    }

    GXSetCopyFilter(s_pEngineRenderMode->aa, s_pEngineRenderMode->sample_pattern, 1, s_pEngineRenderMode->vfilter);
    VISetNextFrameBuffer(s_pEngineCurrentBuffer);
    VIFlush();
    VIWaitForRetrace();
    VIDEO_DampenFrameRate__Fv();

    if (s_pEngineCurrentBuffer == s_pEngineFrameBuffer1)
        s_pEngineCurrentBuffer = s_pEngineFrameBuffer2;
    else
        s_pEngineCurrentBuffer = s_pEngineFrameBuffer1;

    GXFlush();
    GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
    GXSetBreakPt(writePtr);
    GXSetDrawSync(0xB00B);

    s32 used;
    if ((u32)writePtr >= (u32)readPtr)
        used = (u32)writePtr - (u32)readPtr;
    else
        used = FIFO_SIZE - ((u32)readPtr - (u32)writePtr);
    if (used > s_MaxRasterTime)
        s_MaxRasterTime = used;

    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

// 0x8000C860: only the (nonzero, 0xFFFF) initialization path has effects.
// Start-up code of the file: sets the timing pair.
void __sinit_GC_Video_cpp(int mode, int param)
{
    if (param == 0xFFFF && mode != 0)
    {
        s_FrameTiming.frameInterval = 0.0;
        s_FrameTiming.lastAdjustmentTime = 0.0;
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

void ENG_WaitForGraphicsSynch(void)
{
    void *readPtr;
    void *writePtr;
    GXSetDrawSync(0xBEEF);
    while (GXReadDrawSync() != 0xBEEF)
        ;
    GXFlush();
    GXSetDrawSync(0xD00F);
    GXFlush();
    GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
    GXSetBreakPt(writePtr);
    while (GXReadDrawSync() != 0xD00F)
        ;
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
    case 0: GXSetDispCopyGamma(0); break;
    case 1: GXSetDispCopyGamma(1); break;
    case 2: GXSetDispCopyGamma(2); break;
    }
}

void ENG_SetGlobalAlpha(float alpha)
{
    s_GlobalAlpha = alpha;
}

void _GLOBAL__I_GC_Video_cpp(void)
{
    __sinit_GC_Video_cpp(1, 0xFFFF);
}
