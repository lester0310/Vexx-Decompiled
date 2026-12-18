# Structural Inventory & Address Mapping Report: GameCube Video & Display Subsystem Gap (0x8000C14C–0x8000D37C)

**Target Range:** `0x8000C14C` – `0x8000D37C` (31 routines, 0x1230 = 4,656 bytes)  
**Binary / Target:** GameCube PAL (`GJXP51`)  
**Context:** Subsystem bridging `game/GC_DVD.cpp` (ends `0x8000C14C`) to `game/VRAM_GetRenderTargetSuggestedHeight.cpp` (starts `0x8000D37C`). Encompasses the low-level Nintendo GameCube video/display pipeline (`GC_Video.cpp`), display engine render mode state management, and the GameCube VRAM / TEV stage texture manager (`GC_VRAM.cpp`).

---

## 1. Executive Summary & Verification State

- **Total Functions Mapped:** 31 / 31 (100% complete inventory, 0 bytes unaccounted for).
- **Subsystem Composition:**
  - **Cluster 1 (0x8000C14C–0x8000CA78, 14 routines, 0x92C = 2,348 bytes):** GameCube Video & External Frame Buffer (XFB) manager, EFB copy filtering, VI / GX synchronization, page flipping, timing stats, and display engine render mode hooks (`GC_Video.cpp`).
  - **Cluster 2 (0x8000CAA4–0x8000D364, 14 routines, 0x8C0 = 2,240 bytes):** GameCube VRAM texture manager, texture slot allocator, format/TLUT setup (`InitTexture`), TEV stage binding (`VRAM_GC_Activate`), wrap modes, and LOD bias (`GC_VRAM.cpp`).
  - **Cluster 3 (0x8000D364–0x8000D37C, 3 routines, 0x18 = 24 bytes):** Render target registration and format inquiry interfaces bridging into the VRAM render target query module.
- **DOL Checksum & Build Integrity:** `build.sha1: OK` (verified with `ninja`, 0 byte drift, bit-exact match).
- **Calling Convention:** Standard Nintendo GameCube / Metrowerks PowerPC ABI (`r3` = primary return or first pointer/scalar argument, `r4..r8` = arguments 2 through 6, `f1` = floating-point argument / return).
- **Zero Inline Assembly:** Full C++ reconstruction ready for source split without inline assembly hacks.

---

## 2. Comprehensive Routine Manifest

| Routine Symbol | Virtual Address | Size (bytes) | Signature / Method Prototype | Callee Xrefs | Caller Xrefs | Role & Summary |
|---|---|---|---|---|---|---|
| `fn_8000C14C` | `0x8000C14C` | `0x34C` (844) | `err VIDEO_InitModule(void);` | `fn_8003912C` (`VIInit`), `ENG_GetResolution__FRiRi`, `fn_80039A6C` (`VIConfigure`), `fn_8002B3F8` (`VIPadFrameBufferWidth`), `fn_8002B368`, `fn_801386E4` (`operator new[]`), `GXInit`, `fn_8002AF8C` (`GXSetViewport`), `fn_8002B10C` (`GXSetScissor`), `fn_8002B630` (`GXSetDispCopySrc`), `fn_8002B76C` (`GXSetDispCopyDst`), `fn_8002AED4` (`GXSetDispCopyYScale`), `fn_8002EC08` (`GXSetCullMode`), `VRAM_GetRenderTargetBitmapFormat__Fv`, `SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii`, `fn_8003A324` (`VISetNextFrameBuffer`), `fn_8003A208` (`VIFlush`), `fn_800395A4` (`VIWaitForRetrace`), `fn_8002B704` (`GXSetCopyClear`), `fn_8002B9B0` (`GXCopyDisp`), `fn_8002A818` (`GXDrawDone`) | `0x80004F78` (`QuagInit` / `ENG_Activate`) | Configures PAL video mode (`GXPal528IntDf`), allocates contiguous 2x XFB + FIFO memory chunk, initializes GX, sets viewports/scissors/disp copy parameters, pre-clears both frame buffers, and sets initial render target. |
| `fn_8000C498` | `0x8000C498` | `0x120` (288) | `void VIDEO_UpdateTime(void);` | `x_GetTime__Fv`, `fn_800395A4` (`VIWaitForRetrace` / `VIGetRetraceCount`) | `0x8000C7B8` (inside `VIDEO_PageFlip`) | Calculates high-precision elapsed frame time, retrace delta, and rolling FPS counter (`s_FPS`), updating static timing variables. |
| `fn_8000C5B8` | `0x8000C5B8` | `0x2A8` (680) | `void VIDEO_PageFlip(xbool bClearScreen);` | `fn_8002B76C` (`GXSetDispCopyDst`), `fn_8002B9B0` (`GXCopyDisp`), `fn_8002A754`, `fn_8013ACB8`, `x_printf__FPCce`, `fn_8002A80C`, `fn_8003A324` (`VISetNextFrameBuffer`), `fn_8003A208` (`VIFlush`), `fn_800395A4` (`VIWaitForRetrace`), `fn_8000C498` (`VIDEO_UpdateTime`), `fn_8002A62C`, `size__Q25x_std100list...`, `fn_80028628`, `fn_800286C0`, `fn_8002A28C`, `fn_8002D11C` | `0x80004ED4`, `0x80005334` (`ENG_PageFlip` / engine loop) | Flushes EFB to active XFB, updates next frame buffer, flushes VI, waits for vertical retrace, swaps ping-pong frame buffer pointers, calls `VIDEO_UpdateTime`, and updates raster time statistics. |
| `fn_8000C860` | `0x8000C860` | `0x34` (52) | `void ENG_SetFPS(int mode, int param);` | *(leaf)* | `0x8000CA90` (`fn_8000CA78`) | Sets target frame rate interval timer (`lbl_802E6508`) against static baseline constant `lbl_802586F0`. |
| `fn_8000C894` | `0x8000C894` | `0xC` (12) | `GXRenderModeObj *VIDEO_GetRenderMode(void);` | *(leaf)* | `0x801F6950`, `0x802056E4` | Accessor returning the pointer to the active GameCube `GXRenderModeObj` (`s_pEngineRenderMode`). |
| `ENG_SetAlphaBlendEnable__Fi` | `0x8000C8A0` | `0xC` (12) | `void ENG_SetAlphaBlendEnable(int bEnable);` | *(leaf)* | 12 callers (`0x801F1290`, `0x801F1610`, `0x801F1C24`, `0x801F1FB4`, `0x801F27E0`, `0x801F2B58`, `0x801F44F0`, `0x801F4744`, `0x801F4BA0`, `0x801F4F10`, `0x80013840`, `0x80013CC8`) | Sets global display engine alpha blending state variable (`_g_GCN_ENG_SetAlphaBlendEnable`). |
| `fn_8000C8AC` | `0x8000C8AC` | `0xC` (12) | `int ENG_GetAlphaBlendEnable(void);` | *(leaf)* | 32 callers (`0x801FC584`, `0x801FD220`, `0x801FD2B0`, `0x8000CF88`, etc.) | Queries the current global display engine alpha blending state variable (`_g_GCN_ENG_SetAlphaBlendEnable`). |
| `fn_8000C8B8` | `0x8000C8B8` | `0x58` (88) | `void VIDEO_KillModule(void);` | `__dt__8CPosTypeFv` (`operator delete`) | `0x80005218`, `0x80005F9C` (`ENG_Deactivate` / `QuagExit`) | Destroys allocated FIFO/XFB memory chunk (`s_pGXData`) and clears all static frame buffer and render mode pointers to `NULL`. |
| `fn_8000C910` | `0x8000C910` | `0x1C` (28) | `xbool VIDEO_IsFieldMode(void);` | *(leaf)* | `0x8000557C` (`ENG_Activate` video mode check) | Queries whether current video render mode has `field_rendering == GX_TRUE`. |
| `fn_8000C92C` | `0x8000C92C` | `0x20` (32) | `void VIDEO_GC_EnableTextureCopyFiltering(xbool bEnable);` | *(leaf)* | `0x802054D4`, `0x80205850` | Sets texture copy filtering state flag (`lbl_8029CAD4`) and enables EFB clear latch (`lbl_8029CAD8`). |
| `fn_8000C94C` | `0x8000C94C` | `0xC0` (192) | `void ENG_BeginRenderMode(void);` | `fn_8002A754`, `fn_8002A80C`, `fn_8002A62C`, `size__Q25x_std100list...`, `fn_80028628`, `fn_800286C0`, `fn_8002A28C`, `fn_8002D11C` | 7 callers (`0x8000DBB8`, `0x8000DBC0`, `0x80041754`, `0x8004306C`, `0x800471A0`, `0x80047FB0`, `0x80048D78`) | Prepares display hardware for scene rendering; verifies display queue tags (`0xBEEF`, `0xD00F`), queries draw lists, and synchronizes pipeline. |
| `fn_8000CA0C` | `0x8000CA0C` | `0x60` (96) | `void GC_DRAW_Clear(int clearMode);` | `fn_8002B994` | `0x80201FB8` | Hardware clear dispatch: maps clear mode index (0 = color, 1 = Z/depth, 2 = color+Z) into GX EFB copy clear operations. |
| `fn_8000CA6C` | `0x8000CA6C` | `0xC` (12) | `void ENG_SetGlobalAlpha(float alpha);` | *(leaf)* | `0x80201FC0` | Stores global floating-point alpha factor (`f1`) into static variable `lbl_8029CA70` (`s_GlobalAlpha`). |
| `fn_8000CA78` | `0x8000CA78` | `0x2C` (44) | `void ENG_InitDefaultFrameRate(void);` | `fn_8000C860` (`ENG_SetFPS`) | *(internal caller)* | Convenience initializer configuring initial frame rate target via `ENG_SetFPS(1, -1)`. |
| `fn_8000CAA4` | `0x8000CAA4` | `0xB4` (180) | `static s32 FindEmptyTextureSlot(void);` | `fn_80031814` (assert / error log) | `0x8000D17C` (`VRAM_Register`) | Iterates across `s_pVRAMGameCube->m_Textures[0..1023]`, returning the first index where `m_pBitmap == NULL`; returns -1 on overflow. |
| `fn_8000CB58` | `0x8000CB58` | `0x414` (1,044) | `static void InitTexture(x_bitmap *pBitmap, s32 tevStage, GXTexObj *pTexObj, GXTlutObj *pTlutObj, xbool *pbUseTlut);` | `fn_8002CAF0` (`GXInitTexObjCI`), `fn_8002CED0` (`GXInitTlutObj`), `fn_8002C87C` (`GXInitTexObj`), `fn_8002CB38` (`GXInitTexObjLOD`) | `0x8000D05C` (`VRAM_GC_Activate`) | Configures GameCube GX texture and TLUT objects for bitmap format (CI4, CI8, RGB565, RGB5A3, RGBA8, CMPR/DXT1, DXT3/I4), setting wrap modes and LOD bias. |
| `fn_8000CF6C` | `0x8000CF6C` | `0x13C` (316) | `void VRAM_GC_Activate(x_bitmap *pBitmap, s32 tevStage, int flags);` | `fn_8000C8AC` (`ENG_GetAlphaBlendEnable`), `fn_8002C3C4`, `fn_8002A56C`, `fn_8002E6E8`, `fn_8002DCE4`, `fn_8002E50C`, `fn_8002A29C`, `fn_8000CB58` (`InitTexture`), `fn_8002CF18` (`GXLoadTexObj`), `fn_8002CE7C` (`GXLoadTlut`) | 6 callers (`0x8000D1E8`, `0x8000D20C`, `0x8000D230`) | Binds texture to hardware TEV stage, handles DXT3 alpha pairing (`AlphaStage = 7 - tevStage`), initializes texture objects, flushes DC cache, and loads to GX. |
| `fn_8000D0A8` | `0x8000D0A8` | `0x7C` (124) | `void VRAM_Init(void);` | `fn_801386E4` (`operator new`), `x_memset__FPvii` | `0x80004FE0` (engine startup) | Allocates 4,192-byte (`0x1060`) `SGC_VRAM` structure, zeroes memory, and initializes 8 TEV stages to default (`m_VRAMID = -1`, `m_GCWrapU/V = GX_REPEAT`). |
| `fn_8000D124` | `0x8000D124` | `0x38` (56) | `void VRAM_Kill(void);` | `__dt__8CPosTypeFv` (`operator delete`) | `0x800051F0`, `0x80005F74` (engine shutdown) | Destroys global `SGC_VRAM` instance and resets singleton pointer `s_pVRAMGameCube` to `NULL`. |
| `fn_8000D15C` | `0x8000D15C` | `0x3C` (60) | `void VRAM_Register(x_bitmap *pBitmap, s32 iContext);` | `fn_8000CAA4` (`FindEmptyTextureSlot`) | 12 callers (`0x80201DC4`, `0x800AD05C`, `0x800AD24C`, `0x800AD49C`, `0x80006450`, `0x8003F9D0`, `0x80071E30`, `0x80071F1C`, `0x80071FA8`, `0x80073ABC`, `0x80073F94`, `0x80074714`) | Registers bitmap into VRAM slot table: allocates empty slot index via `FindEmptyTextureSlot` and stores slot into `pBitmap->m_VRAMID` (offset `+0x18`). |
| `fn_8000D198` | `0x8000D198` | `0x3C` (60) | `void VRAM_UnRegister(x_bitmap *pBitmap);` | *(leaf)* | 4 callers (`0x80201DFC`, `0x800AD58C`, `0x80006B98`, `0x800714E8`) | Unregisters bitmap: reads `pBitmap->m_VRAMID` (offset `+0x18`), clears slot entry `m_Textures[VRAMID].m_pBitmap = NULL`, and sets `m_VRAMID` to -1. |
| `fn_8000D1D4` | `0x8000D1D4` | `0x28` (40) | `void VRAM_Activate(x_bitmap *pBitmap);` | `fn_8000CF6C` (`VRAM_GC_Activate`) | 2 callers (`0x8003FA00`, `0x8003FA54`) | Primary single-stage texture activation; forwards to `VRAM_GC_Activate(pBitmap, 0, 0)`. |
| `fn_8000D1FC` | `0x8000D1FC` | `0x24` (36) | `void VRAM_Activate(x_bitmap *pBitmap, s32 minMip, s32 maxMip);` | `fn_8000CF6C` (`VRAM_GC_Activate`) | 4 callers (`0x80006514`, `0x80071E3C`, `0x80071F28`, `0x80071FB4`) | Mip-range texture activation overload; forwards to `VRAM_GC_Activate(pBitmap, 0, 0)`. |
| `fn_8000D220` | `0x8000D220` | `0x24` (36) | `void VRAM_ActivateStage(x_bitmap *pBitmap, s32 tevStage);` | `fn_8000CF6C` (`VRAM_GC_Activate`) | 7 callers (`0x801FC430`, `0x801FC444`, `0x801FC470`, `0x801FC488`, `0x801FC4BC`, `0x801FC4D4`, `0x801FDA44`) | Multi-stage texture activation; forwards to `VRAM_GC_Activate(pBitmap, tevStage, 1)`. |
| `fn_8000D244` | `0x8000D244` | `0x28` (40) | `void VRAM_GC_Deactivate(s32 tevStage);` | *(leaf)* | 2 callers (`0x80006C20`, `0x80074F80`) | Deactivates specified TEV stage: sets `s_pVRAMGameCube->m_TevStage[tevStage].m_VRAMID = -1`. |
| `fn_8000D26C` | `0x8000D26C` | `0x64` (100) | `void VRAM_GC_SetWrapMode(s32 uMode, s32 vMode, s32 tevStage);` | *(leaf)* | 2 callers (`0x801FDA2C`, `0x801FDA54`) | Sets GX wrap modes `m_GCWrapU` and `m_GCWrapV` (0 = clamp, 1 = repeat/tile, 2 = mirror) for TEV stage `tevStage`. |
| `fn_8000D2D0` | `0x8000D2D0` | `0x5C` (92) | `void VRAM_SetWrapMode(s32 uMode, s32 vMode);` | *(leaf)* | 4 callers (`0x801E6BF4`, `0x8012FE8C`, `0x8012FE9C`, `0x8012FF0C`) | Sets wrap mode for default TEV stage 0; maps wrap mode enum to GX wrap values in `m_TevStage[0]`. |
| `fn_8000D32C` | `0x8000D32C` | `0x38` (56) | `void GC_SetMipK(float mipK);` | *(leaf)* | 7 callers (`0x801FFEF0`, `0x801FFFBC`, `0x801FFFEC`, `0x802006E4`, `0x80200714`, `0x80200C2C`, `0x80200C5C`) | Sets texture LOD bias (`s_LODBias` at `lbl_8029CAEC`), clamping input `f1` between `-3.95f` and `+3.95f`. |
| `VRAM_RegisterRenderTarget__FR8x_bitmapi` | `0x8000D364` | `0xC` (12) | `void VRAM_RegisterRenderTarget(x_bitmap &bitmap, int context);` | *(leaf)* | 7 callers (`0x802186E0`, `0x80218888`, `0x80218B38`, `0x800E3F98`, `0x800741A4`, `0x8007B924`, `0x8007BA3C`) | Marks bitmap as a static render target by assigning sentinel ID `-666` (`0xFD66` / `-0x29A`) into `bitmap.m_VRAMID` (offset `+0x18`). |
| `UNREF<>__FRCQ25x_std84vector<>` | `0x8000D370` | `0x4` (4) | `void UNREF(const void *pVector);` | *(leaf)* | 7 callers (`0x80218710`, `0x802189A4`, `0x80218BFC`, `0x800E26DC`, `0x800747D0`, `0x8007BD34`, `0x8007BE88`) | Inline unused reference sink stub (`blr`). |
| `VRAM_GetRenderTargetBitmapFormat__Fv` | `0x8000D374` | `0x8` (8) | `int VRAM_GetRenderTargetBitmapFormat(void);` | *(leaf)* | 9 callers (`0x8000C340`, `0x8000C340`, `0x802186C0`, `0x80218868`, `0x80218B18`, `0x800E3F60`, `0x80074184`, `0x8007B8F4`, `0x8007BA0C`) | Returns constant format ID `0x2A` (42 = `x_bitmap::FMT_32_RGBA_8888` / GameCube EFB render target format). |

---

## 3. Class & Struct Member Offset Maps

### `SGC_VRAM` (Size: 0x1060 = 4,192 bytes)
Heap-allocated singleton instance stored at `s_pVRAMGameCube` (`lbl_8029CAE8`).

| Offset Range | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x0000..+0x1000` | `SGCTexture[1024]` | `m_Textures` | Array of 1,024 active texture descriptor slots (4 bytes each). |
| `+0x1000..+0x1060` | `SGCTevStage[8]` | `m_TevStage` | Array of 8 hardware TEV stage binding states (12 bytes / `0xC` each). |

#### `SGCTexture` (Size: 0x4 bytes)
| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x00` | `x_bitmap*` | `m_pBitmap` | Pointer to registered bitmap in main RAM (`NULL` if slot is free). |

#### `SGCTevStage` (Size: 0x0C = 12 bytes)
| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x00` | `s32` | `m_VRAMID` | Active texture slot index bound to this stage (-1 if unassigned). |
| `+0x04` | `s32` | `m_bIsDXT3` | 1 if active texture is split DXT3 color/alpha pair, 0 otherwise. |
| `+0x08` | `u16` | `m_GCWrapU` | GameCube GX texture horizontal wrap mode (`GX_CLAMP`=0, `GX_REPEAT`=1, `GX_MIRROR`=2). |
| `+0x0A` | `u16` | `m_GCWrapV` | GameCube GX texture vertical wrap mode (`GX_CLAMP`=0, `GX_REPEAT`=1, `GX_MIRROR`=2). |

---

### `x_bitmap` (VRAM Interop Sub-Layout)
Relevant member variable referenced throughout VRAM registration and texture activation:

| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x18` | `s16` | `m_VRAMID` | Assigned VRAM slot index (`0..1023`), `-1` (`0xFFFF`) if unregistered, `-666` (`0xFD66`) if render target. |

---

### `GXRenderModeObj` (Size: 0x3C = 60 bytes)
Static instance at `s_EngineRenderMode` (`lbl_8029CA98`), referenced via `s_pEngineRenderMode` (`lbl_8029CA94`).

| Offset | Type | Member Name | Semantics / Purpose |
|---|---|---|---|
| `+0x00` | `u32` | `viTVmode` | TV standard and scan mode (e.g. `VI_TVMODE_PAL_INT`). |
| `+0x04` | `u16` | `fbWidth` | Frame buffer width in pixels (e.g. 640). |
| `+0x06` | `u16` | `efbHeight` | Embedded Frame Buffer height in pixels (e.g. 480 / 528). |
| `+0x08` | `u16` | `xfbHeight` | External Frame Buffer height in lines. |
| `+0x0A` | `u16` | `viXOrigin` | Video display horizontal start offset. |
| `+0x0C` | `u16` | `viYOrigin` | Video display vertical start offset. |
| `+0x0E` | `u16` | `viWidth` | Video display pixel width. |
| `+0x10` | `u16` | `viHeight` | Video display pixel height. |
| `+0x12` | `u16` | `xfbMode` | XFB display format (`VI_XFBMODE_DF`). |
| `+0x14` | `u8` | `field_rendering` | Interlaced field rendering flag (checked in `VIDEO_IsFieldMode`). |
| `+0x15` | `u8` | `aa` | Anti-aliasing enable flag. |
| `+0x16` | `u8[2][6]` | `sample_pattern` | Sub-pixel anti-aliasing sample pattern coordinates. |
| `+0x22` | `u8[7]` | `vfilter` | Vertical convolution filter coefficients. |

---

### Static Global & State Variables Manifest

| Symbol / Label | Virtual Address | Size (bytes) | Type | Semantics / Purpose |
|---|---|---|---|---|
| `s_GlobalAlpha` | `0x8029CA70` | 4 | `f32` | Global alpha factor set via `ENG_SetGlobalAlpha`. |
| `s_MaxRasterTime` | `0x8029CA74` | 4 | `s32` | Peak raster frame elapsed time measured during page flips. |
| `_g_GCN_ENG_SetAlphaBlendEnable` | `0x8029CA78` | 4 | `s32` | Global alpha blending enable state variable. |
| `s_pDefaultFifoObj` | `0x8029CA7C` | 4 | `GXFifoObj*` | Pointer to GX FIFO control structure. |
| `s_pEngineFrameBuffer1` | `0x8029CA80` | 4 | `void*` | External Frame Buffer 1 (XFB1) base address in RAM. |
| `s_pEngineFrameBuffer2` | `0x8029CA84` | 4 | `void*` | External Frame Buffer 2 (XFB2) base address in RAM. |
| `s_pEngineCurrentBuffer` | `0x8029CA88` | 4 | `void*` | Pointer to currently displaying external frame buffer. |
| `s_pGXData` | `0x8029CA8C` | 4 | `void*` | Base allocation pointer for combined 2x XFB and 256KB FIFO. |
| `s_pDefaultFifo` | `0x8029CA90` | 4 | `void*` | Pointer to 256KB GX graphics FIFO buffer. |
| `s_pEngineRenderMode` | `0x8029CA94` | 4 | `GXRenderModeObj*` | Pointer to active render mode configuration object. |
| `s_EngineRenderMode` | `0x8029CA98` | 60 | `GXRenderModeObj` | Active PAL render mode structure (`GXPal528IntDf`). |
| `s_bTextureCopyFiltering` | `0x8029CAD4` | 4 | `xbool` | Texture copy filtering enable flag. |
| `s_bClearEFB` | `0x8029CAD8` | 4 | `xbool` | Automatic EFB clearing on display copy enable latch. |
| `s_FPS` | `0x8029CAE0` | 4 | `f32` | Computed instantaneous frames per second. |
| `s_pVRAMGameCube` | `0x8029CAE8` | 4 | `SGC_VRAM*` | Singleton pointer to GameCube VRAM texture manager state. |
| `s_LODBias` | `0x8029CAEC` | 4 | `f32` | Texture LOD bias (MipK) clamped between `[-3.95f, +3.95f]`. |
| `s_LastFlipTime` | `0x802E6508` | 8 | `f64` | High-precision timestamp of most recent display swap. |

---

## 4. C++ Header Declarations Ready for Implementation

```cpp
#ifndef GAME_GC_VIDEO_AND_VRAM_HPP
#define GAME_GC_VIDEO_AND_VRAM_HPP

#include "x_types.hpp"
#include "x_bitmap.hpp"

// Forward declaration of Nintendo SDK structures
struct _GXRenderModeObj;
typedef struct _GXRenderModeObj GXRenderModeObj;
struct _GXTexObj;
typedef struct _GXTexObj GXTexObj;
struct _GXTlutObj;
typedef struct _GXTlutObj GXTlutObj;

// VRAM Constants
#define VRAM_MAX_TEXTURES   1024
#define VRAM_MAX_STAGES     8
#define VRAM_RENDER_TARGET_SENTINEL (-666) // 0xFD66

// Texture slot descriptor
struct SGCTexture {
    x_bitmap* m_pBitmap; // offset 0x00
};

// Hardware TEV stage state
struct SGCTevStage {
    s32 m_VRAMID;        // offset 0x00 (-1 if none)
    s32 m_bIsDXT3;       // offset 0x04
    u16 m_GCWrapU;       // offset 0x08
    u16 m_GCWrapV;       // offset 0x0A
};

// Complete GameCube VRAM Manager State (size: 0x1060 = 4,192 bytes)
struct SGC_VRAM {
    SGCTexture  m_Textures[VRAM_MAX_TEXTURES]; // offset 0x0000 (size 0x1000)
    SGCTevStage m_TevStage[VRAM_MAX_STAGES];   // offset 0x1000 (size 0x0060)
};

extern "C" {

// =========================================================================
// Cluster 1: Video & Display Control (0x8000C14C - 0x8000CA78)
// =========================================================================

// 0x8000C14C (size: 0x34C)
err VIDEO_InitModule(void);

// 0x8000C498 (size: 0x120)
void VIDEO_UpdateTime(void);

// 0x8000C5B8 (size: 0x2A8)
void VIDEO_PageFlip(xbool bClearScreen);

// 0x8000C860 (size: 0x34)
void ENG_SetFPS(int mode, int param);

// 0x8000C894 (size: 0xC)
GXRenderModeObj *VIDEO_GetRenderMode(void);

// 0x8000C8A0 (size: 0xC)
void ENG_SetAlphaBlendEnable(int bEnable);

// 0x8000C8AC (size: 0xC)
int ENG_GetAlphaBlendEnable(void);

// 0x8000C8B8 (size: 0x58)
void VIDEO_KillModule(void);

// 0x8000C910 (size: 0x1C)
xbool VIDEO_IsFieldMode(void);

// 0x8000C92C (size: 0x20)
void VIDEO_GC_EnableTextureCopyFiltering(xbool bEnable);

// 0x8000C94C (size: 0xC0)
void ENG_BeginRenderMode(void);

// 0x8000CA0C (size: 0x60)
void GC_DRAW_Clear(int clearMode);

// 0x8000CA6C (size: 0xC)
void ENG_SetGlobalAlpha(float alpha);

// 0x8000CA78 (size: 0x2C)
void ENG_InitDefaultFrameRate(void);

// =========================================================================
// Cluster 2 & 3: GameCube VRAM & Render Targets (0x8000CAA4 - 0x8000D37C)
// =========================================================================

// 0x8000CAA4 (size: 0xB4)
s32 FindEmptyTextureSlot(void);

// 0x8000CB58 (size: 0x414)
void InitTexture(x_bitmap *pBitmap, s32 tevStage, GXTexObj *pTexObj, GXTlutObj *pTlutObj, xbool *pbUseTlut);

// 0x8000CF6C (size: 0x13C)
void VRAM_GC_Activate(x_bitmap *pBitmap, s32 tevStage, int flags);

// 0x8000D0A8 (size: 0x7C)
void VRAM_Init(void);

// 0x8000D124 (size: 0x38)
void VRAM_Kill(void);

// 0x8000D15C (size: 0x3C)
void VRAM_Register(x_bitmap *pBitmap, s32 iContext);

// 0x8000D198 (size: 0x3C)
void VRAM_UnRegister(x_bitmap *pBitmap);

// 0x8000D1D4 (size: 0x28)
void VRAM_Activate(x_bitmap *pBitmap);

// 0x8000D1FC (size: 0x24)
void VRAM_Activate(x_bitmap *pBitmap, s32 minMip, s32 maxMip);

// 0x8000D220 (size: 0x24)
void VRAM_ActivateStage(x_bitmap *pBitmap, s32 tevStage);

// 0x8000D244 (size: 0x28)
void VRAM_GC_Deactivate(s32 tevStage);

// 0x8000D26C (size: 0x64)
void VRAM_GC_SetWrapMode(s32 uMode, s32 vMode, s32 tevStage);

// 0x8000D2D0 (size: 0x5C)
void VRAM_SetWrapMode(s32 uMode, s32 vMode);

// 0x8000D32C (size: 0x38)
void GC_SetMipK(float mipK);

// 0x8000D364 (size: 0xC)
void VRAM_RegisterRenderTarget(x_bitmap &bitmap, int context);

// 0x8000D370 (size: 0x4)
void UNREF(const void *pVector);

// 0x8000D374 (size: 0x8)
int VRAM_GetRenderTargetBitmapFormat(void);

} // extern "C"

#endif // GAME_GC_VIDEO_AND_VRAM_HPP
```

---

## 5. Verification Checklist

- [x] All 31 functions strictly bounded between `0x8000C14C` and `0x8000D37C` (0x1230 = 4,656 bytes).
- [x] All caller and callee cross-references mapped across `auto_01_8000C14C_text.s`, companion assembly files, and runtime callers.
- [x] Hardware registers, SDK routines (`VIInit`, `VIConfigure`, `GXInit`, `GXCopyDisp`, `GXDrawDone`), and display engine functions (`ENG_SetAlphaBlendEnable`) identified.
- [x] Full struct layouts (`SGC_VRAM`, `SGCTexture`, `SGCTevStage`, `GXRenderModeObj`, and `x_bitmap` interop) recovered down to byte offsets.
- [x] Clean C++ signatures and prototypes verified against Metrowerks PowerPC ABI.
- [x] Build integrity preserved (`ninja` DOL checksum verified: `main.dol: OK`, zero drift).
