# Structural Inventory & Address Mapping Report: Input Queue, Stack Memory & Text Subsystem Gap (`0x8000D384`–`0x8000E384`)

**Target Subsystems:**
1. **Render Target Queries & Hooks** (`0x8000D384`–`0x8000D38C`, 12 bytes)
2. **Accumulated Timer Utility** (`accum_timer`: `0x8000D390`–`0x8000D4DC`, 332 bytes)
3. **Input Event Priority Queue** (`INPUTQ`: `0x8000D4DC`–`0x8000D6E4`, 520 bytes)
4. **Double-Buffered Stack Memory Allocator** (`SMEM` / `E_SMem`: `0x8000D6E4`–`0x8000DC6C`, 1,416 bytes)
5. **Debug Text Console & Rendering System** (`TEXT` / `E_Text`: `0x8000DC6C`–`0x8000E384`, 1,816 bytes)

---

## 1. Executive Summary & Verification Metrics

- **Target Binary:** Vexx (Nintendo GameCube, PAL GJXP51, Retail SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Span Range:** `0x8000D384` through `0x8000E384` (directly bridges `VRAM_GetRenderTargetSuggestedHeight` at `0x8000D37C` to `view_core::Clean` at `0x8000E384`).
- **Span Span & Capacity:** Exactly `0x1000` bytes (4,096 bytes / 1,024 instructions).
- **Cumulative Function Count:** 23 functions (7 sub-modules / functional clusters).
- **Cumulative Drift:** **0 bytes (Exact 100.0% boundary alignment)**.
  - Preceding routine: `VRAM_GetRenderTargetSuggestedHeight__Fv` (`0x8000D37C`–`0x8000D384`, size `0x8`).
  - First gap routine: `VRAM_GetRenderTargetSuggestedWidth__Fv` (`0x8000D384`–`0x8000D38C`, size `0x8`).
  - Terminal gap routine: `TEXT_PrintStringAt__FPCcii` (`0x8000E20C`–`0x8000E384`, size `0x178`).
  - Subsequent routine: `Clean__4viewFv` (`0x8000E384`–`0x8000E704`, size `0x380`).
- **Compiler / Toolchain:** ProDG / GCC 2.95.3 (Nintendo GameCube EABI).
- **Calling Convention:** Metrowerks / ProDG PowerPC EABI:
  - Integer / pointer arguments: `r3..r10` (`r3` = primary return or `this`).
  - Floating-point arguments: `f1..f8` (`f1` = return value).
  - Volatile scratch: `r0`, `r3..r12`, `f0..f13`, `lr`, `ctr`, `cr0..cr1`.
  - Non-volatile callee-saved: `r13` (SDA), `r14..r31`, `f14..f31`.
- **Build Integrity:** Verified clean build via `ninja` (`build/GJXP51/main.dol: OK`, zero drift, 93.00% game code progress).

---

## 2. Comprehensive Routine Manifest

| Routine Symbol | Virtual Address | Size (bytes) | Signature / Method Prototype | Callee Xrefs | Caller Xrefs | Subsystem / Role Summary |
|---|---|---|---|---|---|---|
| `VRAM_GetRenderTargetSuggestedWidth__Fv` | `0x8000D384` | `0x8` (8) | `int VRAM_GetRenderTargetSuggestedWidth(void);` | *(leaf)* | `0x8007B904`, `0x8007BA1C` | Returns default suggested render target width constant (256 / `0x100`). |
| `VRAM_UnRegisterRenderTarget__FR8x_bitmap` | `0x8000D38C` | `0x4` (4) | `void VRAM_UnRegisterRenderTarget(x_bitmap &bitmap);` | *(leaf)* | `0x8000C3C8` (inside `VIDEO_InitModule`) | Hardware unregister hook for dynamic render targets (stub `blr` on GameCube). |
| `__ct__11accum_timerFv` | `0x8000D390` | `0x30` (48) | `accum_timer::accum_timer(void);` | `Clear__11accum_timerFv` | `0x80005BB8`, `0x80005BC4` | Constructor for `accum_timer`; invokes `Clear()` and returns `this`. |
| `__dt__11accum_timerFv` | `0x8000D3C0` | `0x28` (40) | `accum_timer::~accum_timer(void);` | `__builtin_delete` | `0x80005EB0`, `0x80005EC0` | Scalar deleting destructor; frees instance if deallocation flag (`r4 & 1`) is non-zero. |
| `Clear__11accum_timerFv` | `0x8000D3E8` | `0x44` (68) | `void accum_timer::Clear(void);` | *(leaf)* | `0x80004F4C`, `0x80004F58`, `0x8000D3A4` | Clears circular timing buffer (8 samples x 64-bit), resets sample index, sample count, and start tick. |
| `StartTiming__11accum_timerFv` | `0x8000D42C` | `0x34` (52) | `void accum_timer::StartTiming(void);` | `fn_8013ACB8` (`x_GetTimerTicks`) | `0x80005348`, `0x80005370` | Latches 64-bit hardware tick count via `x_GetTimerTicks()` into `m_StartTick`. |
| `EndTiming__11accum_timerFv` | `0x8000D460` | `0x7C` (124) | `void accum_timer::EndTiming(void);` | `fn_8013ACB8` (`x_GetTimerTicks`) | `0x800052C8`, `0x80005340` | Computes 64-bit elapsed tick delta, pushes sample into 8-entry circular ring buffer, and updates count. |
| `INPUTQ_EnQueue__FR11input_event` | `0x8000D4DC` | `0x140` (320) | `void INPUTQ_EnQueue(input_event &event);` | *(leaf)* | `0x800082C8`, `0x80008334`, `0x800083A8`, `0x80008420`, `0x80008498` | Enqueues event into circular queue (capacity 256); performs chronological insertion sort on timestamp `event.sort_key`. |
| `INPUTQ_InitModule__Fv` | `0x8000D61C` | `0x2C` (44) | `void INPUTQ_InitModule(void);` | *(leaf)* | `0x80007E24` (controller pad manager init) | Initializes input queue; marks `s_InputQInitialized = 1` and resets head, tail, and count to 0. |
| `INPUTQ_KillModule__Fv` | `0x8000D648` | `0x10` (16) | `void INPUTQ_KillModule(void);` | *(leaf)* | `0x80007E7C` (controller pad manager kill) | Destroys input queue module; sets `s_InputQInitialized = 0`. |
| `INPUTQ_DeQueue__FR11input_event` | `0x8000D658` | `0x80` (128) | `int INPUTQ_DeQueue(input_event &event);` | *(leaf)* | `0x80007F20` | Pops oldest event from circular queue, copies 20 bytes into caller's buffer, and updates tail pointer; returns 1 on success, 0 on empty. |
| `INPUTQ_GetNEvents__Fv` | `0x8000D6D8` | `0xC` (12) | `int INPUTQ_GetNEvents(void);` | *(leaf)* | `0x80007F0C` | Returns current pending event count (`s_InputQCount`). |
| `InitializeSection__Fv` | `0x8000D6E4` | `0x148` (328) | `void InitializeSection(void);` | *(leaf)* | `0x8000DB10`, `0x8000DC1C` | Initializes active scratch memory section; sets stack pointer to buffer base, configures stack limit, and initializes floating-point usage stats. |
| `SMEM_StackAlloc__Fi` | `0x8000D82C` | `0x140` (320) | `void *SMEM_StackAlloc(int nBytes);` | *(leaf)* | 22 callers (`0x80071B50`, `0x80072FD4`, `0x8008E36C`, `0x800DE500`, etc.) | Bump-allocator: aligns size upward to 32 bytes (`(nBytes + 31) & ~31`), checks overflow against stack limit, updates min/peak float stats, and returns pointer. |
| `SMEM_StackPopToMarker__Fv` | `0x8000D96C` | `0x13C` (316) | `void SMEM_StackPopToMarker(void);` | 18 callers (`0x80071C38`, `0x800736B4`, `0x8008E694`, `0x800DF938`, etc.) | Pops top marker from marker stack (`s_SMEMMarkers`), restores current stack pointer, and recalibrates allocation statistics. |
| `SMEM_InitModule__Fi` | `0x8000DAA8` | `0x8C` (140) | `void SMEM_InitModule(int totalBytes);` | `operator new[]`, `InitializeSection__Fv` | `0x80004FCC` (engine startup `QuagInit`) | Allocates two 16-byte-aligned heap buffers (`s_pSMEMBuffers[2]`), resets section state, calls `InitializeSection()`, and sets `s_SMEMInitialized = 1`. |
| `SMEM_KillModule__Fv` | `0x8000DB34` | `0x5C` (92) | `void SMEM_KillModule(void);` | `operator delete` | `0x80005204`, `0x80005F88` (`ENG_Deactivate` / `QuagExit`) | Frees both heap buffers via `operator delete`, resets pointers and sizes, and marks `s_SMEMInitialized = 0`. |
| `SMEM_Toggle__Fv` | `0x8000DB90` | `0xA4` (164) | `void SMEM_Toggle(void);` | `ENG_BeginRenderMode`, `operator delete`, `operator new[]`, `InitializeSection__Fv` | `0x8000535C` (engine main loop frame flip) | Flips active ping-pong scratch buffer (`s_SMEMCurrentBufferIndex = 1 - s_SMEMCurrentBufferIndex`); resizes heap buffers if requested size changed, and calls `InitializeSection()`. |
| `SMEM_StackPushMarker__Fv` | `0x8000DC34` | `0x38` (56) | `int SMEM_StackPushMarker(void);` | *(leaf)* | 18 callers (`0x80071B44`, `0x80072F98`, `0x8008E664`, `0x800DE4E4`, etc.) | Pushes current stack pointer onto marker stack (`s_SMEMMarkers[++s_SMEMTopMarker]`); returns remaining bytes in stack section. |
| `TEXT_InitModule__FiiiiiiPFiiPCci_v` | `0x8000DC6C` | `0x270` (624) | `void TEXT_InitModule(int screenWidth, int screenHeight, int charWidth, int charHeight, int marginX, int marginY, void (*renderCallback)(int, int, const char*, int));` | `operator new[]`, `x_memset__FPvii` | `0x80005028` (engine activation `ENG_Activate`) | Configures debug console grid (`cols = (w - 2*mx)/cw`, `rows = (h - 2*my)/ch`), allocates double-buffered text cell grids (normal & half scale) and line tables, zeroes buffers, and binds render callback. |
| `TEXT_SwitchBuffers__Fv` | `0x8000DEDC` | `0xC4` (196) | `void TEXT_SwitchBuffers(void);` | `x_memset__FPvii` | `0x80005360` (engine frame flip loop) | Flips active text grid buffer (`s_TextActiveBuffer = 1 - s_TextActiveBuffer`), clears newly activated character buffers via `x_memset`, and resets cursor mode. |
| `TEXT_RenderAllText__Fv` | `0x8000DFA0` | `0x26C` (620) | `void TEXT_RenderAllText(void);` | `s_pTextRenderCallback` (via `blrl`) | `0x800052D8` (scene draw dispatch) | Scans active normal-scale and half-scale text grid rows for non-null text spans; invokes registered character render callback for each active run. |
| `TEXT_PrintStringAt__FPCcii` | `0x8000E20C` | `0x178` (376) | `void TEXT_PrintStringAt(const char *str, int x, int y);` | *(leaf)* | Exported debug console API | Prints formatted ASCII string into active text grid buffer at column `x`, row `y`; handles `\b` (8-character tab stops), `\r`, and `\n` (newline with column rewind). |

---

## 3. Subsystem Architectural Breakdowns & Evidence

### A. Render Target Accessors (`0x8000D384`–`0x8000D38C`)
- `0x8000D384` (`VRAM_GetRenderTargetSuggestedWidth`):
  - Complement to `VRAM_GetRenderTargetSuggestedHeight` (`0x8000D37C`). Both return `256` (`0x100`).
  - Called in pair at `0x8007B904` and `0x8007BA1C` to query dimension constraints for render target allocation.
- `0x8000D38C` (`VRAM_UnRegisterRenderTarget`):
  - Corresponds to PS2 symbol `0x0034d620: VRAM_UnRegisterRenderTarget__FR8x_bitmap`.
  - On GameCube, render target textures do not require dynamic unregistration from the GX texture cache; compiled as a minimal leaf stub (`blr`).

### B. High-Precision Accumulated Timer (`accum_timer`: `0x8000D390`–`0x8000D4DC`)
- Class `accum_timer` tracks rolling frame and subsystem timing using a sliding window of 8 timing ticks.
- Object size: `0x50` (80 bytes).
- Sampling uses `fn_8013ACB8` (`x_GetTimerTicks`), which reads the PowerPC 64-bit time base register (`mftb`).
- `EndTiming()` computes elapsed duration with carry arithmetic:
  ```assembly
  subfc r8, r12, r4    # elapsed_lo = cur_lo - start_lo
  subfe r7, r11, r3    # elapsed_hi = cur_hi - start_hi (with borrow)
  ```
- Samples are written into `m_History[m_Index]`, and `m_Index` wraps circularly: `(m_Index + 1) & 7`.

### C. Input Event Priority Queue (`INPUTQ`: `0x8000D4DC`–`0x8000D6E4`)
- Queue capacity: 256 events (`s_Queue[256]` at `0x802E6518`, 5,120 bytes).
- Event struct size: 20 bytes (5 words: `words[4]` + `sort_key`).
- `INPUTQ_EnQueue` performs chronological insertion sort:
  - If a incoming event has a lower `sort_key` (timestamp) than preceding events in the queue, existing events are shifted forward to maintain strictly sorted order.
- Module state:
  - `_s_Initialized` (`0x8029CAF0`): module active flag.
  - `_s_Head` (`0x802E7918`): write cursor.
  - `_s_Tail` (`0x802E791C`): read cursor.
  - `_s_Count` (`0x802E7920`): number of queued events.

### D. Double-Buffered Stack Memory Allocator (`SMEM`: `0x8000D6E4`–`0x8000DC6C`)
- Corresponds to Acclaim PS2 engine file `E_SMem.cpp` (`__sinit_E_SMem.cpp`).
- Provides low-overhead scratchpad allocation for per-frame temporary allocations (collision testing, display lists, particle simulations).
- Architecture:
  - Two contiguous heap chunks allocated via `operator new[]`: `s_pSMEMBuffers[0]` and `s_pSMEMBuffers[1]`.
  - `SMEM_Toggle()` flips active section every frame in the main loop (`0x8000535C`).
  - Allocation is a bump-pointer advance: `(nBytes + 31) & ~31` (32-byte cache line alignment).
  - Marker stack supports nested scopes up to 16 levels:
    - `SMEM_StackPushMarker()` records current pointer.
    - `SMEM_StackPopToMarker()` rewinds stack pointer to saved position.
- Runtime Statistics Tracking:
  - Floating-point statistics variables in `.data`:
    - `StatSMemAvailable` (`0x8029CB04`): available memory (current, min, max).
    - `StatSMemStackUsed` (`0x8029CB10`): stack memory allocated (current, min, max peak).
  - Converts integer byte deltas to IEEE-754 floats via PowerPC int-to-float bias `0x43300000 80000000`.

### E. Debug Text Console System (`TEXT`: `0x8000DC6C`–`0x8000E384`)
- Corresponds to Acclaim PS2 engine file `E_Text.cpp`.
- Provides double-buffered character grid overlay for on-screen debug diagnostics.
- Grid metrics:
  - Screen dimensions and margins passed to `TEXT_InitModule(640, 480, 16, 16, 16, 16, callback)`.
  - Columns: `(640 - 2*16) / 16 = 38` cols.
  - Rows: `(480 - 2*16) / 16 = 27` rows.
- Two character grids:
  - Normal font (`s_SmallText[2]` at `0x802E797C`): `(width + 1) * height` bytes.
  - Half-scale font (`s_LargeText[2]` at `0x802E7984`): `(width/2 + 1) * (height/2)` bytes.
- Rendering:
  - `TEXT_RenderAllText()` parses continuous text runs and calls registered callback function (`fn_80006CF0`) via `blrl`.
  - `TEXT_PrintStringAt()` parses escape codes (`\b`, `\r`, `\n`) and writes into active grid buffer.

---

## 4. Class & Struct Member Offset Maps

### `input_event` (Size: `0x14` / 20 bytes)
| Offset | Type | Name | Purpose |
|---|---|---|---|
| `+0x00` | `s32` | `words[0]` | Event type / command ID |
| `+0x04` | `s32` | `words[1]` | Device index / port |
| `+0x08` | `s32` | `words[2]` | Value / parameter 1 |
| `+0x0C` | `s32` | `words[3]` | Value / parameter 2 |
| `+0x10` | `s32` | `sort_key` | Chronological sorting key / timestamp |

### `accum_timer` (Size: `0x50` / 80 bytes)
| Offset | Type | Name | Purpose |
|---|---|---|---|
| `+0x00` | `s32` | `m_Index` | Current write index in ring buffer (`0..7`) |
| `+0x04` | `s32` | `m_Count` | Total valid samples accumulated (`0..8`) |
| `+0x08` | `s64[8]` | `m_History` | Array of 8 64-bit elapsed duration ticks |
| `+0x48` | `s64` | `m_StartTick` | Latch timestamp recorded by `StartTiming()` |

### `SMEM` State & Statistics (`.data` & `.bss`)
| Address | Section | Type | Symbol | Description |
|---|---|---|---|---|
| `0x8029CAF8` | `.data` | `int` | `s_SMEMInitialized` | Module active latch (1 = active, 0 = killed) |
| `0x8029CAFC` | `.data` | `void*[2]` | `s_pSMEMBuffers` | Pointers to the two double-buffered heap chunks |
| `0x8029CB04` | `.data` | `float[3]` | `StatSMemAvailable` | Floating-point available memory: `[cur, min, max]` |
| `0x8029CB10` | `.data` | `float[3]` | `StatSMemStackUsed` | Floating-point stack memory used: `[cur, min, peak]` |
| `0x802E7924` | `.bss` | `int` | `s_SMEMCurrentBufferIndex` | Active ping-pong buffer index (`0` or `1`) |
| `0x802E7928` | `.bss` | `int` | `s_SMEMBufferSize` | Allocated size of each buffer chunk (bytes) |
| `0x802E792C` | `.bss` | `int` | `s_SMEMTotalSize` | Target allocation size requested by caller |
| `0x802E7930` | `.bss` | `void*[16]` | `s_SMEMMarkers` | Marker stack (up to 16 nested markers) |
| `0x802E7970` | `.bss` | `int` | `s_SMEMTopMarker` | Index of active top marker on stack |
| `0x802E7974` | `.bss` | `void*` | `s_pSMEMStackTop` | Stack limit pointer (`base + bufferSize`) |
| `0x802E7978` | `.bss` | `void*` | `s_pSMEMStackCur` | Current allocation bump-pointer |

### `TEXT` Console State (`.data` & `.bss`)
| Address | Section | Type | Symbol | Description |
|---|---|---|---|---|
| `0x8029CB28` | `.data` | `int` | `s_TextInitialized` | Initialization refcount |
| `0x802E797C` | `.bss` | `char*[2]` | `s_SmallText` | Double-buffered character grids (normal 16x16) |
| `0x802E7984` | `.bss` | `char*[2]` | `s_LargeText` | Double-buffered character grids (half 8x8) |
| `0x802E798C` | `.bss` | `char**` | `s_pTextLineGrid` | Array of row pointers |
| `0x802E7998` | `.bss` | `int` | `_s_Width` | Console width in columns (characters) |
| `0x802E799C` | `.bss` | `int` | `_s_Height` | Console height in rows (lines) |
| `0x802E79A0` | `.bss` | `int` | `s_CharWidth` | Character cell width in pixels |
| `0x802E79A4` | `.bss` | `int` | `s_CharHeight` | Character cell height in pixels |
| `0x802E79A8` | `.bss` | `int` | `s_MarginX` | Screen margin X in pixels |
| `0x802E79AC` | `.bss` | `int` | `s_MarginY` | Screen margin Y in pixels |
| `0x802E79B0` | `.bss` | `int` | `s_TextActiveBuffer` | Active grid index being written to (`0` or `1`) |
| `0x802E79B8` | `.bss` | `int` | `s_TextFontMode` | Current scale mode (`0` = normal, `1` = half-scale) |
| `0x802E79BC` | `.bss` | `void(*)(...)` | `s_pTextRenderCallback` | Callback for drawing text runs |

---

## 5. Complete Recovered C++ Prototypes & Header

```cpp
#ifndef GAME_INPUTQ_SMEM_TEXT_GAP_HPP
#define GAME_INPUTQ_SMEM_TEXT_GAP_HPP

#include "types.h"
#include "x_bitmap.h"

extern "C" {

// ============================================================================
// 1. Render Target Hooks (0x8000D384 - 0x8000D38C)
// ============================================================================

// 0x8000D384 (size: 0x8)
int VRAM_GetRenderTargetSuggestedWidth(void);

// 0x8000D38C (size: 0x4)
void VRAM_UnRegisterRenderTarget(x_bitmap &bitmap);

// ============================================================================
// 2. Accumulated Timer (0x8000D390 - 0x8000D4DC)
// ============================================================================

class accum_timer {
public:
    // 0x8000D390 (size: 0x30)
    accum_timer(void);

    // 0x8000D3C0 (size: 0x28)
    virtual ~accum_timer(void);

    // 0x8000D3E8 (size: 0x44)
    void Clear(void);

    // 0x8000D42C (size: 0x34)
    void StartTiming(void);

    // 0x8000D460 (size: 0x7C)
    void EndTiming(void);

public:
    int m_Index;           // +0x00: index into circular buffer (0..7)
    int m_Count;           // +0x04: valid samples count (0..8)
    s64 m_History[8];      // +0x08: circular buffer of 8 elapsed tick deltas
    s64 m_StartTick;       // +0x48: timestamp latched at StartTiming
};

// ============================================================================
// 3. Input Event Queue Subsystem (0x8000D4DC - 0x8000D6E4)
// ============================================================================

struct input_event {
    int words[4];          // +0x00: command, port, parameter words
    int sort_key;          // +0x10: timestamp sorting key
};

// 0x8000D4DC (size: 0x140)
void INPUTQ_EnQueue(input_event &event);

// 0x8000D61C (size: 0x2C)
void INPUTQ_InitModule(void);

// 0x8000D648 (size: 0x10)
void INPUTQ_KillModule(void);

// 0x8000D658 (size: 0x80)
int INPUTQ_DeQueue(input_event &event);

// 0x8000D6D8 (size: 0xC)
int INPUTQ_GetNEvents(void);

// ============================================================================
// 4. Double-Buffered Stack Memory Allocator (0x8000D6E4 - 0x8000DC6C)
// ============================================================================

// 0x8000D6E4 (size: 0x148)
void InitializeSection(void);

// 0x8000D82C (size: 0x140)
void *SMEM_StackAlloc(int nBytes);

// 0x8000D96C (size: 0x13C)
void SMEM_StackPopToMarker(void);

// 0x8000DAA8 (size: 0x8C)
void SMEM_InitModule(int totalBytes);

// 0x8000DB34 (size: 0x5C)
void SMEM_KillModule(void);

// 0x8000DB90 (size: 0xA4)
void SMEM_Toggle(void);

// 0x8000DC34 (size: 0x38)
int SMEM_StackPushMarker(void);

// ============================================================================
// 5. Debug Text Console & Rendering (0x8000DC6C - 0x8000E384)
// ============================================================================

typedef void (*TextRenderCallback)(int x, int y, const char *str, int fontMode);

// 0x8000DC6C (size: 0x270)
void TEXT_InitModule(int screenWidth, int screenHeight,
                     int charWidth, int charHeight,
                     int marginX, int marginY,
                     TextRenderCallback renderCallback);

// 0x8000DEDC (size: 0xC4)
void TEXT_SwitchBuffers(void);

// 0x8000DFA0 (size: 0x26C)
void TEXT_RenderAllText(void);

// 0x8000E20C (size: 0x178)
void TEXT_PrintStringAt(const char *str, int x, int y);

} // extern "C"

#endif // GAME_INPUTQ_SMEM_TEXT_GAP_HPP
```

---

## 6. Verification Checklist

- [x] All 23 routines delimited with exact start addresses and byte-precise sizes from `0x8000D384` to `0x8000E384` (summing exactly to `0x1000` / 4,096 bytes).
- [x] 0-byte drift confirmed against surrounding modules (`VRAM_GetRenderTargetSuggestedHeight` at `0x8000D37C` and `view_core::Clean` at `0x8000E384`).
- [x] Caller and callee cross-references mapped across retail GameCube DOL disassembly and corroborated with PS2 symbols (`runs/root-data/vexx_ps2_funcs.tsv`).
- [x] All struct member layouts and offsets (`input_event`, `accum_timer`, `SMEM` runtime state and markers, `TEXT` double buffers and line grids) reconstructed.
- [x] Full clean C++ prototypes matching Metrowerks / ProDG PowerPC calling conventions.
- [x] Strict compliance: zero inline assembly, ninja build verified (`main.dol: OK`), no changes to build configuration files.
