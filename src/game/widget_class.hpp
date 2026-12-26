#ifndef GAME_WIDGET_CLASS_HPP
#define GAME_WIDGET_CLASS_HPP

// CWidget: a text or a picture of a menu, on the shared CActor. The functions are in widget.cpp, which has an older form of the class.
// Class and function names are from the PS2 build, the order of the virtual functions from the method table (0x802AEFE8). INFERRED: the return
// types and the member names. A member unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface

#include "game/actor.hpp"
#include "game/text_id.hpp"

class CWidget : public CActor {
public:
    CWidget(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                 // 1
    virtual void Update(float time);                                                 // 2
    virtual void Render();                                                           // 5
    virtual int ParseProperty(CTextFileParser& parser);                              // 46
    virtual void Setup();                                                            // 49
    virtual void Begin();                                                            // 50
    virtual void End();                                                              // 55
    virtual ~CWidget();                                                              // 91
    virtual int HandleUp();                                                          // 98
    virtual int HandleDown();                                                        // 99
    virtual int HandleLeft();                                                        // 100
    virtual int HandleRight();                                                       // 101
    virtual int fn_800F3278();                                                       // 102
    virtual int HandleSelect();                                                      // 103
    virtual int HandleStart();                                                       // 104
    virtual int HandleCancel();                                                      // 105
    virtual void HandleQuit();                                                       // 106
    virtual int HandleButtonsJustPressed(unsigned int pressed, unsigned int held);   // 107
    virtual int HandleButtonsJustReleased(unsigned int released, unsigned int held); // 108
    virtual int HandleGotFocus();                                                    // 109
    virtual int HandleLosingFocus();                                                 // 110
    virtual void Finalize();                                                         // 111: computes the places and sizes

    const char* FinalText() const;

    char unknown616[64];
    const char* m_text;       // 680: an x_std::string
    CTextId m_textId;         // 684
    char unknown692[68];
    int m_font;               // 760
    char unknown764[68];
};

#endif
