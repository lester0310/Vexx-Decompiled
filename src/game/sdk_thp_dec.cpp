// Vexx (GJXP51) - Dolphin SDK: THP video decoder (JPEG frames to YUV420 textures)
// Range: 0x802193F0 - 0x80220930
// Built with CodeWarrior GC/1.2.5. Written from the retail disassembly.
#include "game/platform_dolphin_sdk_types.hpp"
#include "game/sdk_math.hpp"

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
u32 PPCMfhid2(); // PPCMfhid2
void DCZeroRange(void*, u32);       // DCZeroRange
void LCStoreData(void*, void*, u32); // LCStoreData
void LCQueueWait(u32);              // LCQueueWait

s32 THPVideoDecode(void* file, void* tileY, void* tileU, void* tileV, void* work);
void __THPSetupBuffers();
u8 __THPReadFrameHeader();
u8 __THPReadScaneHeader();
u8 __THPReadQuantizationTable();
u8 __THPReadHuffmanTableSpecification();
void __THPHuffGenerateSizeTable();
void __THPHuffGenerateCodeTable();
void __THPHuffGenerateDecoderTables(u8 index);
void __THPRestartDefinition();
void __THPPrepBitStream();
void __THPDecompressYUV(void* tileY, void* tileU, void* tileV);
void __THPDecompressiMCURow512x448();
void __THPDecompressiMCURow640x480();
void __THPDecompressiMCURowNxN();
void __THPHuffDecodeDCTCompY(register THPFileInfo* info, register THPCoeff* block);
void __THPHuffDecodeDCTCompU(register THPFileInfo* info, register THPCoeff* block);
void __THPHuffDecodeDCTCompV(register THPFileInfo* info, register THPCoeff* block);
}

static const u8 jpegNaturalOrder[80] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,
    6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31,
    39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
    // A damaged block may run past the end
    63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63};

static const f64 aanScaleFactor[8] = {1.0f, 1.387039899826f, 1.306563019753f, 1.175875544548f,
                                      1.0f, 0.785694956779f, 0.541196107864f, 0.275899380445f};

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
static f32* idctQuant __attribute__((aligned(32)));
static u32 oldGQR5;
static u32 oldGQR6;
static u8* workArea;
static THPFileInfo* fileInfo;
static BOOL initialized;

extern "C" {

// Name from the official library, identified by use; not in the PS2 symbols.
s32 THPVideoDecode(void* file, void* tileY, void* tileU, void* tileV, void* work) {
    u8 allDone, status;
    s32 errorCode;

    if (!file)
        goto noInput;
    if (!tileY || !tileU || !tileV)
        goto noOutput;
    if (!work)
        goto noWork;
    if (!(PPCMfhid2() & 0x10000000))
        goto noLockedCache;
    if (!initialized)
        goto notInitialized;

    workArea = (u8*)work;
    fileInfo = (THPFileInfo*)(((u32)workArea + 31) & ~31);
    workArea = (u8*)(((u32)workArea + 31) & ~31) + sizeof(THPFileInfo);
    DCZeroRange(fileInfo, sizeof(THPFileInfo));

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
                status = __THPReadHuffmanTableSpecification();
                if (status != 0)
                    goto headerError;
            } else if (status == 0xC0) {
                status = __THPReadFrameHeader();
                if (status != 0)
                    goto headerError;
            } else {
                goto unsupportedMarker;
            }
        } else if (0xD8 <= status && status <= 0xDF) {
            if (status == 0xDD) {
                __THPRestartDefinition();
            } else if (status == 0xDB) {
                status = __THPReadQuantizationTable();
                if (status != 0)
                    goto headerError;
            } else if (status == 0xDA) {
                status = __THPReadScaneHeader();
                if (status != 0)
                    goto headerError;
                allDone = 1;
            } else if (status == 0xD8) {
                status = 0; // start of image: nothing to read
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

    __THPSetupBuffers();
    __THPDecompressYUV(tileY, tileU, tileV);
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

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPSetupBuffers() {
    u8 i;
    THPCoeff* buffer = (THPCoeff*)(((u32)workArea + 31) & ~31);
    for (i = 0; i < 6; i++)
        mcuBuffer[i] = &buffer[i * 64];
}

// Name from the official library, identified by use; not in the PS2 symbols.
u8 __THPReadFrameHeader() {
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

// Name from the official library, identified by use; not in the PS2 symbols.
u8 __THPReadScaneHeader() {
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

// Name from the official library, identified by use; not in the PS2 symbols.
u8 __THPReadQuantizationTable() {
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

// Name from the official library, identified by use; not in the PS2 symbols.
u8 __THPReadHuffmanTableSpecification() {
    u8 i, index, type;
    u16 length, count;

    huffmanSizeTab = workArea;
    huffmanCodeTab = (u16*)&workArea[257];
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
        __THPHuffGenerateSizeTable();
        __THPHuffGenerateCodeTable();
        __THPHuffGenerateDecoderTables(index);
        fileInfo->validHuffmanTabs |= 1 << index;
        length = (u16)(length - (count + 17));
    } while (length);
    return 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPHuffGenerateSizeTable() {
    s32 p = 0;
    s32 l, i;

    for (l = 1; l <= 16; l++) {
        i = (s32)huffmanBits[l - 1];
        while (i--)
            huffmanSizeTab[p++] = (u8)l;
    }
    huffmanSizeTab[p] = 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPHuffGenerateCodeTable() {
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

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPHuffGenerateDecoderTables(u8 index) {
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

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPRestartDefinition() {
    fileInfo->hasRestart = 1;
    fileInfo->file += 2;
    fileInfo->nMCU = (u16)(fileInfo->file[0] << 8 | fileInfo->file[1]);
    fileInfo->file += 2;
    fileInfo->currMCU = fileInfo->nMCU;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPPrepBitStream() {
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

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPDecompressYUV(void* tileY, void* tileU, void* tileV) {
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

    __THPPrepBitStream();

    if (fileInfo->xPixelSize == 512 && height == 448) {
        while (line < height) {
            __THPDecompressiMCURow512x448();
            line += 16;
        }
    } else if (fileInfo->xPixelSize == 640 && height == 480) {
        while (line < height) {
            __THPDecompressiMCURow640x480();
            line += 16;
        }
    } else {
        while (line < height) {
            __THPDecompressiMCURowNxN();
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

// Inverse DCT of one luma block into the upper half of a tile row. index: block in mcuBuffer, xPos: its first pixel.
// The luma and the chroma helper have the same code. Only the order of `work` and `in` differs, and only this pair gives
// retail's registers in all three row functions, so the original probably had two copies as well.
static inline void InverseDCTTopLuma(u32 index, register u32 xPos) {
    register f32* work;
    register THPCoeff* in = mcuBuffer[index];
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

// The same for a chroma block.
static inline void InverseDCTTopChroma(register THPCoeff* in, register u32 xPos) {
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
static inline void InverseDCTBottom(register THPCoeff* in, u32 column) {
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

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPDecompressiMCURow512x448() {
    u8 mcu;
    u32 x;

    LCQueueWait(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[0]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[1]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[2]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[3]);
        __THPHuffDecodeDCTCompU(fileInfo, mcuBuffer[4]);
        __THPHuffDecodeDCTCompV(fileInfo, mcuBuffer[5]);

        idctBase = lcWork512[0];
        x = (u32)(mcu * 16);
        idctWidth = 512;
        idctQuant = QuantTable(fileInfo, 0);
        InverseDCTTopLuma(0, x);
        InverseDCTTopLuma(1, x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork512[1];
        idctWidth = 256;
        x /= 2;
        idctQuant = QuantTable(fileInfo, 1);
        InverseDCTTopChroma(mcuBuffer[4], x);

        idctBase = lcWork512[2];
        idctQuant = QuantTable(fileInfo, 2);
        InverseDCTTopChroma(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            if (--fileInfo->currMCU == 0) {
                fileInfo->currMCU = fileInfo->nMCU;
                fileInfo->cnt = 1 + ((fileInfo->cnt + 6) & ~7);
                if (fileInfo->cnt > 33)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(fileInfo->dLC[0], lcWork512[0], 0x2000);
    LCStoreData(fileInfo->dLC[1], lcWork512[1], 0x800);
    LCStoreData(fileInfo->dLC[2], lcWork512[2], 0x800);
    fileInfo->dLC[0] += 0x2000;
    fileInfo->dLC[1] += 0x800;
    fileInfo->dLC[2] += 0x800;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPDecompressiMCURow640x480() {
    u8 mcu;
    u32 x;

    LCQueueWait(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[0]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[1]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[2]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[3]);
        __THPHuffDecodeDCTCompU(fileInfo, mcuBuffer[4]);
        __THPHuffDecodeDCTCompV(fileInfo, mcuBuffer[5]);

        idctBase = lcWork640[0];
        x = (u32)(mcu * 16);
        idctWidth = 640;
        idctQuant = QuantTable(fileInfo, 0);
        InverseDCTTopLuma(0, x);
        InverseDCTTopLuma(1, x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork640[1];
        idctWidth = 320;
        x /= 2;
        idctQuant = QuantTable(fileInfo, 1);
        InverseDCTTopChroma(mcuBuffer[4], x);

        idctBase = lcWork640[2];
        idctQuant = QuantTable(fileInfo, 2);
        InverseDCTTopChroma(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            fileInfo->currMCU--;
            if (fileInfo->currMCU == 0) {
                fileInfo->currMCU = fileInfo->nMCU;
                fileInfo->cnt = 1 + ((fileInfo->cnt + 6) & ~7);
                if (fileInfo->cnt > 32)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(fileInfo->dLC[0], lcWork640[0], 0x2800);
    LCStoreData(fileInfo->dLC[1], lcWork640[1], 0xA00);
    LCStoreData(fileInfo->dLC[2], lcWork640[2], 0xA00);
    fileInfo->dLC[0] += 0x2800;
    fileInfo->dLC[1] += 0xA00;
    fileInfo->dLC[2] += 0xA00;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPDecompressiMCURowNxN() {
    THPFileInfo* info;
    u8 mcu;
    u32 width = fileInfo->xPixelSize;
    u32 x;

    LCQueueWait(3);
    for (mcu = 0; mcu < fileInfo->xMCU; mcu++) {
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[0]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[1]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[2]);
        __THPHuffDecodeDCTCompY(fileInfo, mcuBuffer[3]);
        __THPHuffDecodeDCTCompU(fileInfo, mcuBuffer[4]);
        __THPHuffDecodeDCTCompV(fileInfo, mcuBuffer[5]);

        idctBase = lcWork640[0];
        idctWidth = width;
        x = (u32)(mcu * 16);
        idctQuant = fileInfo->quantTabs[fileInfo->components[0].quantizationTable];
        InverseDCTTopLuma(0, x);
        InverseDCTTopLuma(1, x + 8);
        InverseDCTBottom(mcuBuffer[2], x);
        InverseDCTBottom(mcuBuffer[3], x + 8);

        idctBase = lcWork640[1];
        idctWidth = width / 2;
        x /= 2;
        idctQuant = fileInfo->quantTabs[fileInfo->components[1].quantizationTable];
        InverseDCTTopChroma(mcuBuffer[4], x);

        idctBase = lcWork640[2];
        idctQuant = fileInfo->quantTabs[fileInfo->components[2].quantizationTable];
        InverseDCTTopChroma(mcuBuffer[5], x);

        if (fileInfo->hasRestart) {
            x = fileInfo->currMCU;
            fileInfo->currMCU = x - 1;
            info = fileInfo;
            if (info->currMCU == 0) {
                info->currMCU = info->nMCU;
                info = fileInfo;
                info->cnt = 1 + ((info->cnt + 6) & ~7);
                if (fileInfo->cnt > 32)
                    fileInfo->cnt = 33;
                fileInfo->components[0].predDC = 0;
                fileInfo->components[1].predDC = 0;
                fileInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(fileInfo->dLC[0], lcWork640[0], width / 16 * 256);
    LCStoreData(fileInfo->dLC[1], lcWork640[1], width / 16 * 64);
    LCStoreData(fileInfo->dLC[2], lcWork640[2], width / 16 * 64);
    fileInfo->dLC[0] += width / 16 * 256;
    fileInfo->dLC[1] += width / 16 * 64;
    fileInfo->dLC[2] += width / 16 * 64;
}

// Huffman decoding of one Y, U or V block: the DC difference, then up to 63 AC coefficients.
// Whole functions in assembly, transcribed from the retail disassembly (owner's approval of 2026-12-23,
// docs/asm-exceptions.md). To be double-checked: analysis-notes/units/sdk_thp_dec/2026-12-23-huffman-asm-review.md
// info: 1668/1674/1680 predDC of Y/U/V, 1692 file, 1696 currByte, 1700 cnt. Tables: 0 quick, 32 increment,
// 64 values, 68 maxCode, 140 valPtr. A port needs C++ versions.
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __THPHuffDecodeDCTCompY(THPFileInfo* info, THPCoeff* block) {
    nofralloc
    stwu r1,-32(r1)
    stw r31,28(r1)
    stw r30,24(r1)
    stw r29,20(r1)
    dcbz 0,r4
    lwz r12,yDCTab
    lwz r11,1700(r3)
    addi r9,r12,32
    lwz r10,1696(r3)
    addi r5,r11,4
    cmpwi r11,28
    rlwnm r8,r10,r5,27,31
    bgt Lf4
    lbzx r5,r12,r8
    lbzx r9,r9,r8
    cmpwi r5,255
    beq L50
    add r11,r11,r9
    stw r11,1700(r3)
    b L298
L50:
    addi r6,r12,68
    addi r11,r11,5
    li r0,20
    li r5,5
    addi r6,r6,20
L64:
    cmpwi r11,33
    slwi r8,r8,1
    beq L84
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
    addi r11,r11,1
    b Lc8
L84:
    lwz r9,1692(r3)
    li r11,1
    lwzu r10,4(r9)
    lwzu r0,4(r6)
    stw r9,1692(r3)
    rlwimi r8,r10,1,31,31
    stw r10,1696(r3)
    b Lb4
La4:
    slwi r8,r8,1
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
Lb4:
    cmpw r8,r0
    addi r11,r11,1
    addi r5,r5,1
    bgt La4
    b Ld4
Lc8:
    cmpw r8,r0
    addi r5,r5,1
    bgt L64
Ld4:
    stw r11,1700(r3)
    slwi r0,r5,2
    add r5,r12,r0
    lwz r6,64(r12)
    lwz r0,140(r5)
    add r0,r0,r6
    lbzx r5,r8,r0
    b L298
Lf4:
    cmpwi r11,33
    lwz r8,1692(r3)
    beq L1b0
    cmpwi r11,32
    rlwnm r5,r10,r5,27,31
    beq L134
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    cmpwi r8,255
    add r5,r11,r9
    beq L214
    cmpwi r5,33
    stw r5,1700(r3)
    bgt L214
    mr r5,r8
    b L298
L134:
    lwzu r10,4(r8)
    stw r8,1692(r3)
    rlwimi r5,r10,4,28,31
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    stw r10,1696(r3)
    cmpwi r8,255
    stw r9,1700(r3)
    beq L160
    mr r5,r8
    b L298
L160:
    addi r6,r12,68
    li r11,20
    addi r6,r6,20
    slwi r8,r5,27
    li r11,5
    rlwimi r8,r10,31,1,31
L178:
    subfic r10,r11,31
    lwzu r0,4(r6)
    srw r5,r8,r10
    cmpw r5,r0
    addi r11,r11,1
    bgt L178
    stw r11,1700(r3)
L194:
    slwi r0,r11,2
    lwz r7,64(r12)
    add r6,r12,r0
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
    b L298
L1b0:
    lwzu r10,4(r8)
    srwi r5,r10,27
    stw r8,1692(r3)
    lbzx r11,r12,r5
    lbzx r9,r9,r5
    cmpwi r11,255
    stw r10,1696(r3)
    addi r9,r9,1
    beq L1e0
    stw r9,1700(r3)
    mr r5,r11
    b L298
L1e0:
    li r11,5
    li r6,20
L1e8:
    subfic r8,r11,31
    addi r11,r11,1
    addi r6,r6,4
    srw r5,r10,r8
    add r7,r12,r6
    lwz r0,68(r7)
    cmpw r5,r0
    bgt L1e8
    addi r0,r11,1
    stw r0,1700(r3)
    b L194
L214:
    subfic r0,r11,33
    li r5,-1
    slw r7,r5,r0
    andc r5,r10,r7
    addi r7,r12,68
    lwz r8,1692(r3)
    subfic r6,r11,33
    addi r11,r6,1
    slwi r6,r6,2
    lwzu r10,4(r8)
    add r7,r7,r6
    stw r8,1692(r3)
    slwi r5,r5,1
    stw r10,1696(r3)
    rlwimi r5,r10,1,31,31
    lwzu r6,4(r7)
    li r8,2
    b L270
L25c:
    slwi r5,r5,1
    addi r11,r11,1
    lwzu r6,4(r7)
    add r5,r5,r9
    addi r8,r8,1
L270:
    cmpw r5,r6
    rlwnm r9,r10,r8,31,31
    bgt L25c
    stw r8,1700(r3)
    slwi r0,r11,2
    add r6,r12,r0
    lwz r7,64(r12)
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
L298:
    li r0,32
    dcbz r4,r0
    li r7,0
    li r0,64
    dcbz r4,r0
    cmpwi r5,0
    beq L334
    lwz r7,1700(r3)
    subfic r8,r7,33
    lwz r6,1696(r3)
    subfc. r9,r8,r5
    addi r10,r7,-1
    bgt L2e4
    add r0,r7,r5
    slw r7,r6,r10
    stw r0,1700(r3)
    subfic r0,r5,32
    srw r7,r7,r0
    b L310
L2e4:
    lwz r7,1692(r3)
    slw r0,r6,r10
    lwzu r6,4(r7)
    addi r9,r9,1
    stw r6,1696(r3)
    srw r6,r6,r8
    stw r7,1692(r3)
    add r0,r6,r0
    stw r9,1700(r3)
    subfic r9,r5,32
    srw r7,r0,r9
L310:
    extsh r0,r7
    cntlzw r6,r0
    subfic r0,r5,32
    cmpw r6,r0
    ble L334
    li r0,-1
    slw r0,r0,r5
    add r7,r0,r7
    addi r7,r7,1
L334:
    li r0,96
    dcbz r4,r0
    lha r0,1668(r3)
    add r0,r0,r7
    sth r0,1668(r3)
    sth r0,0(r4)
    lwz r8,yACTab
    lwz r6,1700(r3)
    addi r7,r8,32
    lwz r0,1696(r3)
    li r5,1
    lis r9,jpegNaturalOrder@ha
    addi r10,r9,jpegNaturalOrder@l
    b L658
L36c:
    addi r31,r6,4
    cmpwi r6,28
    rlwnm r12,r0,r31,27,31
    bgt L430
    lbzx r30,r8,r12
    lbzx r31,r7,r12
    cmpwi r30,255
    beq L394
    add r6,r6,r31
    b L5b8
L394:
    addi r6,r6,5
    addi r9,r8,68
    li r11,20
    li r31,5
    addi r9,r9,20
L3a8:
    cmpwi r6,33
    slwi r12,r12,1
    beq L3c8
    rlwnm r30,r0,r6,31,31
    lwzu r11,4(r9)
    or r12,r12,r30
    addi r6,r6,1
    b L408
L3c8:
    lwz r30,1692(r3)
    li r6,1
    lwzu r0,4(r30)
    lwzu r11,4(r9)
    stw r30,1692(r3)
    rlwimi r12,r0,1,31,31
    b L3f4
L3e4:
    slwi r12,r12,1
    rlwnm r30,r0,r6,31,31
    lwzu r11,4(r9)
    or r12,r12,r30
L3f4:
    cmpw r12,r11
    addi r6,r6,1
    addi r31,r31,1
    bgt L3e4
    b L414
L408:
    cmpw r12,r11
    addi r31,r31,1
    bgt L3a8
L414:
    slwi r9,r31,2
    lwz r11,64(r8)
    add r9,r8,r9
    lwz r9,140(r9)
    add r9,r9,r11
    lbzx r30,r12,r9
    b L5b8
L430:
    cmpwi r6,33
    lwz r12,1692(r3)
    beq L46c
    cmpwi r6,32
    rlwnm r31,r0,r31,27,31
    beq L4d0
    lbzx r30,r8,r31
    lbzx r29,r7,r31
    cmpwi r30,255
    add r31,r6,r29
    beq L53c
    cmpwi r31,33
    bgt L53c
    mr r6,r31
    b L5b8
L46c:
    lwzu r0,4(r12)
    srwi r31,r0,27
    stw r12,1692(r3)
    lbzx r30,r8,r31
    lbzx r12,r7,r31
    cmpwi r30,255
    addi r6,r12,1
    beq L490
    b L5b8
L490:
    li r30,5
    li r6,20
L498:
    subfic r12,r30,31
    addi r30,r30,1
    addi r6,r6,4
    srw r31,r0,r12
    add r12,r8,r6
    lwz r9,68(r12)
    cmpw r31,r9
    bgt L498
    lwz r11,64(r8)
    addi r6,r30,1
    lwz r9,140(r12)
    add r9,r9,r11
    lbzx r30,r31,r9
    b L5b8
L4d0:
    lwzu r0,4(r12)
    stw r12,1692(r3)
    rlwimi r31,r0,4,28,31
    lbzx r30,r8,r31
    lbzx r6,r7,r31
    cmpwi r30,255
    beq L4f0
    b L5b8
L4f0:
    addi r9,r8,68
    li r6,20
    addi r9,r9,20
    slwi r12,r31,27
    li r6,5
    rlwimi r12,r0,31,1,31
L508:
    subfic r30,r6,31
    lwzu r11,4(r9)
    srw r31,r12,r30
    cmpw r31,r11
    addi r6,r6,1
    bgt L508
    slwi r9,r6,2
    lwz r11,64(r8)
    add r9,r8,r9
    lwz r9,140(r9)
    add r9,r9,r11
    lbzx r30,r31,r9
    b L5b8
L53c:
    subfic r9,r6,33
    li r11,-1
    slw r9,r11,r9
    andc r31,r0,r9
    addi r9,r8,68
    lwz r12,1692(r3)
    subfic r11,r6,33
    addi r30,r11,1
    slwi r11,r11,2
    lwzu r0,4(r12)
    add r9,r9,r11
    stw r12,1692(r3)
    slwi r31,r31,1
    rlwimi r31,r0,1,31,31
    lwzu r11,4(r9)
    li r6,2
    b L594
L580:
    slwi r31,r31,1
    addi r30,r30,1
    lwzu r11,4(r9)
    add r31,r31,r29
    addi r6,r6,1
L594:
    cmpw r31,r11
    rlwnm r29,r0,r6,31,31
    bgt L580
    slwi r9,r30,2
    lwz r11,64(r8)
    add r9,r8,r9
    lwz r9,140(r9)
    add r9,r9,r11
    lbzx r30,r31,r9
L5b8:
    andi. r29,r30,15
    srawi r30,r30,4
    beq L648
    add r5,r5,r30
    subfic r31,r6,33
    subfc. r12,r31,r29
    addi r9,r6,-1
    bgt L5ec
    add r6,r6,r29
    slw r11,r0,r9
    subfic r9,r29,32
    srw r30,r11,r9
    b L610
L5ec:
    lwz r11,1692(r3)
    slw r9,r0,r9
    lwzu r0,4(r11)
    addi r6,r12,1
    stw r11,1692(r3)
    srw r11,r0,r31
    add r9,r11,r9
    subfic r12,r29,32
    srw r30,r9,r12
L610:
    cntlzw r11,r30
    subfic r9,r29,32
    cmpw r11,r9
    ble L630
    li r9,-1
    slw r9,r9,r29
    add r30,r9,r30
    addi r30,r30,1
L630:
    add r9,r10,r5
    lbz r9,0(r9)
    extsh r11,r30
    slwi r9,r9,1
    sthx r11,r4,r9
    b L654
L648:
    cmpwi r30,15
    bne L660
    addi r5,r5,15
L654:
    addi r5,r5,1
L658:
    cmpwi r5,64
    blt L36c
L660:
    stw r6,1700(r3)
    stw r0,1696(r3)
    lwz r31,28(r1)
    lwz r30,24(r1)
    lwz r29,20(r1)
    addi r1,r1,32
    blr
}

// Name from the official library, identified by use; not in the PS2 symbols.
asm void __THPHuffDecodeDCTCompU(THPFileInfo* info, THPCoeff* block) {
    nofralloc
    stwu r1,-24(r1)
    stw r31,20(r1)
    stw r30,16(r1)
    dcbz 0,r4
    lwz r12,uDCTab
    lwz r11,1700(r3)
    addi r9,r12,32
    lwz r10,1696(r3)
    addi r5,r11,4
    cmpwi r11,28
    rlwnm r8,r10,r5,27,31
    bgt Lf0
    lbzx r5,r12,r8
    lbzx r9,r9,r8
    cmpwi r5,255
    beq L4c
    add r11,r11,r9
    stw r11,1700(r3)
    b L294
L4c:
    addi r6,r12,68
    addi r11,r11,5
    li r0,20
    li r5,5
    addi r6,r6,20
L60:
    cmpwi r11,33
    slwi r8,r8,1
    beq L80
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
    addi r11,r11,1
    b Lc4
L80:
    lwz r9,1692(r3)
    li r11,1
    lwzu r10,4(r9)
    lwzu r0,4(r6)
    stw r9,1692(r3)
    rlwimi r8,r10,1,31,31
    stw r10,1696(r3)
    b Lb0
La0:
    slwi r8,r8,1
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
Lb0:
    cmpw r8,r0
    addi r11,r11,1
    addi r5,r5,1
    bgt La0
    b Ld0
Lc4:
    cmpw r8,r0
    addi r5,r5,1
    bgt L60
Ld0:
    stw r11,1700(r3)
    slwi r0,r5,2
    add r5,r12,r0
    lwz r6,64(r12)
    lwz r0,140(r5)
    add r0,r0,r6
    lbzx r5,r8,r0
    b L294
Lf0:
    cmpwi r11,33
    lwz r8,1692(r3)
    beq L1ac
    cmpwi r11,32
    rlwnm r5,r10,r5,27,31
    beq L130
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    cmpwi r8,255
    add r5,r11,r9
    beq L210
    cmpwi r5,33
    stw r5,1700(r3)
    bgt L210
    mr r5,r8
    b L294
L130:
    lwzu r10,4(r8)
    stw r8,1692(r3)
    rlwimi r5,r10,4,28,31
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    stw r10,1696(r3)
    cmpwi r8,255
    stw r9,1700(r3)
    beq L15c
    mr r5,r8
    b L294
L15c:
    addi r6,r12,68
    li r11,20
    addi r6,r6,20
    slwi r8,r5,27
    li r11,5
    rlwimi r8,r10,31,1,31
L174:
    subfic r10,r11,31
    lwzu r0,4(r6)
    srw r5,r8,r10
    cmpw r5,r0
    addi r11,r11,1
    bgt L174
    stw r11,1700(r3)
L190:
    slwi r0,r11,2
    lwz r7,64(r12)
    add r6,r12,r0
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
    b L294
L1ac:
    lwzu r10,4(r8)
    srwi r5,r10,27
    stw r8,1692(r3)
    lbzx r11,r12,r5
    lbzx r9,r9,r5
    cmpwi r11,255
    stw r10,1696(r3)
    addi r9,r9,1
    beq L1dc
    stw r9,1700(r3)
    mr r5,r11
    b L294
L1dc:
    li r11,5
    li r6,20
L1e4:
    subfic r8,r11,31
    addi r11,r11,1
    addi r6,r6,4
    srw r5,r10,r8
    add r7,r12,r6
    lwz r0,68(r7)
    cmpw r5,r0
    bgt L1e4
    addi r0,r11,1
    stw r0,1700(r3)
    b L190
L210:
    subfic r0,r11,33
    li r5,-1
    slw r7,r5,r0
    andc r5,r10,r7
    addi r7,r12,68
    lwz r8,1692(r3)
    subfic r6,r11,33
    addi r11,r6,1
    slwi r6,r6,2
    lwzu r10,4(r8)
    add r7,r7,r6
    stw r8,1692(r3)
    slwi r5,r5,1
    stw r10,1696(r3)
    rlwimi r5,r10,1,31,31
    lwzu r6,4(r7)
    li r8,2
    b L26c
L258:
    slwi r5,r5,1
    addi r11,r11,1
    lwzu r6,4(r7)
    add r5,r5,r9
    addi r8,r8,1
L26c:
    cmpw r5,r6
    rlwnm r9,r10,r8,31,31
    bgt L258
    stw r8,1700(r3)
    slwi r0,r11,2
    add r6,r12,r0
    lwz r7,64(r12)
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
L294:
    li r0,32
    dcbz r4,r0
    li r7,0
    li r0,64
    dcbz r4,r0
    cmpwi r5,0
    beq L330
    lwz r9,1700(r3)
    subfic r10,r9,33
    lwz r7,1696(r3)
    subfc. r11,r10,r5
    addi r12,r9,-1
    bgt L2e0
    add r0,r9,r5
    slw r9,r7,r12
    stw r0,1700(r3)
    subfic r0,r5,32
    srw r7,r9,r0
    b L30c
L2e0:
    lwz r9,1692(r3)
    slw r0,r7,r12
    lwzu r7,4(r9)
    addi r11,r11,1
    stw r7,1696(r3)
    srw r7,r7,r10
    stw r9,1692(r3)
    add r0,r7,r0
    stw r11,1700(r3)
    subfic r11,r5,32
    srw r7,r0,r11
L30c:
    extsh r0,r7
    cntlzw r6,r0
    subfic r0,r5,32
    cmpw r6,r0
    ble L330
    li r0,-1
    slw r0,r0,r5
    add r7,r0,r7
    addi r7,r7,1
L330:
    li r0,96
    dcbz r4,r0
    lha r0,1674(r3)
    lis r5,jpegNaturalOrder@ha
    addi r8,r5,jpegNaturalOrder@l
    add r0,r0,r7
    sth r0,1674(r3)
    li r6,1
    sth r0,0(r4)
    b L690
L358:
    lwz r30,uACTab
    lwz r31,1700(r3)
    addi r11,r30,32
    lwz r12,1696(r3)
    addi r5,r31,4
    cmpwi r31,28
    rlwnm r10,r12,r5,27,31
    bgt L438
    lbzx r5,r30,r10
    lbzx r11,r11,r10
    cmpwi r5,255
    beq L394
    add r31,r31,r11
    stw r31,1700(r3)
    b L5dc
L394:
    addi r7,r30,68
    addi r31,r31,5
    li r0,20
    li r5,5
    addi r7,r7,20
L3a8:
    cmpwi r31,33
    slwi r10,r10,1
    beq L3c8
    rlwnm r11,r12,r31,31,31
    lwzu r0,4(r7)
    or r10,r10,r11
    addi r31,r31,1
    b L40c
L3c8:
    lwz r11,1692(r3)
    li r31,1
    lwzu r12,4(r11)
    lwzu r0,4(r7)
    stw r11,1692(r3)
    rlwimi r10,r12,1,31,31
    stw r12,1696(r3)
    b L3f8
L3e8:
    slwi r10,r10,1
    rlwnm r11,r12,r31,31,31
    lwzu r0,4(r7)
    or r10,r10,r11
L3f8:
    cmpw r10,r0
    addi r31,r31,1
    addi r5,r5,1
    bgt L3e8
    b L418
L40c:
    cmpw r10,r0
    addi r5,r5,1
    bgt L3a8
L418:
    stw r31,1700(r3)
    slwi r0,r5,2
    add r5,r30,r0
    lwz r7,64(r30)
    lwz r0,140(r5)
    add r0,r0,r7
    lbzx r5,r10,r0
    b L5dc
L438:
    cmpwi r31,33
    lwz r10,1692(r3)
    beq L4f4
    cmpwi r31,32
    rlwnm r5,r12,r5,27,31
    beq L478
    lbzx r10,r30,r5
    lbzx r11,r11,r5
    cmpwi r10,255
    add r5,r31,r11
    beq L558
    cmpwi r5,33
    stw r5,1700(r3)
    bgt L558
    mr r5,r10
    b L5dc
L478:
    lwzu r12,4(r10)
    stw r10,1692(r3)
    rlwimi r5,r12,4,28,31
    lbzx r10,r30,r5
    lbzx r11,r11,r5
    stw r12,1696(r3)
    cmpwi r10,255
    stw r11,1700(r3)
    beq L4a4
    mr r5,r10
    b L5dc
L4a4:
    addi r7,r30,68
    li r31,20
    addi r7,r7,20
    slwi r10,r5,27
    li r31,5
    rlwimi r10,r12,31,1,31
L4bc:
    subfic r12,r31,31
    lwzu r0,4(r7)
    srw r5,r10,r12
    cmpw r5,r0
    addi r31,r31,1
    bgt L4bc
    stw r31,1700(r3)
L4d8:
    slwi r0,r31,2
    lwz r9,64(r30)
    add r7,r30,r0
    lwz r0,140(r7)
    add r0,r0,r9
    lbzx r5,r5,r0
    b L5dc
L4f4:
    lwzu r12,4(r10)
    srwi r5,r12,27
    stw r10,1692(r3)
    lbzx r31,r30,r5
    lbzx r11,r11,r5
    cmpwi r31,255
    stw r12,1696(r3)
    addi r11,r11,1
    beq L524
    stw r11,1700(r3)
    mr r5,r31
    b L5dc
L524:
    li r31,5
    li r7,20
L52c:
    subfic r10,r31,31
    addi r31,r31,1
    addi r7,r7,4
    srw r5,r12,r10
    add r9,r30,r7
    lwz r0,68(r9)
    cmpw r5,r0
    bgt L52c
    addi r0,r31,1
    stw r0,1700(r3)
    b L4d8
L558:
    subfic r0,r31,33
    li r5,-1
    slw r9,r5,r0
    andc r5,r12,r9
    addi r9,r30,68
    lwz r10,1692(r3)
    subfic r7,r31,33
    addi r31,r7,1
    slwi r7,r7,2
    lwzu r12,4(r10)
    add r9,r9,r7
    stw r10,1692(r3)
    slwi r5,r5,1
    stw r12,1696(r3)
    rlwimi r5,r12,1,31,31
    lwzu r7,4(r9)
    li r10,2
    b L5b4
L5a0:
    slwi r5,r5,1
    addi r31,r31,1
    lwzu r7,4(r9)
    add r5,r5,r11
    addi r10,r10,1
L5b4:
    cmpw r5,r7
    rlwnm r11,r12,r10,31,31
    bgt L5a0
    stw r10,1700(r3)
    slwi r0,r31,2
    add r7,r30,r0
    lwz r9,64(r30)
    lwz r0,140(r7)
    add r0,r0,r9
    lbzx r5,r5,r0
L5dc:
    clrlwi. r30,r5,28
    srawi r7,r5,4
    beq L680
    add r6,r6,r7
    lwz r9,1700(r3)
    subfic r10,r9,33
    lwz r7,1696(r3)
    subf. r11,r10,r30
    addi r12,r9,-1
    bgt L61c
    add r0,r9,r30
    slw r9,r7,r12
    stw r0,1700(r3)
    subfic r0,r30,32
    srw r7,r9,r0
    b L648
L61c:
    lwz r9,1692(r3)
    slw r0,r7,r12
    lwzu r7,4(r9)
    addi r11,r11,1
    stw r7,1696(r3)
    srw r7,r7,r10
    stw r9,1692(r3)
    add r0,r7,r0
    stw r11,1700(r3)
    subfic r11,r30,32
    srw r7,r0,r11
L648:
    cntlzw r5,r7
    subfic r0,r30,32
    cmpw r5,r0
    ble L668
    li r0,-1
    slw r0,r0,r30
    add r7,r0,r7
    addi r7,r7,1
L668:
    add r5,r8,r6
    lbz r0,0(r5)
    extsh r5,r7
    slwi r0,r0,1
    sthx r5,r4,r0
    b L68c
L680:
    cmpwi r7,15
    bne L698
    addi r6,r6,15
L68c:
    addi r6,r6,1
L690:
    cmpwi r6,64
    blt L358
L698:
    lwz r31,20(r1)
    lwz r30,16(r1)
    addi r1,r1,24
    blr
}

// Name from the official library, identified by use; not in the PS2 symbols.
asm void __THPHuffDecodeDCTCompV(THPFileInfo* info, THPCoeff* block) {
    nofralloc
    stwu r1,-24(r1)
    stw r31,20(r1)
    stw r30,16(r1)
    dcbz 0,r4
    lwz r12,vDCTab
    lwz r11,1700(r3)
    addi r9,r12,32
    lwz r10,1696(r3)
    addi r5,r11,4
    cmpwi r11,28
    rlwnm r8,r10,r5,27,31
    bgt Lf0
    lbzx r5,r12,r8
    lbzx r9,r9,r8
    cmpwi r5,255
    beq L4c
    add r11,r11,r9
    stw r11,1700(r3)
    b L294
L4c:
    addi r6,r12,68
    addi r11,r11,5
    li r0,20
    li r5,5
    addi r6,r6,20
L60:
    cmpwi r11,33
    slwi r8,r8,1
    beq L80
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
    addi r11,r11,1
    b Lc4
L80:
    lwz r9,1692(r3)
    li r11,1
    lwzu r10,4(r9)
    lwzu r0,4(r6)
    stw r9,1692(r3)
    rlwimi r8,r10,1,31,31
    stw r10,1696(r3)
    b Lb0
La0:
    slwi r8,r8,1
    rlwnm r9,r10,r11,31,31
    lwzu r0,4(r6)
    or r8,r8,r9
Lb0:
    cmpw r8,r0
    addi r11,r11,1
    addi r5,r5,1
    bgt La0
    b Ld0
Lc4:
    cmpw r8,r0
    addi r5,r5,1
    bgt L60
Ld0:
    stw r11,1700(r3)
    slwi r0,r5,2
    add r5,r12,r0
    lwz r6,64(r12)
    lwz r0,140(r5)
    add r0,r0,r6
    lbzx r5,r8,r0
    b L294
Lf0:
    cmpwi r11,33
    lwz r8,1692(r3)
    beq L1ac
    cmpwi r11,32
    rlwnm r5,r10,r5,27,31
    beq L130
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    cmpwi r8,255
    add r5,r11,r9
    beq L210
    cmpwi r5,33
    stw r5,1700(r3)
    bgt L210
    mr r5,r8
    b L294
L130:
    lwzu r10,4(r8)
    stw r8,1692(r3)
    rlwimi r5,r10,4,28,31
    lbzx r8,r12,r5
    lbzx r9,r9,r5
    stw r10,1696(r3)
    cmpwi r8,255
    stw r9,1700(r3)
    beq L15c
    mr r5,r8
    b L294
L15c:
    addi r6,r12,68
    li r11,20
    addi r6,r6,20
    slwi r8,r5,27
    li r11,5
    rlwimi r8,r10,31,1,31
L174:
    subfic r10,r11,31
    lwzu r0,4(r6)
    srw r5,r8,r10
    cmpw r5,r0
    addi r11,r11,1
    bgt L174
    stw r11,1700(r3)
L190:
    slwi r0,r11,2
    lwz r7,64(r12)
    add r6,r12,r0
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
    b L294
L1ac:
    lwzu r10,4(r8)
    srwi r5,r10,27
    stw r8,1692(r3)
    lbzx r11,r12,r5
    lbzx r9,r9,r5
    cmpwi r11,255
    stw r10,1696(r3)
    addi r9,r9,1
    beq L1dc
    stw r9,1700(r3)
    mr r5,r11
    b L294
L1dc:
    li r11,5
    li r6,20
L1e4:
    subfic r8,r11,31
    addi r11,r11,1
    addi r6,r6,4
    srw r5,r10,r8
    add r7,r12,r6
    lwz r0,68(r7)
    cmpw r5,r0
    bgt L1e4
    addi r0,r11,1
    stw r0,1700(r3)
    b L190
L210:
    subfic r0,r11,33
    li r5,-1
    slw r7,r5,r0
    andc r5,r10,r7
    addi r7,r12,68
    lwz r8,1692(r3)
    subfic r6,r11,33
    addi r11,r6,1
    slwi r6,r6,2
    lwzu r10,4(r8)
    add r7,r7,r6
    stw r8,1692(r3)
    slwi r5,r5,1
    stw r10,1696(r3)
    rlwimi r5,r10,1,31,31
    lwzu r6,4(r7)
    li r8,2
    b L26c
L258:
    slwi r5,r5,1
    addi r11,r11,1
    lwzu r6,4(r7)
    add r5,r5,r9
    addi r8,r8,1
L26c:
    cmpw r5,r6
    rlwnm r9,r10,r8,31,31
    bgt L258
    stw r8,1700(r3)
    slwi r0,r11,2
    add r6,r12,r0
    lwz r7,64(r12)
    lwz r0,140(r6)
    add r0,r0,r7
    lbzx r5,r5,r0
L294:
    li r0,32
    dcbz r4,r0
    li r7,0
    li r0,64
    dcbz r4,r0
    cmpwi r5,0
    beq L330
    lwz r9,1700(r3)
    subfic r10,r9,33
    lwz r7,1696(r3)
    subf. r11,r10,r5
    addi r12,r9,-1
    bgt L2e0
    add r0,r9,r5
    slw r9,r7,r12
    stw r0,1700(r3)
    subfic r0,r5,32
    srw r7,r9,r0
    b L30c
L2e0:
    lwz r9,1692(r3)
    slw r0,r7,r12
    lwzu r7,4(r9)
    addi r11,r11,1
    stw r7,1696(r3)
    srw r7,r7,r10
    stw r9,1692(r3)
    add r0,r7,r0
    stw r11,1700(r3)
    subfic r11,r5,32
    srw r7,r0,r11
L30c:
    extsh r0,r7
    cntlzw r6,r0
    subfic r0,r5,32
    cmpw r6,r0
    ble L330
    li r0,-1
    slw r0,r0,r5
    add r7,r0,r7
    addi r7,r7,1
L330:
    li r0,96
    dcbz r4,r0
    lha r0,1680(r3)
    lis r5,jpegNaturalOrder@ha
    addi r8,r5,jpegNaturalOrder@l
    add r0,r0,r7
    sth r0,1680(r3)
    li r6,1
    sth r0,0(r4)
    b L690
L358:
    lwz r30,vACTab
    lwz r31,1700(r3)
    addi r11,r30,32
    lwz r12,1696(r3)
    addi r5,r31,4
    cmpwi r31,28
    rlwnm r10,r12,r5,27,31
    bgt L438
    lbzx r5,r30,r10
    lbzx r11,r11,r10
    cmpwi r5,255
    beq L394
    add r31,r31,r11
    stw r31,1700(r3)
    b L5dc
L394:
    addi r7,r30,68
    addi r31,r31,5
    li r0,20
    li r5,5
    addi r7,r7,20
L3a8:
    cmpwi r31,33
    slwi r10,r10,1
    beq L3c8
    rlwnm r11,r12,r31,31,31
    lwzu r0,4(r7)
    or r10,r10,r11
    addi r31,r31,1
    b L40c
L3c8:
    lwz r11,1692(r3)
    li r31,1
    lwzu r12,4(r11)
    lwzu r0,4(r7)
    stw r11,1692(r3)
    rlwimi r10,r12,1,31,31
    stw r12,1696(r3)
    b L3f8
L3e8:
    slwi r10,r10,1
    rlwnm r11,r12,r31,31,31
    lwzu r0,4(r7)
    or r10,r10,r11
L3f8:
    cmpw r10,r0
    addi r31,r31,1
    addi r5,r5,1
    bgt L3e8
    b L418
L40c:
    cmpw r10,r0
    addi r5,r5,1
    bgt L3a8
L418:
    stw r31,1700(r3)
    slwi r0,r5,2
    add r5,r30,r0
    lwz r7,64(r30)
    lwz r0,140(r5)
    add r0,r0,r7
    lbzx r5,r10,r0
    b L5dc
L438:
    cmpwi r31,33
    lwz r10,1692(r3)
    beq L4f4
    cmpwi r31,32
    rlwnm r5,r12,r5,27,31
    beq L478
    lbzx r10,r30,r5
    lbzx r11,r11,r5
    cmpwi r10,255
    add r5,r31,r11
    beq L558
    cmpwi r5,33
    stw r5,1700(r3)
    bgt L558
    mr r5,r10
    b L5dc
L478:
    lwzu r12,4(r10)
    stw r10,1692(r3)
    rlwimi r5,r12,4,28,31
    lbzx r10,r30,r5
    lbzx r11,r11,r5
    stw r12,1696(r3)
    cmpwi r10,255
    stw r11,1700(r3)
    beq L4a4
    mr r5,r10
    b L5dc
L4a4:
    addi r7,r30,68
    li r31,20
    addi r7,r7,20
    slwi r10,r5,27
    li r31,5
    rlwimi r10,r12,31,1,31
L4bc:
    subfic r12,r31,31
    lwzu r0,4(r7)
    srw r5,r10,r12
    cmpw r5,r0
    addi r31,r31,1
    bgt L4bc
    stw r31,1700(r3)
L4d8:
    slwi r0,r31,2
    lwz r9,64(r30)
    add r7,r30,r0
    lwz r0,140(r7)
    add r0,r0,r9
    lbzx r5,r5,r0
    b L5dc
L4f4:
    lwzu r12,4(r10)
    srwi r5,r12,27
    stw r10,1692(r3)
    lbzx r31,r30,r5
    lbzx r11,r11,r5
    cmpwi r31,255
    stw r12,1696(r3)
    addi r11,r11,1
    beq L524
    stw r11,1700(r3)
    mr r5,r31
    b L5dc
L524:
    li r31,5
    li r7,20
L52c:
    subfic r10,r31,31
    addi r31,r31,1
    addi r7,r7,4
    srw r5,r12,r10
    add r9,r30,r7
    lwz r0,68(r9)
    cmpw r5,r0
    bgt L52c
    addi r0,r31,1
    stw r0,1700(r3)
    b L4d8
L558:
    subfic r0,r31,33
    li r5,-1
    slw r9,r5,r0
    andc r5,r12,r9
    addi r9,r30,68
    lwz r10,1692(r3)
    subfic r7,r31,33
    addi r31,r7,1
    slwi r7,r7,2
    lwzu r12,4(r10)
    add r9,r9,r7
    stw r10,1692(r3)
    slwi r5,r5,1
    stw r12,1696(r3)
    rlwimi r5,r12,1,31,31
    lwzu r7,4(r9)
    li r10,2
    b L5b4
L5a0:
    slwi r5,r5,1
    addi r31,r31,1
    lwzu r7,4(r9)
    add r5,r5,r11
    addi r10,r10,1
L5b4:
    cmpw r5,r7
    rlwnm r11,r12,r10,31,31
    bgt L5a0
    stw r10,1700(r3)
    slwi r0,r31,2
    add r7,r30,r0
    lwz r9,64(r30)
    lwz r0,140(r7)
    add r0,r0,r9
    lbzx r5,r5,r0
L5dc:
    clrlwi. r30,r5,28
    srawi r7,r5,4
    beq L680
    add r6,r6,r7
    lwz r9,1700(r3)
    subfic r10,r9,33
    lwz r7,1696(r3)
    subf. r11,r10,r30
    addi r12,r9,-1
    bgt L61c
    add r0,r9,r30
    slw r9,r7,r12
    stw r0,1700(r3)
    subfic r0,r30,32
    srw r7,r9,r0
    b L648
L61c:
    lwz r9,1692(r3)
    slw r0,r7,r12
    lwzu r7,4(r9)
    addi r11,r11,1
    stw r7,1696(r3)
    srw r7,r7,r10
    stw r9,1692(r3)
    add r0,r7,r0
    stw r11,1700(r3)
    subfic r11,r30,32
    srw r7,r0,r11
L648:
    cntlzw r5,r7
    subfic r0,r30,32
    cmpw r5,r0
    ble L668
    li r0,-1
    slw r0,r0,r30
    add r7,r0,r7
    addi r7,r7,1
L668:
    add r5,r8,r6
    lbz r0,0(r5)
    extsh r5,r7
    slwi r0,r0,1
    sthx r5,r4,r0
    b L68c
L680:
    cmpwi r7,15
    bne L698
    addi r6,r6,15
L68c:
    addi r6,r6,1
L690:
    cmpwi r6,64
    blt L358
L698:
    lwz r31,20(r1)
    lwz r30,16(r1)
    addi r1,r1,24
    blr
}

// Name from the official library, identified by use; not in the PS2 symbols.
BOOL THPInit() {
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
