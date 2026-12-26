// Text message, 0x800EEB20 - 0x800EED68.
// INFERRED: the file name, from the class.
#pragma implementation "text_message.hpp"
#include "game/text_message.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80269F90[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269FBC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269FD8[] = "Filename not saved in release builds.";
extern const char lbl_8026A000[] = "Blocking on an async load for CRC=%x.\n";
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CTextMessage::CMessages* CTextMessage::m_Messages __attribute__((aligned(8))) = 0;
CWidget** FindMessage(CWidget** first, CWidget** last, CTextMessage* const& message) __asm__("find_PP7CWidget_P7CWidget___5x_stdFPP7CWidgetPP7CWidgetRCP7CWidget");  // x_std::find

// 0x800EEB20
CTextMessage::CTextMessage(const char* text, float time, float scale, int font, float x, float y, int horizontal, int vertical)
    : CWidget(0x400000, text) {
    if (time >= 0.0f) SetTimer(time);
    float across, down;
    switch (horizontal) {
    case kCentre:
    default: across = -0.5f; break;
    case kStart: across = 0.0f; break;
    case kEnd: across = -1.0f; break;
    }
    switch (vertical) {
    case kCentre:
    default: down = -0.5f; break;
    case kStart: down = 0.0f; break;
    case kEnd: down = -1.0f; break;
    }
    m_letterWidth = scale;
    m_letterHeight = scale;
    m_x = x;
    m_offsetX = across;
    m_y = y;
    m_offsetY = down;
    m_font = font;
}

// Constants that no function here reads: they belong to functions that the original linker removed.
extern "C" {
extern const float lbl_8026A034[] = {0.0f, -0.5f, -1.0f};
}

// 0x800EEC48
CTextMessage::~CTextMessage() {
    if (m_Messages) {
        CWidget** found = FindMessage(m_Messages->m_first, m_Messages->m_last, this);
        if (found != m_Messages->m_last) m_Messages->erase(found);
        if (m_Messages->m_last <= m_Messages->m_first) {
            delete m_Messages;
            m_Messages = 0;
        }
    }
}

// 0x800EECF4
// Name INFERRED (not recovered): describes what the code does.
void CTextMessage::HandleTimer() { End(); }

// 0x800EED28
void CTextMessage::Update(float time) { CWidget::Update(time); }

// 0x800EED48
void CTextMessage::Render() { CWidget::Render(); }
