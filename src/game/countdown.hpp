#ifndef GAME_COUNTDOWN_HPP
#define GAME_COUNTDOWN_HPP

// CCountdownDisplay: a clock on the screen that counts down or up, with a picture that slides in beside it. The level scripts start it by name, and hear when
// the time is over. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/actor.hpp"
#include "game/countdown_parts.hpp"
#include "game/owned_string.hpp"
#include "game/safe_ptr.hpp"
#pragma interface

struct CCountdownList;

class CCountdownDisplay : public CActor {
public:
    enum StateType { kAppearing, kRunning, kDisappearing };  // INFERRED: the names

    class CSlideInBehaviour : public CSlideInParts {
    public:
        void Update(float time);
    };

    CCountdownDisplay(float startTime, const char* name, CActor* owner, float rate, const char* fileName, const CSoundInfo* sound);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual void Setup();             // 49: Setup__17CCountdownDisplayFv
    virtual ~CCountdownDisplay();     // 91

    void fn_801E7E7C(float time);     // sets the time
    void SetStartTime(float startTime);
    void Pause(int isPaused);
    void UpdateState(float time);
    int BuildText(char* text);        // returns the whole seconds
    void RenderText(const char* text);
    void RenderSprite();
    void HandleCountdownExpiration();
    void HandleCountupExpiration();

    static CCountdownDisplay* Find(const char* name, const CLevel* level);
    static void Kill(const char* name, const CLevel* level);  // without a name: all of the level
    static void AddToGlobalList(CCountdownDisplay* display);
    static void RemoveFromGlobalList(CCountdownDisplay* display);

    static CCountdownList* m_AllCountdowns;

    int m_state;                 // 616: StateType
    float m_pulse;               // 620: time left of the larger digits
    int m_shownNumber;           // 624
    float m_alpha;               // 628
    int m_isPaused;              // 632
    CCountdownFormat m_format;   // 636
    OwnedString m_countdownName;  // 652
    float m_startTime;           // 656
    float m_time;                // 660
    safe_ptr<CActor> m_owner;    // 664
    float m_rate;                // 676: above 0 counts down
    CScreenSprite* m_sprite;     // 680
    CSlideInBehaviour m_slideIn; // 684
    float m_digitWidth;          // 724
    float m_pointWidth;          // 728
    const CSoundInfo* m_sound;   // 732
    int m_isInGhostShip;         // 736: no sound there
};

#endif
