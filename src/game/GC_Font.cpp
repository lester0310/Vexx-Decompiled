// GameCube debug font: draws text from a bitmap of glyphs (0x800063A8 - 0x80006DD4)

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80257F00[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80257F2C[] = "OS HALTED in DebugHalt()\n";
}

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
typedef double f64;
typedef int xbool;

#define FONT_VERSION 4
#define FONT_BITMAP_SIZE 256
#define FONT_BITMAP_COLORS 2

struct x_bitmap {
    enum format { FMT_FONT = 24 };
    enum flags { FLAG_40 = 0x40 };

    u8* m_pClut;        // 0x00
    u8* m_pPixel;       // 0x04
    s32 m_DataSize;     // 0x08
    s32 m_ClutSize;     // 0x0C
    s16 m_Width;        // 0x10
    s16 m_Height;       // 0x12
    s16 m_PhysicalWidth;    // 0x14
    s16 m_PhysicalHeight;   // 0x16
    s16 m_VRAMID;       // 0x18
    u16 m_Flags;        // 0x1A
    u8 m_LastColor;     // 0x1C
    s8 m_Format;        // 0x1D
    u8 unknown1E;
    s8 m_NMips;         // 0x1F

    x_bitmap() { Reset(); }
    ~x_bitmap();
    void Reset() __asm__("Reset__8x_bitmapFv");
    void Kill() __asm__("KillBitmap__8x_bitmapFv");
};

struct BitmapFormatInfo {
    s32 unknown0[2];
    s32 BPP;            // 0x08: bits for each pixel
    s32 BPC;            // 0x0C: bits for each color
    s32 unknown10[9];
};

struct xcolor {
    u8 R, G, B, A;

    xcolor(u8 r, u8 g, u8 b, u8 a)
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
};

struct matrix4 {
    f32 M[4][4];
};

// One character: its place in the bitmap and the spaces around it
struct font_glyph {
    f32 U0, V0;         // 0x00
    f32 U1, V1;         // 0x08
    s16 A;              // 0x10: space before the character
    s16 B;              // 0x12: width of the character
    s16 C;              // 0x14: space after the character
};

extern "C" {
extern const BitmapFormatInfo s_FormatInfo[] __asm__("s_Format__8x_bitmap");
extern u8 s_FontPixels[] __asm__("lbl_8028B4E0");
extern u16 s_FontClut[16] __asm__("lbl_8029B4E0");
extern u32 s_FontData[] __asm__("lbl_8029B500");

// 0x8029B4E0: the two colours of the font, transparent and white. The hardware wants a multiple of 32 bytes.
u16 s_FontClut[16] __attribute__((aligned(32))) = {0x0000, 0xFFFF};

void SetupBitmap(x_bitmap*, s32 format, s32 width, s32 height, s32 physicalWidth, s32 physicalHeight, xbool dataOwned,
                 s32 dataSize, u8* pPixel, xbool clutOwned, s32 clutSize, u8* pClut, s32 nColors, s32 nMips)
    __asm__("safe_x_bitmap_setup_bitmap");
void VRAM_Register(x_bitmap*) __asm__("VRAM_Register__FR8x_bitmap");
void VRAM_UnRegister(x_bitmap*) __asm__("VRAM_UnRegister__FR8x_bitmap");
void VRAM_Activate(x_bitmap*, s32 stage) __asm__("VRAM_ActivateStage__FRC8x_bitmapi");
void VRAM_Deactivate(s32 stage) __asm__("VRAM_DeactivateStage__Fi");

void ENG_GetProjection(matrix4*) __asm__("ENG_GetProjection__FR7matrix4");
void ENG_GetViewport(s32&, s32&, s32&, s32&) __asm__("ENG_GetViewport__FRiRiRiRi");
void ENG_SetViewport(s32, s32, s32, s32) __asm__("ENG_SetViewport__Fiiii");
void ENG_Get2DClipArea(s32&, s32&, s32&, s32&);
void ENG_Set2DClipArea(s32, s32, s32, s32) __asm__("ENG_Set2DClipArea__Fiiii");

void GXClearVtxDesc(void) __asm__("GXClearVtxDesc");
void GXSetVtxDesc(int attribute, int type) __asm__("GXSetVtxDesc");
void GXSetVtxAttrFmt(int format, int attribute, int count, int type, u8 fraction) __asm__("GXSetVtxAttrFmt");
void GXSetTexCoordGen2(int, int, int, u32, u8, u32) __asm__("GXSetTexCoordGen2");
void GXSetNumTexGens(u8) __asm__("GXSetNumTexGens");
void GXFlush(void) __asm__("GXFlush");
void GXBegin(int primitive, int format, u16 count) __asm__("GXBegin");
void GXSetCullMode(int) __asm__("GXSetCullMode");
void GXSetNumChans(u8) __asm__("GXSetNumChans");
void GXSetChanCtrl(int, u8, int, int, u32, int, int) __asm__("GXSetChanCtrl");
void GXSetTevOp(int stage, int mode) __asm__("GXSetTevOp");
void GXSetAlphaCompare(int, u8, int, int, u8) __asm__("GXSetAlphaCompare");
void GXSetTevOrder(int stage, int coordinate, int map, int color) __asm__("GXSetTevOrder");
void GXSetNumTevStages(u8) __asm__("GXSetNumTevStages");
void GXSetBlendMode(int, int, int, int) __asm__("GXSetBlendMode");
void GXSetColorUpdate(u8) __asm__("GXSetColorUpdate");
void GXSetAlphaUpdate(u8) __asm__("GXSetAlphaUpdate");
void GXSetZMode(u8, int, u8) __asm__("GXSetZMode");
void GXSetZCompLoc(u8) __asm__("GXSetZCompLoc");
void GXSetProjection(const matrix4*, int type) __asm__("GXSetProjection");
void GXLoadPosMtxImm(f32 m[3][4], u32 id) __asm__("GXLoadPosMtxImm");
void GXLoadNrmMtxImm(f32 m[3][4], u32 id) __asm__("GXLoadNrmMtxImm");
void GXSetCurrentMtx(u32 id) __asm__("GXSetCurrentMtx");
void PSMTXIdentity(f32 m[3][4]) __asm__("PSMTXIdentity");
void C_MTXOrtho(matrix4*, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ) __asm__("C_MTXOrtho");
}

void ENG_GetResolution(s32& width, s32& height) __asm__("ENG_GetResolution__FRiRi");
int x_printf(const char* format, ...);

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned char u8;
    float f32;
};
extern volatile PPCWGPipe GXWGFifo;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a)
{
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

static x_bitmap s_Bitmap;
static u32 s_RowHeight;
static u32 s_BitmapWidth;
static u32 s_BitmapHeight;
static s8 s_FirstChar;
static s8 s_DefaultChar;
static u32 s_NGlyphs;
static font_glyph* s_pGlyphs;
static matrix4 s_Projection;
static s32 s_ViewportL, s_ViewportT, s_ViewportR, s_ViewportB;
static s32 s_ClipL, s_ClipT, s_ClipR, s_ClipB;

// Give a bitmap pixels and a palette that are linked into the game
static inline void SetupStaticBitmap(x_bitmap& bitmap, s32 format, s32 width, s32 height, s32 physicalWidth,
                                     s32 physicalHeight, xbool owned, u8* pPixel, u8* pClut, s32 nColors)
{
    SetupBitmap(&bitmap, format, width, height, physicalWidth, physicalHeight, owned,
                width * height * s_FormatInfo[format].BPP / 8, pPixel, owned,
                nColors * s_FormatInfo[format].BPC / 8, pClut, nColors, 0);
}

extern "C" {

// 0x800063A8: set up the font bitmap and read the header of the glyph data
// Name INFERRED (not recovered): describes what the code does.
xbool FONT_InitModule__Fv(void)
{
    SetupStaticBitmap(s_Bitmap, x_bitmap::FMT_FONT, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE,
                      0, s_FontPixels, (u8*)s_FontClut, FONT_BITMAP_COLORS);
    s_Bitmap.m_Flags |= x_bitmap::FLAG_40;
    VRAM_Register(&s_Bitmap);

    u32* pData = s_FontData;
    u32 version = *pData++;
    s_RowHeight = *pData++;
    s_BitmapWidth = *pData++;
    s_BitmapHeight = *pData++;
    pData++;                            // number of characters
    if (version != FONT_VERSION)
    {
        x_printf("Font: Incorrect version number on font glyph data!\n");
        return 0;
    }
    s8* pChars = (s8*)pData;
    s_FirstChar = *pChars++;
    s_DefaultChar = *pChars++;
    pChars += 2;
    pData = (u32*)pChars;
    s_NGlyphs = *pData++;
    s_pGlyphs = (font_glyph*)pData;
    return 1;
}

// 0x800064F4: save the view and set up the GX state to draw text
// Name INFERRED (not recovered): describes what the code does.
void FONT_BeginRender__Fv(void)
{
    matrix4 ortho;
    f32 identity[3][4];
    s32 width, height;

    VRAM_Activate(&s_Bitmap, 0);
    GXSetCullMode(0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 7, 1);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);

    ENG_GetProjection(&s_Projection);
    ENG_GetResolution(width, height);
    ENG_GetViewport(s_ViewportL, s_ViewportT, s_ViewportR, s_ViewportB);
    ENG_SetViewport(0, 0, width, height);
    ENG_Get2DClipArea(s_ClipL, s_ClipT, s_ClipR, s_ClipB);
    ENG_Set2DClipArea(0, 0, width, height);

    C_MTXOrtho(&ortho, 0.0f, height - 1, 0.0f, width - 1, 0.0f, 1.0f);
    GXSetProjection(&ortho, 1);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 15);
    GXLoadNrmMtxImm(identity, 15);
    GXSetCurrentMtx(15);

    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXSetVtxAttrFmt(7, 13, 1, 4, 0);
}

// 0x80006798: draw a string in one color
// Name INFERRED (not recovered): describes what the code does.
void FONT_Render__FPCcii5color(const char* pString, s32 xPos, s32 yPos, xcolor color)
{
    f32 x = xPos;
    f32 y = yPos;

    while (*pString)
    {
        s32 c = (u8)*pString++;
        if (c == '\n')
        {
            x = xPos;
            y += s_RowHeight;
        }
        if (c < s_FirstChar)
            continue;

        const font_glyph& glyph = s_pGlyphs[c - s_FirstChar];
        x += glyph.A;
        f32 x0 = x - 0.5f;
        f32 y0 = y - 0.5f;
        f32 x1 = x0 + (glyph.B + 1.0f);
        f32 y1 = y0 + (s_RowHeight + 1.0f);
        x += glyph.C;
        f32 u0 = glyph.U0 * (s_BitmapWidth - 1) / s_BitmapWidth;
        f32 u1 = glyph.U1 * (s_BitmapWidth - 1) / s_BitmapWidth;
        f32 v0 = glyph.V0 * (s_BitmapHeight - 1) / s_BitmapHeight;
        f32 v1 = glyph.V1 * (s_BitmapHeight - 1) / s_BitmapHeight;

        GXBegin(128, 7, 4);
        GXPosition3f32(x0, y0, 0.0f);
        GXColor4u8(color.R, color.G, color.B, color.A);
        GXTexCoord2f32(u0, v0);
        GXPosition3f32(x1, y0, 0.0f);
        GXColor4u8(color.R, color.G, color.B, color.A);
        GXTexCoord2f32(u1, v0);
        GXPosition3f32(x1, y1, 0.0f);
        GXColor4u8(color.R, color.G, color.B, color.A);
        GXTexCoord2f32(u1, v1);
        GXPosition3f32(x0, y1, 0.0f);
        GXColor4u8(color.R, color.G, color.B, color.A);
        GXTexCoord2f32(u0, v1);
    }
    GXFlush();
}

}

// Constants of a function that the original linker dropped as unused: the same set that FONT_Render__FPCcii5color has.
extern const f64 lbl_80257FB0[2] = { 4503601774854144.0, 4503599627370496.0 };     // signed and unsigned bias
extern const f32 lbl_80257FC0[3] = { 0.5f, 1.0f, 0.0f };

// The functions from here to the end are inline functions that retail emits between the static initializer
// (0x80006B2C) and its two stubs. The pragmas make this file their home, so they are normal globals.
#pragma implementation
#pragma interface
extern "C" {

// 0x80006B80: free the font bitmap
// Name INFERRED (not recovered): describes what the code does.
inline void FONT_KillModule__Fv(void)
{
    VRAM_UnRegister(&s_Bitmap);
    s_Bitmap.Kill();
}

// 0x80006BB8: restore the view that FONT_BeginRender__Fv saved
// Name INFERRED (not recovered): describes what the code does.
inline void FONT_EndRender__Fv(void)
{
    GXSetProjection(&s_Projection, 0);
    ENG_SetViewport(s_ViewportL, s_ViewportT, s_ViewportR, s_ViewportB);
    ENG_Set2DClipArea(s_ClipL, s_ClipT, s_ClipR, s_ClipB);
    VRAM_Deactivate(0);
}

// 0x80006C34: width of a string
// Name INFERRED (not recovered): describes what the code does.
inline s32 FONT_GetTextWidth__FPCc(const char* pString)
{
    f32 width = 0.0f;
    while (*pString)
    {
        s32 c = (u8)*pString++;
        if (c < s_FirstChar)
            continue;
        const font_glyph& glyph = s_pGlyphs[c - s_FirstChar];
        width += glyph.A;
        width += glyph.C;
    }
    return (s32)width;
}

// 0x80006CF0: draw a yellow string with a shadow
// Name INFERRED (not recovered): describes what the code does.
inline void FONT_RenderText__FiiPCc(s32 x, s32 y, const char* pString)
{
    FONT_Render__FPCcii5color(pString, x + 2, y + 2, xcolor(0, 0, 0, 180));
    FONT_Render__FPCcii5color(pString, x, y, xcolor(255, 220, 0, 255));
}

}
