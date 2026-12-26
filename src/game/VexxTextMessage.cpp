// Vexx (GJXP51) - CTextMessageHandler and CVexxTextMessage: the box with texts at the bottom of the screen
// Range: 0x801A0C3C - 0x801A330C (9936 bytes, 25 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8027DDC8-0x8027DF9C, so the constants must stay literals.
#pragma implementation "vexx_text_message.hpp"
#include "game/vexx_text_message.hpp"
#include "game/screen_sprite.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027DDC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027DDF4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027DE10[] = "Filename not saved in release builds.";
}

// One controller. The buttons are bits.
struct CPadState {
    int m_held;
    int unknown4;
    int m_pressed;
    char unknown12[72];
};
struct CPads {
    char unknown0[24];
    CPadState m_pads[4];    // 24
};

struct CFontCharacter {
    float m_width;
    float m_height;
};
struct CFont {
    int unknown0[2];
    int m_numCharacters;            // 8
    int unknown12;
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
struct CFontList {
    int m_allocator;
    CFont** m_first;

    CFont*& operator[](int i) const { return m_first[i]; }
};
class CFonts {
public:
    CFont* DefaultFont() __asm__("DefaultFont__6CFontsCFv");
    int Add(const char* fileName);
    CFont* Font(int id) {
        if (id == 0) {
            return DefaultFont();
        }
        return m_fonts[id];
    }

private:
    CFontList m_fonts;
};
class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;

    char unknown0[164];
    CFonts* m_fonts;        // 164
};
class CDialogBackground {
public:
    static CDialogBackground* DialogBackground(CLevel& level);
    void SlideIn();
    void SlideOut();
};
struct view {
    int m_words[110];

    view();
    ~view();
    void SetViewport(int left, int top, int right, int bottom);
};
// The pictures of the buttons. The library function draws a part of the screen.
enum HotPoint { TOP_LEFT, TOP_CENTER, TOP_RIGHT, CENTER_LEFT };
void DrawButton(CScreenSprite* sprite, HotPoint hotPoint, float x, float y, int index, float alpha, float scaleX, float scaleY, int useActiveView)
    __asm__("DrawTexture__13CScreenSpriteFQ213CScreenSprite8HotPointffifffi");

extern "C" {
extern CPads m_joystick__13CInputManager;
extern CGame* _g_Game;
extern CGame* _g_JinxedGame;
int s_ButtonPicturesLoaded = 0;                // 1 when the pictures of the buttons are loaded
extern const char* ButtonGraphics__13ResourceNames[];
extern const char AstaranFont__13ResourceNames[];       // the name of the Astani font
extern const char DefaultFont__13ResourceNames[];       // the name of the English font

int PauseScreenActive__11CJinxedGameFv(CGame* game);           // 1 while the level selection is on the screen
void ENG_GetResolution__FRiRi(int& width, int& height);
const view& ENG_GetActiveView__Fv();
void ENG_SetActiveView__FRC4view(const view&);
void DRAW_SetMode__FUi(unsigned int mode);
char NormalizeCharacter__Fi(char c);               // CTextId::NormalCharacter
void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(MessageText& text);
unsigned int x_strlen__FPCc(const char* text);
CVexxTextMessage** find_PP16CVexxTextMessage_P16CVexxTextMessage___5x_stdFPP16CVexxTextMessagePP16CVexxTextMessageRCP16CVexxTextMessage(CVexxTextMessage** first, CVexxTextMessage** last, CVexxTextMessage* const& value);  // find
}
float x_cos(float angle);

static inline bool HasControl(CActor* actor) { return actor->m_joystick != 0 && actor->JoystickIsActive(); }
static inline bool CanReleaseControl(CActor* actor) { return actor->m_joystick != 0 && actor->InUseJoysticksAreActive(); }
static inline bool Held(CActor* actor, int button) { return (m_joystick__13CInputManager.m_pads[actor->m_joystick->m_joystick.m_number].m_held & button) != 0; }
static inline bool Pressed(CActor* actor, int button) { return (m_joystick__13CInputManager.m_pads[actor->m_joystick->m_joystick.m_number].m_pressed & button) != 0; }
static inline bool IsTimed(const CVexxTextMessage* message) { return message->m_needsButton == 0 || message->m_duration > 0.0f; }
static inline bool Exists(const safe_ptr<CActor>& actor) {
    bool exists = true;
    if (!actor.target_8) exists = false;
    return exists;
}
// Data of message cause 50: what the text message did
struct CTextMessageEvent {
    int m_code;

    CTextMessageEvent() {}
    CTextMessageEvent(int code) : m_code(code) {}
};

// All actors of a level, children included
struct CDeepIterator {
    CActor* m_actor;

    CDeepIterator(const CActorTree* tree) : m_actor(reinterpret_cast<const int*>(tree)[2] ? *reinterpret_cast<CActor* const*>(tree) : 0) {}
    bool IsValid() const { return m_actor != 0; }
    CActor* operator->() const { return m_actor; }
    void operator++() __asm__("__pp__Q210CActorTree18CConstDeepIteratorFv");
};

Messages* CTextMessageHandler::m_Messages;
float CTextMessageHandler::m_MaximumTextWidth;
float CTextMessageHandler::m_MaximumTextHeight;
int CTextMessageHandler::m_AstaranFontId;
int CTextMessageHandler::m_EnglishFontId;
int CTextMessageHandler::m_ClipTop;
int CTextMessageHandler::m_ClipLeft;
int CTextMessageHandler::m_ClipBottom;
int CTextMessageHandler::m_ClipRight;
CScreenSprite* CTextMessageHandler::m_ButtonSprites[11];

// 0x801A0C3C (312 bytes)
CTextMessageHandler::CTextMessageHandler() {
    m_message = 0;
    m_state = 0;
    m_startX = 0.25f;
    m_startY = 1.2f;
    m_endX = 0.25f;
    m_endY = 0.78f;
    m_slideInTime = 0.2f;
    m_slideOutTime = 1.0f;
    m_holdTime = 3.0f;
    m_stateTime = 0.0f;
    m_slide = 0.0f;
    m_elapsed = 0.0f;
    SetJoystickDoesNotNeedRestored();
    SetRenderOrder(115);
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    m_width = 360.0f;
    m_height = 72.0f;
    m_width = 360.0f;  // INFERRED: set twice. Retail loads this number first, a trace of a second assignment
    m_privateSettings |= 0x2000;
    CFonts* fonts = _g_Game->m_fonts;
    m_MaximumTextWidth = m_width;
    m_MaximumTextHeight = m_height;
    m_AstaranFontId = fonts->Add(AstaranFont__13ResourceNames);
    m_EnglishFontId = _g_Game->m_fonts->Add(DefaultFont__13ResourceNames);
}

// 0x801A0D74 (188 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CTextMessageHandler::DeleteMessages() {
    if (m_Messages != 0) {
        for (int i = m_Messages->size(); i != 0; i--) {
            int index = i - 1;
            CVexxTextMessage* message = (*m_Messages)[index];
            if (m_level == message->m_level) {
                delete message;
                m_Messages->erase(m_Messages->begin() + (i - 1));
            }
        }
    }
}

// 0x801A0E30 (308 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CTextMessageHandler::Reset() {
    DeleteMessages();
    SetActive(1);
    m_message = 0;
    m_state = 0;
    m_startX = 0.25f;
    m_startY = 1.2f;
    m_endX = 0.25f;
    m_endY = 0.78f;
    m_slideInTime = 0.2f;
    m_slideOutTime = 1.0f;
    m_holdTime = 3.0f;
    m_stateTime = 0.0f;
    m_slide = 0.0f;
    m_elapsed = 0.0f;
    SetJoystickDoesNotNeedRestored();
    SetRenderOrder(115);
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    m_width = 360.0f;
    m_height = 72.0f;
    m_width = 360.0f;  // INFERRED: set twice. Retail loads this number first, a trace of a second assignment
    m_privateSettings |= 0x2000;
    CFonts* fonts = _g_Game->m_fonts;
    m_MaximumTextWidth = m_width;
    m_MaximumTextHeight = m_height;
    m_AstaranFontId = fonts->Add(AstaranFont__13ResourceNames);
    m_EnglishFontId = _g_Game->m_fonts->Add(DefaultFont__13ResourceNames);
}

// 0x801A0F64 (196 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CTextMessageHandler::LoadButtons() {
    if (s_ButtonPicturesLoaded != 0) return;
    for (int i = 0; i < 11; i++) {
        CTextMessageHandler::m_ButtonSprites[i] = new CScreenSprite(1);
        CTextMessageHandler::m_ButtonSprites[i]->m_alignment = 4;
        CTextMessageHandler::m_ButtonSprites[i]->Load(0, ButtonGraphics__13ResourceNames[i]);
        CTextMessageHandler::m_ButtonSprites[i]->m_isInCamera = 0;
        CTextMessageHandler::m_ButtonSprites[i]->m_isInCamera = 1;
        CTextMessageHandler::m_ButtonSprites[i]->m_index = 0;
    }
    s_ButtonPicturesLoaded = 1;
}

static inline float CosineInterpolate(float from, float to, float t) {
    return from + (1.0f - x_cos(t * 3.14159265f)) * 0.5f * (to - from);
}

// 0x801A1028 (2212 bytes)
void CTextMessageHandler::Update(float elapsed) {
    m_elapsed = elapsed;
    if (m_joystickNeedsRestored) {
        m_restoreTimer -= elapsed;
        if (m_restoreTimer <= 0.0f) {
            m_level->Player(0)->RestoreJoystick();
            SetJoystickDoesNotNeedRestored();
        }
    }
    if (HasControl(this) && m_message && !IsTimed(m_message)) {
        if (Held(this, 0x1000)) {
            if (m_buttonReleased) elapsed *= 20.0f;
        } else {
            m_buttonReleased = 1;
        }
    }
    CActor::Update(elapsed);

    if (m_Messages) {
        if (!m_message) {
            if (!m_Messages->empty()) {
                m_message = m_Messages->front();
                m_buttonReleased = 1;
                AddChild(m_message);
                if (m_message->m_needsButton && m_level && m_level->Player(0)
                    && CanReleaseControl(m_level->Player(0))) {
                    if (HasControl(m_level->Player(0))) {
                        m_message->m_restoresJoystick = 1;
                    }
                    m_level->Player(0)->ReleaseJoystick();
                    SetJoystickDoesNotNeedRestored();
                }
                m_Messages->erase(m_Messages->begin());
            }
        } else {
            if (m_message->m_canBeSkipped && m_Messages->size() > 1) {
                m_message->m_done = 1;
            }
            if (m_message->m_done) {
                if (Exists(m_message->m_listener) && !m_message->m_silent) {
                    CTextMessageEvent event(0);
                    static_cast<CActor*>(m_message->m_listener)->HandleCause(50, 0, &event);
                }
                if (m_message->m_needsButton && m_message->m_restoresJoystick && m_level
                    && m_level->Player(0)) {
                    SetJoystickNeedsRestored();
                }
                DetachChild(m_message);
                RemoveChild(m_message);
                delete m_message;
                CVexxTextMessage** found = find_PP16CVexxTextMessage_P16CVexxTextMessage___5x_stdFPP16CVexxTextMessagePP16CVexxTextMessageRCP16CVexxTextMessage(m_Messages->begin(), m_Messages->end(), m_message);
                if (found != m_Messages->end()) {
                    m_Messages->erase(found);
                }
                m_message = 0;
                if (!m_Messages->empty()) {
                    m_message = m_Messages->front();
                    m_buttonReleased = 1;
                    while (m_message && m_message->m_canBeSkipped && m_Messages->size() > 1) {
                        m_Messages->erase(m_Messages->begin());
                        if (m_Messages->empty()) {
                            m_message = 0;
                        } else {
                            m_message = m_Messages->front();
                        }
                    }
                    if (m_message) {
                        AddChild(m_message);
                        m_Messages->erase(m_Messages->begin());
                        if (m_level && m_level->Player(0) && m_message->m_needsButton
                            && CanReleaseControl(m_level->Player(0))) {
                            if (HasControl(m_level->Player(0))) {
                                m_message->m_restoresJoystick = 1;
                            }
                            m_level->Player(0)->ReleaseJoystick();
                            SetJoystickDoesNotNeedRestored();
                        }
                    }
                }
                if (!m_message) {
                    m_message = 0;
                    m_state = 3;
                    CDialogBackground::DialogBackground(*m_level)->SlideOut();
                }
            }
        }
    }

    m_stateTime += elapsed;
    switch (m_state) {
    case 0:
        if (m_message) {
            m_state = 1;
            m_slide = 0.0f;
            m_stateTime = 0.0f;
        }
        break;
    case 1:
        if (m_stateTime >= m_slideInTime) {
            m_state = 2;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = m_stateTime / m_slideInTime;
        }
        break;
    case 2:
        if (m_message) {
            m_stateTime = 0.0f;
        } else if (m_stateTime >= m_holdTime) {
            m_state = 3;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        }
        break;
    case 3:
        if (m_message) {
            m_state = 1;
            m_stateTime = m_slide * m_slideInTime;
        } else if (m_stateTime >= m_slideOutTime) {
            m_state = 0;
            m_slide = 0.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = 1.0f - m_stateTime / m_slideOutTime;
        }
        break;
    }

    if (m_state) {
        float slideX = CosineInterpolate(m_startX, m_endX, m_slide);
        float slideY = CosineInterpolate(m_startY, m_endY, m_slide);
        float x = _g_JinxedGame->ScreenWidth() * slideX;
        float y = _g_JinxedGame->ScreenHeight() * slideY;
        SetPosition(x, y);
        float bottom = y + m_height - 1.0f;
        float right = x + m_width - 1.0f;
        CTextMessageHandler::m_ClipTop = (int)y;
        CTextMessageHandler::m_ClipBottom = (int)bottom;
        CTextMessageHandler::m_ClipLeft = (int)x;
        CTextMessageHandler::m_ClipRight = (int)right;
        if (CTextMessageHandler::m_ClipBottom < 0) CTextMessageHandler::m_ClipBottom = 0;
        if (CTextMessageHandler::m_ClipRight < 0) CTextMessageHandler::m_ClipRight = 0;
        if (CTextMessageHandler::m_ClipTop > _g_JinxedGame->ScreenHeight() - 1) CTextMessageHandler::m_ClipTop = _g_JinxedGame->ScreenHeight() - 1;
        if (CTextMessageHandler::m_ClipLeft > _g_JinxedGame->ScreenWidth() - 1) CTextMessageHandler::m_ClipLeft = _g_JinxedGame->ScreenWidth() - 1;
    }
}

// Continues behind a <pause>
static inline void ResumeText(CVexxTextMessage* message) {
    message->m_waiting = 0;
    message->m_shown++;
    message->m_promptScroll = 0.0f;
}

// 0x801A18CC (2036 bytes)
void CVexxTextMessage::Update(float elapsed) {
    CActor::Update(elapsed);
    CTextMessageHandler* owner = static_cast<CTextMessageHandler*>(m_parent);
    if (m_waiting || (m_shown == m_length && !IsTimed(this) && !m_isMenu)) {
        float step = owner->m_elapsed;
        m_promptScroll += step;
    }
    if (m_topLine + m_visibleLines < m_lineCount
        && (m_scrolling || m_line > m_topLine + m_visibleLines)) {
        int top = m_topLine;
        m_scroll += elapsed * 120.0f;
        m_topLine = (int)(m_scroll / m_lineHeight);
        if (m_topLine - top > 1) {
            m_topLine = top + 1;
            m_scroll = m_topLine * m_lineHeight;
        }
        if (!m_scrolling && m_scroll > m_topLine * m_lineHeight) {
            m_scroll = m_topLine * m_lineHeight;
        }
        if (m_line < m_topLine + m_visibleLines - 1) {
            m_scrolling = 0;
            m_scroll = m_topLine * m_lineHeight;
        }
    }
    SetPosition(owner->m_x, owner->m_y);
    m_age += elapsed;
    m_clock += elapsed;
    if (m_age > 0.5f && m_shown < m_length) {
        int running = 1;
        if (m_text[m_shown] == 7) {
            m_waiting = 1;
            if (HasControl(owner) && Pressed(owner, 0x1000)) {
                ResumeText(this);
                owner->m_buttonReleased = 0;
                CTextMessageEvent event;
                event.m_code = 2;
                for (CDeepIterator it(m_level->m_actors); it.IsValid(); ++it) {
                    it->HandleCause(50, 0, &event);
                }
            }
            running = 0;
        } else {
            float t = m_charTime;
            if (m_fast) {
                m_charTime = t + elapsed * 4.0f;
            } else {
                m_charTime = t + elapsed;
            }
        }
        while (m_charTime >= 0.05f && running && m_shown < m_length) {
            m_charTime -= 0.05f;
            if (m_shown < m_length && m_text[m_shown] == 10) {
                if (m_line < m_topLine + m_visibleLines - 1) {
                    if (running) {
                        m_shown++;
                        m_line++;
                    }
                } else {
                    m_scrolling = 1;
                    running = 0;
                }
            }
            if (running) {
                int shown = m_shown;
                if (m_text[shown] != 7) {
                    m_charTimes[shown] = m_clock;
                    m_shown++;
                }
                if (m_shown < m_length && m_text[m_shown] == 7) {
                    CTextMessageEvent event;
                    event.m_code = 1;
                    for (CDeepIterator it(m_level->m_actors); it.IsValid(); ++it) {
                        it->HandleCause(50, 0, &event);
                    }
                    running = 0;
                }
            }
        }
    }
    if (m_shown == m_length && HasControl(owner)) {
        if (m_isMenu) {
            if (Pressed(owner, 0x2000) && InputButtonCanRespond(4)) {
                m_choice = 4;
            }
            if (Pressed(owner, 0x1000) && InputButtonCanRespond(3)) {
                m_choice = 3;
            }
            if (Pressed(owner, 0x800) && InputButtonCanRespond(2)) {
                m_choice = 2;
            }
            if (Pressed(owner, 0x400) && InputButtonCanRespond(1)) {
                m_choice = 1;
            }
            if (m_choice) {
                m_done = 1;
                CTextMessageEvent event;
                event.m_code = 3;
                switch (m_choice) {
                case 1:
                    event.m_code = 3;
                    break;
                case 2:
                    event.m_code = 4;
                    break;
                case 3:
                    event.m_code = 5;
                    break;
                case 4:
                    event.m_code = 6;
                    break;
                }
                for (CDeepIterator it(m_level->m_actors); it.IsValid(); ++it) {
                    it->HandleCause(50, 0, &event);
                }
            }
        } else if (!IsTimed(this)) {
            if (Pressed(owner, 0x1000)) {
                m_done = 1;
            }
        } else {
            m_heldTime += elapsed;
            if (m_heldTime >= m_duration) {
                m_done = 1;
            }
        }
    }
}

// The characters -16 to -1 stand for pictures of buttons.
static inline bool IsIcon(char c) { return (c & ~0xF) == -16; }

// 0x801A20C0 (1636 bytes)
void CVexxTextMessage::Render() {
    int left = CTextMessageHandler::m_ClipLeft;
    int top = CTextMessageHandler::m_ClipTop;
    int right = CTextMessageHandler::m_ClipRight;
    int bottom = CTextMessageHandler::m_ClipBottom;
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
            int font = CTextMessageHandler::m_EnglishFontId;
            int visible = 1;
            int original = 1;
            if (!IsIcon(c)) {
                if (y < originY - m_lineHeight) {
                    visible = 0;
                } else if (m_charTimes[i] + 0.2f > m_clock) {
                    font = CTextMessageHandler::m_AstaranFontId;
                    original = 0;
                } else if (m_charTimes[i] + 0.2f + 0.4f > m_clock) {
                    float t = m_clock - m_charTimes[i] - 0.2f;
                    if (t < 0.2f) {
                        font = CTextMessageHandler::m_AstaranFontId;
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
                normal = NormalizeCharacter__Fi(c);
                width = _g_Game->m_fonts->Font(font)->CharacterWidth(normal);
            }
            column += (int)(width * 0.75f);
            if (visible) {
                if (IsIcon(c)) {
                    int icon = c + 15;
                    if (icon <= 11) {
                        CScreenSprite* sprite = CTextMessageHandler::m_ButtonSprites[icon];
                        view v;
                        v = ENG_GetActiveView__Fv();
                        if (left || top || right || bottom) {
                            v.SetViewport(left, top, right, bottom);
                            ENG_SetActiveView__FRC4view(v);
                            DRAW_SetMode__FUi(0x05353333);
                        } else {
                            DRAW_SetMode__FUi(0x05553333);
                        }
                        DrawButton(sprite, TOP_LEFT, (x - left) / (right - left),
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

    if (m_waiting || (m_shown == m_length && !IsTimed(this) && !m_isMenu)) {
        if ((int)(m_promptScroll * 2.0f) & 1) {
            CScreenSprite* sprite = CTextMessageHandler::m_ButtonSprites[2];
            float x = (originX + 360.0f) / _g_JinxedGame->ScreenWidth();
            float y = (originY + 36.0f) / _g_JinxedGame->ScreenHeight();
            DRAW_SetMode__FUi(0x05553333);
            DrawButton(sprite, CENTER_LEFT, x, y, 0, 1.0f, 1.0f, 1.0f, 0);
        }
    }
}

// 0x801A2724 (1176 bytes): returns the number of characters
int CVexxTextMessage::AssignAndFormatText(const char* text) {
    CFont* font = _g_Game->m_fonts->Font(CTextMessageHandler::m_EnglishFontId);
    float width = 0.0f;
    m_text = text;
    unsigned int index = 0;
    m_lineCount = 1;
    int lastSpace = 0;
    TranslateEscapeSequences__7CTextIdFRQ25x_std6string(m_text);

    unsigned int pos = m_text.find("<pause>", 0);
    while (pos != npos__Q25x_std6string) {
        m_text.replace(pos, 7, 1, 7);
        pos = m_text.find("<pause>", 0);
    }

    SearchAndReplaceText("<1>", (char)-15);
    SearchAndReplaceText("<2>", (char)-14);
    SearchAndReplaceText("<3>", (char)-13);
    SearchAndReplaceText("<4>", (char)-12);
    SearchAndReplaceText("<5>", (char)-11);
    SearchAndReplaceText("<6>", (char)-10);
    SearchAndReplaceText("<7>", (char)-9);
    SearchAndReplaceText("<8>", (char)-8);
    SearchAndReplaceText("<9>", (char)-7);
    SearchAndReplaceText("<10>", (char)-6);
    SearchAndReplaceText("<11>", (char)-5);

    if (m_hasPages != 0) {
        SearchAndReplaceText("\n", 32);
        SearchAndReplaceText("\a", 32);
    }

    pos = m_text.find("<respond", 0);
    if (pos != npos__Q25x_std6string) {
        do {
            m_text.replace(pos, 8, 1, 10);
            m_isMenu = 1;
            while (pos != npos__Q25x_std6string && m_text[pos] != '>') {
                char c = m_text[pos];
                unsigned int diff = (unsigned int)((int)c - '1');
                if (diff <= 3) {
                    SetInputButtonCanRespond((int)c - '0');
                }
                m_text.erase(pos, 1);
            }
            if (m_text[pos] == '>') {
                m_text.erase(pos, 1);
            }
            pos = m_text.find("<respond", 0);
        } while (pos != npos__Q25x_std6string);
    }

    int lines = 0;
    if (index < m_text.length()) {
        do {
        char c = m_text[index];
        if (c == 10) {
            lines++;
            m_lineCount += 1;
            width = 0.0f;
            if (m_hasPages != 0 && lines >= m_visibleLines) {
                m_text.insert(index, 1, 7);
                index++;
                lines = 0;
            }
        } else {
            if ((signed char)(m_text[index] & ~0xf) == -16) {
                width += 32.0f;
            } else {
                if (c == 32) {
                    lastSpace = index;
                }
                if (c != 7) {
                    int glyph = NormalizeCharacter__Fi((int)c);
                    float w;
                    if ((unsigned char)glyph < font->m_numCharacters) {
                        w = font->m_characters[glyph].m_width;
                    } else {
                        w = 0.0f;
                    }
                    width += w * 0.75f;
                }
            }
        }

        if (width > m_maximumWidth) {
            if (m_text[lastSpace] == 32) {
                m_text.replace(lastSpace, 1, 1, 10);
                lines++;
                if (m_hasPages != 0 && lines >= m_visibleLines) {
                    m_text.insert(lastSpace, 1, 7);
                    lastSpace++;
                    lines = 0;
                }
                m_lineCount += 1;
                index = lastSpace;
                width = 0.0f;
            }
        }
        index++;
        } while (index < m_text.length());
    }

    return m_text.length();
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_8027DF54[] = "Blocking on an async load for CRC=%x.\n";
// No function here reads these: they belong to functions that the original linker removed.
extern "C" const float lbl_8027DF7C[] = {0.0f, 0.0f};

// The short functions. The compiler writes them behind the others.
// 0x801A2BBC
inline CTextMessageHandler::~CTextMessageHandler() { DeleteMessages(); }

// 0x801A2C04
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CTextMessageHandler::DeleteButtons() {
    if (s_ButtonPicturesLoaded != 0) {
        for (int i = 0; i < 11; i++) {
            delete CTextMessageHandler::m_ButtonSprites[i];
        }
        s_ButtonPicturesLoaded = 0;
    }
}

// 0x801A2C84: a duration below 0 ends all messages
inline void CTextMessageHandler::Spawn(const char* text, color tint, CActor* listener, int needsButton, int isFast, int canBeSkipped, int hasPages,
                                       float duration, const color* corners) {
    if (duration < 0.0f) {
        if (m_message != 0) {
            m_message->m_done = 1;
            m_message->m_silent = 1;
        }
        if (m_Messages != 0) {
            while (!m_Messages->empty()) {
                delete m_Messages->back();
                m_Messages->pop_back();
            }
        }
        return;
    }
    CVexxTextMessage* message = new CVexxTextMessage(text, tint, listener, m_MaximumTextWidth, needsButton, isFast, canBeSkipped, hasPages, duration, corners);
    if (m_Messages == 0) {
        m_Messages = new Messages;
        m_Messages->reserve(5);
    }
    m_Messages->push_back(message);
}

inline void CTextMessageHandler::Render() {
    if (m_state != 0) {
        if (PauseScreenActive__11CJinxedGameFv(_g_JinxedGame) == 0) {
            CActor::Render();
        }
    }
}

inline void CTextMessageHandler::Setup() {
    CActor::Setup();
    unknown115 = 2;
    if (m_level && m_level->Player(0) && HasControl(m_level->Player(0))) {
        SetJoystick(CJoystick(m_level->Player(0)->Joystick().m_number));
    }
}

inline void CTextMessageHandler::SetPosition(float x, float y) {
    m_x = x;
    m_y = y;
}

inline void CTextMessageHandler::SetJoystickDoesNotNeedRestored() {
    m_joystickNeedsRestored = 0;
    m_restoreTimer = 0.0f;
}

inline void CTextMessageHandler::SetJoystickNeedsRestored() {
    m_joystickNeedsRestored = 1;
    m_restoreTimer = 0.5f;
}

// 0x801A2F28
inline CVexxTextMessage::CVexxTextMessage(const char* text, color tint, CActor* listener, float maximumWidth, int needsButton, int isFast, int canBeSkipped,
                                          int hasPages, float duration, const color* corners) {
    m_lineHeight = 21.599998f;
    m_visibleLines = (int)(CTextMessageHandler::m_MaximumTextHeight / m_lineHeight);
    m_maximumWidth = maximumWidth;
    m_topLine = 0;
    m_done = 0;
    m_silent = 0;
    m_isMenu = 0;
    ClearAllInputButtonsCanRespond();
    m_fast = isFast;
    m_canBeSkipped = canBeSkipped;
    m_hasPages = hasPages;
    m_choice = 0;
    m_age = 0.0f;
    m_line = 0;
    m_charTime = 0.0f;
    m_shown = 0;
    m_color = tint;
    if (corners != 0) {
        m_corners = *corners;
    } else {
        m_corners = tint;
    }
    m_needsButton = needsButton;
    m_heldTime = 0.0f;
    if (needsButton == 0 && duration == 0.0f) {
        m_duration = 3.0f;
    } else {
        m_duration = duration;
    }
    m_scrolling = 0;
    m_scroll = 0.0f;
    m_listener.link(listener);
    m_clock = 0.0f;
    m_length = AssignAndFormatText(text);
    m_charTimes = new float[m_length];
    m_promptScroll = 0.0f;
    m_waiting = 0;
    m_restoresJoystick = 0;
    SetRenderOrder(115);
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    m_privateSettings |= 0x2000;
}

inline void CVexxTextMessage::Setup() {
    CActor::Setup();
    CDialogBackground::DialogBackground(*m_level)->SlideIn();
    unknown115 = 2;
}

inline CVexxTextMessage::~CVexxTextMessage() {
    if (m_parent != 0) {
        if (CTextMessageHandler::m_Messages != 0) {
            CVexxTextMessage** found = find_PP16CVexxTextMessage_P16CVexxTextMessage___5x_stdFPP16CVexxTextMessagePP16CVexxTextMessageRCP16CVexxTextMessage(CTextMessageHandler::m_Messages->begin(), CTextMessageHandler::m_Messages->end(), this);
            if (found != CTextMessageHandler::m_Messages->end()) {
                CTextMessageHandler::m_Messages->erase(found);
            }
        }
    }
    delete[] m_charTimes;
}

inline void CVexxTextMessage::SearchAndReplaceText(const char* pattern, char replacement) {
    unsigned int position = m_text.find(pattern, 0);
    while (position != npos__Q25x_std6string) {
        m_text.replace(position, x_strlen__FPCc(pattern), 1, replacement);
        position = m_text.find(pattern, 0);
    }
}

inline void CVexxTextMessage::SetPosition(float x, float y) {
    m_x = x;
    m_y = y;
}

// The buttons count from 1.
inline void CVexxTextMessage::ClearAllInputButtonsCanRespond() {
    for (int i = 1; i <= 4; ++i) {
        ClearInputButtonCanRespond(i);
    }
}

inline void CVexxTextMessage::ClearInputButtonCanRespond(int button) { m_canRespond[button - 1] = 0; }
inline void CVexxTextMessage::SetInputButtonCanRespond(int button) { m_canRespond[button - 1] = 1; }
inline int CVexxTextMessage::InputButtonCanRespond(int button) { return m_canRespond[button - 1]; }
