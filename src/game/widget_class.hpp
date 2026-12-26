#ifndef GAME_WIDGET_CLASS_HPP
#define GAME_WIDGET_CLASS_HPP

// CWidget: a text or a picture of a menu, on the shared CActor. Widget.cpp has the functions and writes the method table.
// Class and function names are from the PS2 build, the order of the virtual functions from the method table (0x802AEFE8). INFERRED: the return
// types and the member names. A member unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface

#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/color.hpp"
#include "game/history_item.hpp"
#include "game/text_id.hpp"

class CScreenSprite;
class CTextSubstitution;
struct vector2;

class CWidget : public CActor {
public:
    enum State {                     // INFERRED: the names, from the functions that test them
        kCanHaveFocus = 1,
        kFollowsAcross = 4,          // stands after the widget before it
        kFollowsDown = 8,
        kPlaceFromSiblingAcross = 16, // the place counts from the widget before it, not from the parent
        kPlaceFromSiblingDown = 32,
        kFixedAcross = 64,           // the place is on the screen
        kFixedDown = 128,
        kSizeFromSiblingAcross = 256,
        kSizeFromSiblingDown = 512,
        kIsIgnored = 4096,           // by the places and sizes of the others
        kWrapsDown = 0x8000,         // the focus goes from the last one to the first one
        kWrapsAcross = 0x10000,
        kQuitsOnCancel = 0x20000,
        kQuitsOnAccept = 0x40000,
        kEndsOnQuit = 0x80000,
        kHasLines = 0x100000         // the text can have more than one line
    };
    // Repeats buttons that are held. INFERRED: the names
    struct CAutoRepeat {
        unsigned int m_buttons;      // 0: that repeat
        float m_delay;               // 4: before the first time
        float m_factor;              // 8: of the time between two
        float m_least;               // 12: time between two
        int m_held;                  // 16
        float m_time;                // 20: between two, now
        float m_timeLeft;            // 24
    };
    // x_std::vector<CTextSubstitution*>. The library has its functions.
    struct CSubstitutions {
        struct Allocator {
            Allocator();
        };
        CSubstitutions(const Allocator& allocator = Allocator()) __asm__(
            "__ct__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCQ25x_std31allocator_P17CTextSubstitution_");
        ~CSubstitutions();
        void push_back(CTextSubstitution* const& value) __asm__(
            "push_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCP17CTextSubstitution");
        void pop_back() __asm__("pop_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv");
        CTextSubstitution*& back();
        bool any() const;

        int m_allocator;
        CTextSubstitution** m_first;  // 4
        CTextSubstitution** m_last;   // 8
        CTextSubstitution** m_end;    // 12
    };
    // Owns the picture. INFERRED: the name
    struct CSpritePointer {
        CSpritePointer();
        ~CSpritePointer();
        void Set(CScreenSprite* sprite);

        CScreenSprite* m_object;
    };
    // A point of the picture, in parts of its size. INFERRED: an array of objects; retail has the loop that makes one.
    struct CTexturePoint {
        CTexturePoint();

        float m_u, m_v;
    };

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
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
    virtual int HandleQuit();                                                        // 106
    virtual int HandleButtonsJustPressed(unsigned int pressed, unsigned int held);   // 107
    virtual int HandleButtonsJustReleased(unsigned int released, unsigned int held); // 108
    virtual int HandleGotFocus();                                                    // 109
    virtual int HandleLosingFocus();                                                 // 110
    virtual void Finalize();                                                         // 111: computes the places and sizes

    void Initialize();
    const char* FinalText() const;
    vector2 ContentNaturalSize(int font) const;
    void RenderBackgroundFill();
    void RenderSprite(int hasText);
    void RenderText(const char* text, color face, float shiftX, float shiftY, color edge);
    void FinalizeX();
    void FinalizeY();
    void FinalizeMiscellaneous();
    void UpdateInput(float time, CJoystick joystick);
    void RestartAutoRepeat();
    CWidget* FinalFocus();
    void ChangeFocus(CWidget* target);
    CWidget* PreviousActiveSibling(unsigned int ignoredState);
    CWidget* FindFocusAfter(CWidget* from, int wraps);
    CWidget* FindFocusBefore(CWidget* from, int wraps);
    CWidget* FindFocusAbove(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusBelow(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusLeft(float tolerance, int wraps, int controller) const;
    CWidget* FindFocusRight(float tolerance, int wraps, int controller) const;
    void LoadSprite();
    void SetSprite(const char* name);
    void AddTextSubstitution(CTextSubstitution* substitution);
    void ClearSubstitutions();
    void Quit();                     // Quit__7CWidgetFv: calls HandleQuit

    int unknown616;
    int m_isFinal;                   // 620: Finalize was called
    int unknown624;
    float m_age;                     // 628
    unsigned int m_state;            // 632: State
    int m_options;                   // 636: property "w_sp"; 1 can have the focus, 2 sets 0x800000 of the state, 4 a picture for each language
    unsigned char m_controllers;     // 640: property "w_wc"; a bit for each one that can give it the focus, 0 for all
    int m_alignX;                    // 644: property "w_xlay"; 1 centre, 3 right
    int m_alignY;                    // 648: property "w_ylay"; 1 centre, 3 bottom
    int (*m_acceptFunction)(CWidget* widget);  // 652: HandleAccept calls it
    float m_width, m_height;         // 656: in parts of the size of the parent; 0 for the size of the content
    float m_x, m_offsetX;            // 664: in the parent, in parts of its size; and what is added, in parts of the size of this widget
    float m_y, m_offsetY;            // 672: the same from top to bottom
    x_std::string m_text;            // 680: property "w_t"
    CTextId m_textId;                // 684: properties "w_tmf" and "w_tmn"
    CHistoryItem m_textHistory;      // 692: properties "w_thf" and "w_thi"; its value is added to the number of the text
    CSubstitutions m_substitutions;  // 700
    CSpritePointer m_sprite;         // 716
    float m_letterWidth, m_letterHeight;  // 720: properties "w_fsx" and "w_fsy"
    float m_shadowX, m_shadowY;      // 728: properties "w_dsx" and "w_dsy"
    float m_shownX, m_shownY;        // 736: the part of the text that is shown
    CTexturePoint m_corners[2];      // 744: properties "w_u1", "w_v1", "w_u2" and "w_v2"
    int m_font;                      // 760: property "w_fon"
    color m_background;              // 764: properties "w_bc" and "w_ba"
    color m_color;                   // 768: property "w_fc"
    color m_edgeColor;               // 772: property "w_fbc"
    color m_shadowColor;             // 776: property "w_dsc"
    CAutoRepeat* m_autoRepeat;       // 780

    // What Finalize computes: with the parent, in points of the screen
    float m_finalX, m_finalY;        // 784
    float m_finalWidth, m_finalHeight;  // 792
    float m_finalAlpha;              // 800
    float m_finalScaleX, m_finalScaleY;  // 804
    int m_finalFont;                 // 812
    color m_finalColor;              // 816
    color m_finalEdgeColor;          // 820
    CWidget* m_focus;                // 824: the child with the focus
    x_std::string m_spriteName;      // 828: property "w_bm"
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "widget_class_inlines"
inline CWidget::CSubstitutions::Allocator::Allocator() {}
inline CTextSubstitution*& CWidget::CSubstitutions::back() { return m_last[-1]; }
inline bool CWidget::CSubstitutions::any() const { return m_last > m_first; }
inline CWidget::CSpritePointer::CSpritePointer() : m_object(0) {}
inline CWidget::CTexturePoint::CTexturePoint() {}
#pragma interface

#endif
