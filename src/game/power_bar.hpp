#ifndef GAME_POWER_BAR_HPP
#define GAME_POWER_BAR_HPP

// CPowerBar: the power of Vexx on the screen, up to six bars of 100 points. Power that Vexx picks up floats up as a number, and the numbers add
// up to a total. The class and the functions without an address are named in the PS2 build. Member names are descriptive.
#include "game/screen_sprite.hpp"
#pragma interface

struct CCamera;

class CPowerBar : public CScreenSprite {
public:
    // INFERRED: the names of the values
    enum StateType { kHidden, kSlidingIn, kShown, kSlidingOut };

    // Power that was just gained: a number that floats up
    struct CGain {
        int m_amount;
        float m_time;  // 0 to 1
    };

    CPowerBar(const char* fileName, const char* fillFileName);
    virtual ~CPowerBar();
    virtual void Update(float time);
    virtual void Render();

    // Draws a text from right to left, with a shadow
    void RenderCounterValueAsText(const char* text, const CCamera* camera, float scaleX, float scaleY, float x, float y, float alpha);
    void UpdateGains(float time);   // moves the gains
    void AddGain(int amount);   // adds a gain
    void Dismiss(float time);   // hides the bars for a time; below 0 for ever

    vector2 m_hiddenPlace;   // 80
    vector2 m_shownPlace;    // 88
    float m_slideInTime;     // 96
    float m_slideOutTime;    // 100
    float unknown104;
    float m_stateTime;       // 108
    int m_state;             // 112: StateType
    float m_slide;           // 116: 0 hidden to 1 shown
    float m_timeToHide;      // 120: the bars are away while it is above 0
    float m_flashTime;       // 124: counts down while the power is full
    int m_collected;         // 128: the number of the player at the last update
    int m_total;             // 132
    float m_totalAlpha;      // 136
    int m_power;             // 140
    int m_maximum;           // 144
    float m_digitWidth;      // 148
    float m_pulses[6];       // 152: 0 to 1, a new bar grows
    CGain m_gains[3];        // 176
    int m_gainCount;         // 200
    CScreenSprite* m_fill;   // 204
};

#endif
