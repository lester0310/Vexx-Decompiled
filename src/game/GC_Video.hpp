#ifndef GAME_GC_VIDEO_HPP
#define GAME_GC_VIDEO_HPP

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef short s16;
typedef long long s64;
typedef int xbool;
typedef int err;

#define ERR_SUCCESS 0

// Nintendo Dolphin SDK GX / VI Structures
struct _GXRenderModeObj
{
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u16 padding12;
    u32 xfbMode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
};
typedef struct _GXRenderModeObj GXRenderModeObj;

struct _GXFifoObj;
typedef struct _GXFifoObj GXFifoObj;

extern "C" {

// PAL addresses verified against orig/GJXP51/sys/main.dol. Symbol aliases
// preserve the existing linker names; they emit no assembly instructions.
extern f32 s_GlobalAlpha __asm__("lbl_8029CA70");
extern s32 s_MaxRasterTime __asm__("lbl_8029CA74");
extern s32 _g_GCN_ENG_SetAlphaBlendEnable;
extern void *s_pVideoAllocation __asm__("lbl_8029CA7C");
extern void *s_pEngineFrameBuffer1 __asm__("lbl_8029CA80");
extern void *s_pEngineFrameBuffer2 __asm__("lbl_8029CA84");
extern void *s_pEngineCurrentBuffer __asm__("lbl_8029CA88");
extern void *s_pDefaultFifo __asm__("lbl_8029CA8C");
extern GXFifoObj *s_pDefaultFifoObj __asm__("lbl_8029CA90");
extern GXRenderModeObj *s_pEngineRenderMode __asm__("lbl_8029CA94");
extern GXRenderModeObj s_EngineRenderMode __asm__("lbl_8029CA98");
extern xbool s_bTextureCopyFiltering __asm__("lbl_8029CAD4");
extern xbool s_bClearEFB __asm__("lbl_8029CAD8");
extern f64 s_LastFlipTime __asm__("s_FrameBeginTime_920");

// Observed timing pair; descriptive field names remain provisional.
struct VideoFrameTiming
{
    f64 frameInterval;
    f64 lastAdjustmentTime;
};
extern VideoFrameTiming s_FrameTiming __asm__("lbl_802E6508");

err VIDEO_InitModule__Fv(void);
void VIDEO_DampenFrameRate__Fv(void);
void VIDEO_PageFlip__Fi(xbool bClearScreen);

inline err VIDEO_InitModule(void) { return VIDEO_InitModule__Fv(); }
inline void VIDEO_UpdateTime(void) { VIDEO_DampenFrameRate__Fv(); }
inline void VIDEO_PageFlip(xbool bClearScreen) { VIDEO_PageFlip__Fi(bClearScreen); }

// Recovered names are provisional except the existing alpha-blend symbol.
void ENG_SetFPS(int mode, int param); // 52 B
GXRenderModeObj *VIDEO_GetRenderMode(void); // 12 B
int ENG_GetAlphaBlendEnable(void); // 12 B
void VIDEO_KillModule(void); // 88 B
xbool VIDEO_IsFieldMode(void); // 28 B
void VIDEO_GC_EnableTextureCopyFiltering(xbool bEnable); // 32 B
void ENG_WaitForGraphicsSynch(void); // 192 B
// Sets the gamma of the display copy (1.0, 1.7 or 2.2).
void GC_DRAW_Clear(int clearMode); // 96 B
void ENG_SetGlobalAlpha(float alpha); // 12 B
// Registered in .ctorsdtors; initializes timing through ENG_SetFPS(1, 0xFFFF).
// Adjacent wrapper, outside the requested half-open range.
void ENG_InitDefaultFrameRate(void); // 44 B

} // extern "C"

// Preserve the original C++ mangled symbol ENG_SetAlphaBlendEnable__Fi.
void ENG_SetAlphaBlendEnable(int bEnable); // 0x8000C8A0, 12 B

#endif // GAME_GC_VIDEO_HPP
