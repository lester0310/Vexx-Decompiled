#ifndef GAME_VEXX_TEXT_MESSAGE_HPP
#define GAME_VEXX_TEXT_MESSAGE_HPP
#pragma interface

// CVexxTextMessage: a text in the box at the bottom of the screen that appears letter by letter. CTextMessageHandler: shows the messages one after
// the other. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/actor.hpp"
#include "game/color.hpp"
#include "game/message_text.hpp"
#include "game/safe_ptr.hpp"

class CVexxTextMessage : public CActor {
public:
    CVexxTextMessage(const char* text, color tint, CActor* listener, float maximumWidth, int needsButton, int isFast, int canBeSkipped, int hasPages,
                     float duration, const color* corners);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual void Setup();             // 49
    virtual ~CVexxTextMessage();      // 91

    int AssignAndFormatText(const char* text);
    void SearchAndReplaceText(const char* pattern, char replacement);
    void SetPosition(float x, float y);
    void ClearAllInputButtonsCanRespond();
    void ClearInputButtonCanRespond(int button);
    void SetInputButtonCanRespond(int button);
    int InputButtonCanRespond(int button);

    safe_ptr<CActor> m_listener;  // 616: hears that the message has ended
    float m_x;                // 628
    float m_y;                // 632
    float m_age;              // 636
    float m_heldTime;         // 640
    int m_length;             // 644
    int m_shown;              // 648: letters
    float m_charTime;         // 652
    int m_lineCount;          // 656
    int m_visibleLines;       // 660
    int m_topLine;            // 664
    float m_lineHeight;       // 668
    float m_maximumWidth;     // 672
    int m_done;               // 676
    int m_silent;             // 680
    int m_waiting;            // 684: for a button, at a <pause>
    float m_promptScroll;     // 688
    float* m_charTimes;       // 692: when each letter appeared
    float m_clock;            // 696
    MessageText m_text;       // 700
    int m_scrolling;          // 704
    float m_scroll;           // 708
    int m_line;               // 712
    float m_duration;         // 716
    color m_color;            // 720
    color m_corners;          // 724
    int m_needsButton;        // 728
    int m_restoresJoystick;   // 732
    int m_fast;               // 736
    int m_canBeSkipped;       // 740
    int m_hasPages;           // 744: waits for a button when the box is full
    int m_isMenu;             // 748: the text has a <respond...>
    int m_canRespond[4];      // 752
    int m_choice;             // 768
};

class CScreenSprite;

class CTextMessageHandler : public CActor {
public:
    CTextMessageHandler();
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual void Setup();             // 49
    virtual void Reset();             // 66: Reset__19CTextMessageHandlerFv
    virtual ~CTextMessageHandler();   // 91

    void DeleteMessages();            // DeleteMessages__19CTextMessageHandlerFv: those of its level
    static void LoadButtons();        // LoadButtons__19CTextMessageHandlerFv
    static void DeleteButtons();      // DeleteButtons__19CTextMessageHandlerFv
    void Spawn(const char* text, color tint, CActor* listener, int needsButton, int isFast, int canBeSkipped, int hasPages, float duration, const color* corners);
    void SetPosition(float x, float y);
    void SetJoystickDoesNotNeedRestored();
    void SetJoystickNeedsRestored();

    int m_buttonReleased;        // 616
    float m_width;               // 620
    float m_height;              // 624
    float m_x;                   // 628
    float m_y;                   // 632
    CVexxTextMessage* m_message; // 636: the one on the screen
    float m_startX;              // 640
    float m_startY;              // 644
    float m_endX;                // 648
    float m_endY;                // 652
    float m_slideInTime;         // 656
    float m_slideOutTime;        // 660
    float m_holdTime;            // 664
    float m_stateTime;           // 668
    int m_state;                 // 672: 0 hidden, 1 slides in, 2 shown, 3 slides out
    float m_slide;               // 676
    float m_elapsed;             // 680
    float m_restoreTimer;        // 684
    int m_joystickNeedsRestored; // 688

    static Messages* m_Messages;        // wait to be shown
    static float m_MaximumTextWidth;
    static float m_MaximumTextHeight;
    static int m_AstaranFontId;
    static int m_EnglishFontId;
    static int m_ClipTop;               // the box on the screen
    static int m_ClipLeft;
    static int m_ClipBottom;
    static int m_ClipRight;
    static CScreenSprite* m_ButtonSprites[11];  // INFERRED name: the pictures of the buttons
};

#endif
