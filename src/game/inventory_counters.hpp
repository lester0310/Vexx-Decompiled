#ifndef GAME_INVENTORY_COUNTERS_HPP
#define GAME_INVENTORY_COUNTERS_HPP

// The counters of the screen: a picture and the number of the things that Vexx has. The names of the classes and of the functions without an
// address are from the PS2 build. Member names are descriptive.
#include "game/screen_sprite.hpp"
#pragma interface

struct CCamera;

class CInventoryCounter : public CScreenSprite {
public:
    // INFERRED: the names of the values
    enum StateType { kHidden, kSlidingIn, kShown, kSlidingOut };

    CInventoryCounter(const char* fileName);
    virtual ~CInventoryCounter();        // 1
    virtual void Update(float time);     // 2
    virtual void Render();               // 3: Render__17CInventoryCounterFv
    virtual void fn_8015CDF4(int isNow); // 8: hides the counter
    virtual void fn_8015CE28();          // 9
    virtual int ValueToShow() = 0;       // 10

    void fn_8015C890(const char* text, const CCamera* camera, float scaleX, float scaleY, float x, float y, float alpha);  // draws a number

    int m_value;             // 80
    vector2 m_hiddenPlace;   // 84
    vector2 m_shownPlace;    // 92
    float m_slideInTime;     // 100
    float m_slideOutTime;    // 104
    float m_showTime;        // 108: not used
    float m_stateTime;       // 112
    int m_state;             // 116: StateType
    float m_slide;           // 120: 0 hidden to 1 shown
    float m_changeTime;      // 124: 0 to 1, a new number flies in
    float m_digitWidth;      // 128
    float m_timeToHide;      // 132: the counter is away while it is above 0
    int unknown136;          // 136: 1 after fn_8015CE28
};

class CShardCounter : public CInventoryCounter {
public:
    CShardCounter();
    virtual ~CShardCounter();
    virtual int ValueToShow();
    virtual void Render();
};

class CFragmentCounter : public CInventoryCounter {
public:
    CFragmentCounter();
    virtual ~CFragmentCounter();
    virtual int ValueToShow();
    virtual void Render();
};

class CHeartCounter : public CInventoryCounter {
public:
    CHeartCounter();
    virtual ~CHeartCounter();
    virtual int ValueToShow();
};

#endif
