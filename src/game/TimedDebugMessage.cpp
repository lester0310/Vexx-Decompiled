// Vexx (GJXP51) - CTimedDebugMessage: a text that stays on the screen for some time, above the older ones
// INFERRED: the file name, from the class.
// Range: 0x801240EC - 0x80124384 (664 bytes, 4 functions). Built with -mps-float.
#pragma implementation "timed_debug_message.hpp"
#pragma implementation "predefined_link_events_parts.hpp"
#include "game/timed_debug_message.hpp"

// No code of the game reads these
extern "C" {
extern const float lbl_8026E704 = 0.0f;
extern const float lbl_8026E708 = 1.0f;
extern const float lbl_8026E70C = 40.0f;
extern const float lbl_8026E710 = 0.0f;
extern const float lbl_8026E714 = 40.0f;
extern const float lbl_8026E718 = 5.0f;
extern const float lbl_8026E71C = 1.0f;
extern const float lbl_8026E720 = 1.0f;
extern const float lbl_8026E724 = 10000.0f;
extern const float lbl_8026E728 = 60.0f;
extern const float lbl_8026E72C = 0.0f;
extern const float lbl_8026E730 = 0.5f;
extern const float lbl_8026E734 = 1.0f;
extern const float lbl_8026E738 = 30.0f;
extern const float lbl_8026E73C = 5.0f;
extern const float lbl_8026E740 = 1.0f;
extern const float lbl_8026E744 = 0.0f;
extern const char lbl_8026E748[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E774[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E790[] = "Filename not saved in release builds.";
extern const char lbl_8026E7B8[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
extern const char lbl_8026E810[] = "Blocking on an async load for CRC=%x.\n";
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026E838[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E864[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E880[] = "Filename not saved in release builds.";
}

extern "C" {
CTimedDebugMessage::CMessages *m_Messages__18CTimedDebugMessage = 0;  // all messages, or 0
CTimedDebugMessage** find_PP7CWidget_P18CTimedDebugMessage___5x_stdFPP7CWidgetPP7CWidgetRCP18CTimedDebugMessage(CTimedDebugMessage** first, CTimedDebugMessage** last, CTimedDebugMessage* const& message);  // x_std::find
void erase__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__FPP7CWidget(CTimedDebugMessage::CMessages*, CTimedDebugMessage** at);                                                    // erase
}

// 0x801240EC (284 bytes)
void CTimedDebugMessage::Update(float time) {
    float all = 1.0f;
    if (m_shownX < all) {
        float next = m_shownX + (time + time);
        float shown = next <= all ? next : all;
        m_shownX = shown;
        m_shownY = shown;
    }
    CMessages* messages = m_Messages__18CTimedDebugMessage;
    if (messages != 0) {
        // The newest message stands lowest.
        const float lineHeight = 0.05f;
        float before = 0.0f;
        float total = before;
        int isFound = 0;
        for (unsigned int i = 0; i < messages->size(); i++) {
            CTimedDebugMessage* message = (*messages)[i];
            if (message->m_level == m_level) {
                float height = message->m_scale.y * lineHeight;
                total += height;
                isFound = (isFound || message == this);
                if (!isFound) before += height;
            }
        }
        float* place = &m_y;
        place[0] = (0.9f - total) + before;
        place[1] = 0.0f;  // m_offsetY
    }
    CWidget::Update(time);
}

extern "C" const char lbl_8026E8B8[] = "Blocking on an async load for CRC=%x.\n";

// 0x80124208 (156 bytes)
CTimedDebugMessage::CTimedDebugMessage(const char* text, float time) : CWidget(0x400000, text) {
    SetTimer(time);
    m_x = 0.5f;
    m_offsetX = -0.5f;
    m_y = 1.0f;
    m_offsetY = -2.0f;
    m_shownX = 0.01f;
    m_shownY = 0.01f;
}

// 0x801242A4 (172 bytes)
CTimedDebugMessage::~CTimedDebugMessage() {
    if (m_Messages__18CTimedDebugMessage != 0) {
        CTimedDebugMessage** at = find_PP7CWidget_P18CTimedDebugMessage___5x_stdFPP7CWidgetPP7CWidgetRCP18CTimedDebugMessage(m_Messages__18CTimedDebugMessage->m_first, m_Messages__18CTimedDebugMessage->m_last, this);
        if (at != m_Messages__18CTimedDebugMessage->m_last) erase__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__FPP7CWidget(m_Messages__18CTimedDebugMessage, at);
        if (m_Messages__18CTimedDebugMessage->m_last <= m_Messages__18CTimedDebugMessage->m_first) {
            delete m_Messages__18CTimedDebugMessage;
            m_Messages__18CTimedDebugMessage = 0;
        }
    }
}

// 0x80124350 (52 bytes)
void CTimedDebugMessage::HandleTimer() { End(); }

extern "C" {
// The constants of a second constructor that is not in the game: the same as those of the first
extern const float lbl_8026E8F4[] = {0.5f, -0.5f, 1.0f, -2.0f, 0.01f};
// Strings of the inline functions in x_debug.hpp, emitted by this file
extern const char lbl_8026E908[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E934[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E950[] = "";
}
