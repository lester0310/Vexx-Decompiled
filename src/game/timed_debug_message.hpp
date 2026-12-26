#ifndef GAME_TIMED_DEBUG_MESSAGE_HPP
#define GAME_TIMED_DEBUG_MESSAGE_HPP
#pragma interface
// CTimedDebugMessage: a text that stays on the screen for some time. The method table belongs to another part of the game's data.
#include "game/widget_class.hpp"

class CTimedDebugMessage : public CWidget {
public:
    CTimedDebugMessage(const char* text, float time);
    virtual ~CTimedDebugMessage();
    virtual void Update(float time);
    virtual void HandleTimer();

    // x_std::vector<CTimedDebugMessage*>
    struct CMessages {
        ~CMessages();  // __dt__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__Fv
        unsigned int size() const { return (unsigned int)(m_last - m_first); }
        CTimedDebugMessage*& operator[](unsigned int i) { return m_first[i]; }

        int m_allocator;
        CTimedDebugMessage** m_first;
        CTimedDebugMessage** m_last;
        CTimedDebugMessage** m_end;
    };
};

#endif
