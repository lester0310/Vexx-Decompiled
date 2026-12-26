// Vexx (GJXP51) - CLoadingScreen: the picture, the eight turning dots and the text while a level loads
// Range: 0x8015D670 - 0x8015DDF8 (1928 bytes, 4 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802755D8-0x80275720, so the strings and float constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.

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
struct CCamera;
struct view {
    int unknown0;
};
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

class CScreenSprite {
public:
    char unknown0[16];
    int m_flags;                                              // 16
    char unknown20[56];
    // 76: table of virtual functions
    virtual ~CScreenSprite();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SetTexture(int stage, const char* name);     // 4
    virtual void SetPosition(float x, float y);               // 5: in parts of the screen
    virtual void SetSize(float width, float height);          // 6
};

struct SpriteList {
    int words[6];
    int empty() const __asm__("empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator");
};

struct CHUD {
    char unknown0[608];
    const void* m_table;   // 608: the method table
    int unknown612;
    SpriteList m_sprites;  // 616
};

struct CLoadingScreen : CHUD {
    CScreenSprite* m_logo;     // 640
    CScreenSprite* m_dots[8];  // 644
    int m_frame;               // 676
    view m_view;               // 680
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802755D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275604[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275620[] = "Filename not saved in release builds.";

extern const char __vt__14CLoadingScreen[];
extern const char lbl_80274218[];  // the picture of a dot
extern const char lbl_80274260[];  // the large picture

void __ct__4CHUDFPC7CCamera(CHUD*, const CCamera*);
void __dt__4CHUDFv(CHUD*, int mode);
void Render__4CHUDFv(CHUD*);
void AddSprite__4CHUDFP13CScreenSprite(CHUD*, CScreenSprite*);
void* __nw__FUi(unsigned int);
CScreenSprite* __ct__13CScreenSpriteFi(void*, int);
void SetAlpha__13CScreenSpriteFf(CScreenSprite*, float);
void __ct__4viewFv(view*);
void __dt__4viewFv(view*, int mode);
void SetZLimits__4viewff(view*, float, float);
void SetViewport__4viewiiii(view*, int, int, int, int);
CScreenSprite** front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
void pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(SpriteList*);
void DefaultMemberData__14CLoadingScreenFv(CLoadingScreen*);

// 0x8015D670 (536 bytes)
CLoadingScreen* __ct__14CLoadingScreenFv(CLoadingScreen* self) {
    __ct__4CHUDFPC7CCamera(self, 0);
    self->m_table = __vt__14CLoadingScreen;
    __ct__4viewFv(&self->m_view);
    DefaultMemberData__14CLoadingScreenFv(self);

    for (int i = 0; i < 8; ++i) {
        self->m_dots[i] = __ct__13CScreenSpriteFi(__nw__FUi(sizeof(CScreenSprite)), 1);
        self->m_dots[i]->SetTexture(0, lbl_80274218);
        self->m_dots[i]->m_flags = 0;
        self->m_dots[i]->SetSize(1.3f, 1.3f);
        SetAlpha__13CScreenSpriteFf(self->m_dots[i], (float)(i + 1) * (1.0f / 9.0f));
        AddSprite__4CHUDFP13CScreenSprite(self, self->m_dots[i]);
    }

    self->m_logo = __ct__13CScreenSpriteFi(__nw__FUi(sizeof(CScreenSprite)), 1);
    self->m_logo->SetTexture(0, lbl_80274260);
    self->m_logo->m_flags = 0;
    self->m_logo->SetPosition(0.4f, 0.45f);
    self->m_logo->SetSize(1.0f, 1.0f);
    AddSprite__4CHUDFP13CScreenSprite(self, self->m_logo);

    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    SetZLimits__4viewff(&self->m_view, 0.5f, 10000.0f);
    SetViewport__4viewiiii(&self->m_view, 0, 0, width, height);
    return self;
}
}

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
// 0x8015D888 (1176 bytes)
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

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_802756F8[] = "Blocking on an async load for CRC=%x.\n";

// 0x8015DD20 (168 bytes): deletes the sprites.
void __dt__14CLoadingScreenFv(CLoadingScreen* self, int mode) {
    self->m_table = __vt__14CLoadingScreen;
    SpriteList* sprites = &self->m_sprites;
    while (!sprites->empty()) {
        delete *front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(sprites);
        pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv(sprites);
    }
    DefaultMemberData__14CLoadingScreenFv(self);
    __dt__4viewFv(&self->m_view, 2);
    __dt__4CHUDFv(self, mode);
}

// 0x8015DDC8 (48 bytes)
void DefaultMemberData__14CLoadingScreenFv(CLoadingScreen* self) {
    for (int i = 0; i < 8; i++)
        self->m_dots[i] = 0;
    self->m_logo = 0;
    self->m_frame = -8;
}
}
