// Vexx (GJXP51) - CAstaniTranslatingText: a text that changes from the letters of the Astani to normal letters
// Range: 0x80159E28 - 0x8015A148 (800 bytes, 6 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80274FD8-0x802750BC, so the constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/widget_class.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80274FD8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275004[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275020[] = "Filename not saved in release builds.";
}

class CFonts {
public:
    int FindFontId(const char* name) const;
};
class CTextGroups {
public:
    int Find(const char* name) const;
};
struct CGame;
class CJinxedGame {
public:
    char unknown0[164];
    CFonts* m_fonts;            // 164
    char unknown168[28];
    CTextGroups* m_textGroups;  // 196
};

extern "C" {
extern CGame* _g_Game;
extern CJinxedGame* const _g_JinxedGame;
extern const char AstaranFont__13ResourceNames[];  // the name of the Astani font
extern const char AddendumText__13ResourceNames[];  // the names of two text groups
extern const char HeartHintsText__13ResourceNames[];
void* __nw__FUi(unsigned int size);
void LogWarning__5CGameFPCce(CGame*, const char* format, ...);
const float& SmallestFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
}

// x_std::string with the functions that this file uses
class Text {
public:
    Text() : m_data(m_EmptyData) {}
    ~Text() {
        if (m_data != m_EmptyData) Delete();
    }
    Text& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    int compare(const char* text) const __asm__("compare__Q25x_std6stringCFPCc");
    void reserve(unsigned int length) __asm__("reserve__Q25x_std6stringFUi");

private:
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    char* m_data;
    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};

class CAstaniTranslatingText : public CWidget {
public:
    CAstaniTranslatingText(const char* name);
    virtual void Update(float time);
    virtual void Render();
    virtual ~CAstaniTranslatingText();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void PrepareTextId();

    Text m_shownText;    // 832
    int m_astaniFont;    // 836
    float m_progress;    // 840: 0 Astani to 1 normal letters
    int m_textGroup;     // 844. INFERRED
    int m_astaniGroup;   // 848. INFERRED
    int unknown852;
};

// 0x80159F24 - 0x8015A148: small functions. Retail has them behind Render, as inline functions.
inline CActor* CAstaniTranslatingText::Make(const char* name, const char*, const char*) { return new CAstaniTranslatingText(name); }

inline CAstaniTranslatingText::CAstaniTranslatingText(const char* name) : CWidget(name, 0, 0) {
    CJinxedGame* game = _g_JinxedGame;
    m_shownText.reserve(300);
    m_astaniFont = game->m_fonts->FindFontId(AstaranFont__13ResourceNames);
    m_textGroup = game->m_textGroups->Find(AddendumText__13ResourceNames);
    m_astaniGroup = game->m_textGroups->Find(HeartHintsText__13ResourceNames);
    m_progress = 1.0f;
}

inline CAstaniTranslatingText::~CAstaniTranslatingText() {}

inline void CAstaniTranslatingText::Update(float time) {
    if (m_progress < 1.0f) {
        m_progress += time / 0.77f;
        m_progress = SmallestFloat(m_progress, 1.0f);
    }
    CWidget::Update(time);
    PrepareTextId();
}

inline void CAstaniTranslatingText::PrepareTextId() {
    CActor* zone = m_associates.Get() ? m_associates->m_fingered.Get() : 0;
    if (!zone) LogWarning__5CGameFPCce(_g_Game, "Astani translating widget must finger the zone widget");
}

// 0x80159E28 (252 bytes): draws the text in both fonts while it changes
void CAstaniTranslatingText::Render() {
    const char* text = FinalText();
    bool isNew = m_shownText.compare(text) != 0;
    if (isNew) {
        m_shownText = text;
        m_progress = 0.0f;
    }
    if (m_progress < 1.0f) {
        m_font = m_astaniFont;
        SetAlpha(1.0f - m_progress);
        Finalize();
        CWidget::Render();
    }
    if (m_progress > 0.0f) {
        m_font = 0;
        SetAlpha(m_progress);
        Finalize();
        CWidget::Render();
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275088[] = "Blocking on an async load for CRC=%x.\n";
