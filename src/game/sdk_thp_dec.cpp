// Vexx (GJXP51) - Dolphin SDK: THP video decoder (JPEG frames to YUV420 textures)
// Range: 0x802193F0 - 0x80220930
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#include "game/platform_dolphin_sdk_types.hpp"

typedef float f32;
typedef double f64;
typedef int BOOL;

struct THPHuffmanTab {
    u8 quick[32];           // 0: value of each code of up to five bits, 255 if longer
    u8 increment[32];       // 32: length of that code
    u8* values;             // 64
    s32 maxCode[18];        // 68: by code length
    s32 valPtr[18];         // 140: by code length
    s32 unused212[3];
};

struct THPComponent {
    u8 quantizationTable;
    u8 dcTable;
    u8 acTable;
    s16 predDC;             // 4
};

struct THPFileInfo {
    f32 quantTabs[3][64];   // 0
    THPHuffmanTab huffmanTabs[4]; // 768
    THPComponent components[3]; // 1664
    u16 xPixelSize;         // 1682
    u16 yPixelSize;         // 1684
    u16 xMCU;               // 1686
    u16 startLine;          // 1688
    u8* file;               // 1692
    u32 currByte;           // 1696
    u32 cnt;                // 1700: next bit of currByte, from 1; 33 when it is used up
    u8 validHuffmanTabs;    // 1704
    u8 hasRestart;          // 1705
    u16 nMCU;               // 1706
    u16 currMCU;            // 1708
    u8* dLC[3];             // 1712: next row of the Y, U and V textures
};

typedef s16 THPCoeff;

extern "C" {
u32 Clear__17CRealTimeProfilerFv(); // PPCMfhid2
void fn_800318AC(void*, u32);       // DCZeroRange
void fn_80031A88(void*, void*, u32); // LCStoreData
void fn_80031B34(u32);              // LCQueueWait

s32 fn_802193F0(void* file, void* tileY, void* tileU, void* tileV, void* work);
void fn_80219634();
u8 fn_80219678();
u8 fn_802197B4();
u8 fn_802198D0();
u8 fn_80219C8C();
void fn_80219E6C();
void fn_80219F5C();
void fn_80219FC4(u8 index);
void fn_8021A180();
void fn_8021A1D4();
void fn_8021A420(void* tileY, void* tileU, void* tileV);
void fn_8021A52C();
void fn_8021BFB4();
void fn_8021DA40();
void fn_8021F4EC(register THPFileInfo* info, register THPCoeff* block);
void fn_8021FB68(register THPFileInfo* info, register THPCoeff* block);
void fn_80220210(register THPFileInfo* info, register THPCoeff* block);
}

static const u8 jpegNaturalOrder[80] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,
    6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31,
    39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
    // A damaged block may run past the end
    63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63};

static const f64 aanScaleFactor[8] = {1.0,         1.387039899826, 1.306563019753, 1.175875544548,
                                      1.0,         0.785694956779, 0.541196107864, 0.275899380445};

static f32 idctWorkspace[64] __attribute__((aligned(32)));
static u8* lcWork512[3];
static u8* lcWork640[3];
static THPCoeff* mcuBuffer[6];

static THPHuffmanTab* yDCTab __attribute__((aligned(32)));
static THPHuffmanTab* uDCTab __attribute__((aligned(32)));
static THPHuffmanTab* vDCTab __attribute__((aligned(32)));
static THPHuffmanTab* yACTab __attribute__((aligned(32)));
static THPHuffmanTab* uACTab __attribute__((aligned(32)));
static THPHuffmanTab* vACTab __attribute__((aligned(32)));
static u8* huffmanBits;
static u8* huffmanSizeTab;
static u16* huffmanCodeTab;
static u8* idctBase __attribute__((aligned(32)));
static u32 idctWidth __attribute__((aligned(32)));
static f32* idctQuant;
static u32 oldGQR5;
static u32 oldGQR6;
static u8* workArea;
static THPFileInfo* fileInfo;
static BOOL initialized;

extern "C" {

s32 fn_802193F0(void* file, void* tileY, void* tileU, void* tileV, void* work) {
    u8 allDone, status;
    s32 errorCode;

    if (!file)
        goto noInput;
    if (!tileY || !tileU || !tileV)
        goto noOutput;
    if (!work)
        goto noWork;
    if (!(Clear__17CRealTimeProfilerFv() & 0x10000000))
        goto noLockedCache;
    if (!initialized)
        goto notInitialized;

    workArea = (u8*)work;
    fileInfo = (THPFileInfo*)(((u32)workArea + 31) & ~31);
    workArea = (u8*)(((u32)workArea + 31) & ~31) + sizeof(THPFileInfo);
    fn_800318AC(fileInfo, sizeof(THPFileInfo));

    fileInfo->cnt = 33;
    fileInfo->startLine = 0;
    fileInfo->file = (u8*)file;

    allDone = 0;
    for (;;) {
        if (*(fileInfo->file)++ != 255)
            goto badSyntax;
        while (*fileInfo->file == 255)
            fileInfo->file++;
        status = *(fileInfo->file)++;

        if (status <= 0xD7) {
            if (status == 0xC4) {
                status = fn_80219C8C();
                if (status != 0)
                    goto headerError;
            } else if (status == 0xC0) {
                status = fn_80219678();
                if (status != 0)
                    goto headerError;
            } else {
                goto unsupportedMarker;
            }
        } else if (0xD8 <= status && status <= 0xDF) {
            if (status == 0xDD) {
                fn_8021A180();
            } else if (status == 0xDB) {
                status = fn_802198D0();
                if (status != 0)
                    goto headerError;
            } else if (status == 0xDA) {
                status = fn_802197B4();
                if (status != 0)
                    goto headerError;
                allDone = 1;
            } else if (status == 0xD8) {
                // Start of image: nothing to read
            } else {
                goto unsupportedMarker;
            }
        } else if (0xE0 <= status) {
            if ((0xE0 <= status && status <= 0xEF) || status == 0xFE)
                fileInfo->file += fileInfo->file[0] << 8 | fileInfo->file[1];
            else
                goto unsupportedMarker;
        }
        if (allDone)
            break;
    }

    fn_80219634();
    fn_8021A420(tileY, tileU, tileV);
    return 0;

noInput:
    return 25;
noOutput:
    return 27;
noWork:
    return 26;
unsupportedMarker:
    return 11;
badSyntax:
    return 3;
headerError:
    return status;
noLockedCache:
    return 28;
notInitialized:
    return 29;
}

void fn_80219634() {
    u8* buffer = (u8*)(((u32)workArea + 31) & ~31);
    u32 i;
    for (i = 0; i < 6; i++)
        mcuBuffer[i] = (THPCoeff*)(buffer + i * 128);
}

u8 fn_80219678() {
    u8 i, value;

    fileInfo->file += 2;
    if (*(fileInfo->file)++ != 8)
        return 10;
    fileInfo->yPixelSize = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    fileInfo->xPixelSize = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    if (*(fileInfo->file)++ != 3)
        return 12;

    for (i = 0; i < 3; i++) {
        fileInfo->file++;
        value = *(fileInfo->file)++;
        if ((i == 0 && value != 0x22) || (i > 0 && value != 0x11))
            return 19;
        fileInfo->components[i].quantizationTable = *(fileInfo->file)++;
    }
    return 0;
}

u8 fn_802197B4() {
    u8 i, value;

    fileInfo->file += 2;
    if (*(fileInfo->file)++ != 3)
        return 12;

    for (i = 0; i < 3; i++) {
        fileInfo->file++;
        value = *(fileInfo->file)++;
        fileInfo->components[i].dcTable = value >> 4;
        fileInfo->components[i].acTable = value & 15;
        if (!(fileInfo->validHuffmanTabs & (1 << (value >> 4))))
            return 15;
        if (!(fileInfo->validHuffmanTabs & (1 << ((value & 15) + 1))))
            return 15;
    }

    fileInfo->file += 3;
    fileInfo->xMCU = (fileInfo->xPixelSize + 15) / 16;
    fileInfo->components[0].predDC = 0;
    fileInfo->components[1].predDC = 0;
    fileInfo->components[2].predDC = 0;
    return 0;
}

u8 fn_802198D0() {
    u16 length, id, i, row, col;
    f32 table[64];

    length = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    length -= 2;

    do {
        id = *(fileInfo->file)++;
        for (i = 0; i < 64; i++)
            table[jpegNaturalOrder[i]] = *(fileInfo->file)++;

        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                fileInfo->quantTabs[id][i] = (f32)((f64)table[i] * aanScaleFactor[row] * aanScaleFactor[col]);
                i++;
            }
        }
        length -= 65;
    } while (length);
    return 0;
}

u8 fn_80219C8C() {
    u8 i, index;
    u16 length, count;

    huffmanSizeTab = workArea;
    huffmanCodeTab = (u16*)(workArea + 257);
    length = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    length -= 2;

    do {
        i = *(fileInfo->file)++;
        index = i >> 4;
        index += (i & 15) * 2;
        huffmanBits = fileInfo->file;
        count = 0;
        for (i = 0; i < 16; i++)
            count += *(fileInfo->file)++;
        fileInfo->huffmanTabs[index].values = fileInfo->file;
        fileInfo->file += count;
        fn_80219E6C();
        fn_80219F5C();
        fn_80219FC4(index);
        fileInfo->validHuffmanTabs |= 1 << index;
        length = (u16)(length - (count + 17));
    } while (length);
    return 0;
}

void fn_80219E6C() {
    s32 p = 0;
    s32 l, i;

    for (l = 1; l <= 16; l++) {
        i = (s32)huffmanBits[l - 1];
        while (i--)
            huffmanSizeTab[p++] = (u8)l;
    }
    huffmanSizeTab[p] = 0;
}

void fn_80219F5C() {
    u8 si = huffmanSizeTab[0];
    u16 p = 0;
    u16 code = 0;

    while (huffmanSizeTab[p]) {
        while (huffmanSizeTab[p] == si) {
            huffmanCodeTab[p++] = code;
            code++;
        }
        code <<= 1;
        si++;
    }
}

void fn_80219FC4(u8 index) {
    s32 p, l;
    THPHuffmanTab* tab = &fileInfo->huffmanTabs[index];

    p = 0;
    for (l = 1; l <= 16; l++) {
        if (huffmanBits[l - 1]) {
            tab->valPtr[l] = p - huffmanCodeTab[p];
            p += huffmanBits[l - 1];
            tab->maxCode[l] = huffmanCodeTab[p - 1];
        } else {
            tab->maxCode[l] = -1;
            tab->valPtr[l] = -1;
        }
    }
    tab->maxCode[17] = 0xFFFFF;
}

void fn_8021A180() {
    fileInfo->hasRestart = 1;
    fileInfo->file += 2;
    fileInfo->nMCU = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    fileInfo->currMCU = fileInfo->nMCU;
}

void fn_8021A1D4() {
    u32* word;
    u32 offset, i, j, k;
    s32 code;

    word = (u32*)((u32)fileInfo->file & ~3);
    offset = (u32)fileInfo->file & 3;
    if (fileInfo->cnt != 33)
        fileInfo->cnt -= (3 - offset) * 8;
    else
        fileInfo->cnt = offset * 8 + 1;
    fileInfo->file = (u8*)word;
    fileInfo->currByte = *word;

    for (i = 0; i < 4; i++) {
        if (fileInfo->validHuffmanTabs & (1 << i)) {
            for (j = 0; j < 32; j++) {
                fileInfo->huffmanTabs[i].quick[j] = 255;
                for (k = 0; k < 5; k++) {
                    code = (s32)(j >> (4 - k));
                    if (code <= fileInfo->huffmanTabs[i].maxCode[k + 1]) {
                        fileInfo->huffmanTabs[i].quick[j] =
                            fileInfo->huffmanTabs[i].values[fileInfo->huffmanTabs[i].valPtr[k + 1] + code];
                        fileInfo->huffmanTabs[i].increment[j] = (u8)(k + 1);
                        k = 99;
                    }
                }
            }
        }
    }

    {
        u32 yAC = (fileInfo->components[0].acTable << 1) + 1;
        u32 uAC = (fileInfo->components[1].acTable << 1) + 1;
        u32 vAC = (fileInfo->components[2].acTable << 1) + 1;
        yDCTab = &fileInfo->huffmanTabs[fileInfo->components[0].dcTable << 1];
        uDCTab = &fileInfo->huffmanTabs[fileInfo->components[1].dcTable << 1];
        vDCTab = &fileInfo->huffmanTabs[fileInfo->components[2].dcTable << 1];
        yACTab = &fileInfo->huffmanTabs[yAC];
        uACTab = &fileInfo->huffmanTabs[uAC];
        vACTab = &fileInfo->huffmanTabs[vAC];
    }
}

void fn_8021A420(void* tileY, void* tileU, void* tileV) {
    u16 line, height;

    fileInfo->dLC[0] = (u8*)tileY;
    fileInfo->dLC[1] = (u8*)tileU;
    fileInfo->dLC[2] = (u8*)tileV;
    line = fileInfo->startLine;
    height = fileInfo->yPixelSize;
    {
        register u32 gqr5, gqr6;
        // ASM EXCEPTION (docs/asm-exceptions.md): graphics quantization registers
        asm {
            mfspr gqr5, GQR5
            mfspr gqr6, GQR6
        }
        oldGQR5 = gqr5;
        oldGQR6 = gqr6;
        // GQR5: s16 without scale. GQR6: u8, divided by 8 when stored
        asm {
            li r3, 7
            oris r3, r3, 7
            mtspr GQR5, r3
            li r3, 0x3D04
            oris r3, r3, 0x3D04
            mtspr GQR6, r3
        }
    }

    fn_8021A1D4();

    if (fileInfo->xPixelSize == 512 && height == 448) {
        while (line < height) {
            fn_8021A52C();
            line += 16;
        }
    } else if (fileInfo->xPixelSize == 640 && height == 480) {
        while (line < height) {
            fn_8021BFB4();
            line += 16;
        }
    } else {
        while (line < height) {
            fn_8021DA40();
            line += 16;
        }
    }

    {
        register u32 gqr5 = oldGQR5;
        register u32 gqr6 = oldGQR6;
        // ASM EXCEPTION (docs/asm-exceptions.md): graphics quantization registers
        asm {
            mtspr GQR5, gqr5
            mtspr GQR6, gqr6
        }
    }
}

BOOL fn_802208B8() {
    u8* base = (u8*)0xE0000000; // the locked cache
    lcWork512[0] = base;
    base += 0x2000;
    lcWork512[1] = base;
    base += 0x800;
    lcWork512[2] = base;

    base = (u8*)0xE0000000;
    lcWork640[0] = base;
    base += 0x2800;
    lcWork640[1] = base;
    base += 0xA00;
    lcWork640[2] = base;

    // ASM EXCEPTION (docs/asm-exceptions.md): graphics quantization registers
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
    initialized = 1;
    return 1;
}
}
