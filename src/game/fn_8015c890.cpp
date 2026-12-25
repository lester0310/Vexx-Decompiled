// Vexx (GJXP51) - 0x8015C890 - 0x8015CB8C (size 0x2FC)
//
// Draws a string right to left with a drop shadow (a black pass, then a white
// outlined pass), centred on the given position.
// Built with -mps-float. Owns .rodata 0x80275460-0x80275480, so the float
// constants must stay literals.

struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) { a = a_; r = r_; g = g_; b = b_; }
};

struct CTextParams {
    int m_flags;       // 0
    float m_x;         // 4
    float m_y;         // 8
    int m_0C;
    Color m_color;     // 16
    float m_scaleX;    // 20
    float m_scaleY;    // 24
    char pad1C[48 - 28];
    void* m_font;      // 48
    Color m_edge;      // 52
    int m_hasEdge;     // 56
    int m_3C;

    CTextParams() { m_flags = 37; }
    void SetScale(float x, float y) {
        m_scaleX = x;
        m_scaleY = y;
        m_flags |= 4;
    }
    void SetFont(void* font) {
        m_font = font;
        m_flags |= 32;
    }
    void SetColor(const Color& color) {
        m_color = color;
        m_flags |= 1;
    }
    void SetEdge(const Color& color) {
        m_edge = color;
        m_hasEdge = 1;
        m_flags |= 64;
    }
    void ClearEdge() {
        m_hasEdge = 0;
        m_flags &= ~64;
    }
};

struct CFontManager;
struct CFonts {
    int m_0;
    CFontManager* m_manager; // 4
};
struct CRenderer {
    int m_0;
    CFonts* m_fonts; // 4
};
struct CGame {
    char pad0[164];
    CRenderer* m_renderer; // 164
};
extern CGame* _g_Game;

struct CWidget {
    char pad0[128];
    float m_glyphWidth; // 128
};

extern "C" {
int x_strlen__FPCc(const char*);
int ScreenWidth__5CGameCFv(const CGame*);
int ScreenHeight__5CGameCFv(const CGame*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFontManager*, const char*, const CTextParams&);
}

extern "C" void fn_8015C890(CWidget* self, const char* string, void* font, float scaleX, float scaleY, float x, float y, float alpha) {
    CFontManager* fonts = _g_Game->m_renderer->m_fonts->m_manager;
    int length = x_strlen__FPCc(string);
    float width = ScreenWidth__5CGameCFv(_g_Game);
    float height = ScreenHeight__5CGameCFv(_g_Game);
    float sx = scaleX * width / 640.0f;
    float sy = scaleY * height / 480.0f;
    float advance = self->m_glyphWidth * sx * 0.7f;
    x = x * width;
    float startX = x + (length - 2.0f) * advance * 0.5f;
    float top = y * height;
    CTextParams params;
    params.SetScale(sx, sy);
    params.SetFont(font);
    float shadowX = sx + sx;
    float shadowY = sy + sy;
    const char* end = string + length;
    char text[2];
    text[1] = 0;
    for (int pass = 1; pass <= 2; pass++) {
        float penX = startX;
        if (pass == 1) {
            params.SetColor(Color(0, 0, 0));
            params.ClearEdge();
        } else {
            params.SetColor(Color(255, 255, 255));
            params.SetEdge(Color(250, 200, 10));
        }
        params.m_edge.a = params.m_color.a = (unsigned char)(alpha * 255.99f);
        for (const char* p = end - 1; p >= string; p--) {
            unsigned char c = *p;
            if (c != ' ') {
                text[0] = c;
                params.m_x = penX;
                params.m_y = top;
                if (pass == 1) {
                    params.m_x = penX + shadowX;
                    params.m_y = top + shadowY;
                }
                PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(fonts, text, params);
            }
            penX -= advance;
        }
    }
}
