// Vexx (GJXP51) - Dolphin video interface
// Range: 0x80038C7C - 0x8003A638
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

typedef long s32;
typedef unsigned long u32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Context {
    u8 data[712];
};
struct ThreadQueue {
    void* head;
    void* tail;
};
struct Settings {
    u8 unknown0[16];
    signed char displayOffset;          // 16
};

// Signal timing of one video format, in half lines and pixels.
struct VideoTiming {
    u8 equalization;                    // 0
    u16 activeLines;                    // 2
    u16 preOdd, preEven;                // 4: blank half lines before each field
    u16 postOdd, postEven;              // 8: and after it
    u8 burstStart[4];                   // 12
    u16 burstEnd[4];                    // 16
    u16 halfLines;                      // 24
    u16 halfLineWidth;                  // 26
    u8 syncWidth;                       // 28
    u8 colorBurstStart, colorBurstEnd;  // 29
    u8 blankEnd;                        // 31
    u16 blankStart;                     // 32
    u8 digitalBlankEnd;                 // 34
    u16 digitalBlankStart;              // 36
};
struct DisplayState {
    u16 x, y;                           // 0
    u16 width, height;                  // 4
    u16 adjustedX, adjustedY;           // 8
    u16 adjustedHeight;                 // 12
    u16 adjustedPanY, adjustedPanHeight;  // 14
    u16 bufferWidth, bufferHeight;      // 18
    u16 panX, panY;                     // 22
    u16 panWidth, panHeight;            // 26
    s32 fieldMode;                      // 32: the buffer holds both fields
    u32 scanMode;                       // 36
    u32 format;                         // 40
    u8 wordsPerLine, stride, visibleWords;  // 44
    u32 buffer;                         // 48
    u32 top, bottom;                    // 52
    u8 xOffset;                         // 60
    s32 black;                          // 64
    s32 stereo;                         // 68
    u32 rightBuffer;                    // 72
    u32 rightTop, rightBottom;          // 76
    VideoTiming* timing;                // 84
};
struct RenderMode {
    s32 mode;                           // 0
    u16 bufferWidth;                    // 4
    u16 embeddedHeight;                 // 6
    u16 bufferHeight;                   // 8
    u16 x, y;                           // 10
    u16 width, height;                  // 14
    s32 fieldMode;                      // 20
};

typedef void (*RetraceCallback)(u32 count);
typedef void (*InterruptHandler)(s16 interrupt, Context* context);

enum { SCAN_INTERLACED, SCAN_SINGLE_FIELD, SCAN_PROGRESSIVE, SCAN_STEREO };
enum { FORMAT_NTSC, FORMAT_PAL, FORMAT_MPAL, FORMAT_DEBUG, FORMAT_DEBUG_PAL, FORMAT_EURGB60 };
enum { SCREEN_WIDTH = 720 };

#define MAXIMUM(a, b) ((a) > (b) ? (a) : (b))
#define MINIMUM(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(x, low, high) ((x) > (high) ? (high) : (x) < (low) ? (low) : (x))
#define REGISTER_BIT(index) (1ull << (63 - (index)))

extern "C" {
extern volatile u16 videoRegisters[59] : 0xCC002000;
extern u32 bootFormat : 0x800000CC;

int OSDisableInterrupts();
int OSRestoreInterrupts(int);
InterruptHandler __OSSetInterruptHandler(s16 interrupt, InterruptHandler handler);
u32 __OSUnmaskInterrupts(u32 mask);
void OSClearContext(Context*);
void OSSetCurrentContext(Context*);
void OSInitThreadQueue(ThreadQueue*);
void OSSleepThread(ThreadQueue*);
void OSWakeupThread(ThreadQueue*);
Settings* __OSLockSram();
int __OSUnlockSram(int commit);
void SIRefreshSamplingRate();
void OSReport(const char* format, ...);

VideoTiming lbl_802A4420[8] = {
    {6, 240, 24, 25, 3, 2, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 162, 373, 122, 412},
    {6, 240, 24, 24, 4, 4, 12, 12, 12, 12, 520, 520, 520, 520, 526, 429, 64, 71, 105, 162, 373, 122, 412},
    {5, 287, 35, 36, 1, 0, 13, 12, 11, 10, 619, 618, 617, 620, 625, 432, 64, 75, 106, 172, 380, 133, 420},
    {5, 287, 33, 33, 2, 2, 13, 11, 13, 11, 619, 621, 619, 621, 624, 432, 64, 75, 106, 172, 380, 133, 420},
    {6, 240, 24, 25, 3, 2, 16, 15, 14, 13, 518, 517, 516, 519, 525, 429, 64, 78, 112, 162, 373, 122, 412},
    {6, 240, 24, 24, 4, 4, 16, 14, 16, 14, 518, 520, 518, 520, 526, 429, 64, 78, 112, 162, 373, 122, 412},
    {12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 162, 373, 122, 412},
    {12, 480, 44, 44, 10, 10, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 168, 379, 122, 412},
};
// Antialiasing filter.
u16 filterTaps[25] = {
    496, 476, 430, 372, 297, 219, 142, 70, 12, 226, 203, 192, 196, 207, 222, 236, 252, 8, 15, 19, 19, 15, 12, 8, 1,
};

volatile u32 retraceCount;              // retraces since the start
volatile u32 flushFlag;              // the shadow registers are ready to be used
ThreadQueue retraceQueue;
RetraceCallback PreCB;           // before the registers are written
RetraceCallback PostCB;           // after
u32 encoderType;                       // encoder type
s16 displayOffsetH;                       // horizontal position chosen by the user
s16 displayOffsetV;
volatile u32 changeMode;              // the scan mode changed
volatile u64 changed;              // registers changed since the last flush
volatile u32 shdwChangeMode;              // the same two, for the shadow registers
volatile u64 shdwChanged;
VideoTiming* CurrTiming;
u32 CurrTvMode;                       // current format
u32 FBSet;                       // a buffer was set

u16 regs[59];                   // next values
u16 shdwRegs[59];                   // values to write at the next retrace
DisplayState HorVer;

#define CHANGED(index) changed |= REGISTER_BIT(index)

static u32 getCurrentFieldEvenOdd();

static inline s32 firstBit(u64 bits) {
    u32 high;
    u32 low;
    int count;
    high = (u32)(bits >> 32);
    low = (u32)(bits & 0xFFFFFFFF);
    count = __cntlzw(high);
    if (count < 32)
        return count;
    return 32 + __cntlzw(low);
}

static inline int writeRegisters() {
    s32 index;
    if (!(shdwChangeMode == 1 && getCurrentFieldEvenOdd() == 0)) {
        while (shdwChanged) {
            index = firstBit(shdwChanged);
            videoRegisters[index] = shdwRegs[index];
            shdwChanged &= ~REGISTER_BIT(index);
        }
        shdwChangeMode = 0;
        CurrTiming = HorVer.timing;
        CurrTvMode = HorVer.format;
        return 1;
    }
    return 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void __VIRetraceHandler(s16, Context* context) {
    Context temporary;
    u16 value;
    int written;
    u32 source = 0;
    value = videoRegisters[24];
    if (value & 0x8000) {
        videoRegisters[24] = (u16)(value & ~0x8000);
        source |= 1;
    }
    value = videoRegisters[26];
    if (value & 0x8000) {
        videoRegisters[26] = (u16)(value & ~0x8000);
        source |= 2;
    }
    value = videoRegisters[28];
    if (value & 0x8000) {
        videoRegisters[28] = (u16)(value & ~0x8000);
        source |= 4;
    }
    value = videoRegisters[30];
    if (value & 0x8000) {
        videoRegisters[30] = (u16)(value & ~0x8000);
        source |= 8;
    }
    if (source & 4 || source & 8) {
        OSSetCurrentContext(context);
        return;
    }
    retraceCount++;
    OSClearContext(&temporary);
    OSSetCurrentContext(&temporary);
    if (PreCB)
        PreCB(retraceCount);
    if (flushFlag) {
        written = writeRegisters();
        if (written) {
            flushFlag = 0;
            SIRefreshSamplingRate();
        }
    }
    if (PostCB) {
        OSClearContext(&temporary);
        PostCB(retraceCount);
    }
    OSWakeupThread(&retraceQueue);
    OSClearContext(&temporary);
    OSSetCurrentContext(context);
}

#pragma dont_inline on
// Name from the official library, identified by use; not in the PS2 symbols.
static VideoTiming* getTiming(u32 mode) {
    switch (mode) {
    case 0:
        return &lbl_802A4420[0];
    case 1:
        return &lbl_802A4420[1];
    case 4:
        return &lbl_802A4420[2];
    case 5:
        return &lbl_802A4420[3];
    case 20:
        return &lbl_802A4420[0];
    case 21:
        return &lbl_802A4420[1];
    case 8:
        return &lbl_802A4420[4];
    case 9:
        return &lbl_802A4420[5];
    case 2:
        return &lbl_802A4420[6];
    case 3:
        return &lbl_802A4420[7];
    case 16:
        return &lbl_802A4420[2];
    case 17:
        return &lbl_802A4420[3];
    default:
        return 0;
    }
}
#pragma dont_inline reset

// Name from the official library, identified by use; not in the PS2 symbols.
void __VIInit(s32 mode) {
    VideoTiming* timing;
    u32 scanMode;
    u32 format;
    volatile u32 delay;
    u32 control;
    u32 vertical;
    u32 horizontal;
    scanMode = mode & 2;
    format = (u32)mode >> 2;
    bootFormat = format;
    timing = getTiming(mode);
    videoRegisters[1] = 2;
    for (delay = 0; delay < 1000; delay++)
        ;
    videoRegisters[1] = 0;
    videoRegisters[3] = timing->halfLineWidth;
    videoRegisters[2] = (u16)(timing->colorBurstEnd | timing->colorBurstStart << 8);
    videoRegisters[5] = (u16)(timing->syncWidth | timing->blankEnd << 7);
    videoRegisters[4] = (u16)(timing->blankStart << 1);
    videoRegisters[0] = timing->equalization;
    videoRegisters[7] = (u16)(timing->preOdd + timing->activeLines * 2 - 2);
    videoRegisters[6] = (u16)(timing->postOdd + 2);
    videoRegisters[9] = (u16)(timing->preEven + timing->activeLines * 2 - 2);
    videoRegisters[8] = (u16)(timing->postEven + 2);
    videoRegisters[11] = (u16)(timing->burstStart[0] | timing->burstEnd[0] << 5);
    videoRegisters[10] = (u16)(timing->burstStart[2] | timing->burstEnd[2] << 5);
    videoRegisters[13] = (u16)(timing->burstStart[1] | timing->burstEnd[1] << 5);
    videoRegisters[12] = (u16)(timing->burstStart[3] | timing->burstEnd[3] << 5);
    videoRegisters[36] = 40 | 40 << 8;
    videoRegisters[27] = 1;
    videoRegisters[26] = 1 | 1 << 12;
    vertical = timing->halfLines / 2 + 1;
    horizontal = timing->halfLineWidth + 1;
    videoRegisters[25] = (u16)horizontal;
    videoRegisters[24] = (u16)(vertical | 1 << 12);
    if (mode != 2 && mode != 3) {
        control = 1 | scanMode << 2 | format << 8;
        videoRegisters[1] = (u16)control;
        videoRegisters[54] = 0;
    } else {
        control = 1 | 1 << 2 | format << 8;
        videoRegisters[1] = (u16)control;
        videoRegisters[54] = 1;
    }
}

static inline void adjustPosition(u16 activeLines) {
    s32 scale;
    s32 parity;
    HorVer.adjustedX = (u16)CLAMP((s16)HorVer.x + displayOffsetH, 0, SCREEN_WIDTH - HorVer.width);
    scale = HorVer.fieldMode == 0 ? 2 : 1;
    parity = HorVer.y & 1;
    HorVer.adjustedY = (u16)MAXIMUM((s16)HorVer.y + displayOffsetV, parity);
    HorVer.adjustedHeight =
        (u16)(HorVer.height + MINIMUM((s16)HorVer.y + displayOffsetV - parity, 0) -
              MAXIMUM((s16)HorVer.y + (s16)HorVer.height + displayOffsetV - ((s16)activeLines * 2 - parity),
                      0));
    HorVer.adjustedPanY =
        (u16)(HorVer.panY - MINIMUM((s16)HorVer.y + displayOffsetV - parity, 0) / scale);
    HorVer.adjustedPanHeight =
        (u16)(HorVer.panHeight + MINIMUM((s16)HorVer.y + displayOffsetV - parity, 0) / scale -
              MAXIMUM((s16)HorVer.y + (s16)HorVer.height + displayOffsetV - ((s16)activeLines * 2 - parity),
                      0) / scale);
}

static inline void readSettings() {
    Settings* settings;
    settings = __OSLockSram();
    displayOffsetH = settings->displayOffset;
    displayOffsetV = 0;
    __OSUnlockSram(0);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VIInit() {
    u16 control;
    u32 format;
    u16 value;
    encoderType = 1;
    if (!(videoRegisters[1] & 1))
        __VIInit(0);
    retraceCount = 0;
    changed = 0;
    shdwChanged = 0;
    changeMode = 0;
    shdwChangeMode = 0;
    flushFlag = 0;
    videoRegisters[39] = (u16)(filterTaps[0] | (filterTaps[1] & 63) << 10);
    videoRegisters[38] = (u16)(filterTaps[1] >> 6 | filterTaps[2] << 4);
    videoRegisters[41] = (u16)(filterTaps[3] | (filterTaps[4] & 63) << 10);
    videoRegisters[40] = (u16)(filterTaps[4] >> 6 | filterTaps[5] << 4);
    videoRegisters[43] = (u16)(filterTaps[6] | (filterTaps[7] & 63) << 10);
    videoRegisters[42] = (u16)(filterTaps[7] >> 6 | filterTaps[8] << 4);
    videoRegisters[45] = (u16)(filterTaps[9] | filterTaps[10] << 8);
    videoRegisters[44] = (u16)(filterTaps[11] | filterTaps[12] << 8);
    videoRegisters[47] = (u16)(filterTaps[13] | filterTaps[14] << 8);
    videoRegisters[46] = (u16)(filterTaps[15] | filterTaps[16] << 8);
    videoRegisters[49] = (u16)(filterTaps[17] | filterTaps[18] << 8);
    videoRegisters[48] = (u16)(filterTaps[19] | filterTaps[20] << 8);
    videoRegisters[51] = (u16)(filterTaps[21] | filterTaps[22] << 8);
    videoRegisters[50] = (u16)(filterTaps[23] | filterTaps[24] << 8);
    videoRegisters[56] = 640;
    readSettings();
    control = videoRegisters[1];
    HorVer.scanMode = (u32)(control >> 2 & 1);
    HorVer.format = (u32)(control >> 8 & 3);
    format = HorVer.format == FORMAT_DEBUG ? FORMAT_NTSC : HorVer.format;
    HorVer.timing = getTiming((format << 2) + HorVer.scanMode);
    regs[1] = control;
    CurrTiming = HorVer.timing;
    CurrTvMode = HorVer.format;
    HorVer.width = 640;
    HorVer.height = (u16)(CurrTiming->activeLines * 2);
    HorVer.x = (u16)((SCREEN_WIDTH - HorVer.width) / 2);
    HorVer.y = 0;
    adjustPosition(CurrTiming->activeLines);
    HorVer.bufferWidth = 640;
    HorVer.bufferHeight = (u16)(CurrTiming->activeLines * 2);
    HorVer.panX = 0;
    HorVer.panY = 0;
    HorVer.panWidth = 640;
    HorVer.panHeight = (u16)(CurrTiming->activeLines * 2);
    HorVer.fieldMode = 0;
    HorVer.wordsPerLine = 40;
    HorVer.stride = 40;
    HorVer.visibleWords = 40;
    HorVer.xOffset = 0;
    HorVer.black = 1;
    HorVer.stereo = 0;
    OSInitThreadQueue(&retraceQueue);
    value = videoRegisters[24];
    value = (u16)(value & 0x7FFF);
    videoRegisters[24] = value;
    value = videoRegisters[26];
    value = (u16)(value & 0x7FFF);
    videoRegisters[26] = value;
    PreCB = 0;
    PostCB = 0;
    __OSSetInterruptHandler(24, __VIRetraceHandler);
    __OSUnmaskInterrupts(0x80);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VIWaitForRetrace() {
    int enabled;
    u32 count;
    enabled = OSDisableInterrupts();
    count = retraceCount;
    do {
        OSSleepThread(&retraceQueue);
    } while (count == retraceCount);
    OSRestoreInterrupts(enabled);
}

static inline void fieldAddresses(u32 buffer, u16 panX, u16 panY, u8 wordsPerLine, s32 fieldMode, u16 y, u32* top,
                           u32* bottom) {
    u32 bytesPerLine;
    u32 words;
    words = (u32)panX / 16;
    bytesPerLine = (u32)wordsPerLine * 32;
    *top = buffer + words * 32 + bytesPerLine * panY;
    *bottom = fieldMode == 0 ? *top : *top + bytesPerLine;
    if (y % 2 == 1) {
        u32 first = *top;
        *top = *bottom;
        *bottom = first;
    }
    *top = *top & 0x3FFFFFFF;
    *bottom = *bottom & 0x3FFFFFFF;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void setFbbRegs(DisplayState* state, u32* top, u32* bottom, u32* rightTop, u32* rightBottom) {
    u32 blocks;
    fieldAddresses(state->buffer, state->panX, state->adjustedPanY, state->wordsPerLine, state->fieldMode,
                   state->adjustedY, top, bottom);
    if (state->stereo)
        fieldAddresses(state->rightBuffer, state->panX, state->adjustedPanY, state->wordsPerLine, state->fieldMode,
                       state->adjustedY, rightTop, rightBottom);
    if (*top < 0x1000000 && *bottom < 0x1000000 && *rightTop < 0x1000000 && *rightBottom < 0x1000000)
        blocks = 0;
    else
        blocks = 1;
    if (blocks) {
        *top >>= 5;
        *bottom >>= 5;
        *rightTop >>= 5;
        *rightBottom >>= 5;
    }
    regs[15] = (u16)(*top & 0xFFFF);
    CHANGED(15);
    regs[14] = (u16)(*top >> 16 | state->xOffset << 8 | blocks << 12);
    CHANGED(14);
    regs[19] = (u16)(*bottom & 0xFFFF);
    CHANGED(19);
    regs[18] = (u16)(*bottom >> 16);
    CHANGED(18);
    if (state->stereo) {
        regs[17] = (u16)(*rightTop & 0xFFFF);
        CHANGED(17);
        regs[16] = (u16)(*rightTop >> 16);
        CHANGED(16);
        regs[21] = (u16)(*rightBottom & 0xFFFF);
        CHANGED(21);
        regs[20] = (u16)(*rightBottom >> 16);
        CHANGED(20);
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void setVerticalRegs(u16 y, u16 height, u8 equalization, u16 activeLines, u16 preOdd, u16 preEven, u16 postOdd,
                        u16 postEven, s32 black) {
    u16 firstBefore, secondBefore, firstAfter, secondAfter;
    u16 lines;
    u16 perField, perLine;
    if (equalization >= 10) {
        perField = 1;
        perLine = 2;
    } else {
        perField = 2;
        perLine = 1;
    }
    if (y % 2 == 0) {
        firstBefore = (u16)(preOdd + perLine * y);
        firstAfter = (u16)(postOdd + perLine * (perField * activeLines - height - y));
        secondBefore = (u16)(preEven + perLine * y);
        secondAfter = (u16)(postEven + perLine * (perField * activeLines - height - y));
    } else {
        firstBefore = (u16)(preEven + perLine * y);
        firstAfter = (u16)(postEven + perLine * (perField * activeLines - height - y));
        secondBefore = (u16)(preOdd + perLine * y);
        secondAfter = (u16)(postOdd + perLine * (perField * activeLines - height - y));
    }
    lines = (u16)(height / perField);
    if (black) {
        firstBefore += 2 * lines - 2;
        firstAfter += 2;
        secondBefore += 2 * lines - 2;
        secondAfter += 2;
        lines = 0;
    }
    regs[0] = (u16)(equalization | lines << 4);
    CHANGED(0);
    regs[7] = (u16)(firstBefore & 0xFFFF);
    CHANGED(7);
    regs[6] = (u16)(firstAfter & 0xFFFF);
    CHANGED(6);
    regs[9] = (u16)(secondBefore & 0xFFFF);
    CHANGED(9);
    regs[8] = (u16)(secondAfter & 0xFFFF);
    CHANGED(8);
}

static inline void setInterrupts(VideoTiming* timing) {
    u16 vertical;
    u16 horizontal;
    u16 odd;
    vertical = (u16)(timing->halfLines / 2);
    odd = (u16)(timing->halfLines % 2);
    horizontal = (u16)(odd ? timing->halfLineWidth : 0);
    vertical++;
    horizontal++;
    regs[25] = (u16)horizontal;
    CHANGED(25);
    regs[24] = (u16)(vertical | 1 << 12);
    CHANGED(24);
}

static inline void setScale(u16 panWidth, u16 width, s32 stereo) {
    u32 scale;
    panWidth = (u16)(stereo ? panWidth * 2 : panWidth);
    if (panWidth < width) {
        scale = (256 * (u32)panWidth + (u32)width - 1) / (u32)width;
        regs[37] = (u16)(scale | 1 << 12);
        CHANGED(37);
        regs[56] = (u16)panWidth;
        CHANGED(56);
    } else {
        regs[37] = 256;
        CHANGED(37);
    }
}

static inline void setHorizontal(VideoTiming* timing, u16 x, u16 width) {
    u32 end, start, endLow, endHigh;
    regs[3] = (u16)timing->halfLineWidth;
    CHANGED(3);
    regs[2] = (u16)(timing->colorBurstEnd | timing->colorBurstStart << 8);
    CHANGED(2);
    end = (u32)(timing->blankEnd - 40 + x);
    start = (u32)(timing->blankStart + 40 + x - (SCREEN_WIDTH - width));
    endLow = end & 511;
    endHigh = end >> 9;
    regs[5] = (u16)(timing->syncWidth | endLow << 7);
    CHANGED(5);
    regs[4] = (u16)(endHigh | start << 1);
    CHANGED(4);
}

static inline void setBursts(VideoTiming* timing) {
    u16 value;
    value = (u16)(timing->burstStart[0] | timing->burstEnd[0] << 5);
    regs[11] = value;
    CHANGED(11);
    value = (u16)(timing->burstStart[2] | timing->burstEnd[2] << 5);
    regs[10] = value;
    CHANGED(10);
    value = (u16)(timing->burstStart[1] | timing->burstEnd[1] << 5);
    regs[13] = value;
    CHANGED(13);
    value = (u16)(timing->burstStart[3] | timing->burstEnd[3] << 5);
    regs[12] = value;
    CHANGED(12);
}

static inline void setPicture(u16 bufferWidth, s32 fieldMode, u16 panX, u16 panWidth, u8* wordsPerLine, u8* stride,
                       u8* visibleWords, u8* xOffset) {
    *wordsPerLine = (u8)((bufferWidth + 15) / 16);
    *stride = (u8)(fieldMode == 0 ? *wordsPerLine : (u8)(2 * *wordsPerLine));
    *xOffset = (u8)(panX % 16);
    *visibleWords = (u8)((*xOffset + panWidth + 15) / 16);
    regs[36] = (u16)(*stride | *visibleWords << 8);
    CHANGED(36);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VIConfigure(RenderMode* mode) {
    VideoTiming* timing;
    int enabled;
    u32 scanMode;
    u32 bootedFormat, format;
    u32 control;
    u16 clock;
    enabled = OSDisableInterrupts();
    scanMode = (u32)mode->mode & 3;
    if (HorVer.scanMode != scanMode) {
        changeMode = 1;
        HorVer.scanMode = scanMode;
    }
    format = (u32)mode->mode >> 2;
    bootedFormat = bootFormat;
    if (format == FORMAT_DEBUG_PAL) {
        static u32 lbl_80320614;        // the warning was printed
        if (lbl_80320614 == 0) {
            lbl_80320614 = 1;
            OSReport("***************************************\n");
            OSReport(" ! ! ! C A U T I O N ! ! !             \n");
            OSReport("This TV format \"DEBUG_PAL\" is only for \n");
            OSReport("temporary solution until PAL DAC board \n");
            OSReport("is available. Please do NOT use this   \n");
            OSReport("mode in real games!!!                  \n");
            OSReport("***************************************\n");
        }
    }
    if (format == FORMAT_NTSC || format == FORMAT_MPAL)
        HorVer.format = bootedFormat;
    else
        HorVer.format = format;
    HorVer.x = mode->x;
    HorVer.y = (u16)(HorVer.scanMode == SCAN_SINGLE_FIELD ? (u16)(mode->y * 2) : mode->y);
    HorVer.width = mode->width;
    HorVer.bufferWidth = mode->bufferWidth;
    HorVer.bufferHeight = mode->bufferHeight;
    HorVer.fieldMode = mode->fieldMode;
    HorVer.panWidth = HorVer.bufferWidth;
    HorVer.panHeight = HorVer.bufferHeight;
    HorVer.panX = 0;
    HorVer.panY = 0;
    HorVer.height = (u16)(HorVer.scanMode == SCAN_PROGRESSIVE ? HorVer.panHeight
                                : HorVer.scanMode == SCAN_STEREO    ? HorVer.panHeight
                                : HorVer.fieldMode == 0             ? (u16)(2 * HorVer.panHeight)
                                                                          : HorVer.panHeight);
    HorVer.stereo = HorVer.scanMode == SCAN_STEREO ? 1 : 0;
    timing = getTiming((HorVer.format << 2) + HorVer.scanMode);
    HorVer.timing = timing;
    adjustPosition(timing->activeLines);
    if (encoderType == 0)
        HorVer.format = FORMAT_DEBUG;
    setInterrupts(timing);
    control = regs[1];
    if (HorVer.scanMode == SCAN_PROGRESSIVE || HorVer.scanMode == SCAN_STEREO)
        control = (control & ~4) | 1 << 2;
    else
        control = (control & ~4) | (HorVer.scanMode & 1) << 2;
    control = (control & ~8) | HorVer.stereo << 3;
    if (HorVer.format == FORMAT_DEBUG_PAL || HorVer.format == FORMAT_EURGB60)
        control = control & ~0x300;
    else
        control = (control & ~0x300) | HorVer.format << 8;
    regs[1] = (u16)control;
    CHANGED(1);
    clock = regs[54];
    if (mode->mode == 2 || mode->mode == 3)
        clock = (clock & ~1) | 1;
    else
        clock = clock & ~1;
    regs[54] = clock;
    CHANGED(54);
    setScale(HorVer.panWidth, HorVer.width, HorVer.stereo);
    setHorizontal(timing, HorVer.adjustedX, HorVer.width);
    setBursts(timing);
    setPicture(HorVer.bufferWidth, HorVer.fieldMode, HorVer.panX, HorVer.panWidth,
               &HorVer.wordsPerLine, &HorVer.stride, &HorVer.visibleWords, &HorVer.xOffset);
    if (FBSet)
        setFbbRegs(&HorVer, &HorVer.top, &HorVer.bottom, &HorVer.rightTop,
                    &HorVer.rightBottom);
    setVerticalRegs(HorVer.adjustedY, HorVer.adjustedHeight, timing->equalization, timing->activeLines,
                timing->preOdd, timing->preEven, timing->postOdd, timing->postEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VIFlush() {
    int enabled;
    s32 index;
    enabled = OSDisableInterrupts();
    shdwChangeMode |= changeMode;
    changeMode = 0;
    shdwChanged |= changed;
    while (changed) {
        index = firstBit(changed);
        shdwRegs[index] = regs[index];
        changed &= ~REGISTER_BIT(index);
    }
    flushFlag = 1;
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VISetNextFrameBuffer(void* buffer) {
    int enabled = OSDisableInterrupts();
    HorVer.buffer = (u32)buffer;
    FBSet = 1;
    setFbbRegs(&HorVer, &HorVer.top, &HorVer.bottom, &HorVer.rightTop,
                &HorVer.rightBottom);
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void VISetBlack(s32 black) {
    int enabled;
    VideoTiming* timing;
    enabled = OSDisableInterrupts();
    HorVer.black = black;
    timing = HorVer.timing;
    setVerticalRegs(HorVer.adjustedY, HorVer.height, timing->equalization, timing->activeLines, timing->preOdd,
                timing->preEven, timing->postOdd, timing->postEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
u32 VIGetRetraceCount() { return retraceCount; }

static inline u32 currentHalfLine() {
    u32 horizontal;
    u32 previous;
    u32 vertical;
    vertical = videoRegisters[22] & 0x7FFu;
    do {
        previous = vertical;
        horizontal = videoRegisters[23] & 0x7FFu;
        vertical = videoRegisters[22] & 0x7FFu;
    } while (previous != vertical);
    return (vertical - 1) * 2 + (horizontal - 1) / CurrTiming->halfLineWidth;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static u32 getCurrentFieldEvenOdd() { return currentHalfLine() < CurrTiming->halfLines ? 1 : 0; }

// Name from the official library, identified by use; not in the PS2 symbols.
u32 VIGetNextField() {
    u32 next;
    int enabled;
    enabled = OSDisableInterrupts();
    next = getCurrentFieldEvenOdd() ^ 1;
    OSRestoreInterrupts(enabled);
    return next ^ (HorVer.adjustedY & 1);
}

// Name from the official library, identified by use; not in the PS2 symbols.
u32 VIGetCurrentLine() {
    u32 halfLine;
    VideoTiming* timing;
    int enabled;
    timing = CurrTiming;
    enabled = OSDisableInterrupts();
    halfLine = currentHalfLine();
    OSRestoreInterrupts(enabled);
    if (halfLine >= timing->halfLines)
        halfLine -= timing->halfLines;
    return halfLine >> 1;
}

// Name from the official library, identified by use; not in the PS2 symbols.
u32 VIGetTvFormat() {
    u32 format;
    int enabled;
    enabled = OSDisableInterrupts();
    switch (CurrTvMode) {
    case FORMAT_NTSC:
    case FORMAT_DEBUG:
        format = FORMAT_NTSC;
        break;
    case FORMAT_PAL:
    case FORMAT_DEBUG_PAL:
        format = FORMAT_PAL;
        break;
    case FORMAT_MPAL:
    case FORMAT_EURGB60:
        format = CurrTvMode;
        break;
    }
    OSRestoreInterrupts(enabled);
    return format;
}
}
