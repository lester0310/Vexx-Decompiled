// Vexx (GJXP51) - fn_8015d888
// Address: 0x8015D888 - 0x8015DD20 (size 0x498)
// Symbol: Render__14CLoadingScreenFv
//
// PS2 name: CLoadingScreen::Render (high). Built with -mps-float.
// Owns .rodata 0x80275670-0x802756F8, so the strings and float constants must stay literals.
// Member names are descriptive.

struct vector2 {
    float x, y;

    vector2(float x_, float y_) : x(x_), y(y_) {}
};

struct color {
    unsigned char r, g, b, a;

    color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

struct CFont;
struct view;
struct CLevel;
struct CRenderer;

struct CPlatform {
    char pad0[28];
    int m_isRendering; // 28
};

struct CGame {
    char pad0[156];
    CPlatform* m_platform; // 156
};

struct CFontHolder {
    int m_0;
    CFont* m_font; // 4
};

struct CTextResources {
    int m_0;
    CFontHolder* m_large; // 4
};

struct CJinxedGame : CGame {
    int m_160;
    CTextResources* m_text; // 164
    char padA8[216 - 168];
    int m_language;         // 216
};

extern "C" {
extern CGame* _g_Game;
extern CJinxedGame* _g_JinxedGame;
extern CRenderer lbl_803038D8;

void ENG_GetResolution__FRiRi(int&, int&);
void ENG_SetActiveView__FRC4view(view*);
void ENG_BeginRenderMode__Fv();
void ENG_EndRenderMode__Fv();
void ENG_PageFlip__Fv();
float Width__5CFontCFPCc(CFont*, const char*); // Width
void PrintString__5CFontCFRC4viewffPCcffiiiiP5colorP5color(CFont*, const view&, const char*, float x, float y, float scaleX, float scaleY, int, int, int, int,
                 const color&, const color&); // PrintString
void Render__5CFontFPC6CLeveli(const CLevel*, int);         // CFont::Render
void fn_800AD6B4(CRenderer*, int, int);
void fn_800AD6B0(CRenderer*, int, int, int, int, int);
}

struct CHUDItem {
    char pad0[76];

    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void SetPosition(float x, float y); // +40
};

struct CHUD {
    char pad0[640];
};
extern "C" void Render__4CHUDFv(CHUD*); // CHUD::Render

struct view {
    int m_0;
};

struct CLoadingScreen : CHUD {
    int m_640;
    CHUDItem* m_dots[8]; // 644
    int m_frame;         // 676
    view m_view;         // 680
};

// Languages: 1 English, 3 French, 4 German, 6 Spanish, 7 Italian.
static inline const char* LoadingText(int language, const char* english, const char* french, const char* german, const char* italian, const char* spanish) {
    switch (language) {
    case 3:
        return french;
    case 4:
        return german;
    case 7:
        return italian;
    case 6:
        return spanish;
    case 1:
    default:
        return english;
    }
}

// Draws the loading screen: eight dots that turn one step per frame, and the localised loading text.
extern "C" void Render__14CLoadingScreenFv(CLoadingScreen* self) {
    const vector2 places[8] = {
        vector2(0.492f, 0.45f), vector2(0.53f, 0.503f), vector2(0.53f, 0.578f), vector2(0.492f, 0.63f),
        vector2(0.439f, 0.63f), vector2(0.4f, 0.578f), vector2(0.4f, 0.503f), vector2(0.439f, 0.45f)
    };
    self->m_frame++;
    for (int i = 0; i < 8; i++) {
        int place = self->m_frame + i;
        if (place < 0) {
            self->m_dots[i]->SetPosition(places[0].x, places[0].y);
        } else {
            self->m_dots[i]->SetPosition(places[place & 7].x, places[place & 7].y);
        }
    }
    ENG_SetActiveView__FRC4view(&self->m_view);
    if (_g_Game->m_platform->m_isRendering == 0) {
        ENG_BeginRenderMode__Fv();
    }
    char english[] = "Loading";
    char french[] = "Chargement";
    char german[] = "Das Spiel wird geladen";
    char italian[] = "Caricamento in corso";
    char spanish[] = "Cargando";
    const char* text = LoadingText(_g_JinxedGame->m_language, english, french, german, italian, spanish);
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    CFont* font = _g_JinxedGame->m_text->m_large->m_font;
    const float scale = 1.3f;
    float textWidth = Width__5CFontCFPCc(font, text);
    PrintString__5CFontCFRC4viewffPCcffiiiiP5colorP5color(font, self->m_view, text, (width - textWidth * scale) * 0.5f, height * 0.75f, scale, scale, 0, 0, 0, 0,
                color(255, 255, 0, 255), color(255, 0, 0, 255));
    Render__4CHUDFv(self);
    fn_800AD6B4(&lbl_803038D8, 1, 0);
    fn_800AD6B0(&lbl_803038D8, 1, 99999, 99999, 99999, 99999);
    if (_g_Game->m_platform->m_isRendering == 0) {
        Render__5CFontFPC6CLeveli(0, 1);
        ENG_EndRenderMode__Fv();
        ENG_PageFlip__Fv();
    }
}
