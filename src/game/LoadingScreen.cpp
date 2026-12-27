// Vexx (GJXP51) - CLoadingScreen: the picture, the eight turning dots and the text while a level loads
// Range: 0x8015D670 - 0x8015DDF8 (1928 bytes, 4 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802755D8-0x80275720, so the strings and float constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.

#pragma implementation "loading_screen.hpp"
#include "game/loading_screen.hpp"
#include "game/color.hpp"

class CFont;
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
void ENG_BeginRenderMode__Fv();
void ENG_EndRenderMode__Fv();
void ENG_PageFlip__Fv();
float Width__5CFontCFPCc(CFont*, const char*); // Width
void PrintString__5CFontCFRC4viewffPCcffiiiiP5colorP5color(CFont*, const CCameraView&, const char*, float x, float y, float scaleX, float scaleY, int, int, int, int,
                 const color&, const color&); // PrintString
void Render__5CFontFPC6CLeveli(const CLevel*, int);         // CFont::Render
void Update__14CMemoryMonitorFii(CRenderer*, int, int);
void Render__14CMemoryMonitorFiiiii(CRenderer*, int, int, int, int, int);
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802755D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275604[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275620[] = "Filename not saved in release builds.";

extern const char lbl_80274218[];  // the picture of a dot
extern const char lbl_80274260[];  // the large picture
}

// 0x8015D670 (536 bytes)
CLoadingScreen::CLoadingScreen() : CHUD(0) {
    DefaultMemberData();

    for (int i = 0; i < 8; ++i) {
        m_dots[i] = new CScreenSprite(1);
        m_dots[i]->Load(0, lbl_80274218);
        m_dots[i]->m_index = 0;
        m_dots[i]->SetScale(1.3f, 1.3f);
        m_dots[i]->SetAlpha((float)(i + 1) * (1.0f / 9.0f));
        AddSprite(m_dots[i]);
    }

    m_logo = new CScreenSprite(1);
    m_logo->Load(0, lbl_80274260);
    m_logo->m_index = 0;
    m_logo->SetPosition(0.4f, 0.45f);
    m_logo->SetScale(1.0f, 1.0f);
    AddSprite(m_logo);

    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    m_view.SetZLimits(0.5f, 10000.0f);
    m_view.SetViewport(0, 0, width, height);
}

// A place on the screen, in parts of its size
struct ScreenPlace {
    float x, y;

    ScreenPlace(float newX, float newY) : x(newX), y(newY) {}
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
// 0x8015D888 (1176 bytes)
void CLoadingScreen::Render() {
    const ScreenPlace places[8] = {
        ScreenPlace(0.492f, 0.45f), ScreenPlace(0.53f, 0.503f), ScreenPlace(0.53f, 0.578f), ScreenPlace(0.492f, 0.63f),
        ScreenPlace(0.439f, 0.63f), ScreenPlace(0.4f, 0.578f), ScreenPlace(0.4f, 0.503f), ScreenPlace(0.439f, 0.45f)
    };
    m_frame++;
    for (int i = 0; i < 8; i++) {
        int place = m_frame + i;
        if (place < 0) {
            m_dots[i]->SetPosition(places[0].x, places[0].y);
        } else {
            m_dots[i]->SetPosition(places[place & 7].x, places[place & 7].y);
        }
    }
    m_view.Activate();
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
    PrintString__5CFontCFRC4viewffPCcffiiiiP5colorP5color(font, m_view, text, (width - textWidth * scale) * 0.5f, height * 0.75f, scale, scale, 0, 0, 0, 0,
                color(255, 255, 0, 255), color(255, 0, 0, 255));
    CHUD::Render();
    Update__14CMemoryMonitorFii(&lbl_803038D8, 1, 0);
    Render__14CMemoryMonitorFiiiii(&lbl_803038D8, 1, 99999, 99999, 99999, 99999);
    if (_g_Game->m_platform->m_isRendering == 0) {
        Render__5CFontFPC6CLeveli(0, 1);
        ENG_EndRenderMode__Fv();
        ENG_PageFlip__Fv();
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_802756F8[] = "Blocking on an async load for CRC=%x.\n";

// 0x8015DD20 (168 bytes): deletes the sprites.
CLoadingScreen::~CLoadingScreen() {
    while (!m_sprites.empty()) {
        delete m_sprites.front();
        m_sprites.pop_front();
    }
    DefaultMemberData();
}

// 0x8015DDC8 (48 bytes)
void CLoadingScreen::DefaultMemberData() {
    for (int i = 0; i < 8; i++)
        m_dots[i] = 0;
    m_logo = 0;
    m_frame = -8;
}
