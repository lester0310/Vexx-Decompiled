// Vexx (GJXP51) - front-end splash screen
// Range: 0x8003F964 - 0x8003FAC8 (356 bytes, 1 function)
extern "C" {
void* __nw__FUi(unsigned int);
// No code of the game reads these
extern "C" {
extern const char lbl_802591A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802591CC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802591E8[] = "Filename not saved in release builds.";
extern const char lbl_80259210[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

// 0x8003F964 (356 bytes): ShowSplashScreen__Fv
extern void* (*_STDIO_Open)(char*, const char*);
extern void (*_STDIO_Close)(void*);
void Reset__8x_bitmapFv(void*);
void Load__8x_bitmapFPUi(void*, void*);
void VRAM_Register__FR8x_bitmap(void*);
void ENG_PageFlip__Fv();
void ENG_BeginRenderMode__Fv();
void DRAW_SetMode__FUi(unsigned);
void ENG_SetFogLocked__Fi(int);
void VRAM_Activate__FRC8x_bitmap(void*);
struct Color { unsigned char r, g, b, a; };
void DRAW_Sprite__FRC5colorfffff(const Color&, float, float, float, float, float);
void ENG_EndRenderMode__Fv();
void __dt__8x_bitmapFv(void*, int);
inline void setWhite(Color* color, int channel) {
    color->a = channel;
    color->r = channel;
    color->g = channel;
    color->b = channel;
}

inline void drawSplash(void* bitmap, Color& white) {
    Color* color = &white;
    ENG_BeginRenderMode__Fv();
    DRAW_SetMode__FUi(0x55555333);
    ENG_SetFogLocked__Fi((int)bitmap);
    VRAM_Activate__FRC8x_bitmap(bitmap);
    setWhite(color, -1);
    DRAW_Sprite__FRC5colorfffff(*color, 0.0f, 0.0f, 0.0f, 640.0f, 480.0f);
    ENG_EndRenderMode__Fv();
}

// Name INFERRED (not recovered): describes what the code does.
void ShowSplashScreen__Fv() {
    // Load the front-end splash image and draw it to both buffers.
    void* file = _STDIO_Open("Data\\Textures\\FrontEnd\\SplashScreen.tgax", "rb");
    void* bitmap = __nw__FUi(32);
    Reset__8x_bitmapFv(bitmap);
    if (file) {
        if (bitmap) {
            Color white;
            Load__8x_bitmapFPUi(bitmap, file);
            VRAM_Register__FR8x_bitmap(bitmap);
            ENG_PageFlip__Fv();
            drawSplash(bitmap, white);
            ENG_PageFlip__Fv();
            drawSplash(bitmap, white);
            ENG_PageFlip__Fv();
        }
        _STDIO_Close(file);
    }
    if (bitmap)
        __dt__8x_bitmapFv(bitmap, 3);
}
}
