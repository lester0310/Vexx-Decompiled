// CWidget: the texts and pictures of menus, 0x800EF804 - 0x800F3958.
// INFERRED: the file name, from the class. Class and function names are from the PS2 build.
#pragma implementation "widget_class.hpp"
#include "game/widget_class.hpp"
#include "game/property_parser.hpp"
#include "game/screen_sprite.hpp"
#include "game/widget_sprite.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026A308[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A334[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A350[] = "Filename not saved in release builds.";
extern const char lbl_8026A378[] = "";

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int m_DebugDrawOutlines__7CWidget __attribute__((aligned(8))) = 0;  // draws the frame of each widget. INFERRED
extern int Show__13DebugSettings;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
}
CActor::dynamic_cast_info_type CWidget::m_dynamic_cast_info = {&m_dynamic_cast_info__6CActor};

class CTextSubstitution {
public:
    CTextSubstitution();
    int ParseProperty(CTextFileParser& parser);
    static int IsProperty(const CTextFileParser& parser);
    static int IsStartedBy(const CTextFileParser& parser);

    int m_kind;            // 0
    x_std::string m_from;  // 4
    x_std::string m_to;    // 8
    int m_value;           // 12
};

// Two floats: a place and a shift, or a width and a height. INFERRED: probably a vector2 of the original
struct Pair {
    float x, y;

    Pair() {}
    Pair(float newX, float newY) { Set(newX, newY); }
    void Set(float newX, float newY) __asm__("Set__7vector2Fff");
};
static inline Pair& PairAt(float& first) { return reinterpret_cast<Pair&>(first); }
static inline void SetPair(float& first, float x, float y) {
    PairAt(first).x = x;
    PairAt(first).y = y;
}

struct FontMetrics {
    char unknown0[524];
    float lineHeight;      // 524
};
class CFont {
public:
    // What PrintString needs
    struct CPrintParameters {
        int flags;
        float x, y;        // 4
        int count;         // 12: of letters, with the flag 2
        color front;       // 16
        float scaleX, scaleY;  // 20
        int unknown28[5];
        const CLevel* level;   // 48
        color edge;        // 52: with the flag 64
        int unknown56[2];
    };
    float Width(const char* text) const;
    float Width(const char* text, int count) const;
    void PrintString(float x, float y, const char* text, float scaleX, float scaleY, int, int, int, int) const;
    void PrintString(const char* text, const CPrintParameters& parameters) const;

    char unknown0[16];
    FontMetrics* metrics;  // 16
};
class CFonts {
public:
    int Add(const char* name);
    CFont*& Get(int number) const { return m_fonts[number]; }
    inline CFont* Find(int number);

    int unknown0;
    CFont** m_fonts;       // 4
};
extern "C" CFont* DefaultFont__6CFontsCFv(CFonts* fonts);  // the default font
inline CFont* CFonts::Find(int number) {
    if (!number) return DefaultFont__6CFontsCFv(this);
    return Get(number);
}
class CHistories {
public:
    int Value(unsigned int id);
};
class CTextGroup {
public:
    const char* Text(unsigned int number) const __asm__("Text__10CTextGroupCFUs");  // an unsigned short; the caller does not cut it
};
class Languages {
public:
    enum LanguageType { kDefaultLanguage };  // INFERRED: the name
    struct CInfo {
        char unknown0[8];
        const char* name;  // 8: of the folder
    };
    static const CInfo* Info(LanguageType language);
};
class CGame {
public:
    // x_std::vector<CLevel*>
    struct CLevels {
        CLevel* Top() const { return m_last > m_first ? m_last[-1] : 0; }
        int IsTop(const CLevel* level) const { return level == Top(); }

        int m_allocator;
        CLevel** m_first;
        CLevel** m_last;
        CLevel** m_end;
    };
    int ScreenWidth();
    int ScreenHeight();
    const char* DataFileName(const char* name) const;

    char unknown0[8];
    CLevels m_levels;            // 8
    char unknown24[140];
    CFonts* m_fonts;             // 164
    char unknown168[8];
    CHistories* m_histories;     // 176
    char unknown180[16];
    CTextGroup* m_textGroups;    // 196
    char unknown200[16];
    Languages::LanguageType m_language;  // 216
};
extern CGame* _g_Game;

int x_strlen(const char* text);
extern "C" {
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
char* x_strchr__FPCcc(const char*, int);
const char* Apply__17CTextSubstitutionFRCQ25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__PCc(const CWidget::CSubstitutions*, const char*);
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* iterator);
void DRAW_SetMode__FUi(int);
void DRAW_Rectangle__Ffffff5color5color5color5color(color, color, color, color, float, float, float, float, float);
extern unsigned int npos__Q25x_std6string;
extern int (*_STDIO_FileExists)(const char*);
}

// The state of a controller
struct CPadState {
    char unknown0[24];
    unsigned int m_held;         // 24
    int unknown28;
    unsigned int m_pressed;      // 32
    unsigned int m_released;     // 36
    char unknown40[44];
};
class CInputManager {
public:
    static CPadState m_joystick[];
};
static inline unsigned int HeldOf(const CJoystick& joystick) { return CInputManager::m_joystick[joystick.m_number].m_held; }
static inline unsigned int PressedOf(const CJoystick& joystick) { return CInputManager::m_joystick[joystick.m_number].m_pressed; }
static inline unsigned int ReleasedOf(const CJoystick& joystick) { return CInputManager::m_joystick[joystick.m_number].m_released; }

// Red, green, blue and alpha, stored from the last to the first. INFERRED: another constructor of the original color
struct ReverseColor : public color {
    ReverseColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        b = blue;
        g = green;
        r = red;
    }
    // From a number of a level file: red is the lowest byte
    ReverseColor(unsigned int number) {
        unsigned char alpha = number >> 24, blue = number >> 16, green = number >> 8, red = number;
        a = alpha;
        b = blue;
        g = green;
        r = red;
    }
};
extern ReverseColor m_DebugOutlineColor__7CWidget, White, NoColor;
static inline void SetBytes(color& result, int red, int green, int blue, int alpha) {
    result.a = alpha;
    result.r = red;
    result.g = green;
    result.b = blue;
}
static inline void ReadColor(CTextFileParser& parser, color& result) {
    int number;
    parser.Get(&number);
    result = ReverseColor(static_cast<unsigned int>(number));
}
// A color counts as unset while its red, green and blue are zero.
static inline int IsUnset(color value) { return value.r == 0 && value.g == 0 && value.b == 0; }
static inline float Larger(float a, float b) { return b >= a ? b : a; }

static inline int In(const CWidget* widget, unsigned int state) { return (widget->m_state & state) != 0; }
static inline bool IsIn(const CWidget* widget, unsigned int state) { return (widget->m_state & state) != 0; }
static inline CWidget* ParentOf(const CWidget* widget) { return static_cast<CWidget*>(widget->m_parent); }
static inline CWidget* NextOf(const CWidget* widget) { return static_cast<CWidget*>(widget->CActorSiblingLinks::m_next); }
static inline CWidget* PreviousOf(const CWidget* widget) { return static_cast<CWidget*>(widget->CActorSiblingLinks::m_previous); }
static inline CWidget* FirstOf(const CActorSiblings& list) { return static_cast<CWidget*>(list.m_count ? list.m_first : 0); }
static inline CWidget* FirstOf(const CWidget* widget) { return FirstOf(widget->m_children); }
static inline CWidget* LastOf(const CActorSiblings& list) { return static_cast<CWidget*>(list.m_count ? list.m_last : 0); }
// The second loop of FindFocusAfter and FindFocusBefore needs this form (INFERRED: a second accessor or an iterator constructor).
static inline CWidget* HeadOf(const CActorSiblings& list) {
    if (!list.m_count) return 0;
    return static_cast<CWidget*>(list.m_first);
}
static inline CWidget* TailOf(const CActorSiblings& list) {
    if (!list.m_count) return 0;
    return static_cast<CWidget*>(list.m_last);
}
static inline int CanHaveFocus(const CWidget* widget) {
    int can = 0;
    if (widget->m_isActive && In(widget, CWidget::kCanHaveFocus)) can = 1;
    return can;
}
static inline int UsesInput(const CWidget* widget) {
    int uses = 0;
    if (widget->m_joystick && widget->JoystickIsActive()) uses = 1;
    return uses;
}
static inline int UsesInputs(const CWidget* widget) {
    int uses = 0;
    if (widget->m_joystick && widget->JoysticksAreActive()) uses = 1;
    return uses;
}
static inline int Accepts(const CWidget* widget, int controller) {
    int accepts = 0;
    if (!controller || !widget->m_controllers || ((widget->m_controllers >> (controller - 1)) & 1)) accepts = 1;
    return accepts;
}
static inline const vector3& ScaleOf(const CActor* actor) { return actor->m_scale; }
static inline int HasSprite(const CWidget* widget) {
    int has = 1;
    if (!widget->m_sprite.m_object) has = 0;
    return has;
}

// Goes over all actors of a level: CActorTree::CConstDeepIterator
struct DeepIterator {
    CActor* node;

    DeepIterator(CActor* actor) : node(actor) {}
    DeepIterator(const CActorSiblings& list) : node(list.m_count ? list.m_first : 0) {}
    bool operator!=(const DeepIterator& other) const { return node != other.node; }
    CActor* get() const { return node; }
    void next() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
};
static inline const CActorSiblings& ActorsOf(const CLevel* level) { return *reinterpret_cast<const CActorSiblings*>(level->m_actors); }
struct ListIterator {
    CWidget* node;

    ListIterator(CWidget* widget) : node(widget) {}
    void next() { node = NextOf(node); }
    void previous() { node = PreviousOf(node); }
};
// dynamic_cast to CWidget
static inline int IsWidget(CActor* actor) {
    int result = 0;
    const CActor::dynamic_cast_info_type* own = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* type = &CWidget::m_dynamic_cast_info;
    if (type == own || (own && CActor::dynamic_cast_type_is_in_hierarchy(type, own->m_parent))) result = 1;
    return result;
}
static inline CWidget* AsWidget(CActor* actor) {
    if (actor && IsWidget(actor)) return static_cast<CWidget*>(actor);
    return 0;
}

// 0x800EF804
void CWidget::Initialize() {
    unknown616 = 0;
    m_isFinal = 0;
    unknown624 = 0;
    m_age = 0.0f;
    m_state = 0;
    m_alignX = 0;
    m_alignY = 0;
    m_letterWidth = 1.0f;
    m_letterHeight = 1.0f;
    m_focus = 0;
    m_font = 0;
    m_autoRepeat = 0;
    m_acceptFunction = 0;
    m_width = 0.0f;
    m_height = 0.0f;
    m_shownX = 1.0f;
    m_shownY = 1.0f;
    PairAt(m_x) = Pair(0.0f, 0.0f);
    PairAt(m_y) = Pair(0.0f, 0.0f);
    m_options = 0;
    m_controllers = 0;
    m_shadowY = 0.0f;
    m_shadowX = 0.0f;
    m_corners[0].m_u = 0.0f;
    m_corners[0].m_v = 0.0f;
    m_corners[1].m_u = 0.0f;
    m_corners[1].m_v = 0.0f;
    m_finalY = 0.0f;
    m_finalX = 0.0f;
    m_finalHeight = 0.0f;
    m_finalWidth = 0.0f;
    m_finalAlpha = 0.0f;
    m_finalScaleY = 0.0f;
    m_finalScaleX = 0.0f;
    m_finalFont = 0;
    m_finalColor = color(0, 0, 0, 255);
    m_finalEdgeColor = color(0, 0, 0, 255);
    SetBytes(m_color, 0, 0, 0, 0);
    SetBytes(m_edgeColor, 0, 0, 0, 0);
    SetBytes(m_shadowColor, 0, 0, 0, 255);
    SetBytes(m_background, 0, 0, 0, 0);
    unknown115 = 2;
    SuppressParticles(0);
}

// 0x800EF9AC
CWidget::CWidget(unsigned int state, const char* text) : CActor(0, 0, 0) {
    Initialize();
    m_state = state;
    m_text = text;
    if (state & 2) {
        m_width = 0.84f;
        m_height = 0.8f;
        m_x = 0.08f;
        m_offsetX = 0.0f;
        m_y = 0.1f;
        m_offsetY = 0.0f;
    }
    if (state & 8) {
        m_width = 0.9f;
        m_x = 0.05f;
        m_offsetX = 0.0f;
    }
}

// 0x800EFAD4
CWidget::CWidget(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) { Initialize(); }

// 0x800EFB64
int CWidget::HandleUp() {
    int handled = 0;
    if (In(this, kCanHaveFocus) && In(this, 0xA000)) {
        if (m_focus) handled = m_focus->HandleUp();
        if (!handled && m_isFinal) {
            int wrap = In(this, kWrapsDown);
            CWidget* next = FindFocusBefore(m_focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus(next);
            }
        }
    } else if (m_focus) handled = m_focus->HandleUp();
    return handled;
}

// 0x800EFC64
int CWidget::HandleDown() {
    int handled = 0;
    if (In(this, kCanHaveFocus) && In(this, 0xA000)) {
        if (m_focus) handled = m_focus->HandleDown();
        if (!handled && m_isFinal) {
            int wrap = In(this, kWrapsDown);
            CWidget* next = FindFocusAfter(m_focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus(next);
            }
        }
    } else if (m_focus) handled = m_focus->HandleDown();
    return handled;
}

// 0x800EFD64
int CWidget::HandleLeft() {
    int handled = 0;
    if (In(this, 0x14000)) {
        if (m_focus) handled = m_focus->HandleLeft();
        if (!handled && m_isFinal) {
            int wrap = In(this, kWrapsAcross);
            CWidget* next = FindFocusBefore(m_focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus(next);
            }
        }
    } else if (m_focus) handled = m_focus->HandleLeft();
    return handled;
}

// 0x800EFE54
int CWidget::HandleRight() {
    int handled = 0;
    if (In(this, 0x14000)) {
        if (m_focus) handled = m_focus->HandleRight();
        if (!handled && m_isFinal) {
            int wrap = In(this, kWrapsAcross);
            CWidget* next = FindFocusAfter(m_focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus(next);
            }
        }
    } else if (m_focus) handled = m_focus->HandleRight();
    return handled;
}

// 0x800EFF44
static inline int Test(unsigned int value, unsigned int mask) {
    if (!(value & mask)) return 0;
    return 1;
}
int CWidget::HandleButtonsJustPressed(unsigned int pressed, unsigned int held) {
    int handled = 0;
    if (pressed & 0x100) handled = HandleSelect();
    else if (pressed & 0x1000) handled = HandleAccept();
    else if (pressed & 0x200) handled = HandleStart();
    else if (pressed & 0x400) handled = HandleCancel();
    else {
        int up = Test(pressed, 0x440001), down = Test(pressed, 0x880004), left = Test(pressed, 0x110038), right = Test(pressed, 0x2200C2);
        if (up) handled = HandleUp();
        if (down) handled = HandleDown();
        if (left) handled = HandleLeft();
        if (right) handled = HandleRight();
    }
    return handled;
}

// 0x800F00BC
void CWidget::Begin() {
    CActor* root = m_level->m_screenProxy;
    if (IsIn(this, 0x800000)) {
        SetPair(m_width, m_scale.x, m_scale.y);
        m_width /= 64.0f;
        m_height /= 48.0f;
        SetScale(1.0f, 1.0f, 1.0f);
    } else if (root && !IsIn(this, 0x400000)) {
        SetPair(m_width, m_scale.x, m_scale.y);
        m_width /= root->m_scale.x;
        m_height /= root->m_scale.y;
        SetScale(1.0f, 1.0f, 1.0f);
    }
    CActor::Begin();
}

// 0x800F01C4
static inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }
void CWidget::RenderBackgroundFill() {
    color fill = m_background;
    fill.a = (int)Clamp((int)fill.a * Alpha(), 0.0f, 255.0f);
    if (fill.a) {
        DRAW_SetMode__FUi(fill.a == 255 ? 0x05555533 : 0x05553533);
        DRAW_Rectangle__Ffffff5color5color5color5color(fill, fill, fill, fill, m_finalX, m_finalY, 0.0f, m_finalWidth, m_finalHeight);
    }
}

// 0x800F02DC
void CWidget::Render() {
    if (m_isActive) {
        if (!m_isFinal) Finalize();
        if (m_background.a) RenderBackgroundFill();
        const char* text = FinalText();
        RenderSprite(text != 0);
        if (m_shadowX != 0.0f || m_shadowY != 0.0f) RenderText(text, m_shadowColor, m_shadowX, m_shadowY, NoColor);
        RenderText(text, m_finalColor, 0.0f, 0.0f, m_finalEdgeColor);
        if (m_children.m_count) RenderChildren();
        if (!ParentOf(this) && m_focus && _g_Game->m_levels.IsTop(m_level)) {
            CWidget* leaf = FinalFocus();
            if (leaf) {
                float x = leaf->m_finalX - leaf->m_finalScaleX * 10.0f;
                float y = leaf->m_finalY;
                _g_Game->m_fonts->Find(leaf->m_finalFont)->PrintString(x, y, ">", leaf->m_finalScaleX, leaf->m_finalScaleY, 0, 0, 0, 0);
            }
        }
        if (Show__13DebugSettings && m_DebugDrawOutlines__7CWidget) {
            DRAW_SetMode__FUi(0x05555553);
            DRAW_Rectangle__Ffffff5color5color5color5color(m_DebugOutlineColor__7CWidget, m_DebugOutlineColor__7CWidget, m_DebugOutlineColor__7CWidget, m_DebugOutlineColor__7CWidget, m_finalX, m_finalY, 0.0f, m_finalWidth, m_finalHeight);
        }
    }
}

// 0x800F054C
void CWidget::Update(float seconds) {
    if (m_isActive) {
        m_shownX = m_scale.x;
        m_shownY = m_scale.y;
        m_age += seconds;
        if (UsesInput(this) && !ParentOf(this)) UpdateInput(seconds, Joystick());
        else if (UsesInputs(this) && !ParentOf(this)) {
            for (int i = 0; i <= 7; ++i) UpdateInput(seconds, CJoystick(i));
        }
        CActor::Update(seconds);
        if (!ParentOf(this)) Finalize();
    }
}

// 0x800F0698
void CWidget::UpdateInput(float seconds, CJoystick joystick) {
    unsigned int pressed = PressedOf(joystick);
    unsigned int released = ReleasedOf(joystick);
    unsigned int held = HeldOf(joystick);
    if (m_autoRepeat) {
        if (m_autoRepeat->m_held != held) {
            RestartAutoRepeat();
            m_autoRepeat->m_held = held;
        } else if (m_autoRepeat->m_time > 0.0f) {
            m_autoRepeat->m_timeLeft -= seconds;
            if (m_autoRepeat->m_timeLeft <= 0.0f) {
                m_autoRepeat->m_time = Larger(m_autoRepeat->m_factor * m_autoRepeat->m_time, m_autoRepeat->m_least);
                m_autoRepeat->m_timeLeft = m_autoRepeat->m_time;
                pressed |= m_autoRepeat->m_buttons & held;
            }
        } else m_autoRepeat->m_time = 0.0f;
    }
    if (pressed) HandleButtonsJustPressed(pressed, held);
    if (released) HandleButtonsJustReleased(released, held);
}

// 0x800F07F0
static inline const char* FindText(unsigned int id, int history) {
    if (history) id = (id & 0xFFFF0000) | (((id & 0xFFFF) + _g_Game->m_histories->Value(history)) & 0xFFFF);
    return _g_Game->m_textGroups->Text(id);
}
static inline const char* TextOf(const CWidget* self) {
    if (self->m_text.length()) return self->m_text.c_str();
    if (!self->m_textId.m_id) return 0;
    return FindText(self->m_textId.m_id, self->m_textHistory.m_id);
}
const char* CWidget::FinalText() const {
    const char* text = TextOf(this);
    if (m_substitutions.any()) text = Apply__17CTextSubstitutionFRCQ25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__PCc(&m_substitutions, text);
    return text;
}

// 0x800F08A0
static inline float TextPosition(float x, int align, const char* text, int count, float scale, float width, int font) {
    if (count < 0) count = x_strlen(text);
    CFont* face = _g_Game->m_fonts->Get(font);
    float position = x;
    if (face) {
        int extra = (int)(width - face->Width(text, count) * scale);
        switch (align) {
        case 0: break;
        case 1: position += extra / 2; break;
        case 2: break;
        case 3: position += extra; break;
        }
    }
    return position;
}
void CWidget::RenderText(const char* text, color front, float shiftX, float shiftY, color back) {
    CFont* font = _g_Game->m_fonts->Find(m_finalFont);
    if (text && *text && font) {
        float scaleX = m_finalScaleX * m_letterWidth;
        float scaleY = m_finalScaleY * m_letterHeight;
        float x = m_finalX + shiftX * scaleX;
        float y = m_finalY + shiftY * scaleY;
        bool alignsX = m_alignX != 0 && m_alignX != 2;
        bool alignsY = m_alignY != 0 && m_alignY != 2;
        float lineHeight = font->metrics->lineHeight;
        color face = front;
        color edge = back;
        face.a = (int)(Alpha() * 255.99f);
        edge.a = (int)(Alpha() * 255.99f);
        if (alignsY) {
            int lines = 1;
            if (In(this, kHasLines)) {
                const char* end = x_strchr__FPCcc(text, '\n');
                while (end) {
                    end = x_strchr__FPCcc(end + 1, '\n');
                    ++lines;
                }
            }
            int extra = (int)(m_finalHeight - lines * lineHeight * scaleY);
            switch (m_alignY) {
            case 0: break;
            case 1: y += extra / 2; break;
            case 2: break;
            case 3: y += extra; break;
            }
        }
        CFont::CPrintParameters parameters;
        parameters.flags = 37;
        parameters.level = m_level;
        parameters.front = face;
        parameters.scaleX = scaleX;
        parameters.scaleY = scaleY;
        if (!IsUnset(edge)) {
            parameters.flags |= 64;
            parameters.edge = edge;
        }
        if (In(this, kHasLines)) {
            float step = font->metrics->lineHeight * scaleY;
            const char* line = text;
            const char* end = x_strchr__FPCcc(line, '\n');
            parameters.flags |= 2;
            while (end) {
                int count = end - line;
                float left = alignsX ? TextPosition(x, m_alignX, line, end - line, scaleX, m_finalWidth, m_finalFont) : x;
                parameters.x = left;
                parameters.y = y;
                parameters.count = count;
                font->PrintString(line, parameters);
                y += step;
                line = end + 1;
                end = x_strchr__FPCcc(line, '\n');
            }
            float left = alignsX ? TextPosition(x, m_alignX, line, -1, scaleX, m_finalWidth, m_finalFont) : x;
            parameters.x = left;
            parameters.y = y;
            parameters.flags &= ~2;
            font->PrintString(line, parameters);
        } else {
            float left = alignsX ? TextPosition(x, m_alignX, text, -1, scaleX, m_finalWidth, m_finalFont) : x;
            parameters.x = left;
            parameters.y = y;
            font->PrintString(text, parameters);
        }
    }
}

// 0x800F0EC0
void CWidget::RenderSprite(int hasText) {
    if (HasSprite(this)) {
        int screenWidth = _g_Game->ScreenWidth();
        int screenHeight = _g_Game->ScreenHeight();
        float x = m_finalX, y = m_finalY;
        int w = 1, h = 1;
        m_sprite.m_object->GetCurrentSize(w, h);
        float width = w * m_finalScaleX, height = h * m_finalScaleY;
        switch (hasText ? 0 : m_alignX) {
        case 1: x += (m_finalWidth - width) * 0.5f; break;
        case 2: break;
        case 3: x += m_finalWidth - width; break;
        case 0: width = m_finalWidth; break;
        }
        switch (hasText ? 0 : m_alignY) {
        case 1: y += (m_finalHeight - height) * 0.5f; break;
        case 2: break;
        case 3: y += m_finalHeight - height; break;
        case 0: height = m_finalHeight; break;
        }
        m_sprite.m_object->SetPosition(x / screenWidth, y / screenHeight);
        m_sprite.m_object->SetScale(width / w, height / h);
        m_sprite.m_object->DrawTexture(m_finalAlpha);
    }
}

// 0x800F11B8
void CWidget::FinalizeX() {
    int screen = _g_Game->ScreenWidth();
    CWidget* parent = ParentOf(this);
    CActor* root = m_level->m_screenProxy;
    if (In(this, 0x800000)) {
        float dx = m_position.x + 32.0f;
        float dy = 24.0f - m_position.y;
        m_x = dx * 0.015625f;
        m_offsetX = -0.5f;
        m_y = dy / 48.0f;
        m_offsetY = -0.5f;
    } else if (root && !In(this, 0x400000)) {
        float dx = m_position.x - root->m_position.x + ScaleOf(root).x * 0.5f;
        float dy = -m_position.y - root->m_position.y + ScaleOf(root).y * 0.5f;
        m_x = dx / ScaleOf(root).x;
        m_offsetX = -0.5f;
        m_y = dy / ScaleOf(root).y;
        m_offsetY = -0.5f;
    }
    m_finalWidth = 0.0f;
    bool fixed = m_width != 0.0f;
    CWidget* sizeBase = In(this, kSizeFromSiblingAcross) ? PreviousActiveSibling(kIsIgnored) : parent;
    CWidget* base = In(this, kPlaceFromSiblingAcross) ? PreviousActiveSibling(kIsIgnored) : parent;
    float x = base ? base->m_finalX : 0.0f;
    if (In(this, kFixedAcross)) {
        x = m_x;
        m_finalX = x;
    } else if (!base && In(this, kPlaceFromSiblingAcross) && parent) {
        x = parent->ContentNaturalSize(parent->m_finalFont).x * parent->m_finalScaleX + parent->m_finalX;
    } else if (In(this, kFollowsAcross)) {
        CWidget* before = PreviousActiveSibling(kIsIgnored);
        if (before) x = before->m_finalX + before->m_finalWidth;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->m_finalWidth;
    if (!In(this, kFixedAcross)) m_finalX = m_finalWidth * m_offsetX + (extent * m_x + x);
    if (fixed) {
        float size = m_width * (!sizeBase ? (float)screen : sizeBase->m_finalWidth);
        m_finalWidth = size * m_shownX;
    } else {
        vector2 textSize = ContentNaturalSize(m_finalFont);
        float right = m_finalX + textSize.x;
        for (CWidget* child = FirstOf(this); child; child = NextOf(child)) {
            if (child->m_isActive && !In(child, kIsIgnored)) {
                child->Finalize();
                if (In(this, 0x400)) right = *max__H1Zf_5x_stdRCX01T1_RCX01(right, m_finalX + child->m_finalWidth);
                else right = *max__H1Zf_5x_stdRCX01T1_RCX01(right, child->m_finalX + child->m_finalWidth);
            }
        }
        m_finalWidth = right - m_finalX;
        if (!In(this, 0x200000)) m_finalWidth *= m_finalScaleX;
    }
    if (!In(this, kFixedAcross)) m_finalX = m_finalWidth * m_offsetX + (extent * m_x + x);
}

// 0x800F1674
void CWidget::FinalizeY() {
    int screen = _g_Game->ScreenHeight();
    CWidget* parent = ParentOf(this);
    m_finalHeight = 0.0f;
    bool fixed = m_height != 0.0f;
    CWidget* sizeBase = In(this, kSizeFromSiblingDown) ? PreviousActiveSibling(kIsIgnored) : parent;
    CWidget* base = In(this, kPlaceFromSiblingDown) ? PreviousActiveSibling(kIsIgnored) : parent;
    float y = base ? base->m_finalY : 0.0f;
    if (In(this, kFixedDown)) {
        y = m_y;
        m_finalY = y;
    } else if (!base && In(this, kPlaceFromSiblingDown) && parent) {
        y = parent->ContentNaturalSize(parent->m_finalFont).y * parent->m_finalScaleY + parent->m_finalY;
    } else if (In(this, kFollowsDown)) {
        CWidget* before = PreviousActiveSibling(kIsIgnored);
        if (before) y = before->m_finalY + before->m_finalHeight;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->m_finalHeight;
    if (!In(this, kFixedDown)) m_finalY = m_finalHeight * m_offsetY + (extent * m_y + y);
    if (fixed) {
        float size = m_height * (!sizeBase ? (float)screen : sizeBase->m_finalHeight);
        m_finalHeight = size * m_shownY;
    } else {
        vector2 textSize = ContentNaturalSize(m_finalFont);
        float bottom = m_finalY + textSize.y;
        for (CWidget* child = FirstOf(this); child; child = NextOf(child)) {
            if (child->m_isActive && !In(child, kIsIgnored)) {
                child->Finalize();
                bottom = *max__H1Zf_5x_stdRCX01T1_RCX01(bottom, child->m_finalY + child->m_finalHeight);
            }
        }
        m_finalHeight = (bottom - m_finalY) * m_finalScaleY;
    }
    if (!In(this, kFixedDown)) m_finalY = m_finalHeight * m_offsetY + (extent * m_y + y);
}

// 0x800F19EC
void CWidget::FinalizeMiscellaneous() {
    CWidget* parent = ParentOf(this);
    PairAt(m_finalScaleX) = PairAt(m_shownX);
    m_finalFont = m_font;
    m_finalAlpha = Alpha();
    m_finalColor = m_color;
    m_finalEdgeColor = m_edgeColor;
    if (!parent) {
        if (m_children.m_count > 0) {
            m_width = m_width == 0.0f && !In(this, 0x400) ? 1.0f : m_width;
            m_height = m_height == 0.0f ? 1.0f : m_height;
        }
        if (IsUnset(m_finalColor)) m_finalColor = White;
        if (IsUnset(m_finalEdgeColor)) m_finalColor = White;
    } else {
        if (!m_finalFont) m_finalFont = parent->m_finalFont;
        m_finalAlpha *= parent->m_finalAlpha;
        m_finalScaleX *= parent->m_finalScaleX;
        m_finalScaleY *= parent->m_finalScaleY;
        if (IsUnset(m_finalColor)) m_finalColor = parent->m_finalColor;
        if (IsUnset(m_finalEdgeColor)) m_finalEdgeColor = parent->m_finalEdgeColor;
    }
    if (!m_finalFont) m_finalFont = 1;
}

// 0x800F1C08
vector2 CWidget::ContentNaturalSize(int font) const {
    vector2 size;
    size.x = 0.0f;
    size.y = 0.0f;
    const char* text = FinalText();
    if (font && text && *text) {
        if (In(this, kHasLines)) {
            CFont* face = _g_Game->m_fonts->Get(font);
            const char* line = text;
            float width = 0.0f;
            for (const char* end = x_strchr__FPCcc(line, 10); end; end = x_strchr__FPCcc(line, 10)) {
                width = Larger(face->Width(line, end - line), width);
                size.y += face->metrics->lineHeight;
                line = end + 1;
            }
            size.x = Larger(face->Width(line), width);
            size.y += face->metrics->lineHeight;
        } else {
            CFont* face = _g_Game->m_fonts->Get(font);
            size.x += face->Width(text);
            size.y += face->metrics->lineHeight;
        }
    }
    size.x *= m_letterWidth;
    size.y *= m_letterHeight;
    return size;
}

// 0x800F1DD0
CWidget* CWidget::FindFocusAfter(CWidget* from, int wrap) {
    CWidget* found = 0;
    CWidget* widget = !from ? FirstOf(this) : NextOf(from);
    for (; !found && widget; widget = NextOf(widget))
        if (CanHaveFocus(widget)) found = widget;
    if (found) return found;
    if (wrap && from)
        for (ListIterator it(HeadOf(m_children)); !found && it.node; it.next())
            if (CanHaveFocus(it.node)) found = it.node;
    return found;
}

// 0x800F1EDC
CWidget* CWidget::FindFocusBefore(CWidget* from, int wrap) {
    CWidget* found = 0;
    CWidget* widget = !from ? LastOf(m_children) : PreviousOf(from);
    for (; !found && widget; widget = PreviousOf(widget))
        if (CanHaveFocus(widget)) found = widget;
    if (!found && wrap && from) {
        ListIterator it(TailOf(m_children));
        for (; !found && it.node; it.previous())
            if (CanHaveFocus(it.node)) found = it.node;
    }
    return found;
}

// 0x800F1FF4
static inline float Gap(float low, float size, float from, float to) {
    float high = low + size;
    if (low > to) return low - to;
    if (high < from) return from - high;
    return 0.0f;
}
CWidget* CWidget::FindFocusRight(float tolerance, int wrap, int player) const {
    const CLevel* level = m_level;
    if (!m_isFinal) const_cast<CWidget*>(this)->Finalize();
    float from = m_finalY, size = m_finalHeight, to = from + size, edge = m_finalX;
    CWidget *wrapped = 0, *found = 0;
    float nearest = 1e30f;
    for (DeepIterator it(ActorsOf(level)); it != DeepIterator((CActor*)0); it.next()) {
        CWidget* widget = AsWidget(it.get());
        if (widget && widget != this && CanHaveFocus(widget) && Accepts(widget, player)) {
            if (!widget->m_isFinal) widget->Finalize();
            if (Gap(widget->m_finalY, widget->m_finalHeight, from, to) <= tolerance * size) {
                if (widget->m_finalX < edge) {
                    if (wrap && widget->m_finalX < nearest) { wrapped = widget; nearest = widget->m_finalX; }
                } else if (widget->m_finalX < nearest) found = widget;
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F2268
CWidget* CWidget::FindFocusLeft(float tolerance, int wrap, int player) const {
    const CLevel* level = m_level;
    if (!m_isFinal) const_cast<CWidget*>(this)->Finalize();
    float from = m_finalY, size = m_finalHeight, to = from + size, edge = m_finalX;
    CWidget* wrapped = 0; float farthest = -1e30f; CWidget* found = 0; float nearest = -1e30f;
    for (DeepIterator it(ActorsOf(level)); it != DeepIterator((CActor*)0); it.next()) {
        CWidget* widget = AsWidget(it.get());
        if (widget && widget != this && CanHaveFocus(widget) && Accepts(widget, player)) {
            if (!widget->m_isFinal) widget->Finalize();
            if (Gap(widget->m_finalY, widget->m_finalHeight, from, to) <= tolerance * size) {
                if (widget->m_finalX > edge) {
                    if (wrap && widget->m_finalX > farthest) { wrapped = widget; farthest = widget->m_finalX; }
                } else if (widget->m_finalX > nearest) { found = widget; nearest = widget->m_finalX; }
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F24EC
CWidget* CWidget::FindFocusAbove(float tolerance, int wrap, int player) const {
    const CLevel* level = m_level;
    if (!m_isFinal) const_cast<CWidget*>(this)->Finalize();
    float from = m_finalX, size = m_finalWidth, to = from + size, edge = m_finalY;
    CWidget* wrapped = 0; float farthest = -1e30f; CWidget* found = 0; float nearest = -1e30f;
    for (DeepIterator it(ActorsOf(level)); it != DeepIterator((CActor*)0); it.next()) {
        CWidget* widget = AsWidget(it.get());
        if (widget && widget != this && CanHaveFocus(widget) && Accepts(widget, player)) {
            if (!widget->m_isFinal) widget->Finalize();
            if (Gap(widget->m_finalX, widget->m_finalWidth, from, to) <= tolerance * size) {
                if (widget->m_finalY > edge) {
                    if (wrap && widget->m_finalY > farthest) { wrapped = widget; farthest = widget->m_finalY; }
                } else if (widget->m_finalY > nearest) { found = widget; nearest = widget->m_finalY; }
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F2770
CWidget* CWidget::FindFocusBelow(float tolerance, int wrap, int player) const {
    const CLevel* level = m_level;
    if (!m_isFinal) const_cast<CWidget*>(this)->Finalize();
    float from = m_finalX, size = m_finalWidth, to = from + size, edge = m_finalY;
    CWidget* wrapped = 0; float farthest = 1e30f; CWidget* found = 0; float nearest = 1e30f;
    for (DeepIterator it(ActorsOf(level)); it != DeepIterator((CActor*)0); it.next()) {
        CWidget* widget = AsWidget(it.get());
        if (widget && widget != this && CanHaveFocus(widget) && Accepts(widget, player)) {
            if (!widget->m_isFinal) widget->Finalize();
            if (Gap(widget->m_finalX, widget->m_finalWidth, from, to) <= tolerance * size) {
                if (widget->m_finalY < edge) {
                    if (wrap && widget->m_finalY < farthest) { wrapped = widget; farthest = widget->m_finalY; }
                } else if (widget->m_finalY < nearest) { found = widget; nearest = widget->m_finalY; }
            }
        }
    }
    return found ? found : wrapped;
}
extern "C" {
extern const CProperty m_MemberProperties__7CWidget[] = {
    {"w_t", 15, 680, 0},
    {"w_bm", 15, 828, 0},
    {"w_xlay", 14, 644, 0},
    {"w_ylay", 14, 648, 0},
    {"w_fsx", 13, 720, 0},
    {"w_fsy", 13, 724, 0},
    {"w_sp", 4, 636, 0},
    {"w_wc", 5, 640, 0},
    {"w_dsx", 13, 728, 0},
    {"w_dsy", 13, 732, 0},
    {"w_u1", 13, 744, 0},
    {"w_v1", 13, 748, 0},
    {"w_u2", 13, 752, 0},
    {"w_v2", 13, 756, 0},
    {0, 0, 0, 0},
};
}

// 0x800F29F4
int CWidget::ParseProperty(CTextFileParser& parser) {
    bool parsed = false;
    if (parser.GetProperty(this, m_MemberProperties__7CWidget)) {
        parsed = true;
        if (parser == "w_t") CTextId::TranslateEscapeSequences(m_text);
        else if (parser == "w_sp") {
            if (m_options & 1) m_state |= kCanHaveFocus;
            else m_state &= ~kCanHaveFocus;
            if (m_options & 2) m_state |= 0x800000;
            else m_state &= ~0x800000;
        }
    } else if (CActor::ParseProperty(parser)) parsed = true;
    else if (m_textId.ParseProperty(parser, "w_tmf", "w_tmn")) parsed = true;
    else if (CTextSubstitution::IsProperty(parser)) {
        if (CTextSubstitution::IsStartedBy(parser)) {
            CSubstitutions& list = m_substitutions;
            CTextSubstitution* substitution = new CTextSubstitution;
            list.push_back(substitution);
            list.back()->ParseProperty(parser);
        } else {
            CSubstitutions& list = m_substitutions;
            if (list.any()) list.back()->ParseProperty(parser);
        }
        parsed = true;
    } else if (parser == "w_fon") {
        m_font = _g_Game->m_fonts->Add(parser.Value());
    } else if (parser == "w_fc") {
        ReadColor(parser, m_color);
        m_color.a = 255;
        parsed = true;
    } else if (parser == "w_fbc") {
        ReadColor(parser, m_edgeColor);
        m_edgeColor.a = 255;
        parsed = true;
    } else if (parser == "w_dsc") {
        ReadColor(parser, m_shadowColor);
        m_shadowColor.a = 255;
        parsed = true;
    } else if (parser == "w_bc") {
        unsigned char alpha = m_background.a;
        ReadColor(parser, m_background);
        m_background.a = alpha;
        parsed = true;
    } else if (parser == "w_ba") {
        float alpha;
        parser.Get(&alpha);
        m_background.a = (int)(alpha * 255.99f);
        parsed = true;
    } else if (m_textHistory.ParseProperty(parser, "w_thf", "w_thi")) parsed = true;
    return parsed;
}

// Puts the folder of the language before the name of the file
static inline void Localize(Languages::LanguageType language, x_std::string& name) {
    if (language) {
        unsigned int slash = name.find_last_of("\\/", npos__Q25x_std6string);
        if (slash != npos__Q25x_std6string) {
            name.insert(slash, Languages::Info(language)->name);
            name.insert(slash, 1, '\\');
        }
    }
}

// 0x800F2E98
void CWidget::LoadSprite() {
    m_sprite.Set(0);
    if (m_spriteName.length()) {
        m_sprite.Set(new CScreenSprite(1));
        int isLoaded = 0;
        if ((m_options & 4) && _g_Game->m_language) {
            x_std::string name(m_spriteName);
            Localize(_g_Game->m_language, name);
            x_std::string file(_g_Game->DataFileName(name.c_str()));
            file += 'x';
            if (_STDIO_FileExists(file.c_str())) isLoaded = m_sprite.m_object->Load(0, name.c_str());
        }
        if (isLoaded || m_sprite.m_object->Load(0, m_spriteName.c_str())) {
            m_sprite.m_object->m_index = 0;
            m_sprite.m_object->m_alignment = 0;
            m_sprite.m_object->m_isInCamera = 0;
            if (m_corners[0].m_u != m_corners[1].m_u) m_sprite.m_object->SetUV(m_corners[0].m_u, m_corners[0].m_v, m_corners[1].m_u, m_corners[1].m_v);
        }
    }
}
typedef unsigned char Byte;
ReverseColor m_DebugOutlineColor__7CWidget(Byte(255), Byte(255), Byte(0), Byte(255));
ReverseColor White(Byte(255), Byte(255), Byte(255), Byte(255));
ReverseColor NoColor(Byte(0), Byte(0), Byte(0), Byte(255));

// The inline functions after this point belong to this file: the compiler writes them after the static initializer.

// 0x800F3160
// Name INFERRED (not recovered): describes what the code does.
inline const CActor::dynamic_cast_info_type* CWidget::dynamic_cast_info() const { return &m_dynamic_cast_info; }

// 0x800F316C
inline CActor* CWidget::Make(const char* name, const char* className, const char* geometryFileName) { return new CWidget(name, className, geometryFileName); }

// 0x800F31B4
inline CWidget::~CWidget() {
    delete m_autoRepeat;
    m_autoRepeat = 0;
    ClearSubstitutions();
}

// 0x800F3278
inline int CWidget::HandleAccept() {
    int handled = 0;
    if (m_acceptFunction) m_acceptFunction(this);
    else if (m_focus) handled = m_focus->HandleAccept();
    if (In(this, kQuitsOnAccept)) Quit();
    return handled;
}

// 0x800F330C
inline int CWidget::HandleSelect() {
    int handled = 0;
    if (m_focus) handled = m_focus->HandleSelect();
    return handled;
}

// 0x800F3350
inline int CWidget::HandleStart() {
    int handled = 0;
    if (m_focus) handled = m_focus->HandleStart();
    return handled;
}

// 0x800F3394
inline int CWidget::HandleCancel() {
    int handled = 0;
    if (m_focus) handled = m_focus->HandleCancel();
    if (In(this, kQuitsOnCancel)) Quit();
    return handled;
}

// 0x800F3410
inline int CWidget::HandleQuit() {
    if (ParentOf(this)) ParentOf(this)->HandleQuit();
    if (In(this, kEndsOnQuit)) End();
    return 1;
}

// 0x800F3494
inline void CWidget::Quit() { HandleQuit(); }

// 0x800F34C8
inline int CWidget::HandleButtonsJustReleased(unsigned int released, unsigned int held) { return 0; }

// 0x800F34D0
inline int CWidget::HandleGotFocus() {
    bool handled = false;
    if (FindFocusAfter(0, 0)) {
        ChangeFocus(FindFocusAfter(0, 0));
        handled = true;
    }
    return handled;
}

// 0x800F3534
inline int CWidget::HandleLosingFocus() { return 0; }

// 0x800F353C
inline void CWidget::Setup() {
    CActor::Setup();
    SetRenderOrder(114);
    m_privateSettings |= 0x2000;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    m_state |= kHasLines;
    LoadSprite();
}

// 0x800F35A0
inline void CWidget::End() {
    if (ParentOf(this) && ParentOf(this)->m_focus == this) ParentOf(this)->m_focus = 0;
    CActor::End();
}

// 0x800F35E0
inline CWidget* CWidget::FinalFocus() {
    CWidget* leaf = m_focus;
    while (leaf && leaf->m_focus) leaf = leaf->m_focus;
    return leaf;
}

// 0x800F3618
inline void CWidget::ChangeFocus(CWidget* target) {
    if (m_focus != target) {
        if (!target) {
            if (m_focus) {
                m_focus->HandleLosingFocus();
                m_focus = target;
            }
        } else {
            CWidget* child = target;
            while (child && ParentOf(child) != this) child = ParentOf(child);
            if (m_focus && m_focus != child) {
                m_focus->HandleLosingFocus();
                m_focus = 0;
            }
            m_focus = child;
            child->HandleGotFocus();
            if (child != target) child->ChangeFocus(target);
        }
    }
}

// 0x800F3708
inline void CWidget::Finalize() {
    if (m_isActive) {
        FinalizeMiscellaneous();
        FinalizeX();
        FinalizeY();
        m_isFinal = 1;
        for (CWidget* child = FirstOf(this); child; child = NextOf(child)) child->Finalize();
    }
}

// 0x800F3798
inline CWidget* CWidget::PreviousActiveSibling(unsigned int ignoredState) {
    CWidget* found = 0;
    for (ListIterator it(PreviousOf(this)); !found && it.node; it.previous())
        if (it.node->m_isActive && !In(it.node, ignoredState)) found = it.node;
    return found;
}

// 0x800F37F0
inline void CWidget::RestartAutoRepeat() {
    if (m_autoRepeat) {
        m_autoRepeat->m_held = 0;
        m_autoRepeat->m_time = m_autoRepeat->m_delay;
        m_autoRepeat->m_timeLeft = m_autoRepeat->m_time;
    }
}

// 0x800F3820
inline void CWidget::SetSprite(const char* name) {
    m_spriteName = name;
    LoadSprite();
}

// 0x800F3858
inline void CWidget::AddTextSubstitution(CTextSubstitution* substitution) {
    if (substitution) m_substitutions.push_back(substitution);
}

// 0x800F388C
inline void CWidget::ClearSubstitutions() {
    while (m_substitutions.any()) {
        delete m_substitutions.back();
        m_substitutions.pop_back();
    }
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026A600[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026A628 = 0.0f;
extern const float lbl_8026A62C = 40.0f;
extern const float lbl_8026A630 = 400.0f;
extern const float lbl_8026A634 = 0.5f;
extern const float lbl_8026A638 = -0.5f;
extern const float lbl_8026A63C = 0.5f;
extern const float lbl_8026A640 = -0.5f;
extern const float lbl_8026A644 = 0.5f;
extern const float lbl_8026A648 = -0.5f;
extern const float lbl_8026A64C = 0.0f;
extern const float lbl_8026A650 = -1.0f;
extern const float lbl_8026A654 = 1.0f;
extern const float lbl_8026A658 = 0.0f;
extern const float lbl_8026A65C = 0.0f;
extern const float lbl_8026A660 = -1.0f;
extern const float lbl_8026A664 = 0.0f;
extern const float lbl_8026A668 = 1.0f;
extern const float lbl_8026A66C = 0.0f;
extern const float lbl_8026A670 = 1.0f;
extern const float lbl_8026A674 = -1.0f;
extern const float lbl_8026A678 = 0.0f;
extern const float lbl_8026A67C = 1.0f;
extern const float lbl_8026A680 = -1.0f;
extern const float lbl_8026A684 = 0.0f;
extern const float lbl_8026A688 = 0.0f;
extern const float lbl_8026A68C = 0.0f;
}
