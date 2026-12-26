#ifndef GAME_TEXT_MESSAGE_HPP
#define GAME_TEXT_MESSAGE_HPP
// CTextMessage: a text at a place of the screen that goes away after some time. Class and function names are from the PS2 build. Member names are
// descriptive. The symbols of the method table and of four functions have the wrong class name CCommonSelectMenu, which is another class of the
// PS2 build. CommonSelectMenu.cpp writes the method table.
#pragma interface
#include "game/widget_class.hpp"

class CTextMessage : public CWidget {
public:
    enum Alignment { kCentre, kStart, kEnd };  // INFERRED: the names. Start is left or top.

    // x_std::vector<CWidget*>
    struct CMessages {
        ~CMessages();  // __dt__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__Fv
        void erase(CWidget** position);

        int m_allocator;
        CWidget** m_first;
        CWidget** m_last;
        CWidget** m_end;
    };

    CTextMessage(const char* text, float time, float scale, int font, float x, float y, int horizontal, int vertical);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual void HandleTimer();       // 56
    virtual ~CTextMessage();          // 91

    static CMessages* m_Messages;     // all messages, or 0
};

#endif
