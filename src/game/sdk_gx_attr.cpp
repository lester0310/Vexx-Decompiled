// Vexx (GJXP51) - Dolphin SDK: graphics vertex attributes
// Range: 0x80028C90 - 0x8002A5B4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

enum GxAttribute { GX_ATTRIBUTE_END = 0xFF };
struct GxDescriptor {
    GxAttribute attribute;                    // 0
    int type;                           // 4
};
struct GxFormat {
    GxAttribute attribute;                    // 0
    int count;                          // 4
    int type;                           // 8
    u8 fraction;                        // 12
};

extern "C" {
u8 lbl_8031FF20[4] = {0, 4, 1, 2}; // bytes of a color: none, direct, 8 or 16-bit index
u8 lbl_8031FF24[4] = {0, 8, 1, 2}; // bytes of a texture coordinate
u8 lbl_8031FF28[4] = {0, 12, 1, 2}; // bytes of a position or normal
void __GXSetMatrixIndex(int attribute);

// 0x80028C90: what a vertex holds
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXXfVtxSpecs() {
    u32 colors;
    u32 normals;
    u32 coordinates;
    u32 value;
    colors = (((gx->descriptorLow >> 13) & 3) ? 1 : 0);
    colors += (((gx->descriptorLow >> 15) & 3) ? 1 : 0);
    normals = gx->hasBinormals ? 2 : (gx->hasNormals ? 1 : 0);
    coordinates = ((gx->descriptorHigh & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 2) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 4) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 6) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 8) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 10) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 12) & 3) ? 1 : 0);
    coordinates += (((gx->descriptorHigh >> 14) & 3) ? 1 : 0);
    value = colors | (normals << 2) | (coordinates << 4);
    SEND_TRANSFORM_REGISTER(0x1008, value);
    gx->bpSent = 1;
}

// 0x80028DE8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetVtxDesc(int attribute, int type) {
    switch (attribute) {
    case 0:
        SET_FIELD(gx->descriptorLow, 1, 0, type);
        break;
    case 1:
        SET_FIELD(gx->descriptorLow, 1, 1, type);
        break;
    case 2:
        SET_FIELD(gx->descriptorLow, 1, 2, type);
        break;
    case 3:
        SET_FIELD(gx->descriptorLow, 1, 3, type);
        break;
    case 4:
        SET_FIELD(gx->descriptorLow, 1, 4, type);
        break;
    case 5:
        SET_FIELD(gx->descriptorLow, 1, 5, type);
        break;
    case 6:
        SET_FIELD(gx->descriptorLow, 1, 6, type);
        break;
    case 7:
        SET_FIELD(gx->descriptorLow, 1, 7, type);
        break;
    case 8:
        SET_FIELD(gx->descriptorLow, 1, 8, type);
        break;
    case 9:
        SET_FIELD(gx->descriptorLow, 2, 9, type);
        break;
    case 10:
        if (type) {
            gx->hasNormals = 1;
            gx->hasBinormals = 0;
            gx->normalType = type;
        } else {
            gx->hasNormals = 0;
        }
        break;
    case 25:
        if (type) {
            gx->hasBinormals = 1;
            gx->hasNormals = 0;
            gx->normalType = type;
        } else {
            gx->hasBinormals = 0;
        }
        break;
    case 11:
        SET_FIELD(gx->descriptorLow, 2, 13, type);
        break;
    case 12:
        SET_FIELD(gx->descriptorLow, 2, 15, type);
        break;
    case 13:
        SET_FIELD(gx->descriptorHigh, 2, 0, type);
        break;
    case 14:
        SET_FIELD(gx->descriptorHigh, 2, 2, type);
        break;
    case 15:
        SET_FIELD(gx->descriptorHigh, 2, 4, type);
        break;
    case 16:
        SET_FIELD(gx->descriptorHigh, 2, 6, type);
        break;
    case 17:
        SET_FIELD(gx->descriptorHigh, 2, 8, type);
        break;
    case 18:
        SET_FIELD(gx->descriptorHigh, 2, 10, type);
        break;
    case 19:
        SET_FIELD(gx->descriptorHigh, 2, 12, type);
        break;
    case 20:
        SET_FIELD(gx->descriptorHigh, 2, 14, type);
        break;
    }
    if (gx->hasNormals || gx->hasBinormals) {
        SET_FIELD(gx->descriptorLow, 2, 11, gx->normalType);
    } else {
        SET_FIELD(gx->descriptorLow, 2, 11, 0);
    }
    gx->dirty |= 8;
}

static inline void setDescriptor(GxAttribute attribute, int type) {
    switch (attribute) {
    case 0:
        SET_FIELD(gx->descriptorLow, 1, 0, type);
        break;
    case 1:
        SET_FIELD(gx->descriptorLow, 1, 1, type);
        break;
    case 2:
        SET_FIELD(gx->descriptorLow, 1, 2, type);
        break;
    case 3:
        SET_FIELD(gx->descriptorLow, 1, 3, type);
        break;
    case 4:
        SET_FIELD(gx->descriptorLow, 1, 4, type);
        break;
    case 5:
        SET_FIELD(gx->descriptorLow, 1, 5, type);
        break;
    case 6:
        SET_FIELD(gx->descriptorLow, 1, 6, type);
        break;
    case 7:
        SET_FIELD(gx->descriptorLow, 1, 7, type);
        break;
    case 8:
        SET_FIELD(gx->descriptorLow, 1, 8, type);
        break;
    case 9:
        SET_FIELD(gx->descriptorLow, 2, 9, type);
        break;
    case 10:
        if (type) {
            gx->hasNormals = 1;
            gx->hasBinormals = 0;
            gx->normalType = type;
        } else {
            gx->hasNormals = 0;
        }
        break;
    case 25:
        if (type) {
            gx->hasBinormals = 1;
            gx->hasNormals = 0;
            gx->normalType = type;
        } else {
            gx->hasBinormals = 0;
        }
        break;
    case 11:
        SET_FIELD(gx->descriptorLow, 2, 13, type);
        break;
    case 12:
        SET_FIELD(gx->descriptorLow, 2, 15, type);
        break;
    case 13:
        SET_FIELD(gx->descriptorHigh, 2, 0, type);
        break;
    case 14:
        SET_FIELD(gx->descriptorHigh, 2, 2, type);
        break;
    case 15:
        SET_FIELD(gx->descriptorHigh, 2, 4, type);
        break;
    case 16:
        SET_FIELD(gx->descriptorHigh, 2, 6, type);
        break;
    case 17:
        SET_FIELD(gx->descriptorHigh, 2, 8, type);
        break;
    case 18:
        SET_FIELD(gx->descriptorHigh, 2, 10, type);
        break;
    case 19:
        SET_FIELD(gx->descriptorHigh, 2, 12, type);
        break;
    case 20:
        SET_FIELD(gx->descriptorHigh, 2, 14, type);
        break;
    }
}

// 0x80029148
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetVtxDescv(const GxDescriptor* list) {
    while (list->attribute != GX_ATTRIBUTE_END) {
        setDescriptor(list->attribute, list->type);
        list++;
    }
    if (gx->hasNormals || gx->hasBinormals) {
        SET_FIELD(gx->descriptorLow, 2, 11, gx->normalType);
    } else {
        SET_FIELD(gx->descriptorLow, 2, 11, 0);
    }
    gx->dirty |= 8;
}

#pragma dont_inline on
// 0x800294CC
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXSetVCD() {
    gxPipe.b = 8;
    gxPipe.b = 0x50;
    gxPipe.w = gx->descriptorLow;
    gxPipe.b = 8;
    gxPipe.b = 0x60;
    gxPipe.w = gx->descriptorHigh;
    __GXXfVtxSpecs();
}

#pragma dont_inline reset

// 0x80029520: bytes in a vertex
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXCalculateVLim() {
    u32 low;
    int normals;
    u32 size;
    u32 high;
    if (gx->vertexCount == 0)
        return;
    low = gx->descriptorLow;
    high = gx->descriptorHigh;
    normals = gx->formatA[0];
    size = low & 1;
    size += (low >> 1) & 1;
    size += (low >> 2) & 1;
    size += (low >> 3) & 1;
    size += (low >> 4) & 1;
    size += (low >> 5) & 1;
    size += (low >> 6) & 1;
    size += (low >> 7) & 1;
    size += (low >> 8) & 1;
    size += lbl_8031FF28[(low >> 9) & 3];
    normals = (normals & 0x200) >> 9;
    normals = (normals == 1) ? 3 : 1;
    size += lbl_8031FF28[(low >> 11) & 3] * normals;
    size += lbl_8031FF20[(low >> 13) & 3];
    size += lbl_8031FF20[(low >> 15) & 3];
    size += lbl_8031FF24[high & 3];
    size += lbl_8031FF24[(high >> 2) & 3];
    size += lbl_8031FF24[(high >> 4) & 3];
    size += lbl_8031FF24[(high >> 6) & 3];
    size += lbl_8031FF24[(high >> 8) & 3];
    size += lbl_8031FF24[(high >> 10) & 3];
    size += lbl_8031FF24[(high >> 12) & 3];
    size += lbl_8031FF24[(high >> 14) & 3];
    gx->vertexSize = size;
}

// 0x80029644
// Name from the official library, identified by use; not in the PS2 symbols.
void GXGetVtxDesc(int attribute, u32* type) {
    u32 value;
    switch (attribute) {
    case 0:
        value = gx->descriptorLow & 1;
        break;
    case 1:
        value = (gx->descriptorLow >> 1) & 1;
        break;
    case 2:
        value = (gx->descriptorLow >> 2) & 1;
        break;
    case 3:
        value = (gx->descriptorLow >> 3) & 1;
        break;
    case 4:
        value = (gx->descriptorLow >> 4) & 1;
        break;
    case 5:
        value = (gx->descriptorLow >> 5) & 1;
        break;
    case 6:
        value = (gx->descriptorLow >> 6) & 1;
        break;
    case 7:
        value = (gx->descriptorLow >> 7) & 1;
        break;
    case 8:
        value = (gx->descriptorLow >> 8) & 1;
        break;
    case 9:
        value = (gx->descriptorLow >> 9) & 3;
        break;
    case 10:
        value = gx->hasNormals ? (gx->descriptorLow >> 11) & 3 : 0;
        break;
    case 25:
        value = gx->hasBinormals ? (gx->descriptorLow >> 11) & 3 : 0;
        break;
    case 11:
        value = (gx->descriptorLow >> 13) & 3;
        break;
    case 12:
        value = (gx->descriptorLow >> 15) & 3;
        break;
    case 13:
        value = gx->descriptorHigh & 3;
        break;
    case 14:
        value = (gx->descriptorHigh >> 2) & 3;
        break;
    case 15:
        value = (gx->descriptorHigh >> 4) & 3;
        break;
    case 16:
        value = (gx->descriptorHigh >> 6) & 3;
        break;
    case 17:
        value = (gx->descriptorHigh >> 8) & 3;
        break;
    case 18:
        value = (gx->descriptorHigh >> 10) & 3;
        break;
    case 19:
        value = (gx->descriptorHigh >> 12) & 3;
        break;
    case 20:
        value = (gx->descriptorHigh >> 14) & 3;
        break;
    default:
        value = 0;
        break;
    }
    *type = value;
}

// 0x800297F8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXClearVtxDesc() {
    gx->descriptorLow = 0;
    SET_FIELD(gx->descriptorLow, 2, 9, 1);
    gx->descriptorHigh = 0;
    gx->hasNormals = 0;
    gx->hasBinormals = 0;
    gx->dirty |= 8;
}

// 0x80029844
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetVtxAttrFmt(int format, int attribute, int count, int type, u8 fraction) {
    u32* wordA;
    u32* wordB;
    u32* wordC;
    wordA = &gx->formatA[format];
    wordB = &gx->formatB[format];
    wordC = &gx->formatC[format];
    switch (attribute) {
    case 9:
        SET_FIELD(*wordA, 1, 0, count);
        SET_FIELD(*wordA, 3, 1, type);
        SET_FIELD(*wordA, 5, 4, fraction);
        break;
    case 10:
    case 25:
        SET_FIELD(*wordA, 3, 10, type);
        if (count == 2) {
            SET_FIELD(*wordA, 1, 9, 1);
            SET_FIELD(*wordA, 1, 31, 1);
        } else {
            SET_FIELD(*wordA, 1, 9, count);
            SET_FIELD(*wordA, 1, 31, 0);
        }
        break;
    case 11:
        SET_FIELD(*wordA, 1, 13, count);
        SET_FIELD(*wordA, 3, 14, type);
        break;
    case 12:
        SET_FIELD(*wordA, 1, 17, count);
        SET_FIELD(*wordA, 3, 18, type);
        break;
    case 13:
        SET_FIELD(*wordA, 1, 21, count);
        SET_FIELD(*wordA, 3, 22, type);
        SET_FIELD(*wordA, 5, 25, fraction);
        break;
    case 14:
        SET_FIELD(*wordB, 1, 0, count);
        SET_FIELD(*wordB, 3, 1, type);
        SET_FIELD(*wordB, 5, 4, fraction);
        break;
    case 15:
        SET_FIELD(*wordB, 1, 9, count);
        SET_FIELD(*wordB, 3, 10, type);
        SET_FIELD(*wordB, 5, 13, fraction);
        break;
    case 16:
        SET_FIELD(*wordB, 1, 18, count);
        SET_FIELD(*wordB, 3, 19, type);
        SET_FIELD(*wordB, 5, 22, fraction);
        break;
    case 17:
        SET_FIELD(*wordB, 1, 27, count);
        SET_FIELD(*wordB, 3, 28, type);
        SET_FIELD(*wordC, 5, 0, fraction);
        break;
    case 18:
        SET_FIELD(*wordC, 1, 5, count);
        SET_FIELD(*wordC, 3, 6, type);
        SET_FIELD(*wordC, 5, 9, fraction);
        break;
    case 19:
        SET_FIELD(*wordC, 1, 14, count);
        SET_FIELD(*wordC, 3, 15, type);
        SET_FIELD(*wordC, 5, 18, fraction);
        break;
    case 20:
        SET_FIELD(*wordC, 1, 23, count);
        SET_FIELD(*wordC, 3, 24, type);
        SET_FIELD(*wordC, 5, 27, fraction);
        break;
    }
    gx->dirty |= 16;
    gx->dirtyFormats |= (u8)(1 << (u8)format);
}

static inline void setFormat(u32* wordA, u32* wordB, u32* wordC, GxAttribute attribute, int count, int type, u8 fraction) {
    switch (attribute) {
    case 9:
        SET_FIELD(*wordA, 1, 0, count);
        SET_FIELD(*wordA, 3, 1, type);
        SET_FIELD(*wordA, 5, 4, fraction);
        break;
    case 10:
    case 25:
        SET_FIELD(*wordA, 3, 10, type);
        if (count == 2) {
            SET_FIELD(*wordA, 1, 9, 1);
            SET_FIELD(*wordA, 1, 31, 1);
        } else {
            SET_FIELD(*wordA, 1, 9, count);
            SET_FIELD(*wordA, 1, 31, 0);
        }
        break;
    case 11:
        SET_FIELD(*wordA, 1, 13, count);
        SET_FIELD(*wordA, 3, 14, type);
        break;
    case 12:
        SET_FIELD(*wordA, 1, 17, count);
        SET_FIELD(*wordA, 3, 18, type);
        break;
    case 13:
        SET_FIELD(*wordA, 1, 21, count);
        SET_FIELD(*wordA, 3, 22, type);
        SET_FIELD(*wordA, 5, 25, fraction);
        break;
    case 14:
        SET_FIELD(*wordB, 1, 0, count);
        SET_FIELD(*wordB, 3, 1, type);
        SET_FIELD(*wordB, 5, 4, fraction);
        break;
    case 15:
        SET_FIELD(*wordB, 1, 9, count);
        SET_FIELD(*wordB, 3, 10, type);
        SET_FIELD(*wordB, 5, 13, fraction);
        break;
    case 16:
        SET_FIELD(*wordB, 1, 18, count);
        SET_FIELD(*wordB, 3, 19, type);
        SET_FIELD(*wordB, 5, 22, fraction);
        break;
    case 17:
        SET_FIELD(*wordB, 1, 27, count);
        SET_FIELD(*wordB, 3, 28, type);
        SET_FIELD(*wordC, 5, 0, fraction);
        break;
    case 18:
        SET_FIELD(*wordC, 1, 5, count);
        SET_FIELD(*wordC, 3, 6, type);
        SET_FIELD(*wordC, 5, 9, fraction);
        break;
    case 19:
        SET_FIELD(*wordC, 1, 14, count);
        SET_FIELD(*wordC, 3, 15, type);
        SET_FIELD(*wordC, 5, 18, fraction);
        break;
    case 20:
        SET_FIELD(*wordC, 1, 23, count);
        SET_FIELD(*wordC, 3, 24, type);
        SET_FIELD(*wordC, 5, 27, fraction);
        break;
    }
}

// 0x80029BA0
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetVtxAttrFmtv(int format, const GxFormat* list) {
    u32* wordA;
    u32* wordB;
    u32* wordC;
    wordA = &gx->formatA[format];
    wordB = &gx->formatB[format];
    wordC = &gx->formatC[format];
    while (list->attribute != GX_ATTRIBUTE_END) {
        setFormat(wordA, wordB, wordC, list->attribute, list->count, list->type, list->fraction);
        list++;
    }
    gx->dirty |= 16;
    gx->dirtyFormats |= (u8)(1 << (u8)format);
}

// 0x80029F1C
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXSetVAT() {
    u8 i;
    for (i = 0; i < 8; i++) {
        if (gx->dirtyFormats & (1 << i)) {
            gxPipe.b = 8;
            gxPipe.b = (u8)i | 0x70;
            gxPipe.w = gx->formatA[i];
            gxPipe.b = 8;
            gxPipe.b = (u8)i | 0x80;
            gxPipe.w = gx->formatB[i];
            gxPipe.b = 8;
            gxPipe.b = (u8)i | 0x90;
            gxPipe.w = gx->formatC[i];
        }
    }
    gx->dirtyFormats = 0;
}

// 0x80029FB8
// Name from the official library, identified by use; not in the PS2 symbols.
void GXGetVtxAttrFmt(int format, int attribute, int* count, int* type, u8* fraction) {
    u32* wordA;
    u32* wordB;
    u32* wordC;
    wordA = &gx->formatA[format];
    wordB = &gx->formatB[format];
    wordC = &gx->formatC[format];
    switch (attribute) {
    case 9:
        *count = *wordA & 1;
        *type = (*wordA >> 1) & 7;
        *fraction = (u8)((*wordA >> 4) & 31);
        break;
    case 10:
    case 25:
        *count = (*wordA >> 9) & 1;
        if (*count == 1 && (*wordA >> 31))
            *count = 2;
        *type = (*wordA >> 10) & 7;
        *fraction = 0;
        break;
    case 11:
        *count = (*wordA >> 13) & 1;
        *type = (*wordA >> 14) & 7;
        *fraction = 0;
        break;
    case 12:
        *count = (*wordA >> 17) & 1;
        *type = (*wordA >> 18) & 7;
        *fraction = 0;
        break;
    case 13:
        *count = (*wordA >> 21) & 1;
        *type = (*wordA >> 22) & 7;
        *fraction = (u8)((*wordA >> 25) & 31);
        break;
    case 14:
        *count = *wordB & 1;
        *type = (*wordB >> 1) & 7;
        *fraction = (u8)((*wordB >> 4) & 31);
        break;
    case 15:
        *count = (*wordB >> 9) & 1;
        *type = (*wordB >> 10) & 7;
        *fraction = (u8)((*wordB >> 13) & 31);
        break;
    case 16:
        *count = (*wordB >> 18) & 1;
        *type = (*wordB >> 19) & 7;
        *fraction = (u8)((*wordB >> 22) & 31);
        break;
    case 17:
        *count = (*wordB >> 27) & 1;
        *type = (*wordB >> 28) & 7;
        *fraction = (u8)(*wordC & 31);
        break;
    case 18:
        *count = (*wordC >> 5) & 1;
        *type = (*wordC >> 6) & 7;
        *fraction = (u8)((*wordC >> 9) & 31);
        break;
    case 19:
        *count = (*wordC >> 14) & 1;
        *type = (*wordC >> 15) & 7;
        *fraction = (u8)((*wordC >> 18) & 31);
        break;
    case 20:
        *count = (*wordC >> 23) & 1;
        *type = (*wordC >> 24) & 7;
        *fraction = (u8)((*wordC >> 27) & 31);
        break;
    default:
        *count = 1;
        *type = 0;
        *fraction = 0;
        break;
    }
}

// 0x8002A200
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetArray(int attribute, void* base, u8 stride) {
    int index;
    int saved;
    u32 address;
    if (attribute == 25)
        attribute = 10;
    index = attribute - 9;
    gxPipe.b = 8;
    gxPipe.b = index | 0xA0;
    address = (u32)base & 0x3FFFFFFF;
    gxPipe.w = address;
    if ((saved = index - 12) >= 0 && saved < 4)
        gx->arrayBase[saved] = address;
    gxPipe.b = 8;
    gxPipe.b = index | 0xB0;
    gxPipe.w = stride;
    if ((saved = index - 12) >= 0 && saved < 4)
        gx->arrayStride[saved] = stride;
}

// 0x8002A28C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXInvalidateVtxCache() {
    gxPipe.b = 0x48;
}

// 0x8002A29C: how a texture coordinate is made
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetTexCoordGen2(int target, int function, int source, u32 matrix, u8 normalizes, u32 postMatrix) {
    u32 value;
    u32 row;
    u32 form;
    u32 value2;
    value = 0;
    form = 0;
    row = 5;
    switch (source) {
    case 0:
        row = 0;
        form = 1;
        break;
    case 1:
        row = 1;
        form = 1;
        break;
    case 2:
        row = 3;
        form = 1;
        break;
    case 3:
        row = 4;
        form = 1;
        break;
    case 19:
        row = 2;
        break;
    case 20:
        row = 2;
        break;
    case 4:
        row = 5;
        break;
    case 5:
        row = 6;
        break;
    case 6:
        row = 7;
        break;
    case 7:
        row = 8;
        break;
    case 8:
        row = 9;
        break;
    case 9:
        row = 10;
        break;
    case 10:
        row = 11;
        break;
    case 11:
        row = 12;
        break;
    }
    switch (function) {
    case 1:
        SET_FIELD(value, 1, 1, 0);
        SET_FIELD(value, 1, 2, form);
        SET_FIELD(value, 3, 4, 0);
        SET_FIELD(value, 5, 7, row);
        break;
    case 0:
        SET_FIELD(value, 1, 1, 1);
        SET_FIELD(value, 1, 2, form);
        SET_FIELD(value, 3, 4, 0);
        SET_FIELD(value, 5, 7, row);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        SET_FIELD(value, 1, 1, 0);
        SET_FIELD(value, 1, 2, form);
        SET_FIELD(value, 3, 4, 1);
        SET_FIELD(value, 5, 7, row);
        SET_FIELD(value, 3, 12, source - 12);
        SET_FIELD(value, 3, 15, function - 2);
        break;
    case 10:
        SET_FIELD(value, 1, 1, 0);
        SET_FIELD(value, 1, 2, form);
        if (source == 19)
            SET_FIELD(value, 3, 4, 2);
        else
            SET_FIELD(value, 3, 4, 3);
        SET_FIELD(value, 5, 7, 2);
        break;
    }
    SEND_TRANSFORM_REGISTER(target + 0x1040, value);
    value2 = 0;
    SET_FIELD(value2, 6, 0, postMatrix - 64);
    SET_FIELD(value2, 1, 8, normalizes);
    SEND_TRANSFORM_REGISTER(target + 0x1050, value2);
    switch (target) {
    case 0:
        SET_FIELD(gx->matrixIndexA, 6, 6, matrix);
        break;
    case 1:
        SET_FIELD(gx->matrixIndexA, 6, 12, matrix);
        break;
    case 2:
        SET_FIELD(gx->matrixIndexA, 6, 18, matrix);
        break;
    case 3:
        SET_FIELD(gx->matrixIndexA, 6, 24, matrix);
        break;
    case 4:
        SET_FIELD(gx->matrixIndexB, 6, 0, matrix);
        break;
    case 5:
        SET_FIELD(gx->matrixIndexB, 6, 6, matrix);
        break;
    case 6:
        SET_FIELD(gx->matrixIndexB, 6, 12, matrix);
        break;
    default:
        SET_FIELD(gx->matrixIndexB, 6, 18, matrix);
        break;
    }
    __GXSetMatrixIndex(target + 1);
}

// 0x8002A56C
// Name from the official library, identified by use; not in the PS2 symbols.
void GXSetNumTexGens(u8 count) {
    SET_FIELD(gx->generalMode, 4, 0, count);
    SEND_TRANSFORM_REGISTER(0x103F, count);
    gx->dirty |= 4;
}
}
