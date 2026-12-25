// Vexx (GJXP51) - 0x801A20C0 - 0x801A2724 (size 0x664)
// CVexxTextMessage::Render()
//
// Draws the characters that are already shown, button icons inside the text included, and the blinking
// "press a button" icon. Built with -mps-float.
// Owns .rodata 0x8027DEC0-0x8027DEF8, so those constants must stay literals.

struct color {
    unsigned char r, g, b, a;
};

struct view {
    int m_words[110];

    view() __asm__("__ct__4viewFv");
    ~view();
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
};

struct CFontCharacter {
    float m_width;
    float m_height;
};

struct CFont {
    int m_0;
    int m_4;
    int m_numCharacters;            // 8
    int m_C;
    CFontCharacter* m_characters;   // 16

    float CharacterWidth(char c) const {
        float width;
        if ((unsigned char)c < m_numCharacters) {
            width = m_characters[c].m_width;
        } else {
            width = 0.0f;
        }
        return width;
    }
    void PrintString(float x, float y, const char* text, color tint, float scale, float spacing, int left, int top,
                     int right, int bottom, const color* corners) __asm__("PrintString__5CFontCFffPCc5colorffiiiiP5color");
};

struct CFontManager;
extern "C" CFont* fn_802454E8(CFontManager*);

struct CFontVector {
    int m_allocator;
    CFont** m_begin;

    CFont*& operator[](int i) const { return m_begin[i]; }
};

struct CFontManager {
    CFontVector m_fonts;

    CFont* Font(int id) {
        if (id == 0) {
            return fn_802454E8(this);
        }
        return m_fonts[id];
    }
};

struct CGame {
    char pad0[164];
    CFontManager* m_fonts;  // 164

    int ScreenWidth() __asm__("ScreenWidth__5CGame");
    int ScreenHeight() __asm__("ScreenHeight__5CGame");
};

struct CScreenSprite {
    enum HotPoint { TOP_LEFT, TOP_CENTER, TOP_RIGHT, CENTER_LEFT };

    void DrawTexture(HotPoint hotPoint, float x, float y, int index, float alpha, float scaleX, float scaleY,
                     int useActiveView) __asm__("fn_8012F884");
};

extern "C" {
extern CGame* _g_Game;
extern CGame* _g_JinxedGame;
extern int lbl_80320850;                // font of characters that were just added
extern int m_EnglishFontId__19CTextMessageHandler;                // normal font
extern int lbl_80320858;                // clip rectangle: top
extern int lbl_8032085C;                // left
extern int lbl_80320860;                // bottom
extern int lbl_80320864;                // right
extern CScreenSprite* lbl_8031FDE0[];   // button icons

void ENG_GetResolution__FRiRi(int& width, int& height);
const view& ENG_GetActiveView__Fv();
void ENG_SetActiveView__FRC4view(const view&);          // ENG_SetActiveView
void DRAW_SetMode__FUi(unsigned int mode);    // DRAW_SetMode
char fn_80082E80(char c);                // CTextId::NormalCharacter
}

struct CVexxTextMessage {
    char pad0[628];
    float m_x;              // 628
    float m_y;              // 632
    float m_age;            // 636
    float m_heldTime;       // 640
    int m_length;           // 644
    int m_shown;            // 648
    float m_charTime;       // 652
    int m_lineCount;        // 656
    int m_visibleLines;     // 660
    int m_topLine;          // 664
    float m_lineHeight;     // 668
    int m_2A0;
    int m_done;             // 676
    int m_2A8;
    int m_waiting;          // 684
    float m_promptScroll;   // 688
    float* m_charTimes;     // 692
    float m_clock;          // 696
    char* m_text;           // 700
    int m_scrolling;        // 704
    float m_scroll;         // 708
    int m_line;             // 712
    float m_duration;       // 716
    color m_color;          // 720
    color m_corners;        // 724
    int m_needsButton;      // 728
    char pad2DC[748 - 732];
    int m_isMenu;           // 748

    bool IsTimed() const { return m_needsButton == 0 || m_duration > 0.0f; }
    void Render();
};

// Characters -16 to -1 stand for button icons.
static inline bool IsIcon(char c) { return (c & ~0xF) == -16; }

void CVexxTextMessage::Render() {
    int left = lbl_8032085C;
    int top = lbl_80320858;
    int right = lbl_80320864;
    int bottom = lbl_80320860;
    float originX = m_x;
    float originY = m_y;
    int screenWidth, screenHeight;
    ENG_GetResolution__FRiRi(screenWidth, screenHeight);

    int column = 0;
    int row = 0;
    for (int i = 0; i < m_shown; i++) {
        float x = column + originX;
        float y = row + originY - m_scroll;
        char c = m_text[i];
        switch (c) {
        case 10:
            column = 0;
            row += (int)m_lineHeight;
            break;
        case 7:
            break;
        default: {
            float scale = 0.75f;
            int font = m_EnglishFontId__19CTextMessageHandler;
            int visible = 1;
            int original = 1;
            if (!IsIcon(c)) {
                if (y < originY - m_lineHeight) {
                    visible = 0;
                } else if (m_charTimes[i] + 0.2f > m_clock) {
                    font = lbl_80320850;
                    original = 0;
                } else if (m_charTimes[i] + 0.2f + 0.4f > m_clock) {
                    float t = m_clock - m_charTimes[i] - 0.2f;
                    if (t < 0.2f) {
                        font = lbl_80320850;
                        scale = (0.2f - t) * 3.75f;
                    } else {
                        scale = (t - 0.2f) * 3.75f;
                    }
                }
            }
            char normal;
            float width;
            if (IsIcon(c)) {
                normal = c;
                width = 38.399998f;  // retail has 0x42199999, one step below 38.4f
            } else {
                normal = fn_80082E80(c);
                width = _g_Game->m_fonts->Font(font)->CharacterWidth(normal);
            }
            column += (int)(width * 0.75f);
            if (visible) {
                if (IsIcon(c)) {
                    int icon = c + 15;
                    if (icon <= 11) {
                        CScreenSprite* sprite = lbl_8031FDE0[icon];
                        view v;
                        v = ENG_GetActiveView__Fv();
                        if (left || top || right || bottom) {
                            v.SetViewport(left, top, right, bottom);
                            ENG_SetActiveView__FRC4view(v);
                            DRAW_SetMode__FUi(0x05353333);
                        } else {
                            DRAW_SetMode__FUi(0x05553333);
                        }
                        sprite->DrawTexture(CScreenSprite::TOP_LEFT, (x - left) / (right - left),
                                            (y + -4.0f - top) / (bottom - top), 0, 1.0f, 1.0f, 1.0f, 1);
                        v.SetViewport(0, 0, screenWidth, screenHeight);
                        ENG_SetActiveView__FRC4view(v);
                    }
                } else {
                    CFont* face = _g_Game->m_fonts->Font(font);
                    if (scale * width >= 1.0f) {
                        char text[2];
                        if (original) {
                            text[0] = c;
                        } else {
                            text[0] = normal;
                        }
                        text[1] = 0;
                        x += (width * 0.75f - scale * width) / 2.0f;
                        face->PrintString(x, y, text, m_color, scale, 0.9f, left, top, right, bottom, &m_corners);
                    }
                }
            }
        }
        }
    }

    if (m_waiting || (m_shown == m_length && !IsTimed() && !m_isMenu)) {
        if ((int)(m_promptScroll * 2.0f) & 1) {
            CScreenSprite* sprite = lbl_8031FDE0[2];
            float x = (originX + 360.0f) / _g_JinxedGame->ScreenWidth();
            float y = (originY + 36.0f) / _g_JinxedGame->ScreenHeight();
            DRAW_SetMode__FUi(0x05553333);
            sprite->DrawTexture(CScreenSprite::CENTER_LEFT, x, y, 0, 1.0f, 1.0f, 1.0f, 0);
        }
    }
}
