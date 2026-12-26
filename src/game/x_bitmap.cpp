// Vexx (GJXP51) - x_bitmap
// Address: 0x80131610 - 0x801347B0, 34 functions.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802703D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80270404[] = "OS HALTED in DebugHalt()\n";
}

struct PixelFormatInfo {
    int id;
    int hasClut;
    int indexBits;
    int entryBits;
    int colorBits;
    unsigned int mask[4];
    int shift[4];
};

// Indexed by x_bitmap::format.
extern const PixelFormatInfo s_Format__8x_bitmap[] = {
    {0, 0, 0, 0, 0, {0x00000000, 0x00000000, 0x00000000, 0x00000000}, {-8, -8, -8, -8}},
    {1, 1, 4, 16, 16, {0x0000F800, 0x000007E0, 0x0000001F, 0x00000000}, {8, 3, -3, -8}},
    {2, 1, 4, 24, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, -8}},
    {3, 1, 4, 32, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, 16}},
    {4, 1, 4, 32, 24, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x00000000}, {24, 16, 8, -8}},
    {5, 1, 4, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {6, 1, 4, 32, 32, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF}, {24, 16, 8, 0}},
    {7, 1, 4, 32, 32, {0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000}, {0, 8, 16, 24}},
    {8, 1, 4, 32, 24, {0x000000FF, 0x0000FF00, 0x00FF0000, 0x00000000}, {0, 8, 16, 16}},
    {9, 1, 4, 16, 16, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000001}, {8, 3, -2, -7}},
    {10, 1, 4, 16, 16, {0x00007C00, 0x000003E0, 0x0000001F, 0x00008000}, {7, 2, -3, 8}},
    {11, 1, 4, 16, 15, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000000}, {8, 3, -2, -8}},
    {12, 1, 4, 16, 15, {0x00007C00, 0x000003E0, 0x0000001F, 0x00000000}, {7, 2, -3, 7}},
    {13, 1, 4, 16, 16, {0x0000001F, 0x000003E0, 0x00007C00, 0x00008000}, {-3, 2, 7, 8}},
    {14, 1, 4, 16, 15, {0x0000001F, 0x000003E0, 0x00007C00, 0x00000000}, {-3, 2, 7, 7}},
    {15, 1, 8, 16, 16, {0x0000F800, 0x000007E0, 0x0000001F, 0x00000000}, {8, 3, -3, -8}},
    {16, 1, 8, 24, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, -8}},
    {17, 1, 8, 32, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, 16}},
    {18, 1, 8, 32, 24, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x00000000}, {24, 16, 8, -8}},
    {19, 1, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {20, 1, 8, 32, 32, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF}, {24, 16, 8, 0}},
    {21, 1, 8, 32, 32, {0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000}, {0, 8, 16, 24}},
    {22, 1, 8, 32, 24, {0x000000FF, 0x0000FF00, 0x00FF0000, 0x00000000}, {0, 8, 16, 16}},
    {23, 1, 8, 16, 16, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000001}, {8, 3, -2, -7}},
    {24, 1, 8, 16, 16, {0x00007C00, 0x000003E0, 0x0000001F, 0x00008000}, {7, 2, -3, 8}},
    {25, 1, 8, 16, 15, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000000}, {8, 3, -2, -8}},
    {26, 1, 8, 16, 15, {0x00007C00, 0x000003E0, 0x0000001F, 0x00000000}, {7, 2, -3, 7}},
    {27, 1, 8, 16, 16, {0x0000001F, 0x000003E0, 0x00007C00, 0x00008000}, {-3, 2, 7, 8}},
    {28, 1, 8, 16, 15, {0x0000001F, 0x000003E0, 0x00007C00, 0x00000000}, {-3, 2, 7, 7}},
    {29, 0, 16, 16, 16, {0x0000F800, 0x000007E0, 0x0000001F, 0x00000000}, {8, 3, -3, -8}},
    {30, 0, 16, 16, 16, {0x00000F00, 0x000000F0, 0x0000000F, 0x0000F000}, {4, 0, -4, 8}},
    {31, 0, 16, 16, 16, {0x0000F000, 0x00000F00, 0x000000F0, 0x0000000F}, {8, 4, 0, -4}},
    {32, 0, 16, 16, 16, {0x00007C00, 0x000003E0, 0x0000001F, 0x00008000}, {7, 2, -3, 8}},
    {33, 0, 16, 16, 16, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000001}, {8, 3, -2, -7}},
    {34, 0, 16, 16, 15, {0x00007C00, 0x000003E0, 0x0000001F, 0x00000000}, {7, 2, -3, 7}},
    {35, 0, 16, 16, 15, {0x0000F800, 0x000007C0, 0x0000003E, 0x00000000}, {8, 3, -2, -8}},
    {36, 0, 16, 16, 16, {0x0000001F, 0x000003E0, 0x00007C00, 0x00008000}, {-3, 2, 7, 8}},
    {37, 0, 16, 16, 15, {0x0000001F, 0x000003E0, 0x00007C00, 0x00000000}, {-3, 2, 7, 7}},
    {38, 0, 24, 24, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, -8}},
    {39, 0, 24, 24, 24, {0x0000F800, 0x000007E0, 0x0000001F, 0x00FF0000}, {8, 3, -3, 16}},
    {40, 0, 32, 32, 24, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x00000000}, {24, 16, 8, -8}},
    {41, 0, 32, 32, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, 16}},
    {42, 0, 32, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {43, 0, 32, 32, 32, {0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF}, {24, 16, 8, 0}},
    {44, 0, 32, 32, 32, {0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000}, {0, 8, 16, 24}},
    {45, 0, 32, 32, 32, {0x0000FF00, 0x00FF0000, 0xFF000000, 0x000000FF}, {8, 16, 24, 0}},
    {46, 0, 4, 4, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, -8}},
    {47, 0, 8, 8, 24, {0x00FF0000, 0x0000FF00, 0x000000FF, 0x00000000}, {16, 8, 0, -8}},
    {48, 0, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {49, 0, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {50, 0, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {51, 0, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {52, 0, 8, 32, 32, {0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000}, {16, 8, 0, 24}},
    {53, 0, 16, 16, 16, {0x0000FF00, 0x000000FF, 0x00000000, 0x00000000}, {8, 0, 0, 0}},
    {54, 0, 32, 32, 16, {0x0000FF00, 0x000000FF, 0x00000000, 0x00000000}, {8, 0, -8, 8}},
};

extern "C" {
extern void __builtin_delete(void*);
extern int (*_STDIO_Read)(void*, void*, int);
extern void* x_memcpy_pointer(void*, void*, int);
extern void x_memset__FPvii(void*, int, int);
}

struct TexelVec {
    float x, y, z;
    TexelVec() {}
    TexelVec(float a, float b, float c) : x(a), y(b), z(c) {}
};
static inline TexelVec operator*(const TexelVec& a, float s) {
    return TexelVec(a.x * s, a.y * s, a.z * s);
}
static inline TexelVec operator+(const TexelVec& a, const TexelVec& b) {
    return TexelVec(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline TexelVec operator/(const TexelVec& a, float s) {
    float inverse = 1.0f / s;
    return TexelVec(a.x * inverse, a.y * inverse, a.z * inverse);
}

extern "C" {
// The variables of this file; the compiler places them in this order
extern int lbl_8030AC2C;
extern int lbl_8030AC30;
extern int lbl_8030AC34;
extern int lbl_8030AC38;
extern int lbl_8030AC3C;
extern int lbl_8030AC40;
extern int lbl_8030AC44;
extern int lbl_8030AC48;
extern int lbl_8030AC4C;
extern int lbl_8030AC50;
extern int lbl_8030AC54;
extern int lbl_8030AC58;
extern int lbl_8030AC5C;
extern int lbl_8030AC60;
extern unsigned int lbl_8030AC64;
extern unsigned int lbl_8030AC68;
extern unsigned int lbl_8030AC6C;
extern unsigned int lbl_8030AC70;
extern unsigned int lbl_8030AC74;
extern unsigned int lbl_8030AC78;
extern unsigned int lbl_8030AC7C;
extern unsigned int lbl_8030AC80;
extern int lbl_8030AC84;
extern int lbl_8030AC88;
extern int lbl_8030AC8C;
extern int lbl_8030AC90;
extern int lbl_8030AC94;
extern int lbl_8030AC98;
extern int lbl_8030AC9C;
extern int lbl_8030ACA0;
extern void (*lbl_8030ACA4)();
extern void (*lbl_8030ACA8)();
extern void (*lbl_8030ACAC)();
extern void (*lbl_8030ACB0)();

// 0x80131610 (968 bytes): fn_80131610
void fn_80131610() {
    // S3TC colour block (8 bytes): two RGB565 end points, then 2-bit indices.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 8 + (lbl_8030AC2C / 4) * 8;
    const unsigned short* block = (const unsigned short*)(lbl_8030AC38 + offset);
    TexelVec q[4];
    int hasTransparent = 0;
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    if (c0 <= c1) {
        q[2] = (q[0] + q[1]) / 2.0f;
        q[3] = TexelVec(0.0f, 0.0f, 0.0f);
        hasTransparent = 1;
    } else {
        q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
        q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    }
    block += 2;
    const unsigned char* rows = (const unsigned char*)block;
    int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    lbl_8030AC3C = (((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
                    (unsigned short)(int)q[k].z) &
                   ~0x100;
    if (!hasTransparent || k != 3) {
        lbl_8030AC3C |= 0xff000000;
    }
}

// 0x801319D8 (808 bytes): fn_801319D8
void fn_801319D8() {
    // S3TC block with explicit 4-bit alpha (16 bytes): alpha rows, then colour.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 16 + (lbl_8030AC2C / 4) * 16;
    int colorOffset = offset + 8;
    int base = lbl_8030AC38;
    const unsigned short* alphaRows = (const unsigned short*)(base + offset);
    const unsigned short* block = (const unsigned short*)(base + colorOffset);
    TexelVec q[4];
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
    q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    block += 2;
    const unsigned char* rows = (const unsigned char*)block;
    unsigned int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    lbl_8030AC3C = ((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
                   (unsigned short)(int)q[k].z;
    unsigned int alpha = alphaRows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 4);
    lbl_8030AC3C |= alpha << 28;
}

// 0x80131D00 (1412 bytes): fn_80131D00
void fn_80131D00() {
    // S3TC block with interpolated 8-bit alpha (16 bytes): two end points and
    // sixteen 3-bit codes, then the colour block.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 16 + (lbl_8030AC2C / 4) * 16;
    int colorOffset = offset + 8;
    int base = lbl_8030AC38;
    const unsigned short* alphaBlock = (const unsigned short*)(base + offset);
    const unsigned short* block = (const unsigned short*)(base + colorOffset);
    TexelVec q[4];
    unsigned char a[8];
    a[0] = ((const unsigned char*)alphaBlock)[0];
    a[1] = ((const unsigned char*)alphaBlock)[1];
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
    q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    if (a[0] > a[1]) {
        a[2] = (6 * a[0] + a[1] + 3) / 7;
        a[3] = (5 * a[0] + 2 * a[1] + 3) / 7;
        a[4] = (4 * a[0] + 3 * a[1] + 3) / 7;
        a[5] = (3 * a[0] + 4 * a[1] + 3) / 7;
        a[6] = (2 * a[0] + 5 * a[1] + 3) / 7;
        a[7] = (a[0] + 6 * a[1] + 3) / 7;
    } else {
        a[2] = (4 * a[0] + a[1] + 2) / 5;
        a[3] = (3 * a[0] + 2 * a[1] + 2) / 5;
        a[4] = (2 * a[0] + 3 * a[1] + 2) / 5;
        a[5] = (a[0] + 4 * a[1] + 2) / 5;
        a[6] = 0;
        a[7] = 255;
    }
    block += 2;
    alphaBlock++;
    const unsigned char* rows = (const unsigned char*)block;
    unsigned int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    unsigned int bit = ((lbl_8030AC30 & 3) * 4 + (lbl_8030AC2C & 3)) * 3;
    lbl_8030AC3C = ((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
                   (unsigned short)(int)q[k].z;
    // The 3-bit code can cross a halfword, so read 32 bits around it.
    if (bit <= 15) {
        k = alphaBlock[0] | (alphaBlock[1] << 16);
    } else {
        bit -= 16;
        k = alphaBlock[1] | (alphaBlock[2] << 16);
    }
    k >>= bit;
    k &= 7;
    lbl_8030AC3C |= a[k] << 24;
}
}

struct MipEntry {
    int offset;
    int field4;
};

struct PixelBitmap {
    char* clut;
    char* pixels;
    void* field8;
    int clutSize;
    short width;
    short height;
    short physWidth;
    short physHeight;
    short field18;
    unsigned short flags;
    signed char mipCount;
    signed char format;
    unsigned char field1E;
    unsigned char hasMipTable;
};

static inline char* GetMipPixels(const PixelBitmap* bitmap, int mip) {
    if (bitmap->hasMipTable) {
        MipEntry* table = (MipEntry*)bitmap->pixels;
        return (char*)table + table[mip].offset;
    }
    return bitmap->pixels;
}

// Empty allocation tag. Retail emits it ahead of the later constants.
extern const char lbl_80270F88[] = "";

extern "C" {
extern PixelFormatInfo lbl_8030ACB4;
extern PixelFormatInfo lbl_8030ACE8;
extern char* lbl_8030AD1C;
extern char* lbl_8030AD20;
extern void fn_80134234();
extern void fn_80134254();
extern void fn_80134278();
extern void fn_8013429C();
extern void fn_801342E0();
extern void fn_8013433C();
extern void fn_8013436C();
extern void fn_80134390();
extern void fn_801343B4();
extern void fn_80134420();
extern void fn_80134448();
extern void fn_801344A4();
extern void fn_801344C0();
extern void fn_801344DC();
extern void fn_801344F8();
extern void fn_80134518();
// Second name for lbl_8030AC38: the order of the address loads depends on the
// symbol, and this one gives retail's order.
extern int texel_base __asm__("lbl_8030AC38");

// 0x80132284 (1660 bytes): fn_80132284 — select the source and destination
// bitmaps and the pixel access functions for a conversion.
void fn_80132284(PixelBitmap* dst, PixelBitmap* src, int dstPalette, int srcPalette, int mip) {
    *(int*)&lbl_8030ACA4 = *(int*)&lbl_8030ACA8 = *(int*)&lbl_8030ACAC = *(int*)&lbl_8030ACB0 = 0;
    texel_base = lbl_8030AC44 = lbl_8030AC50 = lbl_8030AC5C = 0;
    lbl_8030AC34 = lbl_8030AC40 = lbl_8030AC4C = lbl_8030AC58 = 0;
    *(int*)&lbl_8030AD1C = 0;

    *(PixelBitmap**)&lbl_8030AD20 = dst;
    PixelFormatInfo dstFormat = s_Format__8x_bitmap[dst->format];
    lbl_8030ACE8 = dstFormat;
    if (dstFormat.hasClut) {
        lbl_8030AC44 = (int)(dst->clut + (dst->clutSize * s_Format__8x_bitmap[dst->format].entryBits * dstPalette) / 8);
    } else {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC44 = (int)pixels;
    }
    if (dstFormat.hasClut) {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC5C = (int)pixels;
    } else {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC5C = (int)pixels;
    }
    if (dstFormat.entryBits == 16) {
        lbl_8030ACA8 = fn_8013436C;
    } else if (dstFormat.entryBits == 24) {
        lbl_8030ACA8 = fn_801343B4;
    } else if (dstFormat.entryBits == 32) {
        lbl_8030ACA8 = fn_80134390;
    }
    if (dstFormat.indexBits == 4) {
        lbl_8030ACB0 = fn_80134518;
    } else if (dstFormat.indexBits == 8) {
        lbl_8030ACB0 = fn_801344F8;
    }
    lbl_8030AC74 = dstFormat.mask[0];
    lbl_8030AC78 = dstFormat.mask[1];
    lbl_8030AC7C = dstFormat.mask[2];
    lbl_8030AC80 = dstFormat.mask[3];
    lbl_8030AC94 = dstFormat.shift[0];
    lbl_8030AC98 = dstFormat.shift[1];
    lbl_8030AC9C = dstFormat.shift[2];
    lbl_8030ACA0 = dstFormat.shift[3];

    *(PixelBitmap**)&lbl_8030AD1C = src;
    PixelFormatInfo srcFormat = s_Format__8x_bitmap[src->format];
    lbl_8030ACB4 = srcFormat;
    if (srcFormat.hasClut) {
        lbl_8030AC38 = (int)(src->clut + (src->clutSize * s_Format__8x_bitmap[src->format].entryBits * srcPalette) / 8);
    } else {
        char* pixels = GetMipPixels(src, mip);
        lbl_8030AC38 = (int)pixels;
    }
    if (srcFormat.hasClut) {
        char* pixels = GetMipPixels(src, mip);
        lbl_8030AC50 = (int)pixels;
    } else {
        lbl_8030AC50 = 0;
    }
    if (srcFormat.entryBits == 8) {
        lbl_8030ACA4 = fn_80134234;
    } else if (srcFormat.entryBits == 16) {
        lbl_8030ACA4 = fn_80134254;
    } else if (srcFormat.entryBits == 24) {
        lbl_8030ACA4 = fn_8013429C;
    } else if (srcFormat.entryBits == 32) {
        lbl_8030ACA4 = fn_80134278;
    }
    if (srcFormat.indexBits == 4) {
        lbl_8030ACAC = fn_80134448;
    } else if (srcFormat.indexBits == 8) {
        lbl_8030ACAC = fn_80134420;
    } else if (srcFormat.indexBits == 16) {
        lbl_8030ACAC = fn_801344A4;
    } else if (srcFormat.indexBits == 24) {
        lbl_8030ACAC = fn_801344C0;
    } else if (srcFormat.indexBits == 32) {
        lbl_8030ACAC = fn_801344DC;
    }
    if (srcFormat.id == 46) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_801342E0;
    } else if (srcFormat.id == 47) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_8013433C;
    }
    // Formats 48 to 52 are S3TC: no alpha or 1-bit, 4-bit alpha, 8-bit alpha.
    if (srcFormat.id == 48) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_80131610;
    } else if (srcFormat.id == 49 || srcFormat.id == 50) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_801319D8;
    } else if (srcFormat.id == 51 || srcFormat.id == 52) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_80131D00;
    }
    lbl_8030AC64 = srcFormat.mask[0];
    lbl_8030AC68 = srcFormat.mask[1];
    lbl_8030AC6C = srcFormat.mask[2];
    lbl_8030AC70 = srcFormat.mask[3];
    lbl_8030AC84 = srcFormat.shift[0];
    lbl_8030AC88 = srcFormat.shift[1];
    lbl_8030AC8C = srcFormat.shift[2];
    lbl_8030AC90 = srcFormat.shift[3];
}

struct x_color_ret {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

// 0x80132900 (472 bytes): fn_80132900 — read CLUT color at index.
x_color_ret fn_80132900(int index) {
    if ((*(unsigned short*)(lbl_8030AD1C + 0x1A) & 4) != 0) {
        int low = index & 31;
        if (low >= 8 && low <= 15) {
            index += 8;
        } else if (low >= 16 && low <= 23) {
            index -= 8;
        }
    }
    lbl_8030AC34 = index;
    lbl_8030ACA4();
    x_color_ret c;
    (void)&c;  // Keep the channel stores based on the stack color.
    c.r = (unsigned char)((lbl_8030AC84 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC64) << -lbl_8030AC84) : (((unsigned int)lbl_8030AC3C & lbl_8030AC64) >> lbl_8030AC84));
    c.g = (unsigned char)((lbl_8030AC88 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC68) << -lbl_8030AC88) : (((unsigned int)lbl_8030AC3C & lbl_8030AC68) >> lbl_8030AC88));
    c.b = (unsigned char)((lbl_8030AC8C < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) << -lbl_8030AC8C) : (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) >> lbl_8030AC8C));
    c.a = (unsigned char)((lbl_8030AC90 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC70) << -lbl_8030AC90) : (((unsigned int)lbl_8030AC3C & lbl_8030AC70) >> lbl_8030AC90));
    if (lbl_8030AC70 == 0) {
        c.a = 0xFF;
    }
    return c;
}

// 0x80132AD8 (500 bytes): fn_80132AD8 — read pixel color at (x, y, mip).
x_color_ret fn_80132AD8(int x, int y, int mip) {
    lbl_8030AC2C = x;
    lbl_8030AC30 = y;
    char* bmp = lbl_8030AD1C;
    int* dst = &lbl_8030AC4C;
    int stride;
    if (*(unsigned char*)(bmp + 0x1F) != 0) {
        stride = *(short*)(*(char**)(bmp + 4) + mip * 8 + 4);
    } else {
        stride = *(short*)(bmp + 0x14);
    }
    *dst = x + y * stride;
    lbl_8030ACAC();
    lbl_8030ACA4();
    x_color_ret c;
    (void)&c;  // Keep the channel stores based on the stack color.
    c.r = (unsigned char)((lbl_8030AC84 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC64) << -lbl_8030AC84) : (((unsigned int)lbl_8030AC3C & lbl_8030AC64) >> lbl_8030AC84));
    c.g = (unsigned char)((lbl_8030AC88 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC68) << -lbl_8030AC88) : (((unsigned int)lbl_8030AC3C & lbl_8030AC68) >> lbl_8030AC88));
    c.b = (unsigned char)((lbl_8030AC8C < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) << -lbl_8030AC8C) : (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) >> lbl_8030AC8C));
    c.a = (unsigned char)((lbl_8030AC90 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC70) << -lbl_8030AC90) : (((unsigned int)lbl_8030AC3C & lbl_8030AC70) >> lbl_8030AC90));
    if (lbl_8030AC70 == 0) {
        c.a = 0xFF;
    }
    return c;
}

static inline int bitmap_stride(char* bmp, int mip) {
    if (*(unsigned char*)(bmp + 0x1f) != 0) {
        return *(short*)(*(char**)(bmp + 4) + mip * 8 + 4);
    }
    return *(short*)(bmp + 0x14);
}

// 0x80132CCC (424 bytes): fn_80132CCC — pack RGBA color into target pixel
// format using global shift/mask tables and invoke pixel-writer lbl_8030ACA8.
void fn_80132CCC(int x, int y, const unsigned int* col, int mip) {
    unsigned int c = *col;
    unsigned int r = (c >> 24) & 0xff;
    unsigned int g = (c >> 16) & 0xff;
    unsigned int b = (c >> 8) & 0xff;
    unsigned int a = (unsigned char)c;
    r = (lbl_8030AC94 < 0 ? (r >> -lbl_8030AC94) : (r << lbl_8030AC94)) & lbl_8030AC74;
    g = (lbl_8030AC98 < 0 ? (g >> -lbl_8030AC98) : (g << lbl_8030AC98)) & lbl_8030AC78;
    b = (lbl_8030AC9C < 0 ? (b >> -lbl_8030AC9C) : (b << lbl_8030AC9C)) & lbl_8030AC7C;
    a = (lbl_8030ACA0 < 0 ? (a >> -lbl_8030ACA0) : (a << lbl_8030ACA0)) & lbl_8030AC80;
    unsigned int unused = ~(lbl_8030AC74 | lbl_8030AC78 | lbl_8030AC7C | lbl_8030AC80);
    lbl_8030AC40 = x + y * bitmap_stride(lbl_8030AD20, mip);
    lbl_8030AC48 = (int)(r | g | b | a | unused);
    lbl_8030ACA8();
}

struct ClutColor {
    unsigned char r, g, b, a;
};

static inline float clut_max(float a, float b) { return a > b ? a : b; }

static inline float clut_min(float a, float b) { return a < b ? a : b; }

// Hue in radians and saturation. The caller ignores both results.
static inline void rgb_to_hue_sat(float r, float g, float b, float* hue, float* sat) {
    float high = clut_max(clut_max(r, g), b);
    float low = clut_min(clut_min(r, g), b);
    *sat = high != 0.0f ? (high - low) / high : 0.0f;
    if (*sat == 0.0f) {
        *hue = 0.0f;
    } else {
        float scale = 1.0f / (high - low);
        if (r == high) {
            *hue = (g - b) * scale;
        } else if (g == high) {
            *hue = 2.0f + (b - r) * scale;
        } else if (b == high) {
            *hue = 4.0f + (r - g) * scale;
        }
        *hue *= 1.0471976f;
        if (*hue < 0.0f) {
            *hue += 6.2831855f;
        }
    }
}

static inline void color_to_hue_sat(unsigned int c, float* hue, float* sat) {
    rgb_to_hue_sat((c >> 24) / 255.0f, ((c >> 16) & 0xff) / 255.0f, ((c >> 8) & 0xff) / 255.0f, hue, sat);
}

// 0x80132E74 (716 bytes): fn_80132E74
int fn_80132E74(const unsigned int* color, const void* clutArg, void*, int count) {
    const ClutColor* clut = (const ClutColor*)clutArg;
    unsigned int c = *color;
    float hue, sat;
    color_to_hue_sat(c, &hue, &sat);
    int bestDist = 0x4000000;
    int best = 0;
    int i;
    if ((unsigned char)c == 0) {
        for (i = 0; i < count; i++) {
            if (clut[i].a == 0) {
                return i;
            }
        }
    }
    int binaryAlpha = 1;
    for (i = 0; i < count; i++) {
        if (clut[i].a > 0 && clut[i].a < 255) {
            binaryAlpha = 0;
            break;
        }
    }
    for (i = 0; i < count; i++) {
        ClutColor entry;
        *(int*)&entry = *(const int*)&clut[i];
        if (binaryAlpha && entry.a == 0) {
            continue;
        }
        unsigned char r = c >> 24, g = c >> 16, b = c >> 8, a = c;
        int dist = (r - entry.r) * (r - entry.r) + (g - entry.g) * (g - entry.g) +
                   (b - entry.b) * (b - entry.b) + (a - entry.a) * (a - entry.a);
        if (dist <= bestDist) {
            bestDist = dist;
            best = i;
            if (bestDist <= 4) {
                break;
            }
        }
    }
    return best;
}
}

struct MipColor {
    unsigned char r, g, b, a;
    MipColor() {}
};

// Pixel read back from the current bitmap; the empty destructor keeps it in memory.
struct MipPixel : MipColor {
    MipPixel() {}
    ~MipPixel() {}
};

struct MipHsv {
    float h, s, v;
    MipHsv() {}
};

struct MipLevel {
    int offset;
    short width;
    short height;
};

extern "C" {
extern void* mip_alloc(int, const char*, int) __asm__("fn_801386E4");
extern void mip_free(void*) __asm__("__dt__8CPosTypeFv");
extern void fn_8024B818(void*, int, int, int, int, void*, int, int, int);
extern void mip_resample(void*, const void*, int, int, void*, int, int) __asm__("fn_80133EB8");
extern int mip_find_color(const void*, const void*, const void*, int) __asm__("fn_80132E74");
extern MipColor mip_clut_color(int) __asm__("fn_80132900");
extern void mip_read_pixel(MipPixel*, int, int, int, ...) __asm__("fn_80132AD8");
extern void mip_put_pixel(int, int, const void*, int) __asm__("fn_80132CCC");
extern void build_mips(PixelBitmap*, int, int, int, unsigned int*) __asm__("BuildMips__8x_bitmapFiiiPUi");
unsigned int mipTints[] = {0xff000000, 0x22ff0000, 0xcc770000, 0x999900, 0xffff0000, 0xff00, 0xffffff00, 0x7700aa00};
}

static inline void ResetBitmap(PixelBitmap* bitmap) {
    bitmap->clut = 0;
    bitmap->pixels = 0;
    bitmap->field8 = 0;
    bitmap->clutSize = 0;
    bitmap->width = 0;
    bitmap->height = 0;
    bitmap->physWidth = 0;
    bitmap->physHeight = 0;
    bitmap->field18 = -1;
    bitmap->flags = 0;
    bitmap->mipCount = 0;
    bitmap->format = -1;
    bitmap->field1E = 0;
    bitmap->hasMipTable = 0;
}

static inline void KillBitmap(PixelBitmap* bitmap) {
    if ((bitmap->flags & 1) && bitmap->pixels != 0) mip_free(bitmap->pixels);
    bitmap->pixels = 0;
    if ((bitmap->flags & 2) && bitmap->clut != 0) mip_free(bitmap->clut);
    ResetBitmap(bitmap);
}

static inline PixelBitmap* NewBitmap() {
    PixelBitmap* bitmap = (PixelBitmap*)mip_alloc(32, lbl_80270F88, 0);
    x_memset__FPvii(bitmap, 0, 32);
    return bitmap;
}

static inline void SetupPalettedBitmap(PixelBitmap* bitmap, int format, int width, int height, int physWidth, int physHeight, char* pixels, int size, char* clut, int clutSize, int clutCount, int mips) {
    bitmap->format = (unsigned char)format;
    if (clut != 0) {
        bitmap->mipCount = clutCount - 1;
    } else {
        bitmap->mipCount = 0;
    }
    bitmap->width = width;
    bitmap->height = height;
    bitmap->physWidth = physWidth;
    bitmap->physHeight = physHeight;
    bitmap->pixels = pixels;
    bitmap->field8 = (void*)size;
    bitmap->clut = clut;
    bitmap->clutSize = clutSize;
    bitmap->field1E = 1;
    bitmap->flags |= 0x10;
    bitmap->hasMipTable = 0;
    if (bitmap->width <= 8 || bitmap->height <= 8) mips = 0;
    if (mips != 0) build_mips(bitmap, 0, 0, 0, 0);
}

static inline float MaxOf(float a, float b) { return a > b ? a : b; }

static inline float MinOf(float a, float b) { return a < b ? a : b; }

static inline void ColorToHsv(float r, float g, float b, float& h, float& s, float& v) {
    float high = MaxOf(MaxOf(r, g), b);
    float low = MinOf(MinOf(r, g), b);
    v = high;
    s = high != 0.0f ? (high - low) / high : 0.0f;
    if (s == 0.0f) {
        h = 0.0f;
    } else {
        float scale = 1.0f / (high - low);
        if (r == high) {
            h = (g - b) * scale;
        } else if (g == high) {
            h = 2.0f + (b - r) * scale;
        } else if (b == high) {
            h = 4.0f + (r - g) * scale;
        }
        h *= 1.0471976f;
        if (h < 0.0f) h += 6.2831855f;
    }
}

static inline void PutColor(int x, int y, const MipColor& color) { mip_put_pixel(x, y, &color, 0); }

static inline int FindColor(const MipColor& color, const void* palette, const void* hsv, int count) {
    return mip_find_color(&color, palette, hsv, count);
}

static inline void PutColorIndex(int x, int y, int index, int mip) {
    int* texel = &lbl_8030AC58;
    PixelBitmap* bitmap = (PixelBitmap*)lbl_8030AD20;
    int stride;
    if (bitmap->hasMipTable) {
        stride = ((MipLevel*)bitmap->pixels)[mip].width;
    } else {
        stride = bitmap->physWidth;
    }
    lbl_8030AC60 = index;
    *texel = x + y * stride;
    lbl_8030ACB0();
}

extern "C" {
// 0x80133140 (3448 bytes): BuildMips__8x_bitmapFiiiPUi — x_bitmap::BuildMips: allocate a level table plus
// levels 1..mips, resample each from the RGBA copy, optionally tint it, and write
// it back in the bitmap format (palette search when the format has a CLUT).
void BuildMips__8x_bitmapFiiiPUi(void* selfPtr, int mips, int align32, int tint, unsigned int* tints) {
    PixelBitmap* self = (PixelBitmap*)selfPtr;
    int w[16];
    int h[16];
    int size[16];
    int offsets[16];
    MipColor palette[256];
    MipHsv hsv[256];
    MipPixel pixel;
    if (self->width <= 8 || self->height <= 8) return;
    int last;
    int total;
    char* data;
    int hasClut = 1;
    if (self->clut == 0) hasClut = 0;
    int w0 = self->physWidth;
    int h0 = self->physHeight;
    w[0] = w0;
    h[0] = h0;
    if (align32 == 0) {
        size[0] = ((w0 * h0 * s_Format__8x_bitmap[self->format].indexBits) / 8 + 15) & ~15;
    } else {
        size[0] = ((w0 * h0 * s_Format__8x_bitmap[self->format].indexBits) / 8 + 31) & ~31;
    }
    last = mips;
    total = size[0];
    int i;
    for (i = 1; i <= mips; i++) {
        w[i] = w[i - 1] >> 1;
        h[i] = h[i - 1] >> 1;
        if (align32 == 0) {
            size[i] = ((w[i] * h[i] * s_Format__8x_bitmap[self->format].indexBits) / 8 + 15) & ~15;
        } else {
            size[i] = ((w[i] * h[i] * s_Format__8x_bitmap[self->format].indexBits) / 8 + 31) & ~31;
        }
        total += size[i];
        if (w[i] == 8 || h[i] == 8) {
            last = i;
            break;
        }
    }
    int tableSize = (last + 1) * sizeof(MipLevel);
    tableSize = (tableSize + 31) & ~31;
    total += tableSize;
    data = (char*)mip_alloc(total, lbl_80270F88, 0);
    if (hasClut) {
        fn_80132284(self, self, 0, 0, 0);
        for (i = 0; i <= (unsigned char)self->mipCount; i++) {
            palette[i] = mip_clut_color(i);
            ColorToHsv((float)palette[i].r, (float)palette[i].g, (float)palette[i].b, hsv[i].h, hsv[i].s, hsv[i].v);
        }
    }
    int offset = tableSize;
    char* full = (char*)mip_alloc(w0 * 4 * h0, lbl_80270F88, 0);
    PixelBitmap* rgba = NewBitmap();
    fn_8024B818(rgba, 42, w0, h0, 0, full, 0, 0, 0);
    fn_80132284(rgba, self, 0, 0, 0);
    for (int y = 0; y < h0; y++) {
        for (int x = 0; x < w0; x++) {
            mip_read_pixel(&pixel, x, y, 0);
            PutColor(x, y, pixel);
        }
    }
    PixelBitmap* from = NewBitmap();
    PixelBitmap* to = NewBitmap();
    for (i = 0; i <= last; i++) {
        offsets[i] = offset;
        if (i == 0) {
            x_memcpy_pointer(data + offset, self->pixels, size[i]);
            offset += size[i];
            continue;
        }
        unsigned int* buf = (unsigned int*)mip_alloc(w[i] * 4 * h[i], lbl_80270F88, 0);
        mip_resample(self, full, w[0], h[0], buf, w[i], h[i]);
        if (tint) {
            if (tints != 0) x_memcpy_pointer(mipTints, tints, 32);
            unsigned int tintColor = mipTints[i];
            int tr = tintColor >> 24, tg = (tintColor >> 16) & 0xff, tb = (tintColor >> 8) & 0xff;
            for (int y = 0; y < h[i]; y++) {
                for (int x = 0; x < w[i]; x++) {
                    unsigned int texel = buf[y * w[i] + x];
                    int r = texel >> 24, g = (texel >> 16) & 0xff, b = (texel >> 8) & 0xff;
                    unsigned int a = texel & 0xffff;
                    if (tints == 0) {
                        if (i <= 7) {
                            r = (r + tr * 7) / 8;
                            g = (g + tg * 7) / 8;
                            b = (b + tb * 7) / 8;
                            buf[y * w[i] + x] = (r << 24) | (g << 16) | (b << 8) | a;
                        }
                    } else if ((unsigned int)(i - 1) <= 6) {
                        buf[y * w[i] + x] = (tr << 24) | (tg << 16) | (tb << 8) | a;
                    }
                }
            }
        }
        if (hasClut) {
            SetupPalettedBitmap(from, 42, w[i], h[i], w[i], h[i], (char*)buf, w[i] * 4 * h[i], self->clut, self->clutSize, (unsigned char)self->mipCount + 1, 0);
            SetupPalettedBitmap(to, self->format, w[i], h[i], w[i], h[i], data + offsets[i], size[i], self->clut, self->clutSize, (unsigned char)self->mipCount + 1, 0);
            fn_80132284(to, from, 0, 0, 0);
            for (int y = 0; y < h[i]; y++) {
                for (int x = 0; x < w[i]; x++) {
                    mip_read_pixel(&pixel, x, y, 0);
                    PutColorIndex(x, y, FindColor(pixel, palette, hsv, (unsigned char)self->mipCount + 1), 0);
                }
            }
        } else {
            fn_8024B818(from, 42, w[i], h[i], 0, buf, 0, 0, hasClut);
            fn_8024B818(to, self->format, w[i], h[i], 0, data + offsets[i], 0, 0, hasClut);
            fn_80132284(to, from, 0, 0, 0);
            for (int y = 0; y < h[i]; y++) {
                for (int x = 0; x < w[i]; x++) {
                    mip_read_pixel(&pixel, x, y, 0);
                    PutColor(x, y, pixel);
                }
            }
        }
        mip_free(buf);
        KillBitmap(from);
        KillBitmap(to);
        offset += size[i];
    }
    KillBitmap(rgba);
    mip_free(rgba);
    mip_free(from);
    mip_free(to);
    mip_free(full);
    if (self->flags & 1) mip_free(self->pixels);
    self->field8 = (void*)total;
    self->pixels = data;
    self->hasMipTable = last;
    for (i = 0; i <= last; i++) {
        ((MipLevel*)data)[i].offset = offsets[i];
        ((MipLevel*)data)[i].width = w[i];
        ((MipLevel*)data)[i].height = h[i];
    }
}

// 0x80133EB8 (460 bytes): fn_80133EB8 — box-filter RGBA mipmap downsampler.
void fn_80133EB8(void* self, const unsigned int* src, int srcW, int srcH, unsigned int* dst, int dstW, int dstH) {
    (void)self;
    int scaleY = srcH / dstH;
    int scaleX = srcW / dstW;
    int blockArea = scaleX * scaleY;
    for (int y = 0; y < dstH; y++) {
        int srcY = y * scaleY;
        int a, b, g, r;
        for (int x = 0; x < dstW; x++) {
            const unsigned int* block = src + (srcW * srcY + x * scaleX);
            int punchThrough = 1;
            int nOpaque = 0;
            int bSum = 0;
            int gSum = 0;
            int rSum = 0;
            int nZero = 0;
            int bZero = 0;
            int gZero = 0;
            int rZero = 0;
            int aSum = 0;
            for (int sy = 0; sy < scaleY; sy++) {
                for (int sx = 0; sx < scaleX; sx++) {
                    unsigned int px = block[sy * srcW + sx];
                    a = px >> 24;
                    r = (px >> 16) & 0xFF;
                    g = (px >> 8) & 0xFF;
                    b = px & 0xFF;
                    aSum += a;
                    if (a > 0 && a < 255) {
                        punchThrough = 0;
                    }
                    if (a != 0) {
                        rSum += r;
                        gSum += g;
                        bSum += b;
                        nOpaque++;
                    } else {
                        rZero += r;
                        gZero += g;
                        bZero += b;
                        nZero++;
                    }
                }
            }
            a = aSum / blockArea;
            if (punchThrough) {
                if (a > 127) {
                    a = 255;
                    r = rSum / nOpaque;
                    g = gSum / nOpaque;
                    b = bSum / nOpaque;
                } else {
                    a = 0;
                    r = rZero / nZero;
                    g = gZero / nZero;
                    b = bZero / nZero;
                }
            } else {
                r = rSum / nOpaque;
                g = gSum / nOpaque;
                b = bSum / nOpaque;
            }
            dst[y * dstW + x] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }
}
extern void __dt__8CPosTypeFv(void*);
extern void Reset__8x_bitmapFv(void*);

// 0x80134084 (120 bytes): __dt__8x_bitmapFv
void __dt__8x_bitmapFv(void* self, int flag) {
    if ((*(unsigned short*)((char*)self + 26) & 1) != 0) {
        __dt__8CPosTypeFv(*(void**)((char*)self + 4));
    }
    if ((*(unsigned short*)((char*)self + 26) & 2) != 0
        && *(int*)((char*)self + 12) > 0) {
        __dt__8CPosTypeFv(*(void**)self);
    }
    Reset__8x_bitmapFv(self);
    if ((flag & 1) != 0) {
        __builtin_delete(self);
    }
}

// 0x801340FC (236 bytes): x_bitmap::SetupBitmap — retail :: name via safe-name
// wrapper + sym_fixups rename.
void safe_x_bitmap_setup_bitmap(void* selfPtr, int fmt, int w, int h, int pw, int ph, int flag1, void* dataPtr,
                                int arg9, int flag2, int arg11, int clutSize, int clutCount, int mipCount) {
    char* self = (char*)selfPtr;
    *(unsigned char*)(self + 0x1d) = (unsigned char)fmt;
    if (clutSize != 0) {
        *(unsigned char*)(self + 0x1c) = (unsigned char)(clutCount - 1);
    } else {
        *(unsigned char*)(self + 0x1c) = 0;
    }
    *(short*)(self + 0x10) = (short)w;
    *(short*)(self + 0x12) = (short)h;
    *(short*)(self + 0x14) = (short)pw;
    *(short*)(self + 0x16) = (short)ph;
    *(int*)(self + 0x0) = clutSize;
    *(int*)(self + 0x4) = arg9;
    *(void**)(self + 0x8) = dataPtr;
    *(int*)(self + 0xc) = arg11;
    *(unsigned char*)(self + 0x1e) = 1;
    if (flag1 != 0) {
        *(unsigned short*)(self + 0x1a) |= 1;
    }
    if (flag2 != 0) {
        *(unsigned short*)(self + 0x1a) |= 2;
    }
    *(unsigned char*)(self + 0x1f) = 0;
    *(unsigned short*)(self + 0x1a) |= 0x10;
    if (*(short*)(self + 0x10) <= 8 || *(short*)(self + 0x12) <= 8) {
        mipCount = 0;
    }
    if (mipCount != 0) {
        BuildMips__8x_bitmapFiiiPUi(selfPtr, mipCount, 0, 0, 0);
    }
}

// 0x801341E8 (76 bytes): SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii
// — x_bitmap::SetupRenderTargetBitmap(format, width, height): format byte at
// 0x1d, width/height halfwords at 0x10/0x14 and 0x12/0x16, flags |= 0x10 at
// 0x1a, byte 0x1e = 1, bytes 0x1c/0x1f = 0, and the four word fields cleared.
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(
        void* self, int format, int width, int height) {
    char* p = (char*)self;
    unsigned short flags = *(unsigned short*)(p + 0x1a);
    flags |= 0x10;
    int* w = (int*)p;
    *(unsigned short*)(p + 0x10) = width;
    *(unsigned short*)(p + 0x12) = height;
    p[0x1d] = format;
    p[0x1c] = 0;
    *(unsigned short*)(p + 0x14) = width;
    *(unsigned short*)(p + 0x16) = height;
    p[0x1e] = 1;
    *(unsigned short*)(p + 0x1a) = flags;
    w[1] = 0;
    w[2] = 0;
    w[0] = 0;
    w[3] = 0;
    p[0x1f] = 0;
}

// 0x80134234 (32 bytes): fn_80134234
void fn_80134234() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(unsigned char*)(base + lbl_8030AC34);
}

// 0x80134254 (36 bytes): fn_80134254
void fn_80134254() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(unsigned short*)(base + lbl_8030AC34 * 2);
}

// 0x80134278 (36 bytes): fn_80134278
void fn_80134278() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(int*)(base + lbl_8030AC34 * 4);
}

// 0x8013429C (68 bytes): fn_8013429C — pack the three bytes at
// lbl_8030AC38 + 3 * lbl_8030AC34 into the word lbl_8030AC3C (big-endian byte
// order: b0 << 16 | b1 << 8 | b2). lbl_8030AC34/38/3C are declared int in the
// fn_80134234 block above. The offset-plus-base address form makes ProDG emit
// retail's add r10,r9,r8 (off+base) and the lbzx/lbz pair.
void fn_8013429C() {
    unsigned int idx = (unsigned int)lbl_8030AC34;
    unsigned int off = idx * 3u;
    unsigned char* base = (unsigned char*)lbl_8030AC38;
    unsigned char* p = (unsigned char*)((int)off + (int)base);
    lbl_8030AC3C = (int)(((unsigned int)p[0] << 16)
        | ((unsigned int)p[1] << 8)
        | (unsigned int)p[2]);
}

// 0x801342E0 (92 bytes): fn_801342E0
void fn_801342E0() {
    int state = lbl_8030AC34;
    int v;
    if ((state & 1) != 0) {
        unsigned int base = lbl_8030AC38;
        v = *(unsigned char*)(base + (state >> 1)) & 0x0F;
    } else {
        unsigned int base = lbl_8030AC38;
        v = *(unsigned char*)(base + (state >> 1)) >> 4;
    }
    v <<= 4;
    lbl_8030AC3C = (v << 16) | (v << 8) | v;
}

// 0x8013433C (48 bytes): fn_8013433C — read byte b at [lbl_8030AC38 +
// lbl_8030AC34], store (b<<16)|(b<<8)|b to lbl_8030AC3C (byte-replicate).
// lbl_8030AC34/38/3C are declared int in the fn_80134234 block above.
void fn_8013433C() {
    unsigned int base = lbl_8030AC38;
    unsigned char b = *(unsigned char*)(base + lbl_8030AC34);
    lbl_8030AC3C = (b << 16) | (b << 8) | b;
}

// 0x8013436C (36 bytes): fn_8013436C — array[lbl_8030AC40] = the low half of lbl_8030AC48
// (halfword store at base+index*2; retail add r9,r9,r9; sthx).
void fn_8013436C() {
    unsigned int base = lbl_8030AC44;
    *(unsigned short*)(base + lbl_8030AC40 * 2) = (unsigned short)lbl_8030AC48;
}

// 0x80134390 (36 bytes): fn_80134390 — array[lbl_8030AC40] = lbl_8030AC48
// (word store at base+index*4; retail slwi r9,r9,2; stwx).
void fn_80134390() {
    unsigned int base = lbl_8030AC44;
    *(int*)(base + lbl_8030AC40 * 4) = lbl_8030AC48;
}

// 0x801343B4 (108 bytes): fn_801343B4
void fn_801343B4() {
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[0] = (lbl_8030AC48 & 0xFF0000) >> 16;
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[1] = (lbl_8030AC48 & 0xFF00) >> 8;
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[2] = *(unsigned char*)((char*)&lbl_8030AC48 + 3);
}

// 0x80134420 (40 bytes): fn_80134420 — read byte b at [lbl_8030AC50 +
// lbl_8030AC4C], store to lbl_8030AC54 then lbl_8030AC34. Referencing AC54
// first makes GCC materialize AC54->r7 / AC34->r11 (retail's assignment); the
// store scheduler then emits retail's AC34-first order. lbl_8030AC34/4C/54
// are declared int in the fn_80134234 block.
void fn_80134420() {
    unsigned int base = lbl_8030AC50;
    unsigned char b = *(unsigned char*)(base + lbl_8030AC4C);
    lbl_8030AC54 = b;
    lbl_8030AC34 = b;
}

// 0x80134448 (92 bytes): fn_80134448
void fn_80134448() {
    int state = lbl_8030AC4C;
    int* out = &lbl_8030AC54;
    int v;
    if ((state & 1) != 0) {
        unsigned int base = lbl_8030AC50;
        v = *(unsigned char*)(base + (state >> 1)) & 0x0F;
    } else {
        unsigned int base = lbl_8030AC50;
        v = *(unsigned char*)(base + (state >> 1)) >> 4;
    }
    *out = v;
    lbl_8030AC34 = lbl_8030AC54;
}

// 0x801344A4 (28 bytes): fn_801344A4
void fn_801344A4() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}

// 0x801344C0 (28 bytes): fn_801344C0
void fn_801344C0() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}

// 0x801344DC (28 bytes): fn_801344DC
void fn_801344DC() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}

// 0x801344F8 (32 bytes): fn_801344F8
void fn_801344F8() {
    const char* base = (const char*)(unsigned int)lbl_8030AC5C;
    *(unsigned char*)(base + lbl_8030AC58) = (unsigned char)lbl_8030AC60;
}

// 0x80134518 (96 bytes): fn_80134518
void fn_80134518() {
    int state = lbl_8030AC58;
    if ((state & 1) != 0) {
        unsigned char* p = (unsigned char*)lbl_8030AC5C + (state >> 1);
        *p = (unsigned char)((*p & 0xF0) | ((unsigned char)lbl_8030AC60 & 0x0F));
    } else {
        unsigned char* p = (unsigned char*)lbl_8030AC5C + (state >> 1);
        *p = (unsigned char)((*p & 0x0F) | (((unsigned char)lbl_8030AC60 & 0x0F) << 4));
    }
}

// 0x80134578 (32 bytes): fn_80134578
void fn_80134578(void* self, int value) {
    int field8 = *(int*)((char*)self + 8);
    int fieldC = *(int*)((char*)self + 0xc);
    *(int*)((char*)self + 4) = value;
    value = value + field8;
    if (fieldC <= 0) {
        return;
    }
    *(int*)self = value;
}

static inline void reset_bitmap_header(void* self) {
    char* s = (char*)self;
    *(int*)(s + 0) = 0;
    *(int*)(s + 4) = 0;
    *(int*)(s + 8) = 0;
    *(int*)(s + 12) = 0;
    *(short*)(s + 16) = 0;
    *(short*)(s + 18) = 0;
    *(short*)(s + 20) = 0;
    *(short*)(s + 22) = 0;
    *(short*)(s + 24) = -1;
    *(short*)(s + 26) = 0;
    *(signed char*)(s + 28) = 0;
    *(signed char*)(s + 29) = -1;
    *(signed char*)(s + 30) = 0;
    *(signed char*)(s + 31) = 0;
}

// 0x80134598 (72 bytes): Reset__8x_bitmapFv — x_bitmap::Reset: clear the four
// word fields (0x00-0x0c), the halfword fields 0x10-0x16 and 0x1a, the flag
// halfword 0x18 = -1, byte 0x1c = 0, 0x1d = -1, 0x1e = 0 and 0x1f = 0.
void Reset__8x_bitmapFv(void* self) {
    reset_bitmap_header(self);
}

// 0x801345E0 (172 bytes): KillBitmap__8x_bitmapFv — x_bitmap::Kill: free owned pixel/clut
// buffers via __dt__8CPosTypeFv and reset all header fields.
void KillBitmap__8x_bitmapFv(void* self) {
    char* s = (char*)self;
    if ((*(unsigned short*)(s + 26) & 1) && *(void**)(s + 4) != 0) {
        __dt__8CPosTypeFv(*(void**)(s + 4));
    }
    *(void**)(s + 4) = 0;
    if ((*(unsigned short*)(s + 26) & 2) && *(void**)s != 0) {
        __dt__8CPosTypeFv(*(void**)s);
    }
    reset_bitmap_header(self);
}

// 0x8013468C (108 bytes): Load__8x_bitmapFPv — x_bitmap::Load(const void*).
int Load__8x_bitmapFPv(void* self, char* arg) {
    if (self != arg) {
        x_memcpy_pointer(self, arg, 32);
    }
    arg += 32;
    *(void**)((char*)self + 4) = arg;
    arg += *(int*)((char*)self + 8);
    if (*(int*)((char*)self + 12) > 0) {
        *(void**)self = arg;
    }
    *(unsigned short*)((char*)self + 26) &= 0x1FC;
    return 1;
}
extern void* fn_801386E4(void*, void*, void*);

struct BitmapFile {
    void* clut;
    void* pixels;
    int pixelSize;
    int clutSize;
};

static inline void* bitmap_alloc(int size) {
    return fn_801386E4((void*)size, (void*)lbl_80270F88, 0);
}

// 0x801346F8 (184 bytes): fn_801346F8 — x_bitmap::Load: read 32-byte header
// via _STDIO_Read, allocate and read pixel buffer (+4/+8) and optional clut
// buffer (+0/+12).
int fn_801346F8(void* self, void* file) {
    BitmapFile* bitmap = (BitmapFile*)self;
    _STDIO_Read(file, bitmap, 32);
    _STDIO_Read(file, bitmap->pixels = bitmap_alloc(bitmap->pixelSize), bitmap->pixelSize);
    if (bitmap->clutSize > 0) {
        _STDIO_Read(file, bitmap->clut = bitmap_alloc(bitmap->clutSize), bitmap->clutSize);
    }
    return 1;
}
}

// The variables of this file
extern "C" {
int lbl_8030AC2C;
int lbl_8030AC30;
int lbl_8030AC34;
int lbl_8030AC38;
int lbl_8030AC3C;
int lbl_8030AC40;
int lbl_8030AC44;
int lbl_8030AC48;
int lbl_8030AC4C;
int lbl_8030AC50;
int lbl_8030AC54;
int lbl_8030AC58;
int lbl_8030AC5C;
int lbl_8030AC60;
unsigned int lbl_8030AC64;
unsigned int lbl_8030AC68;
unsigned int lbl_8030AC6C;
unsigned int lbl_8030AC70;
unsigned int lbl_8030AC74;
unsigned int lbl_8030AC78;
unsigned int lbl_8030AC7C;
unsigned int lbl_8030AC80;
int lbl_8030AC84;
int lbl_8030AC88;
int lbl_8030AC8C;
int lbl_8030AC90;
int lbl_8030AC94;
int lbl_8030AC98;
int lbl_8030AC9C;
int lbl_8030ACA0;
void (*lbl_8030ACA4)();
void (*lbl_8030ACA8)();
void (*lbl_8030ACAC)();
void (*lbl_8030ACB0)();
PixelFormatInfo lbl_8030ACB4;
PixelFormatInfo lbl_8030ACE8;
char* lbl_8030AD1C;
char* lbl_8030AD20;
}
