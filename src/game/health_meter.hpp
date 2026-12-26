#ifndef GAME_HEALTH_METER_HPP
#define GAME_HEALTH_METER_HPP

// CHealthMeter: the health of Vexx as up to six wedges, the number of lives, and a marker that goes round the meter while a time runs down.
// The class and the functions without an address are named in the PS2 build. Member names are descriptive.
#include "game/screen_sprite.hpp"
#pragma interface

class CLevel;

class CHealthMeter : public CScreenSprite {
public:
    // INFERRED: the names of the values
    enum StateType { kHidden, kSlidingIn, kShown, kSlidingOut };

    struct CWedge {
        float m_scale;
        vector2 m_offset;
    };
    // A copy of the marker that fades away behind it
    struct CTrailItem {
        vector2 m_offset;
        float m_scale;   // 8
        float m_age;     // 12
        float m_fade;    // 16: of the alpha, per second
        float m_growth;  // 20: of the scale, per second
        float m_alpha;   // 24
        float m_speed;   // 28: upward
    };
    enum { kWedges = 6, kTrailItems = 15 };

    CHealthMeter();
    virtual ~CHealthMeter();         // 1: __dt__12CHealthMeterFv
    virtual void Update(float time); // 2: Update__12CHealthMeterFf
    virtual void Render();           // 3: Render__12CHealthMeterFv

    void Initialize();
    void LoadTextures();
    void UpdateBubbles(float time);    // moves the trail and adds to it
    void StartNewBubble();              // adds an item to the trail
    void RenderNumber(const char* text, const CLevel* level, float scaleX, float scaleY, float x, float y, float alpha) const;  // draws a number
    int GetDrowningInfo(float& left, float& total) const;  // the time of the marker; 0 when it does not run
    void Dismiss();              // hides the meter
    void Show(int isForced);
    void LockOn();              // shows the meter

    int m_flashStep;          // 80: of the last wedge
    float m_flashTime;        // 84
    float m_flashAlpha;       // 88
    float m_changeTime;       // 92: counts down after a change
    float m_health;           // 96
    int m_lives;              // 100
    float m_livesTime;        // 104: 0 to 1, a new number flies in
    float m_livesAlpha;       // 108
    int m_markerIsActive;     // 112
    float m_markerTime;       // 116: 0 to 1, the marker flies in
    float m_digitWidth;       // 120
    float m_timeToHide;       // 124: the meter is away while it is above 0
    int m_isShown;            // 128: Show
    int m_isAlsoShown;        // 132: LockOn
    float m_markerPlace;      // 136: 0 to 1, the part of the time that is left
    float m_timeLeft;         // 140
    vector2 m_shake;          // 144
    CScreenSprite* m_wedge;   // 152
    CWedge m_wedges[kWedges];           // 156
    CTrailItem m_trail[kTrailItems];    // 228
    int m_trailCount;         // 708
    vector2 m_markerOffset;   // 712
    int m_markerIsDrawn;      // 720
    float m_timeToTrail;      // 724: until the next item
    CScreenSprite* m_marker;  // 728
    vector2 m_hiddenPlace;    // 732
    vector2 m_shownPlace;     // 740
    float m_slideInTime;      // 748
    float m_slideOutTime;     // 752
    float m_showTime;         // 756
    float m_stateTime;        // 760
    int m_state;              // 764: StateType
    float m_slide;            // 768: 0 hidden to 1 shown
    vector2 m_livesOffset;    // 772
};

#endif
