#ifndef GAME_WIDGET_CLASS_HPP
#define GAME_WIDGET_CLASS_HPP

// CWidget: a text or a picture of a menu, on the shared CActor. The functions are in widget.cpp, which has an older form of the class.
// Class and function names are from the PS2 build, the order of the virtual functions from the method table (0x802AEFE8). INFERRED: the return
// types and the member names. A member unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface

#include "game/actor.hpp"
#include "game/color.hpp"
#include "game/text_id.hpp"

class CWidget : public CActor {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;

    CWidget(const char* name, const char* className, const char* geometryFileName);
    CWidget(unsigned int state, const char* text);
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
    virtual int HandleAccept();                                                                      // 102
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
    CWidget* FindFocusAbove(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusBelow(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusLeft(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusRight(float tolerance, int wraps, int controller) const;
    void SetSprite(const char* name);
    void AddTextSubstitution(class CTextSubstitution* substitution);
    void ClearSubstitutions();

    char unknown616[16];
    unsigned int m_state;     // 632
    char unknown636[20];
    float m_width, m_height;  // 656
    float m_x, m_offsetX;     // 664: in the parent, in parts of its size; and what is added, in parts of the size of this widget
    float m_y, m_offsetY;     // 672: the same from top to bottom
    const char* m_text;       // 680: an x_std::string
    CTextId m_textId;         // 684
    char unknown692[28];
    float m_letterWidth, m_letterHeight;  // 720: properties "w_fsx" and "w_fsy"
    float m_shadowX, m_shadowY;  // 728: properties "w_dsx" and "w_dsy"
    float m_shownX, m_shownY; // 736: the part of the text that is shown
    float m_margins[4];       // 744: properties "w_u1", "w_v1", "w_u2" and "w_v2"
    int m_font;               // 760
    color m_background;       // 764
    color m_color;            // 768: property "w_fc"
    color m_shadowColor;      // 772: property "w_fbc"
    char unknown776[56];
};

#endif
