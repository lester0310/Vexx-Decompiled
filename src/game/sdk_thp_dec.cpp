// Vexx (GJXP51) - Dolphin SDK: THP video decoder (JPEG frames to YUV420 textures)
// Range: 0x802193F0 - 0x80220930
// Built with CodeWarrior GC/1.2.5. Written from the retail disassembly.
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
    u8 i;
    THPCoeff* buffer = (THPCoeff*)(((u32)workArea + 31) & ~31);
    for (i = 0; i < 6; i++)
        mcuBuffer[i] = &buffer[i * 64];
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
    u8 i, index, type;
    u16 length, count;

    huffmanSizeTab = workArea;
    huffmanCodeTab = (u16*)(workArea + 257);
    length = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    length -= 2;

    do {
        i = *(fileInfo->file)++;
        huffmanBits = fileInfo->file;
        type = (u8)(i >> 4);
        index = (u8)((i & 15) * 2);
        index = (u8)(index + type);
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
                            *(u8*)(code + fileInfo->huffmanTabs[i].valPtr[k + 1] + (s32)fileInfo->huffmanTabs[i].values);
                        fileInfo->huffmanTabs[i].increment[j] = (u8)(k + 1);
                        k = 99;
                    }
                }
            }
        }
    }

    {
        u32 yDC = (u32)(fileInfo->components[0].dcTable << 1);
        u32 uDC = (u32)(fileInfo->components[1].dcTable << 1);
        u32 vDC = (u32)(fileInfo->components[2].dcTable << 1);
        u32 yAC = (u32)((fileInfo->components[0].acTable << 1) + 1);
        u32 uAC = (u32)((fileInfo->components[1].acTable << 1) + 1);
        u32 vAC = (u32)((fileInfo->components[2].acTable << 1) + 1);
        yDCTab = &fileInfo->huffmanTabs[yDC];
        uDCTab = &fileInfo->huffmanTabs[uDC];
        vDCTab = &fileInfo->huffmanTabs[vDC];
        yACTab = &fileInfo->huffmanTabs[yAC];
        uACTab = &fileInfo->huffmanTabs[uAC];
        vACTab = &fileInfo->huffmanTabs[vAC];
    }
}

void fn_8021A420(void* tileY, void* tileU, void* tileV) {
    u16 line, height;
    register u32 gqr6, gqr5;

    fileInfo->dLC[0] = (u8*)tileY;
    fileInfo->dLC[1] = (u8*)tileU;
    fileInfo->dLC[2] = (u8*)tileV;
    line = fileInfo->startLine;
    height = fileInfo->yPixelSize;

    // ASM EXCEPTION (docs/asm-exceptions.md): graphics quantization registers
    asm {
        mfspr gqr5, GQR5
        mfspr gqr6, GQR6
    }
    oldGQR5 = gqr5;
    oldGQR6 = gqr6;
    // GQR5: s16 without scale. GQR6: u8, scaled when stored
    asm {
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
        li r3, 0x3D04
        oris r3, r3, 0x3D04
        mtspr GQR6, r3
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

    gqr5 = oldGQR5;
    gqr6 = oldGQR6;
    // ASM EXCEPTION (docs/asm-exceptions.md): graphics quantization registers
    asm {
        mtspr GQR5, gqr5
        mtspr GQR6, gqr6
    }
}

static inline f32* QuantTable(THPFileInfo* info, u32 component) {
    return info->quantTabs[info->components[component].quantizationTable];
}

// Inverse DCT of one block into the upper half of a tile row. xPos: first pixel of the block.
static inline void InverseDCTTop(THPCoeff* source, register u32 xPos) {
    register THPCoeff* in = source;
    register f32* work;
    register f32* quant;
    register u32 ac47;
    register u32 ac23;
    register u32 ac1;
    register u8* base;
    register u32 offset0;
    register u32 offset1;
    register u8* out0;
    register u8* out1;
    register u32 temp;
    register f32 t13, t12, t11, t10, t9, t8, t7, t6, t5, t4, t3, t2, t1, t0;
    register f32 c4 = 1.4142135f;
    register f32 c2 = 1.8477590f;
    register f32 c6 = 1.0823922f;
    register f32 c26 = -2.6131260f;
    register f32 bias = 1024.0f; // 128 as a sample level, before the final scale of 1/8

    quant = idctQuant;
    work = idctWorkspace - 2;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired-single inverse DCT, rows
    asm {
        li ac1, 8
        mtctr ac1
    nextRow:
        psq_l t7, 0(in), 0, 5
        psq_l t6, 0(quant), 0, 0
        lwz ac47, 12(in)
        lwz temp, 8(in)
        ps_mul t7, t7, t6
        lwz ac23, 4(in)
        lhz ac1, 2(in)
        or. ac47, ac47, temp
    testRow:
        cmpwi ac47, 0
        bne fullRow
        ps_merge00 t4, t7, t7
        cmpwi ac23, 0
        psq_st t4, 8(work), 0, 0
        bne twoPairs
        psq_st t4, 16(work), 0, 0
        cmpwi ac1, 0
        psq_st t4, 24(work), 0, 0
        bne onePair
        addi quant, quant, 32
        psq_stu t4, 32(work), 0, 0
        addi in, in, 16
        bdnz nextRow
        b rowsDone
    onePair:
        addi in, in, 16
        ps_msub t13, t7, c2, t7
        addi quant, quant, 32
        ps_merge00 t2, t7, t7
        lwz ac23, 4(in)
        ps_sub t1, c2, c6
        ps_msub t12, t7, c4, t13
        lhz ac1, 2(in)
        ps_merge11 t10, t7, t13
        psq_l t6, 0(quant), 0, 0
        ps_nmsub t11, t7, t1, t12
        ps_add t8, t2, t10
        psq_l t7, 0(in), 0, 5
        ps_merge11 t9, t12, t11
        ps_sub t10, t2, t10
        lwz ac47, 12(in)
        ps_add t3, t2, t9
        lwz temp, 8(in)
        ps_sub t9, t2, t9
        psq_stu t8, 8(work), 0, 0
        ps_merge10 t9, t9, t9
        psq_stu t3, 8(work), 0, 0
        ps_merge10 t10, t10, t10
        or ac47, ac47, temp
        psq_stu t9, 8(work), 0, 0
        ps_mul t7, t7, t6
        psq_stu t10, 8(work), 0, 0
        bdnz testRow
        b rowsDone
    twoPairs:
        psq_l t1, 4(in), 0, 5
        psq_l t2, 8(quant), 0, 0
        addi in, in, 16
        ps_mul t1, t1, t2
        addi quant, quant, 32
        ps_sub t12, t7, t1
        ps_add t13, t7, t1
        lwz ac47, 12(in)
        ps_madd t11, t1, c4, t12
        ps_nmsub t10, t1, c4, t13
        ps_mul t3, t12, c2
        ps_merge00 t11, t13, t11
        lwz temp, 8(in)
        ps_nmsub t9, t1, c26, t3
        ps_merge00 t10, t10, t12
        lwz ac23, 4(in)
        ps_sub t9, t9, t13
        ps_nmsub t8, t7, c6, t3
        lhz ac1, 2(in)
        ps_merge11 t13, t13, t9
        ps_msub t3, t12, c4, t9
        psq_l t7, 0(in), 0, 5
        ps_add t2, t11, t13
        ps_sub t8, t8, t3
        psq_l t6, 0(quant), 0, 0
        ps_merge11 t12, t3, t8
        ps_sub t11, t11, t13
        psq_stu t2, 8(work), 0, 0
        ps_add t4, t10, t12
        ps_sub t1, t10, t12
        or ac47, ac47, temp
        psq_stu t4, 8(work), 0, 0
        ps_merge10 t1, t1, t1
        ps_merge10 t11, t11, t11
        psq_stu t1, 8(work), 0, 0
        ps_mul t7, t7, t6
        psq_stu t11, 8(work), 0, 0
        bdnz testRow
        b rowsDone
    fullRow:
        psq_l t2, 4(in), 0, 5
        psq_l t10, 8(quant), 0, 0
        ps_mul t2, t2, t10
        psq_l t13, 8(in), 0, 5
        psq_l t9, 16(quant), 0, 0
        ps_merge01 t4, t7, t2
        psq_l t12, 12(in), 0, 5
        ps_merge01 t1, t2, t7
        psq_l t8, 24(quant), 0, 0
        addi in, in, 16
        ps_madd t11, t13, t9, t4
        ps_nmsub t10, t13, t9, t4
        ps_madd t9, t12, t8, t1
        ps_nmsub t8, t12, t8, t1
        addi quant, quant, 32
        ps_add t4, t11, t9
        ps_sub t12, t11, t9
        ps_msub t13, t8, c4, t9
        lwz ac47, 12(in)
        ps_sub t3, t8, t10
        ps_add t1, t10, t13
        ps_sub t13, t10, t13
        ps_mul t3, t3, c2
        lwz temp, 8(in)
        ps_merge00 t1, t4, t1
        ps_nmsub t9, t10, c26, t3
        ps_msub t11, t8, c6, t3
        lwz ac23, 4(in)
        ps_sub t9, t9, t4
        ps_merge00 t13, t13, t12
        lhz ac1, 2(in)
        ps_madd t10, t12, c4, t9
        ps_merge11 t8, t4, t9
        psq_l t7, 0(in), 0, 5
        ps_sub t11, t11, t10
        ps_add t12, t1, t8
        psq_l t6, 0(quant), 0, 0
        ps_merge11 t11, t10, t11
        ps_sub t4, t1, t8
        ps_mul t7, t7, t6
        ps_add t10, t13, t11
        ps_sub t9, t13, t11
        ps_merge10 t10, t10, t10
        psq_stu t12, 8(work), 0, 0
        ps_merge10 t4, t4, t4
        psq_stu t9, 8(work), 0, 0
        psq_stu t10, 8(work), 0, 0
        or ac47, ac47, temp
        psq_stu t4, 8(work), 0, 0
        bdnz testRow
    rowsDone:
    }
    base = idctBase;
    work = idctWorkspace;
    temp = idctWidth;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired-single inverse DCT, two columns at a time
    asm {
        psq_l t7, 0(work), 0, 0
        slwi xPos, xPos, 2
        psq_l t6, 128(work), 0, 0
        slwi offset1, temp, 2
        psq_l t5, 64(work), 0, 0
        mr offset0, xPos
        ps_add t9, t7, t6
        psq_l t4, 192(work), 0, 0
        ps_sub t3, t7, t6
        add offset1, offset0, offset1
        ps_add t9, t9, bias
        li temp, 3
        ps_add t8, t5, t4
        add out0, base, offset0
        ps_sub t2, t5, t4
        ps_add t4, t9, t8
        add out1, base, offset1
        ps_add t3, t3, bias
        mtctr temp
    nextColumns:
        psq_l t11, 32(work), 0, 0
        ps_msub t2, t2, c4, t8
        psq_l t10, 96(work), 0, 0
        ps_sub t12, t9, t8
        ps_add t1, t3, t2
        psq_l t9, 160(work), 0, 0
        ps_sub t13, t3, t2
        psq_l t8, 224(work), 0, 0
        ps_add t3, t9, t10
        ps_sub t9, t9, t10
        addi work, work, 8
        ps_add t2, t11, t8
        ps_sub t11, t11, t8
        psq_l t7, 0(work), 0, 0
        ps_add t8, t2, t3
        ps_sub t10, t2, t3
        ps_add t3, t9, t11
        psq_l t6, 128(work), 0, 0
        ps_add t2, t4, t8
        ps_mul t3, t3, c2
        psq_l t5, 64(work), 0, 0
        ps_sub t0, t4, t8
        ps_madd t9, t9, c26, t3
        psq_l t4, 192(work), 0, 0
        ps_sub t9, t9, t8
        addi offset0, offset0, 2
        psq_st t2, 0(out0), 0, 6
        ps_msub t11, t11, c6, t3
        ps_add t2, t1, t9
        ps_msub t10, t10, c4, t9
        ps_sub t1, t1, t9
        psq_st t2, 8(out0), 0, 6
        ps_add t3, t13, t10
        ps_add t11, t11, t10
        psq_st t3, 16(out0), 0, 6
        addi offset1, offset1, 2
        ps_sub t2, t12, t11
        ps_add t3, t12, t11
        psq_st t2, 24(out0), 0, 6
        ps_sub t2, t13, t10
        ps_add t9, t7, t6
        psq_st t3, 0(out1), 0, 6
        ps_sub t3, t7, t6
        ps_add t9, t9, bias
        psq_st t2, 8(out1), 0, 6
        ps_add t8, t5, t4
        ps_sub t2, t5, t4
        psq_st t1, 16(out1), 0, 6
        add out0, base, offset0
        ps_add t4, t9, t8
        psq_st t0, 24(out1), 0, 6
        ps_add t3, t3, bias
        add out1, base, offset1
        bdnz nextColumns
        psq_l t11, 32(work), 0, 0
        ps_msub t2, t2, c4, t8
        psq_l t10, 96(work), 0, 0
        ps_sub t12, t9, t8
        ps_add t1, t3, t2
        psq_l t9, 160(work), 0, 0
        ps_sub t13, t3, t2
        psq_l t8, 224(work), 0, 0
        ps_add t3, t9, t10
        ps_sub t9, t9, t10
        ps_add t2, t11, t8
        ps_sub t11, t11, t8
        ps_add t8, t2, t3
        ps_sub t10, t2, t3
        ps_add t3, t9, t11
        ps_add t2, t4, t8
        ps_mul t3, t3, c2
        ps_sub t0, t4, t8
        ps_madd t9, t9, c26, t3
        psq_st t2, 0(out0), 0, 6
        ps_sub t9, t9, t8
        ps_msub t11, t11, c6, t3
        psq_st t0, 24(out1), 0, 6
        ps_add t2, t1, t9
        ps_msub t10, t10, c4, t9
        ps_sub t1, t1, t9
        psq_st t2, 8(out0), 0, 6
        ps_add t3, t13, t10
        ps_add t11, t11, t10
        psq_st t1, 16(out1), 0, 6
        psq_st t3, 16(out0), 0, 6
        ps_sub t2, t12, t11
        ps_add t3, t12, t11
        psq_st t2, 24(out0), 0, 6
        ps_sub t2, t13, t10
        psq_st t3, 0(out1), 0, 6
        psq_st t2, 8(out1), 0, 6
    }
}

// The same for the lower half: eight lines, so one row of tiles, further down.
static inline void InverseDCTBottom(THPCoeff* source, u32 column) {
    register THPCoeff* in = source;
    register f32* work;
    register f32* quant;
    register u32 ac47;
    register u32 xPos = column;
    register u32 ac23;
    register u32 ac1;
    register u8* base;
    register u32 offset0;
    register u32 offset1;
    register u8* out0;
    register u8* out1;
    register u32 temp;
    register f32 t13, t12, t11, t10, t9, t8, t7, t6, t5, t4, t3, t2, t1, t0;
    register f32 c4 = 1.4142135f;
    register f32 c2 = 1.8477590f;
    register f32 c6 = 1.0823922f;
    register f32 c26 = -2.6131260f;
    register f32 bias = 1024.0f; // 128 as a sample level, before the final scale of 1/8

    quant = idctQuant;
    work = idctWorkspace - 2;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired-single inverse DCT, rows
    asm {
        li ac1, 8
        mtctr ac1
    nextRow:
        psq_l t7, 0(in), 0, 5
        psq_l t6, 0(quant), 0, 0
        lwz ac47, 12(in)
        lwz temp, 8(in)
        ps_mul t7, t7, t6
        lwz ac23, 4(in)
        lhz ac1, 2(in)
        or ac47, ac47, temp
    testRow:
        cmpwi ac47, 0
        bne fullRow
        ps_merge00 t4, t7, t7
        cmpwi ac23, 0
        psq_st t4, 8(work), 0, 0
        bne twoPairs
        psq_st t4, 16(work), 0, 0
        cmpwi ac1, 0
        psq_st t4, 24(work), 0, 0
        bne onePair
        addi quant, quant, 32
        psq_stu t4, 32(work), 0, 0
        addi in, in, 16
        bdnz nextRow
        b rowsDone
    onePair:
        ps_msub t13, t7, c2, t7
        addi in, in, 16
        ps_merge00 t2, t7, t7
        addi quant, quant, 32
        ps_sub t1, c2, c6
        lwz ac23, 4(in)
        ps_msub t12, t7, c4, t13
        lhz ac1, 2(in)
        ps_merge11 t10, t7, t13
        psq_l t6, 0(quant), 0, 0
        ps_nmsub t11, t7, t1, t12
        ps_add t8, t2, t10
        psq_l t7, 0(in), 0, 5
        ps_merge11 t9, t12, t11
        ps_sub t10, t2, t10
        lwz ac47, 12(in)
        ps_add t3, t2, t9
        lwz temp, 8(in)
        ps_sub t9, t2, t9
        psq_stu t8, 8(work), 0, 0
        ps_merge10 t9, t9, t9
        psq_stu t3, 8(work), 0, 0
        ps_merge10 t10, t10, t10
        or ac47, ac47, temp
        psq_stu t9, 8(work), 0, 0
        ps_mul t7, t7, t6
        psq_stu t10, 8(work), 0, 0
        bdnz testRow
        b rowsDone
    twoPairs:
        psq_l t1, 4(in), 0, 5
        psq_l t2, 8(quant), 0, 0
        addi in, in, 16
        ps_mul t1, t1, t2
        addi quant, quant, 32
        ps_sub t12, t7, t1
        ps_add t13, t7, t1
        lwz ac47, 12(in)
        ps_madd t11, t1, c4, t12
        ps_nmsub t10, t1, c4, t13
        ps_mul t3, t12, c2
        ps_merge00 t11, t13, t11
        lwz temp, 8(in)
        ps_nmsub t9, t1, c26, t3
        ps_merge00 t10, t10, t12
        lwz ac23, 4(in)
        ps_sub t9, t9, t13
        ps_nmsub t8, t7, c6, t3
        lhz ac1, 2(in)
        ps_merge11 t13, t13, t9
        ps_msub t3, t12, c4, t9
        psq_l t7, 0(in), 0, 5
        ps_add t2, t11, t13
        ps_sub t8, t8, t3
        psq_l t6, 0(quant), 0, 0
        ps_merge11 t12, t3, t8
        ps_sub t11, t11, t13
        psq_stu t2, 8(work), 0, 0
        ps_add t4, t10, t12
        ps_sub t1, t10, t12
        or ac47, ac47, temp
        psq_stu t4, 8(work), 0, 0
        ps_merge10 t1, t1, t1
        ps_merge10 t11, t11, t11
        psq_stu t1, 8(work), 0, 0
        ps_mul t7, t7, t6
        psq_stu t11, 8(work), 0, 0
        bdnz testRow
        b rowsDone
    fullRow:
        psq_l t2, 4(in), 0, 5
        psq_l t10, 8(quant), 0, 0
        ps_mul t2, t2, t10
        psq_l t13, 8(in), 0, 5
        psq_l t9, 16(quant), 0, 0
        ps_merge01 t4, t7, t2
        psq_l t12, 12(in), 0, 5
        ps_merge01 t1, t2, t7
        psq_l t8, 24(quant), 0, 0
        addi in, in, 16
        ps_madd t11, t13, t9, t4
        ps_nmsub t10, t13, t9, t4
        ps_madd t9, t12, t8, t1
        ps_nmsub t8, t12, t8, t1
        addi quant, quant, 32
        ps_add t4, t11, t9
        ps_sub t12, t11, t9
        ps_msub t13, t8, c4, t9
        lwz ac47, 12(in)
        ps_sub t3, t8, t10
        ps_add t1, t10, t13
        ps_sub t13, t10, t13
        ps_mul t3, t3, c2
        lwz temp, 8(in)
        ps_merge00 t1, t4, t1
        ps_nmsub t9, t10, c26, t3
        ps_msub t11, t8, c6, t3
        lwz ac23, 4(in)
        ps_sub t9, t9, t4
        ps_merge00 t13, t13, t12
        lhz ac1, 2(in)
        ps_madd t10, t12, c4, t9
        ps_merge11 t8, t4, t9
        psq_l t7, 0(in), 0, 5
        ps_sub t11, t11, t10
        ps_add t12, t1, t8
        psq_l t6, 0(quant), 0, 0
        ps_merge11 t11, t10, t11
        ps_sub t4, t1, t8
        ps_mul t7, t7, t6
        ps_add t10, t13, t11
        ps_sub t9, t13, t11
        ps_merge10 t10, t10, t10
        psq_stu t12, 8(work), 0, 0
        ps_merge10 t4, t4, t4
        psq_stu t9, 8(work), 0, 0
        psq_stu t10, 8(work), 0, 0
        or ac47, ac47, temp
        psq_stu t4, 8(work), 0, 0
        bdnz testRow
    rowsDone:
    }
    base = idctBase;
    work = idctWorkspace;
    temp = idctWidth;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired-single inverse DCT, two columns at a time
    asm {
        psq_l t7, 0(work), 0, 0
        slwi offset0, temp, 3
        psq_l t6, 128(work), 0, 0
        slwi xPos, xPos, 2
        psq_l t5, 64(work), 0, 0
        slwi offset1, temp, 2
        ps_add t9, t7, t6
        add offset0, offset0, xPos
        psq_l t4, 192(work), 0, 0
        ps_sub t3, t7, t6
        add offset1, offset0, offset1
        ps_add t9, t9, bias
        li temp, 3
        ps_add t8, t5, t4
        add out0, base, offset0
        ps_sub t2, t5, t4
        ps_add t4, t9, t8
        add out1, base, offset1
        ps_add t3, t3, bias
        mtctr temp
    nextColumns:
        psq_l t11, 32(work), 0, 0
        ps_msub t2, t2, c4, t8
        psq_l t10, 96(work), 0, 0
        ps_sub t12, t9, t8
        ps_add t1, t3, t2
        psq_l t9, 160(work), 0, 0
        ps_sub t13, t3, t2
        psq_l t8, 224(work), 0, 0
        ps_add t3, t9, t10
        ps_sub t9, t9, t10
        addi work, work, 8
        ps_add t2, t11, t8
        ps_sub t11, t11, t8
        psq_l t7, 0(work), 0, 0
        ps_add t8, t2, t3
        ps_sub t10, t2, t3
        ps_add t3, t9, t11
        psq_l t6, 128(work), 0, 0
        ps_add t2, t4, t8
        ps_mul t3, t3, c2
        psq_l t5, 64(work), 0, 0
        ps_sub t0, t4, t8
        ps_madd t9, t9, c26, t3
        psq_l t4, 192(work), 0, 0
        ps_sub t9, t9, t8
        addi offset0, offset0, 2
        psq_st t2, 0(out0), 0, 6
        ps_msub t11, t11, c6, t3
        ps_add t2, t1, t9
        ps_msub t10, t10, c4, t9
        ps_sub t1, t1, t9
        psq_st t2, 8(out0), 0, 6
        ps_add t3, t13, t10
        ps_add t11, t11, t10
        psq_st t3, 16(out0), 0, 6
        addi offset1, offset1, 2
        ps_sub t2, t12, t11
        ps_add t3, t12, t11
        psq_st t2, 24(out0), 0, 6
        ps_sub t2, t13, t10
        ps_add t9, t7, t6
        psq_st t3, 0(out1), 0, 6
        ps_sub t3, t7, t6
        ps_add t9, t9, bias
        psq_st t2, 8(out1), 0, 6
        ps_add t8, t5, t4
        ps_sub t2, t5, t4
        psq_st t1, 16(out1), 0, 6
        add out0, base, offset0
        ps_add t4, t9, t8
        psq_st t0, 24(out1), 0, 6
        ps_add t3, t3, bias
        add out1, base, offset1
        bdnz nextColumns
        psq_l t11, 32(work), 0, 0
        ps_msub t2, t2, c4, t8
        psq_l t10, 96(work), 0, 0
        ps_sub t12, t9, t8
        ps_add t1, t3, t2
        psq_l t9, 160(work), 0, 0
        ps_sub t13, t3, t2
        psq_l t8, 224(work), 0, 0
        ps_add t3, t9, t10
        ps_sub t9, t9, t10
        ps_add t2, t11, t8
        ps_sub t11, t11, t8
        ps_add t8, t2, t3
        ps_sub t10, t2, t3
        ps_add t3, t9, t11
        ps_add t2, t4, t8
        ps_mul t3, t3, c2
        ps_sub t0, t4, t8
        ps_madd t9, t9, c26, t3
        psq_st t2, 0(out0), 0, 6
        ps_sub t9, t9, t8
        ps_msub t11, t11, c6, t3
        psq_st t0, 24(out1), 0, 6
        ps_add t2, t1, t9
        ps_msub t10, t10, c4, t9
        ps_sub t1, t1, t9
        psq_st t2, 8(out0), 0, 6
        ps_add t3, t13, t10
        ps_add t11, t11, t10
        psq_st t3, 16(out0), 0, 6
        ps_sub t2, t12, t11
        psq_st t1, 16(out1), 0, 6
        ps_add t3, t12, t11
        psq_st t2, 24(out0), 0, 6
        ps_sub t2, t13, t10
        psq_st t3, 0(out1), 0, 6
        psq_st t2, 8(out1), 0, 6
    }
}

void fn_8021A52C() {
    u8 mcu;
    u32 x;

    fn_80031B34(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        fn_8021F4EC(fileInfo, mcuBuffer[0]);
        fn_8021F4EC(fileInfo, mcuBuffer[1]);
        fn_8021F4EC(fileInfo, mcuBuffer[2]);
        fn_8021F4EC(fileInfo, mcuBuffer[3]);
        fn_8021FB68(fileInfo, mcuBuffer[4]);
        fn_80220210(fileInfo, mcuBuffer[5]);

        idctBase = lcWork512[0];
        x = (u32)(mcu * 16);
        idctWidth = 512;
        idctQuant = QuantTable(fileInfo, 0);
        InverseDCTTop(mcuBuffer[0], x);
        InverseDCTTop(mcuBuffer[1], x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork512[1];
        idctWidth = 256;
        x /= 2;
        idctQuant = QuantTable(fileInfo, 1);
        InverseDCTTop(mcuBuffer[4], x);

        idctBase = lcWork512[2];
        idctQuant = QuantTable(fileInfo, 2);
        InverseDCTTop(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            if (--fileInfo->currMCU == 0) {
                fileInfo->currMCU = fileInfo->nMCU;
                u32 cnt = fileInfo->cnt;
                fileInfo->cnt = 1 + ((cnt + 6) & ~7);
                if (fileInfo->cnt > 33)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    fn_80031A88(fileInfo->dLC[0], lcWork512[0], 0x2000);
    fn_80031A88(fileInfo->dLC[1], lcWork512[1], 0x800);
    fn_80031A88(fileInfo->dLC[2], lcWork512[2], 0x800);
    fileInfo->dLC[0] += 0x2000;
    fileInfo->dLC[1] += 0x800;
    fileInfo->dLC[2] += 0x800;
}

void fn_8021BFB4() {
    u8 mcu;
    u32 x;

    fn_80031B34(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        fn_8021F4EC(fileInfo, mcuBuffer[0]);
        fn_8021F4EC(fileInfo, mcuBuffer[1]);
        fn_8021F4EC(fileInfo, mcuBuffer[2]);
        fn_8021F4EC(fileInfo, mcuBuffer[3]);
        fn_8021FB68(fileInfo, mcuBuffer[4]);
        fn_80220210(fileInfo, mcuBuffer[5]);

        idctBase = lcWork640[0];
        x = (u32)(mcu * 16);
        idctWidth = 640;
        idctQuant = QuantTable(fileInfo, 0);
        InverseDCTTop(mcuBuffer[0], x);
        InverseDCTTop(mcuBuffer[1], x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork640[1];
        idctWidth = 320;
        x /= 2;
        idctQuant = QuantTable(fileInfo, 1);
        InverseDCTTop(mcuBuffer[4], x);

        idctBase = lcWork640[2];
        idctQuant = QuantTable(fileInfo, 2);
        InverseDCTTop(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            fileInfo->currMCU--;
            if (fileInfo->currMCU == 0) {
                fileInfo->currMCU = fileInfo->nMCU;
                u32 cnt = fileInfo->cnt;
                fileInfo->cnt = 1 + ((cnt + 6) & ~7);
                if (fileInfo->cnt > 32)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    fn_80031A88(fileInfo->dLC[0], lcWork640[0], 0x2800);
    fn_80031A88(fileInfo->dLC[1], lcWork640[1], 0xA00);
    fn_80031A88(fileInfo->dLC[2], lcWork640[2], 0xA00);
    fileInfo->dLC[0] += 0x2800;
    fileInfo->dLC[1] += 0xA00;
    fileInfo->dLC[2] += 0xA00;
}

void fn_8021DA40() {
    u8 mcu;
    u32 x;
    u32 rows;
    u32 width = fileInfo->xPixelSize;

    fn_80031B34(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        fn_8021F4EC(fileInfo, mcuBuffer[0]);
        fn_8021F4EC(fileInfo, mcuBuffer[1]);
        fn_8021F4EC(fileInfo, mcuBuffer[2]);
        fn_8021F4EC(fileInfo, mcuBuffer[3]);
        fn_8021FB68(fileInfo, mcuBuffer[4]);
        fn_80220210(fileInfo, mcuBuffer[5]);

        idctBase = lcWork640[0];
        x = (u32)(mcu * 16);
        idctWidth = width;
        idctQuant = QuantTable(fileInfo, 0);
        InverseDCTTop(mcuBuffer[0], x);
        InverseDCTTop(mcuBuffer[1], x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork640[1];
        idctWidth = width / 2;
        x /= 2;
        idctQuant = QuantTable(fileInfo, 1);
        InverseDCTTop(mcuBuffer[4], x);

        idctBase = lcWork640[2];
        idctQuant = QuantTable(fileInfo, 2);
        InverseDCTTop(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            fileInfo->currMCU--;
            if (fileInfo->currMCU == 0) {
                fileInfo->currMCU = fileInfo->nMCU;
                u32 cnt = fileInfo->cnt;
                fileInfo->cnt = 1 + ((cnt + 6) & ~7);
                if (fileInfo->cnt > 32)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    rows = width / 16;
    fn_80031A88(fileInfo->dLC[0], lcWork640[0], rows * 256);
    fn_80031A88(fileInfo->dLC[1], lcWork640[1], rows * 64);
    fn_80031A88(fileInfo->dLC[2], lcWork640[2], rows * 64);
    fileInfo->dLC[0] += rows * 256;
    fileInfo->dLC[1] += rows * 64;
    fileInfo->dLC[2] += rows * 64;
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
