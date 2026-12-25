// Vexx (GJXP51) - front-end splash screen
// Range: 0x8003F964 - 0x8003FAC8 (356 bytes, 1 function)
extern "C" {
void* __nw__FUi(unsigned int);
// 0x8003F964 (356 bytes): fn_8003F964
extern void* (*_STDIO_Open)(char*, const char*);
extern void (*_STDIO_Close)(void*);
extern char lbl_80259268[];
extern const char lbl_80259294[];
void Reset__8x_bitmapFv(void*);
void fn_801346F8(void*, void*);
void fn_8000D15C(void*);
void fn_80005288();
void fn_80006164();
void DRAW_SetMode__FUi(unsigned);
void ENG_SetFogLocked__Fi(int);
void fn_8000D1D4(void*);
struct Color { unsigned char r, g, b, a; };
void fn_80013E24(const Color&, float, float, float, float, float);
void fn_80006174();
void __dt__8x_bitmapFv(void*, int);
inline void setWhite(Color* color, int channel) {
    color->a = channel;
    color->r = channel;
    color->g = channel;
    color->b = channel;
}

inline void drawSplash(void* bitmap, Color& white) {
    Color* color = &white;
    fn_80006164();
    DRAW_SetMode__FUi(0x55555333);
    ENG_SetFogLocked__Fi((int)bitmap);
    fn_8000D1D4(bitmap);
    setWhite(color, -1);
    fn_80013E24(*color, 0.0f, 0.0f, 0.0f, 640.0f, 480.0f);
    fn_80006174();
}

void fn_8003F964() {
    // Load the front-end splash image and draw it to both buffers.
    void* file = _STDIO_Open(lbl_80259268, lbl_80259294);
    void* bitmap = __nw__FUi(32);
    Reset__8x_bitmapFv(bitmap);
    if (file) {
        if (bitmap) {
            Color white;
            fn_801346F8(bitmap, file);
            fn_8000D15C(bitmap);
            fn_80005288();
            drawSplash(bitmap, white);
            fn_80005288();
            drawSplash(bitmap, white);
            fn_80005288();
        }
        _STDIO_Close(file);
    }
    if (bitmap)
        __dt__8x_bitmapFv(bitmap, 3);
}
}
