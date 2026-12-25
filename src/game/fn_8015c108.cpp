// Vexx (GJXP51) - Span Area 1: fn_8015c108
// Address: 0x8015C108 - 0x8015C384 (size 0x27C)
// Symbol: fn_8015C108
// Callee PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters = CFont::PrintString(const char*, const CFont::CPrintParameters&)
// (PS2 name suggestion, high confidence).
// Draws `str` right-to-left twice: a black drop shadow offset by 2*scale,
// then the white text, with the alpha byte taken from `alpha`.
//
// Build note: retail needs -mps-float (frame 304 = 10 saved FPRs x 16 bytes).
// Status: MATCHED 159/159. Hoisting `const char* end = str + len;` before
// `(float)len` puts REG_DEAD(len) on xoris before sched1, dropping its
// INSN_REG_WEIGHT below floatsidf2_loadaddr so xoris separates load2 and loadaddr3.

struct Color {
    signed char r, g, b, a;
    void Set(signed char r_, signed char g_, signed char b_, signed char a_) { a = a_; r = r_; g = g_; b = b_; }
};

struct PrintParams {
    int flags;       // 0
    float x;         // 4
    float y;         // 8
    char pad0c[4];   // 12
    Color color;     // 16
    float scaleX;    // 20
    float scaleY;    // 24
    char pad1c[20];  // 28
    void* viewData;  // 48
    char pad34[12];  // 52
};

struct CharStr {
    unsigned short c : 8;
    unsigned short term : 8;
};

extern "C" {
extern void* _g_Game;
int ScreenWidth__5CGameCFv(void*);
int ScreenHeight__5CGameCFv(void*);
int x_strlen__FPCc(const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(void*, CharStr*, PrintParams*);

void fn_8015C108(char* self, const char* str, void* viewData, float scaleX, float scaleY, float posX, float posY, float alpha) {
    char* game = (char*)_g_Game;
    void* font = *(void**)(*(char**)(*(char**)(game + 164) + 4) + 4);

    int len = x_strlen__FPCc(str);
    const char* end = str + len;
    float scrW = (float)ScreenWidth__5CGameCFv(_g_Game);
    float scrH = (float)ScreenHeight__5CGameCFv(_g_Game);

    float sx = scaleX * scrW / 640.0f;
    float sy = scaleY * scrH / 480.0f;

    float spacing = *(float*)(self + 120) * sx * 0.7f;
    float startX = posX * scrW + ((float)len - 2.0f) * spacing * 0.5f;
    float startY = posY * scrH;

    PrintParams params;
    Color col;
    CharStr cs;

    params.flags = 37;
    params.viewData = viewData;
    params.scaleX = sx;
    params.scaleY = sy;
    cs.term = 0;

    float shadowX = sx + sx;
    float shadowY = sy + sy;

    for (int pass = 1; pass <= 2; ++pass) {
        float x = startX;
        if (pass == 1) {
            col.Set(0, 0, 0, -1);
        } else {
            col.Set(-1, -1, -1, -1);
        }
        params.color = col;
        unsigned char ab = (unsigned char)(alpha * 255.99f);
        params.color.a = ab;

        for (const char* p = end - 1; p >= str; --p) {
            unsigned char ch = *p;
            if (ch != ' ') {
                cs.c = ch;
                params.x = x;
                params.y = startY;
                if (pass == 1) {
                    params.x += shadowX;
                    params.y += shadowY;
                }
                PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, &cs, &params);
            }
            x -= spacing;
        }
    }
}
}


// Per-TU copy of a shared header string (223 copies in retail); owning it keeps the unit's .rodata contiguous.
extern const char lbl_80275388[] = "Blocking on an async load for CRC=%x.\n";
